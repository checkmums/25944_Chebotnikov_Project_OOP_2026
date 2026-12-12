#ifndef GLUKHAR_ALBUM_H
#define GLUKHAR_ALBUM_H

#include <string>

class Album {
public:
    Album(int id, std::string title, int performerId);

    int getId() const noexcept;
    const std::string& getTitle() const noexcept;
    int getPerformerId() const noexcept;

private:
    int id_;
    std::string title_;
    int performerId_;
};

#endif
