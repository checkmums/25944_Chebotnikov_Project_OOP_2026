#include "SortStrategy.h"

#include "TextUtils.h"

bool SortByTitle::comesBefore(const MusicWork& first,
                              const MusicWork& second) const {
    const std::string firstTitle = normalizeText(first.getTitle());
    const std::string secondTitle = normalizeText(second.getTitle());

    if (firstTitle == secondTitle) {
        return first.getId() < second.getId();
    }
    return firstTitle < secondTitle;
}

bool SortByDuration::comesBefore(const MusicWork& first,
                                 const MusicWork& second) const {
    if (first.getDurationSeconds() == second.getDurationSeconds()) {
        return first.getId() < second.getId();
    }
    return first.getDurationSeconds() < second.getDurationSeconds();
}
