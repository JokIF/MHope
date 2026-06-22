#include <gtest/gtest.h>
#include "MHope/MacrosUtils.h"
#include <vector>

// This namespace need for EnumMacro Test
namespace EnumTest
{
template <typename... Ts>
struct TypeList {
    static constexpr size_t size = sizeof...(Ts);
};

template <size_t I, typename... Ts>
struct get_type_impl;

template <size_t I, typename T1, typename... Ts>
struct get_type_impl<I, T1, Ts...> : get_type_impl<I-1, Ts...> {};

template <typename T1, typename... Ts>
struct get_type_impl<0, T1, Ts...> {
    using type = T1;
};

template <size_t I, typename LIST>
struct get_type;

template <size_t I, template<typename...> class LIST, typename... Ts>
struct get_type<I, LIST<Ts...>> {
    using type = get_type_impl<I, Ts...>::type;
};

template <size_t I, typename LIST>
using get_type_t = typename get_type<I, LIST>::type;
}

#define COLLECT_NUM(ctx, num) ctx.push_back(num);
TEST(MacrosUtilsTest, ForEach) {
    std::vector<int> result;
    PP_FOR_EACH(COLLECT_NUM, result, 1, 2, 3, 4, 5);
    std::vector<int> expected = {1, 2, 3, 4, 5};
    EXPECT_EQ(result, expected);

    result.clear();
    PP_FOR_EACH(COLLECT_NUM, result, 42);
    expected = {42};
    EXPECT_EQ(result, expected);

    result.clear();
    PP_FOR_EACH(COLLECT_NUM, result, 1, 2, 3, 4, 5, 6, 7, 8);
    expected = {1, 2, 3, 4, 5, 6, 7, 8};
    EXPECT_EQ(result, expected);
}

#define COLLECT_INDEXED(ctx, idx, num) ctx.push_back(idx);
TEST(MacrosUtilsTest, ForEachIndexed) {
    std::vector<int> indices;
    PP_FOR_EACH_I(COLLECT_INDEXED, indices, 10, 20, 30);
    std::vector<int> expected = {0, 1, 2};
    EXPECT_EQ(indices, expected);

    indices.clear();
    PP_FOR_EACH_I(COLLECT_INDEXED, indices, 100);
    expected = {0};
    EXPECT_EQ(indices, expected);
}

#define PAIR_TYPE_EXPEND(PAIR) PAIR_TYPE PAIR
#define PAIR_TYPE(TYPE, NAME) TYPE
#define MAKE_TYPE_LIST(ctx, pair) PAIR_TYPE_EXPEND(pair)
TEST(MacrosUtilsTest, EnumMacro) {
    using namespace EnumTest;
    using MyList = TypeList<PP_ENUM(MAKE_TYPE_LIST, _, (int, a), (char, b), (double, c))>;
    EXPECT_EQ(MyList::size, 3);
    
    constexpr bool is_same_type_0 = std::is_same_v<get_type_t<0, MyList>, int>;
    EXPECT_TRUE(is_same_type_0);

    constexpr bool is_same_type_1 = std::is_same_v<get_type_t<1, MyList>, char>;
    EXPECT_TRUE(is_same_type_1);

    constexpr bool is_same_type_2 = std::is_same_v<get_type_t<2, MyList>, double>;
    EXPECT_TRUE(is_same_type_2);
}