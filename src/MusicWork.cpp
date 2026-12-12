#include "MusicWork.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

MusicWork::MusicWork(int id, std::string title, std::string author, int durationSeconds,
                     int performerId, int albumId)
    : id_(id), title_(std::move(title)), author_(std::move(author)),
      durationSeconds_(durationSeconds), performerId_(performerId), albumId_(albumId) {
    if (id_ <= 0) {
        throw std::invalid_argument("Идентификатор должен быть положительным");
    }
    validateText(title_, "Название");
    validateText(author_, "Автор");
    if (durationSeconds_ <= 0) {
        throw std::invalid_argument("Продолжительность должна быть положительной");
    }
    if (performerId_ < 0 || albumId_ < 0) {
        throw std::invalid_argument("ID исполнителя и альбома не могут быть отрицательными");
    }
}

int MusicWork::getId() const noexcept {
    return id_;
}

const std::string& MusicWork::getTitle() const noexcept {
    return title_;
}

const std::string& MusicWork::getAuthor() const noexcept {
    return author_;
}

int MusicWork::getDurationSeconds() const noexcept {
    return durationSeconds_;
}

int MusicWork::getPerformerId() const noexcept {
    return performerId_;
}

int MusicWork::getAlbumId() const noexcept {
    return albumId_;
}

std::string MusicWork::getFormattedDuration() const {
    std::ostringstream result;
    result << durationSeconds_ / 60 << ':'
           << std::setfill('0') << std::setw(2) << durationSeconds_ % 60;
    return result.str();
}

void MusicWork::update(std::string title, std::string author, int durationSeconds) {
    validateText(title, "Название");
    validateText(author, "Автор");
    if (durationSeconds <= 0) {
        throw std::invalid_argument("Продолжительность должна быть положительной");
    }

    title_ = std::move(title);
    author_ = std::move(author);
    durationSeconds_ = durationSeconds;
}

void MusicWork::updateReleaseInfo(int performerId, int albumId) {
    if (performerId <= 0) {
        throw std::invalid_argument("ID исполнителя должен быть положительным");
    }
    if (albumId < 0) {
        throw std::invalid_argument("ID альбома не может быть отрицательным");
    }

    performerId_ = performerId;
    albumId_ = albumId;
}

void MusicWork::validateText(const std::string& value, const std::string& fieldName) {
    if (value.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument(fieldName + ": значение не должно быть пустым");
    }
}
