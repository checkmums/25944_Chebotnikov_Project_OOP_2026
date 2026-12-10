#ifndef GLUKHAR_CATALOG_H
#define GLUKHAR_CATALOG_H

#include "MusicWork.h"

#include <cstddef>
#include <memory>
#include <vector>

class Catalog {
public:
    void add(std::unique_ptr<MusicWork> work);
    MusicWork* findById(int id) noexcept;
    const MusicWork* findById(int id) const noexcept;
    bool removeById(int id);
    const std::vector<std::unique_ptr<MusicWork>>& getWorks() const noexcept;
    std::size_t size() const noexcept;

private:
    std::vector<std::unique_ptr<MusicWork>> works_;
};

#endif
