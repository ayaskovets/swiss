#include <swiss/refined.hpp>

#include <gtest/gtest.h>

namespace tests::unit {
// NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers)

TEST(refined, size) {
  using positive =
      swiss::refined<int, [](int value) -> bool { return value > 0; }>;

  static_assert(sizeof(positive) == sizeof(int));
  static_assert(alignof(positive) == alignof(int));
}

TEST(refined, constant_construction) {
  using positive =
      swiss::refined<int, [](int value) -> bool { return value > 0; }>;

  constexpr auto made = positive::construct(64);
  static_assert(made.has_value());
  static_assert(**made == 64);
  static_assert(!positive::construct(0).has_value());
  static_assert(!positive::construct(-1).has_value());

  using even =
      swiss::refined<int, [](int value) -> bool { return value % 2 == 0; }>;
  static_assert(even::construct(2).has_value());
  static_assert(!even::construct(3).has_value());
}

TEST(refined, construction) {
  using positive =
      swiss::refined<int, [](int value) noexcept -> bool { return value > 0; }>;

  int input        = 42;
  auto const value = positive::construct(input);
  ASSERT_TRUE(value.has_value());
  EXPECT_EQ(**value, 42);

  input = -1;
  EXPECT_FALSE(positive::construct(input).has_value());
}

TEST(refined, copy_and_comparison) {
  using positive =
      swiss::refined<int, [](int value) noexcept -> bool { return value > 0; }>;

  auto const first  = positive::construct(4);
  auto const second = positive::construct(8);
  ASSERT_TRUE(first.has_value());
  ASSERT_TRUE(second.has_value());

  auto copy = *first;
  EXPECT_EQ(copy, *first);
  EXPECT_LT(copy, *second);

  copy = *second;
  EXPECT_EQ(copy, *second);
  EXPECT_EQ(*copy, 8);
}

// NOLINTEND(cppcoreguidelines-avoid-magic-numbers)
}  // namespace tests::unit
