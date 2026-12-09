#include "Song.h"

#include <utility>

Song::Song(int id, std::string title, std::string author, int durationSeconds,
           std::string performer)
    : MusicWork(id, std::move(title), std::move(author), durationSeconds),
      performer_(std::move(performer)) {
    validateText(performer_, "Исполнитель");
}

const std::string& Song::getPerformer() const noexcept {
    return performer_;
}

std::string Song::getType() const {
    return "Песня";
}

std::string Song::getAdditionalInfo() const {
    return "Исполнитель: " + performer_;
}
