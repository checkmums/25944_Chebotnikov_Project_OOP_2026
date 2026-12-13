#include "Playlist.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

Playlist::Playlist(int id, std::string name)
    : id_(id), name_(std::move(name)) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID плейлиста должен быть положительным");
    }
    if (name_.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Название плейлиста не должно быть пустым");
    }
}

int Playlist::getId() const noexcept {
    return id_;
}

const std::string& Playlist::getName() const noexcept {
    return name_;
}

const std::vector<int>& Playlist::getWorkIds() const noexcept {
    return workIds_;
}

std::size_t Playlist::size() const noexcept {
    return workIds_.size();
}

bool Playlist::addWorkId(int workId) {
    if (workId <= 0) {
        throw std::invalid_argument("ID произведения должен быть положительным");
    }
    if (contains(workId)) {
        return false;
    }
    workIds_.push_back(workId);
    return true;
}

bool Playlist::removeWorkId(int workId) {
    const auto position = std::find(workIds_.begin(), workIds_.end(), workId);
    if (position == workIds_.end()) {
        return false;
    }
    workIds_.erase(position);
    return true;
}

bool Playlist::contains(int workId) const noexcept {
    return std::find(workIds_.begin(), workIds_.end(), workId) != workIds_.end();
}
