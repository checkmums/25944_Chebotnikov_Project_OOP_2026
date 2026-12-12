#include "Album.h"
#include "Catalog.h"
#include "Performer.h"
#include "Song.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(PerformerTest, StoresData) {
    const Performer performer(1, "Northern Lights");

    EXPECT_EQ(performer.getId(), 1);
    EXPECT_EQ(performer.getName(), "Northern Lights");
}

TEST(PerformerTest, RejectsInvalidData) {
    EXPECT_THROW(Performer(0, "Artist"), std::invalid_argument);
    EXPECT_THROW(Performer(1, ""), std::invalid_argument);
    EXPECT_THROW(Performer(1, "   "), std::invalid_argument);
}

TEST(AlbumTest, StoresData) {
    const Album album(2, "First Album", 1);

    EXPECT_EQ(album.getId(), 2);
    EXPECT_EQ(album.getTitle(), "First Album");
    EXPECT_EQ(album.getPerformerId(), 1);
}

TEST(AlbumTest, RejectsInvalidData) {
    EXPECT_THROW(Album(0, "Album", 1), std::invalid_argument);
    EXPECT_THROW(Album(1, "", 1), std::invalid_argument);
    EXPECT_THROW(Album(1, "Album", 0), std::invalid_argument);
}

TEST(DirectoryTest, StoresAndFindsPerformer) {
    Catalog catalog;
    catalog.addPerformer(Performer(1, "Artist"));

    ASSERT_NE(catalog.findPerformerById(1), nullptr);
    EXPECT_EQ(catalog.findPerformerById(1)->getName(), "Artist");
    EXPECT_EQ(catalog.getPerformers().size(), 1u);
}

TEST(DirectoryTest, RejectsDuplicatePerformerId) {
    Catalog catalog;
    catalog.addPerformer(Performer(1, "First"));

    EXPECT_THROW(catalog.addPerformer(Performer(1, "Second")), std::invalid_argument);
}

TEST(DirectoryTest, StoresAlbumForExistingPerformer) {
    Catalog catalog;
    catalog.addPerformer(Performer(1, "Artist"));
    catalog.addAlbum(Album(10, "Album", 1));

    ASSERT_NE(catalog.findAlbumById(10), nullptr);
    EXPECT_EQ(catalog.findAlbumById(10)->getTitle(), "Album");
    EXPECT_EQ(catalog.getAlbums().size(), 1u);
}

TEST(DirectoryTest, RejectsAlbumWithUnknownPerformer) {
    Catalog catalog;

    EXPECT_THROW(catalog.addAlbum(Album(10, "Album", 99)), std::invalid_argument);
}

TEST(DirectoryTest, RejectsDuplicateAlbumId) {
    Catalog catalog;
    catalog.addPerformer(Performer(1, "Artist"));
    catalog.addAlbum(Album(10, "First", 1));

    EXPECT_THROW(catalog.addAlbum(Album(10, "Second", 1)), std::invalid_argument);
}

TEST(MusicWorkTest, StoresAndUpdatesReleaseInformation) {
    Song song(1, "Track", "Author", 60, false, 5, 10);

    EXPECT_EQ(song.getPerformerId(), 5);
    EXPECT_EQ(song.getAlbumId(), 10);

    song.updateReleaseInfo(6, 0);
    EXPECT_EQ(song.getPerformerId(), 6);
    EXPECT_EQ(song.getAlbumId(), 0);
}

TEST(MusicWorkTest, RejectsInvalidReleaseInformation) {
    Song song(1, "Track", "Author", 60, false);

    EXPECT_THROW(song.updateReleaseInfo(0, 0), std::invalid_argument);
    EXPECT_THROW(song.updateReleaseInfo(1, -1), std::invalid_argument);
}
