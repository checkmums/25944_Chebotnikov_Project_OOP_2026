#ifndef GLUKHAR_PLAYLIST_H
#define GLUKHAR_PLAYLIST_H

#include <cstddef>
#include <string>
#include <vector>

class Playlist {
public:
    Playlist(int id, std::string name);

    int getId() const noexcept;
    const std::string& getName() const noexcept;
    const std::vector<int>& getWorkIds() const noexcept;
    std::size_t size() const noexcept;

    bool addWorkId(int workId);
    bool removeWorkId(int workId);
    bool contains(int workId) const noexcept;

private:
    int id_;
    std::string name_;
    std::vector<int> workIds_;
};

#endif
