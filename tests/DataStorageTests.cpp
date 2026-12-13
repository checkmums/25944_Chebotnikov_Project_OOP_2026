#include "DataStorage.h"

#include "InstrumentalWork.h"
#include "Song.h"

#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
const std::string TEST_FILE = "glukhar_test_data.txt";

class DataStorageTest : public testing::Test {
protected:
    void TearDown() override {
        std::remove(TEST_FILE.c_str());
    }
};
}

TEST_F(DataStorageTest, SavesAndLoadsCompleteCatalog) {
    Catalog source;
    source.addPerformer(Performer(1, "Artist"));
    source.addAlbum(Album(10, "Album", 1));
    source.add(std::make_unique<Song>(
        100, "Song", "Author", 125, true, 1, 10));
    source.add(std::make_unique<InstrumentalWork>(
        101, "Melody", "Composer", 60, "Piano", 1, 0));
    source.addPlaylist(Playlist(5, "Favorites"));
    source.addWorkToPlaylist(5, 100);
    source.addWorkToPlaylist(5, 101);

    DataStorage::save(source, TEST_FILE);
    Catalog loaded;
    ASSERT_TRUE(DataStorage::load(loaded, TEST_FILE));

    ASSERT_NE(loaded.findPerformerById(1), nullptr);
    EXPECT_EQ(loaded.findPerformerById(1)->getName(), "Artist");
    ASSERT_NE(loaded.findAlbumById(10), nullptr);
    EXPECT_EQ(loaded.findAlbumById(10)->getTitle(), "Album");
    ASSERT_EQ(loaded.size(), 2u);

    const auto* song = dynamic_cast<const Song*>(loaded.findById(100));
    ASSERT_NE(song, nullptr);
    EXPECT_TRUE(song->hasExplicitContent());
    EXPECT_EQ(song->getAlbumId(), 10);

    const auto* instrumental =
        dynamic_cast<const InstrumentalWork*>(loaded.findById(101));
    ASSERT_NE(instrumental, nullptr);
    EXPECT_EQ(instrumental->getInstrument(), "Piano");

    ASSERT_NE(loaded.findPlaylistById(5), nullptr);
    EXPECT_EQ(loaded.getPlaylistWorks(5).size(), 2u);
    EXPECT_EQ(loaded.getPlaylistDuration(5), 185);
}

TEST_F(DataStorageTest, ReturnsFalseWhenFileDoesNotExist) {
    std::remove(TEST_FILE.c_str());
    Catalog catalog;

    EXPECT_FALSE(DataStorage::load(catalog, TEST_FILE));
    EXPECT_EQ(catalog.size(), 0u);
}

TEST_F(DataStorageTest, RejectsInvalidFile) {
    {
        std::ofstream output(TEST_FILE);
        output << "not a catalog";
    }

    Catalog catalog;
    EXPECT_THROW(DataStorage::load(catalog, TEST_FILE), std::runtime_error);
}
