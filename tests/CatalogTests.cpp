#include "Catalog.h"
#include "InstrumentalWork.h"
#include "Song.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

TEST(CatalogTest, StartsEmpty) {
    const Catalog catalog;
    EXPECT_EQ(catalog.size(), 0u);
    EXPECT_TRUE(catalog.getWorks().empty());
    EXPECT_EQ(catalog.findById(1), nullptr);
}

TEST(CatalogTest, StoresDifferentTypesInInsertionOrder) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(2, "Song", "Author", 60, false));
    catalog.add(std::make_unique<InstrumentalWork>(1, "Melody", "Author", 90, "Guitar"));

    ASSERT_EQ(catalog.size(), 2u);
    EXPECT_EQ(catalog.getWorks()[0]->getId(), 2);
    EXPECT_EQ(catalog.getWorks()[0]->getType(), "Песня");
    EXPECT_EQ(catalog.getWorks()[1]->getId(), 1);
    EXPECT_EQ(catalog.getWorks()[1]->getType(), "Инструментальная композиция");
}

TEST(CatalogTest, FindsFirstAndLastWorks) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "First", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "Last", "Author", 90, false));

    ASSERT_NE(catalog.findById(1), nullptr);
    ASSERT_NE(catalog.findById(2), nullptr);
    EXPECT_EQ(catalog.findById(1)->getTitle(), "First");
    EXPECT_EQ(catalog.findById(2)->getTitle(), "Last");
}

TEST(CatalogTest, ReturnsNullForMissingOrInvalidId) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));
    EXPECT_EQ(catalog.findById(99), nullptr);
    EXPECT_EQ(catalog.findById(0), nullptr);
    EXPECT_EQ(catalog.findById(-1), nullptr);
}

TEST(CatalogTest, RejectsNullWithoutChangingCatalog) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));
    EXPECT_THROW(catalog.add(nullptr), std::invalid_argument);
    EXPECT_EQ(catalog.size(), 1u);
    ASSERT_NE(catalog.findById(1), nullptr);
    EXPECT_EQ(catalog.findById(1)->getTitle(), "Track");
}

TEST(CatalogTest, RejectsDuplicateIdAcrossDifferentTypes) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Original", "Author", 60, false));
    EXPECT_THROW(catalog.add(std::make_unique<InstrumentalWork>(
                     1, "Duplicate", "Author", 90, "Guitar")), std::invalid_argument);
    EXPECT_EQ(catalog.size(), 1u);
    ASSERT_NE(catalog.findById(1), nullptr);
    EXPECT_EQ(catalog.findById(1)->getTitle(), "Original");
    EXPECT_EQ(catalog.findById(1)->getType(), "Песня");
}

TEST(CatalogTest, AllowsSameTitleWithDifferentIds) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "Track", "Author", 60, false));
    EXPECT_EQ(catalog.size(), 2u);
}

TEST(CatalogTest, OwnsAddedObjectAndKeepsItsAddressWhileGrowing) {
    Catalog catalog;
    auto song = std::make_unique<Song>(1, "First", "Author", 60, false);
    const MusicWork* first = song.get();
    catalog.add(std::move(song));
    EXPECT_EQ(song, nullptr);
    for (int id = 2; id <= 100; ++id) {
        catalog.add(std::make_unique<Song>(id, "Track", "Author", 60, false));
    }
    EXPECT_EQ(catalog.findById(1), first);
    EXPECT_EQ(first->getTitle(), "First");
    EXPECT_EQ(catalog.size(), 100u);
}

namespace {
class TrackedWork : public MusicWork {
public:
    explicit TrackedWork(bool& destroyed)
        : MusicWork(1, "Track", "Author", 60), destroyed_(destroyed) {}
    ~TrackedWork() override { destroyed_ = true; }
    std::string getType() const override { return "Test"; }
    std::string getAdditionalInfo() const override { return ""; }
    void updateAdditionalInfo(std::string) override {}

private:
    bool& destroyed_;
};
}

TEST(CatalogTest, CallsDerivedDestructorWhenCatalogIsDestroyed) {
    bool destroyed = false;
    {
        Catalog catalog;
        catalog.add(std::make_unique<TrackedWork>(destroyed));
        EXPECT_FALSE(destroyed);
    }
    EXPECT_TRUE(destroyed);
}

TEST(CatalogTest, RemovesWorkById) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "First", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "Second", "Author", 90, false));

    EXPECT_TRUE(catalog.removeById(1));
    EXPECT_EQ(catalog.size(), 1u);
    EXPECT_EQ(catalog.findById(1), nullptr);
    ASSERT_NE(catalog.findById(2), nullptr);
}

TEST(CatalogTest, ReturnsFalseWhenRemovingMissingWork) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));

    EXPECT_FALSE(catalog.removeById(99));
    EXPECT_EQ(catalog.size(), 1u);
}
