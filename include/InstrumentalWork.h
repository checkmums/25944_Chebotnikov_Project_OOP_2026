#ifndef GLUKHAR_INSTRUMENTAL_WORK_H
#define GLUKHAR_INSTRUMENTAL_WORK_H

#include "MusicWork.h"

class InstrumentalWork : public MusicWork {
public:
    InstrumentalWork(int id, std::string title, std::string author,
                     int durationSeconds, std::string instrument,
                     int performerId = 0, int albumId = 0);

    const std::string& getInstrument() const noexcept;
    std::string getType() const override;
    std::string getAdditionalInfo() const override;
    void updateAdditionalInfo(std::string value) override;

private:
    std::string instrument_;
};

#endif
