#include <memory>
#include <stdexcept>
#include <utility>
#include <gtest/gtest.h>
#include "all_selector.hpp"
#include "line_selector.hpp"
#include "selection.hpp"
#include "station.hpp"
#include "station_tree.hpp"

TEST(StationTest_Throw, NegativeFlow) {
    EXPECT_THROW(Station("Arbatskaya", "Blue", -1), std::invalid_argument);
}

TEST(StationTest, CompareOnlyByFlow) {
    Station a("Arbatskaya", "Blue", 400);
    Station b("Lubyanka", "Red", 400);
    Station c("Sokolniki", "Red", 300);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a < b);
    EXPECT_TRUE(c < a);
    EXPECT_FALSE(c == a);
}

TEST(StationTreeTest, InsertIncreasesSize) {
    StationTree tree;

    EXPECT_TRUE(tree.empty());
    EXPECT_TRUE(tree.insert(Station("Tverskaya", "Green", 700)));
    EXPECT_TRUE(tree.insert(Station("Arbatskaya", "Blue", 400)));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_FALSE(tree.empty());
}

TEST(StationTreeTest, DuplicateKeyRejected) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));

    EXPECT_FALSE(tree.insert(Station("Lubyanka", "Red", 700)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.find(Station("", "", 700)).lock()->name(), "Tverskaya");
}

TEST(StationTreeTest, FindReturnsRecordFromTree) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));

    std::shared_ptr<Station> found = tree.find(Station("", "", 400)).lock();

    ASSERT_TRUE(found);
    EXPECT_EQ(found->name(), "Arbatskaya");
    EXPECT_EQ(found->line(), "Blue");
}

TEST(StationTreeTest, FindMissingReturnsEmpty) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));

    EXPECT_TRUE(tree.find(Station("", "", 123)).expired());
}

TEST(StationTreeTest, FindRemovedReturnsEmpty) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));

    tree.remove(Station("", "", 400));

    EXPECT_TRUE(tree.find(Station("", "", 400)).expired());
}

TEST(StationTreeTest, Height) {
    StationTree tree;
    EXPECT_EQ(tree.height(), 0u);

    tree.insert(Station("Tverskaya", "Green", 700));
    EXPECT_EQ(tree.height(), 1u);

    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    EXPECT_EQ(tree.height(), 2u);

    tree.insert(Station("Sokolniki", "Red", 300));
    tree.insert(Station("Kievskaya", "Blue", 1100));
    tree.insert(Station("Mayakovskaya", "Green", 1200));
    EXPECT_EQ(tree.height(), 4u);
}

TEST(StationTreeTest, InOrderAscendingReverseDescending) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Sokolniki", "Red", 300));
    tree.insert(Station("Chistye", "Red", 600));

    Selection forward = tree.select(AllSelector());
    Selection backward = tree.select_reverse(AllSelector());

    ASSERT_EQ(forward.size(), 5u);
    ASSERT_EQ(backward.size(), 5u);
    EXPECT_EQ(forward[0].lock()->flow(), 300);
    EXPECT_EQ(forward[1].lock()->flow(), 400);
    EXPECT_EQ(forward[2].lock()->flow(), 600);
    EXPECT_EQ(forward[3].lock()->flow(), 700);
    EXPECT_EQ(forward[4].lock()->flow(), 900);
    for (std::size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(backward[i].lock()->flow(), forward[4 - i].lock()->flow());
    }
}

TEST(StationTreeTest, RemoveLeaf) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));

    EXPECT_TRUE(tree.remove(Station("", "", 400)));
    EXPECT_EQ(tree.size(), 2u);

    Selection all = tree.select(AllSelector());
    ASSERT_EQ(all.size(), 2u);
    EXPECT_EQ(all[0].lock()->flow(), 700);
    EXPECT_EQ(all[1].lock()->flow(), 900);
}

TEST(StationTreeTest, RemoveNodeWithOneChild) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Chistye", "Red", 600));

    EXPECT_TRUE(tree.remove(Station("", "", 400)));
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(tree.height(), 2u);

    Selection all = tree.select(AllSelector());
    ASSERT_EQ(all.size(), 3u);
    EXPECT_EQ(all[0].lock()->flow(), 600);
    EXPECT_EQ(all[1].lock()->flow(), 700);
    EXPECT_EQ(all[2].lock()->flow(), 900);
}

TEST(StationTreeTest, RemoveNodeWithTwoChildren) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Paveletskaya", "Green", 800));
    tree.insert(Station("Kievskaya", "Blue", 1100));
    tree.insert(Station("Smolenskaya", "Blue", 850));

    EXPECT_TRUE(tree.remove(Station("", "", 700)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_EQ(tree.find(Station("", "", 800)).lock()->name(), "Paveletskaya");

    Selection all = tree.select(AllSelector());
    ASSERT_EQ(all.size(), 5u);
    EXPECT_EQ(all[0].lock()->flow(), 400);
    EXPECT_EQ(all[1].lock()->flow(), 800);
    EXPECT_EQ(all[2].lock()->flow(), 850);
    EXPECT_EQ(all[3].lock()->flow(), 900);
    EXPECT_EQ(all[4].lock()->flow(), 1100);
}

TEST(StationTreeTest, RemoveMissingReturnsFalse) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));

    EXPECT_FALSE(tree.remove(Station("", "", 123)));
    EXPECT_EQ(tree.size(), 1u);

    StationTree empty;
    EXPECT_FALSE(empty.remove(Station("", "", 123)));
}

TEST(StationTreeTest, SelectByLine) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Sokolniki", "Red", 300));
    tree.insert(Station("Chistye", "Red", 600));

    Selection red = tree.select(LineSelector("Red"));

    ASSERT_EQ(red.size(), 3u);
    EXPECT_EQ(red[0].lock()->name(), "Sokolniki");
    EXPECT_EQ(red[1].lock()->name(), "Chistye");
    EXPECT_EQ(red[2].lock()->name(), "Lubyanka");
}

TEST(StationTreeTest, SelectNoMatchesGivesEmpty) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));

    Selection none = tree.select(LineSelector("Purple"));
    EXPECT_TRUE(none.empty());

    StationTree empty;
    EXPECT_TRUE(empty.select(AllSelector()).empty());
}

TEST(StationTreeTest, DifferentSelectorsGiveDifferentResults) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));

    EXPECT_EQ(tree.select(AllSelector()).size(), 3u);
    EXPECT_EQ(tree.select(LineSelector("Blue")).size(), 1u);
}

TEST(StationTreeTest, SelectDoesNotChangeTree) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Sokolniki", "Red", 300));

    Selection before = tree.select(AllSelector());
    std::size_t size_before = tree.size();
    std::size_t height_before = tree.height();

    tree.select(LineSelector("Red"));

    Selection after = tree.select(AllSelector());
    EXPECT_EQ(tree.size(), size_before);
    EXPECT_EQ(tree.height(), height_before);
    ASSERT_EQ(after.size(), before.size());
    for (std::size_t i = 0; i < after.size(); ++i) {
        EXPECT_EQ(after[i].lock(), before[i].lock());
    }
}

TEST(SelectionTest, PushBackDoublesCapacity) {
    std::shared_ptr<Station> station = std::make_shared<Station>("Tverskaya", "Green", 700);
    Selection selection;

    EXPECT_EQ(selection.capacity(), 0u);
    selection.push_back(station);
    EXPECT_EQ(selection.capacity(), 1u);
    selection.push_back(station);
    EXPECT_EQ(selection.capacity(), 2u);
    selection.push_back(station);
    EXPECT_EQ(selection.capacity(), 4u);
    EXPECT_EQ(selection.size(), 3u);
}

TEST(SelectionTest_Throw, IndexOutOfRange) {
    Selection selection;

    EXPECT_THROW(selection[0], std::out_of_range);
}

TEST(SelectionTest, CopyIsIndependent) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Sokolniki", "Red", 300));

    Selection original = tree.select(LineSelector("Red"));
    Selection copy(original);
    Selection assigned;
    assigned = original;

    tree.remove(Station("", "", 900));

    EXPECT_EQ(original.size(), 2u);
    EXPECT_EQ(copy.size(), 2u);
    EXPECT_EQ(assigned.size(), 2u);
    EXPECT_EQ(original.expired_count(), 1u);
    EXPECT_EQ(copy.expired_count(), 1u);
    EXPECT_EQ(assigned.expired_count(), 1u);

    copy.push_back(tree.find(Station("", "", 700)));
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(original.size(), 2u);
}

TEST(SelectionTest, MoveLeavesSourceEmpty) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Lubyanka", "Red", 900));

    Selection source = tree.select(AllSelector());
    Selection moved(std::move(source));

    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.capacity(), 0u);
    ASSERT_EQ(moved.size(), 2u);
    EXPECT_EQ(moved[0].lock()->flow(), 700);
    EXPECT_EQ(moved[1].lock()->flow(), 900);

    Selection assigned;
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(assigned.size(), 2u);
}

TEST(SelectionTest, RemovedRecordExpires) {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Sokolniki", "Red", 300));

    Selection red = tree.select(LineSelector("Red"));
    tree.remove(Station("", "", 300));

    ASSERT_EQ(red.size(), 2u);
    EXPECT_FALSE(red[0].lock());
    EXPECT_EQ(red[1].lock()->name(), "Lubyanka");
    EXPECT_EQ(red.expired_count(), 1u);
}

TEST(StationTreeTest, MoveLeavesSourceEmpty) {
    StationTree source;
    source.insert(Station("Tverskaya", "Green", 700));
    source.insert(Station("Lubyanka", "Red", 900));

    StationTree moved(std::move(source));

    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.height(), 0u);
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_FALSE(moved.find(Station("", "", 900)).expired());

    StationTree assigned;
    assigned = std::move(moved);
    EXPECT_EQ(moved.size(), 0u);
    EXPECT_EQ(assigned.size(), 2u);
}

TEST(StationTreeTest, AliveCountZeroAfterDestruction) {
    int before = Station::alive();
    Selection selection;
    {
        StationTree tree;
        tree.insert(Station("Tverskaya", "Green", 700));
        tree.insert(Station("Arbatskaya", "Blue", 400));
        tree.insert(Station("Lubyanka", "Red", 900));
        EXPECT_EQ(Station::alive(), before + 3);
        selection = tree.select(AllSelector());
        EXPECT_EQ(Station::alive(), before + 3);
    }
    EXPECT_EQ(Station::alive(), before);
    EXPECT_EQ(selection.expired_count(), 3u);
}

TEST(StationTreeTest, AliveCountDecreasesByOneAfterRemove) {
    int before = Station::alive();
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Paveletskaya", "Green", 800));

    EXPECT_TRUE(tree.remove(Station("", "", 700)));
    EXPECT_EQ(Station::alive(), before + 3);
    EXPECT_FALSE(tree.remove(Station("", "", 700)));
    EXPECT_EQ(Station::alive(), before + 3);
}
