#ifndef GLUKHAR_SORT_STRATEGY_H
#define GLUKHAR_SORT_STRATEGY_H

#include "MusicWork.h"

class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual bool comesBefore(const MusicWork& first,
                             const MusicWork& second) const = 0;
};

class SortByTitle : public SortStrategy {
public:
    bool comesBefore(const MusicWork& first,
                     const MusicWork& second) const override;
};

class SortByDuration : public SortStrategy {
public:
    bool comesBefore(const MusicWork& first,
                     const MusicWork& second) const override;
};

#endif
