#include "InstrumentalWork.h"

#include <utility>

InstrumentalWork::InstrumentalWork(int id, std::string title, std::string author,
                                 int durationSeconds, std::string instrument,
                                 int performerId, int albumId)
    : MusicWork(id, std::move(title), std::move(author), durationSeconds,
                performerId, albumId),
      instrument_(std::move(instrument)) {
    validateText(instrument_, "Инструмент");
}

const std::string& InstrumentalWork::getInstrument() const noexcept {
    return instrument_;
}

std::string InstrumentalWork::getType() const {
    return "Инструментальная композиция";
}

std::string InstrumentalWork::getAdditionalInfo() const {
    return "Основной инструмент: " + instrument_;
}

void InstrumentalWork::updateAdditionalInfo(std::string value) {
    validateText(value, "Инструмент");
    instrument_ = std::move(value);
}
