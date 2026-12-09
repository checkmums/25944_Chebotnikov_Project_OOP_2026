#ifndef GLUKHAR_CATALOG_H
#define GLUKHAR_CATALOG_H

#include "MusicWork.h"

#include <cstddef>
#include <memory>
#include <vector>

class Catalog {
public:
    void add(std::unique_ptr<MusicWork> work);
    const MusicWork* findById(int id) const noexcept;
    const std::vector<std::unique_ptr<MusicWork>>& getWorks() const noexcept;
    std::size_t size() const noexcept;

private:
    std::vector<std::unique_ptr<MusicWork>> works_;
};

#endif
