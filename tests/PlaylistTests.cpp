#include "Catalog.h"
#include "Playlist.h"
#include "Song.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>

TEST(PlaylistTest, StoresIdAndName) {
    const Playlist playlist(1, "Favorites");

    EXPECT_EQ(playlist.getId(), 1);
    EXPECT_EQ(playlist.getName(), "Favorites");
    EXPECT_TRUE(playlist.getWorkIds().empty());
}

TEST(PlaylistTest, RejectsInvalidData) {
    EXPECT_THROW(Playlist(0, "Favorites"), std::invalid_argument);
    EXPECT_THROW(Playlist(1, ""), std::invalid_argument);
    EXPECT_THROW(Playlist(1, "   "), std::invalid_argument);
}

TEST(PlaylistTest, AddsWorkOnlyOnce) {
    Playlist playlist(1, "Favorites");

    EXPECT_TRUE(playlist.addWorkId(10));
    EXPECT_FALSE(playlist.addWorkId(10));
    EXPECT_TRUE(playlist.contains(10));
    EXPECT_EQ(playlist.size(), 1u);
}

TEST(PlaylistTest, RemovesExistingWork) {
    Playlist playlist(1, "Favorites");
    playlist.addWorkId(10);

    EXPECT_TRUE(playlist.removeWorkId(10));
    EXPECT_FALSE(playlist.removeWorkId(10));
    EXPECT_TRUE(playlist.getWorkIds().empty());
}

TEST(PlaylistCatalogTest, StoresAndFindsPlaylist) {
    Catalog catalog;
    catalog.addPlaylist(Playlist(1, "Favorites"));

    ASSERT_NE(catalog.findPlaylistById(1), nullptr);
    EXPECT_EQ(catalog.findPlaylistById(1)->getName(), "Favorites");
    EXPECT_EQ(catalog.getPlaylists().size(), 1u);
}

TEST(PlaylistCatalogTest, RejectsDuplicatePlaylistId) {
    Catalog catalog;
    catalog.addPlaylist(Playlist(1, "First"));

    EXPECT_THROW(catalog.addPlaylist(Playlist(1, "Second")), std::invalid_argument);
}

TEST(PlaylistCatalogTest, AddsExistingWorksToPlaylistInOrder) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "First", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "Second", "Author", 90, false));
    catalog.addPlaylist(Playlist(1, "Favorites"));

    EXPECT_TRUE(catalog.addWorkToPlaylist(1, 2));
    EXPECT_TRUE(catalog.addWorkToPlaylist(1, 1));
    const auto works = catalog.getPlaylistWorks(1);

    ASSERT_EQ(works.size(), 2u);
    EXPECT_EQ(works[0]->getId(), 2);
    EXPECT_EQ(works[1]->getId(), 1);
}

TEST(PlaylistCatalogTest, RejectsMissingWorkOrPlaylist) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));
    catalog.addPlaylist(Playlist(1, "Favorites"));

    EXPECT_THROW(catalog.addWorkToPlaylist(99, 1), std::invalid_argument);
    EXPECT_THROW(catalog.addWorkToPlaylist(1, 99), std::invalid_argument);
    EXPECT_THROW(catalog.getPlaylistWorks(99), std::invalid_argument);
}

TEST(PlaylistCatalogTest, CalculatesTotalDuration) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "First", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "Second", "Author", 125, false));
    catalog.addPlaylist(Playlist(1, "Favorites"));
    catalog.addWorkToPlaylist(1, 1);
    catalog.addWorkToPlaylist(1, 2);

    EXPECT_EQ(catalog.getPlaylistDuration(1), 185);
}

TEST(PlaylistCatalogTest, RemovesDeletedWorkFromAllPlaylists) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));
    catalog.addPlaylist(Playlist(1, "First"));
    catalog.addPlaylist(Playlist(2, "Second"));
    catalog.addWorkToPlaylist(1, 1);
    catalog.addWorkToPlaylist(2, 1);

    EXPECT_TRUE(catalog.removeById(1));
    EXPECT_TRUE(catalog.getPlaylistWorks(1).empty());
    EXPECT_TRUE(catalog.getPlaylistWorks(2).empty());
}
