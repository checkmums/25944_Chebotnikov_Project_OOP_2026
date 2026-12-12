#ifndef GLUKHAR_MUSIC_WORK_H
#define GLUKHAR_MUSIC_WORK_H

#include <string>

class MusicWork {
public:
    MusicWork(int id, std::string title, std::string author, int durationSeconds,
              int performerId = 0, int albumId = 0);
    virtual ~MusicWork() = default;

    int getId() const noexcept;
    const std::string& getTitle() const noexcept;
    const std::string& getAuthor() const noexcept;
    int getDurationSeconds() const noexcept;
    int getPerformerId() const noexcept;
    int getAlbumId() const noexcept;
    std::string getFormattedDuration() const;
    void update(std::string title, std::string author, int durationSeconds);
    void updateReleaseInfo(int performerId, int albumId);

    virtual std::string getType() const = 0;
    virtual std::string getAdditionalInfo() const = 0;
    virtual void updateAdditionalInfo(std::string value) = 0;

protected:
    static void validateText(const std::string& value, const std::string& fieldName);

private:
    const int id_;
    std::string title_;
    std::string author_;
    int durationSeconds_;
    int performerId_;
    int albumId_;
};

#endif
