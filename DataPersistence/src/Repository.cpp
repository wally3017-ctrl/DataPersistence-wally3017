#include "Repository.h"
#include <stdexcept>

Repository::Repository(IJsonStorage& storage)
    : storage_(storage) {}

// ─── 내부 헬퍼 ──────────────────────────────────────────────────────────────

Employee Repository::fromJson(const nlohmann::json& j) {
    return {
        j.at("id").get<int>(),
        j.at("name").get<std::string>(),
        j.at("department").get<std::string>(),
        j.at("salary").get<int>()
    };
}

nlohmann::json Repository::toJson(const Employee& e) {
    return {
        {"id",         e.id},
        {"name",       e.name},
        {"department", e.department},
        {"salary",     e.salary}
    };
}

int Repository::nextId() {
    auto j = storage_.load();
    int maxId = 0;
    for (const auto& item : j.at("employees")) {
        int id = item.at("id").get<int>();
        if (id > maxId) maxId = id;
    }
    return maxId + 1;
}

// ─── CRUD ───────────────────────────────────────────────────────────────────

void Repository::create(const Employee& emp) {
    auto j = storage_.load();
    Employee newEmp = emp;
    newEmp.id = nextId();
    j.at("employees").push_back(toJson(newEmp));
    storage_.save(j);
}

std::vector<Employee> Repository::readAll() {
    auto j = storage_.load();
    std::vector<Employee> result;
    for (const auto& item : j.at("employees")) {
        result.push_back(fromJson(item));
    }
    return result;
}

std::optional<Employee> Repository::readById(int id) {
    auto j = storage_.load();
    for (const auto& item : j.at("employees")) {
        if (item.at("id").get<int>() == id) {
            return fromJson(item);
        }
    }
    return std::nullopt;
}

std::vector<Employee> Repository::readByKey(const std::string& field, const std::string& value) {
    auto j = storage_.load();
    std::vector<Employee> result;
    for (const auto& item : j.at("employees")) {
        if (!item.contains(field)) continue;
        const auto& v = item.at(field);
        bool match = v.is_string() ? v.get<std::string>() == value
                                   : v.dump() == value;
        if (match) result.push_back(fromJson(item));
    }
    return result;
}

bool Repository::update(int id, const Employee& emp) {
    auto j = storage_.load();
    for (auto& item : j.at("employees")) {
        if (item.at("id").get<int>() == id) {
            item["name"]       = emp.name;
            item["department"] = emp.department;
            item["salary"]     = emp.salary;
            storage_.save(j);
            return true;
        }
    }
    return false;
}

bool Repository::remove(int id) {
    auto j = storage_.load();
    auto& arr = j.at("employees");
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        if ((*it).at("id").get<int>() == id) {
            arr.erase(it);
            storage_.save(j);
            return true;
        }
    }
    return false;
}
