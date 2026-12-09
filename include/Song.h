#ifndef GLUKHAR_SONG_H
#define GLUKHAR_SONG_H

#include "MusicWork.h"

class Song : public MusicWork {
public:
    Song(int id, std::string title, std::string author, int durationSeconds,
         std::string performer);

    const std::string& getPerformer() const noexcept;
    std::string getType() const override;
    std::string getAdditionalInfo() const override;

private:
    std::string performer_;
};

#endif
