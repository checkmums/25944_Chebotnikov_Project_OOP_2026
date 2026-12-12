#ifndef GLUKHAR_PERFORMER_H
#define GLUKHAR_PERFORMER_H

#include <string>

class Performer {
public:
    Performer(int id, std::string name);

    int getId() const noexcept;
    const std::string& getName() const noexcept;

private:
    int id_;
    std::string name_;
};

#endif
