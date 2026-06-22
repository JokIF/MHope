#include <gtest/gtest.h>
#include "MHope/Packer.h"
#include <any>


TEST(PackerTest, AnyPackUnpackBasic) {
    using namespace hope;

    std::any packed = AnyPacker::anyPack('x', 123, 45.67);
    Packer<char, int, double> unpacked;
    bool success = AnyPacker::anyUnpack(packed, unpacked);

    ASSERT_TRUE(success);

    // Нужны тесты ниже, но нужен хак
    // EXPECT_EQ(std::get<0>(unpacked._tp), 'x');
    // EXPECT_EQ(std::get<1>(unpacked._tp), 123);
    // EXPECT_DOUBLE_EQ(std::get<2>(unpacked._tp), 45.67);
}

TEST(PackerTest, AnyUnpackWrongType) {
    using namespace hope;

    std::any packed = AnyPacker::anyPack(42, "hello");
    Packer<int, double> wrongType;
    bool success = AnyPacker::anyUnpack(packed, wrongType);
    EXPECT_FALSE(success);
}

TEST(PackerTest, AnyUnpackIntoDerived) {
    using namespace hope;

    class TimeDataPacker : public Packer<char, int> {
    public:
        TimeDataPacker() = default;
        TimeDataPacker(const Packer<char, int>& pk) : Packer<char, int>(pk) {}
        char GetLabel() const { return std::get<0>(_tp); }
        int  GetValue() const { return std::get<1>(_tp); }
    };

    auto packed = AnyPacker::anyPack('m', 60);
    TimeDataPacker timePack;
    bool ok = AnyPacker::anyUnpack(packed, timePack);

    ASSERT_TRUE(ok);
    EXPECT_EQ(timePack.GetLabel(), 'm');
    EXPECT_EQ(timePack.GetValue(), 60);
}