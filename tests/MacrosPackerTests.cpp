#include <gtest/gtest.h>
#include "MHope/MacrosPacker.h"

PACK_TYPE_FAST(TestPack, (int, Value), (char, Label), (double, Extra));

TEST(MacrosPackerTest, BasicAccessors) {
    hope::Packer<int, char, double> basePacker(42, 'A', 3.14);
    TestPackPacker packer(basePacker);

    EXPECT_EQ(packer.GetValue(), 42);
    EXPECT_EQ(packer.GetLabel(), 'A');
    EXPECT_DOUBLE_EQ(packer.GetExtra(), 3.14);
}

TEST(MacrosPackerTest, MoveConstructor) {
    hope::Packer<int, char, double> basePacker(100, 'B', 2.71);
    TestPackPacker packer(std::move(basePacker));

    EXPECT_EQ(packer.GetValue(), 100);
    EXPECT_EQ(packer.GetLabel(), 'B');
    EXPECT_DOUBLE_EQ(packer.GetExtra(), 2.71);
}

TEST(MacrosPackerTest, DefaultConstructor) {
    TestPackPacker packer;
    SUCCEED();
}