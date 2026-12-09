#include "InstrumentalWork.h"
#include "Song.h"

#include <gtest/gtest.h>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

TEST(SongTest, StoresCommonAndSpecificData) {
    const Song song(1, "Первый снег", "Алексей Волков", 185, "Север");
    EXPECT_EQ(song.getId(), 1);
    EXPECT_EQ(song.getTitle(), "Первый снег");
    EXPECT_EQ(song.getAuthor(), "Алексей Волков");
    EXPECT_EQ(song.getDurationSeconds(), 185);
    EXPECT_EQ(song.getPerformer(), "Север");
}

TEST(InstrumentalWorkTest, StoresCommonAndSpecificData) {
    const InstrumentalWork work(2, "Вечерний город", "Анна Соколова", 242, "Фортепиано");
    EXPECT_EQ(work.getId(), 2);
    EXPECT_EQ(work.getTitle(), "Вечерний город");
    EXPECT_EQ(work.getAuthor(), "Анна Соколова");
    EXPECT_EQ(work.getDurationSeconds(), 242);
    EXPECT_EQ(work.getInstrument(), "Фортепиано");
}

TEST(MusicWorkTest, DispatchesSongMethodsThroughBasePointer) {
    const std::unique_ptr<MusicWork> work =
        std::make_unique<Song>(1, "Track", "Author", 60, "Performer");
    EXPECT_EQ(work->getType(), "Песня");
    EXPECT_EQ(work->getAdditionalInfo(), "Исполнитель: Performer");
}

TEST(MusicWorkTest, DispatchesInstrumentalMethodsThroughBasePointer) {
    const std::unique_ptr<MusicWork> work =
        std::make_unique<InstrumentalWork>(1, "Track", "Author", 60, "Guitar");
    EXPECT_EQ(work->getType(), "Инструментальная композиция");
    EXPECT_EQ(work->getAdditionalInfo(), "Основной инструмент: Guitar");
}

TEST(MusicWorkTest, RejectsNonPositiveIdsForBothTypes) {
    for (const int id : {0, -1, std::numeric_limits<int>::min()}) {
        EXPECT_THROW(Song(id, "Track", "Author", 60, "Performer"), std::invalid_argument);
        EXPECT_THROW(InstrumentalWork(id, "Track", "Author", 60, "Guitar"),
                     std::invalid_argument);
    }
}

TEST(MusicWorkTest, RejectsEmptyOrWhitespaceTitleForBothTypes) {
    for (const std::string title : {"", " ", "\t\n\r\f\v"}) {
        EXPECT_THROW(Song(1, title, "Author", 60, "Performer"), std::invalid_argument);
        EXPECT_THROW(InstrumentalWork(1, title, "Author", 60, "Guitar"),
                     std::invalid_argument);
    }
}

TEST(MusicWorkTest, RejectsEmptyOrWhitespaceAuthorForBothTypes) {
    for (const std::string author : {"", "   ", "\t\n"}) {
        EXPECT_THROW(Song(1, "Track", author, 60, "Performer"), std::invalid_argument);
        EXPECT_THROW(InstrumentalWork(1, "Track", author, 60, "Guitar"),
                     std::invalid_argument);
    }
}

TEST(MusicWorkTest, RejectsNonPositiveDurationForBothTypes) {
    for (const int duration : {0, -1, std::numeric_limits<int>::min()}) {
        EXPECT_THROW(Song(1, "Track", "Author", duration, "Performer"),
                     std::invalid_argument);
        EXPECT_THROW(InstrumentalWork(1, "Track", "Author", duration, "Guitar"),
                     std::invalid_argument);
    }
}

TEST(SongTest, RejectsEmptyOrWhitespacePerformer) {
    for (const std::string performer : {"", "   ", "\t\n"}) {
        EXPECT_THROW(Song(1, "Track", "Author", 60, performer), std::invalid_argument);
    }
}

TEST(InstrumentalWorkTest, RejectsEmptyOrWhitespaceInstrument) {
    for (const std::string instrument : {"", "   ", "\t\n"}) {
        EXPECT_THROW(InstrumentalWork(1, "Track", "Author", 60, instrument),
                     std::invalid_argument);
    }
}

TEST(MusicWorkTest, FormatsDurationAcrossMinuteBoundaries) {
    const int durations[] = {1, 59, 60, 61, 185, 3600};
    const std::string expected[] = {"0:01", "0:59", "1:00", "1:01", "3:05", "60:00"};
    for (int i = 0; i < 6; ++i) {
        const Song song(1, "Track", "Author", durations[i], "Performer");
        EXPECT_EQ(song.getFormattedDuration(), expected[i]);
    }
}

TEST(MusicWorkTest, AcceptsPositiveIntegerLimitsWithoutDurationOverflow) {
    const int maximum = std::numeric_limits<int>::max();
    const Song song(maximum, "Track", "Author", maximum, "Performer");
    EXPECT_EQ(song.getId(), maximum);
    EXPECT_EQ(song.getFormattedDuration(), "35791394:07");
}

TEST(MusicWorkTest, KeepsOriginalTextWithoutTrimming) {
    const Song song(1, "  Ночной трек  ", "Автор", 60, "Исполнитель");
    EXPECT_EQ(song.getTitle(), "  Ночной трек  ");
}
