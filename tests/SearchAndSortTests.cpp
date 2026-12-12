#include "Catalog.h"
#include "Performer.h"
#include "Song.h"
#include "SortStrategy.h"

#include <gtest/gtest.h>
#include <memory>

TEST(SearchTest, FindsTitleByPartialTextIgnoringCase) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "ДИНАСТИЯ", "Author", 150, true));
    catalog.add(std::make_unique<Song>(2, "Другая песня", "Author", 120, false));

    const auto result = catalog.findByTitle("дина");

    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0]->getId(), 1);
}

TEST(SearchTest, HandlesRussianLetterYoIgnoringCase) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Ёлка", "Author", 60, false));

    const auto result = catalog.findByTitle("ёл");

    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0]->getTitle(), "Ёлка");
}

TEST(SearchTest, FindsSeveralWorksWithSameTitlePart) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Night City", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "Night Road", "Author", 90, false));
    catalog.add(std::make_unique<Song>(3, "Morning", "Author", 120, false));

    EXPECT_EQ(catalog.findByTitle("NIGHT").size(), 2u);
}

TEST(SearchTest, ReturnsEmptyResultForMissingTitle) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false));

    EXPECT_TRUE(catalog.findByTitle("Missing").empty());
}

TEST(SearchTest, FindsWorksByPerformerName) {
    Catalog catalog;
    catalog.addPerformer(Performer(10, "VILLIAN, madk1d"));
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false, 10));

    const auto result = catalog.findByPerformer("villian");

    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0]->getId(), 1);
}

TEST(SearchTest, ReturnsEmptyResultForMissingPerformer) {
    Catalog catalog;
    catalog.addPerformer(Performer(1, "Artist"));
    catalog.add(std::make_unique<Song>(1, "Track", "Author", 60, false, 1));

    EXPECT_TRUE(catalog.findByPerformer("Unknown").empty());
}

TEST(SortStrategyTest, SortsWorksByTitle) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Яблоко", "Author", 60, false));
    catalog.add(std::make_unique<Song>(2, "альфа", "Author", 90, false));
    catalog.add(std::make_unique<Song>(3, "Бета", "Author", 120, false));
    const SortByTitle strategy;

    catalog.sort(strategy);

    EXPECT_EQ(catalog.getWorks()[0]->getTitle(), "альфа");
    EXPECT_EQ(catalog.getWorks()[1]->getTitle(), "Бета");
    EXPECT_EQ(catalog.getWorks()[2]->getTitle(), "Яблоко");
}

TEST(SortStrategyTest, SortsWorksByDuration) {
    Catalog catalog;
    catalog.add(std::make_unique<Song>(1, "Long", "Author", 180, false));
    catalog.add(std::make_unique<Song>(2, "Short", "Author", 60, false));
    catalog.add(std::make_unique<Song>(3, "Medium", "Author", 120, false));
    const SortByDuration strategy;

    catalog.sort(strategy);

    EXPECT_EQ(catalog.getWorks()[0]->getId(), 2);
    EXPECT_EQ(catalog.getWorks()[1]->getId(), 3);
    EXPECT_EQ(catalog.getWorks()[2]->getId(), 1);
}
