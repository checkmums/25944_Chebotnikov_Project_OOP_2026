#include "Performer.h"

#include <stdexcept>
#include <utility>

Performer::Performer(int id, std::string name)
    : id_(id), name_(std::move(name)) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID исполнителя должен быть положительным");
    }
    if (name_.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Имя исполнителя не должно быть пустым");
    }
}

int Performer::getId() const noexcept {
    return id_;
}

const std::string& Performer::getName() const noexcept {
    return name_;
}
