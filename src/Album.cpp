#include "Album.h"

#include <stdexcept>
#include <utility>

Album::Album(int id, std::string title, int performerId)
    : id_(id), title_(std::move(title)), performerId_(performerId) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID альбома должен быть положительным");
    }
    if (title_.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Название альбома не должно быть пустым");
    }
    if (performerId_ <= 0) {
        throw std::invalid_argument("ID исполнителя должен быть положительным");
    }
}

int Album::getId() const noexcept {
    return id_;
}

const std::string& Album::getTitle() const noexcept {
    return title_;
}

int Album::getPerformerId() const noexcept {
    return performerId_;
}
