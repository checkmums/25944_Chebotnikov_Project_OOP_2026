#include "DemoData.h"

#include "Song.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(DemoDataTest, FillsEmptyCatalog) {
    Catalog catalog;

    fillWithDemoData(catalog);

    EXPECT_EQ(catalog.getPerformers().size(), 9);
    EXPECT_EQ(catalog.getAlbums().size(), 14);
    EXPECT_EQ(catalog.size(), 58);
    EXPECT_EQ(catalog.getPlaylists().size(), 4);

    const MusicWork* dynasty = catalog.findById(2);
    ASSERT_NE(dynasty, nullptr);
    EXPECT_EQ(dynasty->getTitle(), "ДИНАСТИЯ");
    EXPECT_EQ(dynasty->getAuthor(), "VILLIAN, madk1d");
    EXPECT_EQ(dynasty->getDurationSeconds(), 150);
    EXPECT_EQ(dynasty->getAlbumId(), 2);

    const auto* song = dynamic_cast<const Song*>(dynasty);
    ASSERT_NE(song, nullptr);
    EXPECT_TRUE(song->hasExplicitContent());

    const Album* bratland = catalog.findAlbumById(10);
    ASSERT_NE(bratland, nullptr);
    EXPECT_EQ(bratland->getTitle(), "BRATLAND");
    EXPECT_EQ(bratland->getPerformerId(), 3);

    const MusicWork* hollaHolla = catalog.findById(48);
    ASSERT_NE(hollaHolla, nullptr);
    EXPECT_EQ(hollaHolla->getTitle(), "Holla Holla");
    EXPECT_EQ(hollaHolla->getPerformerId(), 1);
}

TEST(DemoDataTest, RejectsNonEmptyCatalog) {
    Catalog catalog;
    catalog.addPerformer(Performer(100, "Исполнитель"));

    EXPECT_THROW(fillWithDemoData(catalog), std::invalid_argument);
}
