#include "Catalog.h"

#include <stdexcept>
#include <utility>

void Catalog::add(std::unique_ptr<MusicWork> work) {
    if (!work) {
        throw std::invalid_argument("Нельзя добавить пустой указатель");
    }
    if (findById(work->getId()) != nullptr) {
        throw std::invalid_argument("Произведение с таким идентификатором уже существует");
    }
    works_.push_back(std::move(work));
}

MusicWork* Catalog::findById(int id) noexcept {
    for (const auto& work : works_) {
        if (work->getId() == id) {
            return work.get();
        }
    }
    return nullptr;
}

const MusicWork* Catalog::findById(int id) const noexcept {
    for (const auto& work : works_) {
        if (work->getId() == id) {
            return work.get();
        }
    }
    return nullptr;
}

bool Catalog::removeById(int id) {
    for (auto position = works_.begin(); position != works_.end(); ++position) {
        if ((*position)->getId() == id) {
            works_.erase(position);
            return true;
        }
    }
    return false;
}

const std::vector<std::unique_ptr<MusicWork>>& Catalog::getWorks() const noexcept {
    return works_;
}

std::size_t Catalog::size() const noexcept {
    return works_.size();
}
