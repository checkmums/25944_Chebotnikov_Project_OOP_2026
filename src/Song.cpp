#include "Song.h"

#include <stdexcept>
#include <utility>

Song::Song(int id, std::string title, std::string author, int durationSeconds,
           bool explicitContent)
    : MusicWork(id, std::move(title), std::move(author), durationSeconds),
      explicitContent_(explicitContent) {}

bool Song::hasExplicitContent() const noexcept {
    return explicitContent_;
}

std::string Song::getType() const {
    return "Песня";
}

std::string Song::getAdditionalInfo() const {
    if (explicitContent_) {
        return "Нецензурная лексика: да";
    }
    return "Нецензурная лексика: нет";
}

void Song::updateAdditionalInfo(std::string value) {
    if (value == "да" || value == "Да") {
        explicitContent_ = true;
    } else if (value == "нет" || value == "Нет") {
        explicitContent_ = false;
    } else {
        throw std::invalid_argument("Введите 'да' или 'нет'");
    }
}
