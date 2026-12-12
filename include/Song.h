#ifndef GLUKHAR_SONG_H
#define GLUKHAR_SONG_H

#include "MusicWork.h"

class Song : public MusicWork {
public:
    Song(int id, std::string title, std::string author, int durationSeconds,
         bool explicitContent, int performerId = 0, int albumId = 0);

    bool hasExplicitContent() const noexcept;
    std::string getType() const override;
    std::string getAdditionalInfo() const override;
    void updateAdditionalInfo(std::string value) override;

private:
    bool explicitContent_;
};

#endif
