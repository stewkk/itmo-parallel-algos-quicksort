#include <algorithm>
#include <cstdint>
#include <random>
#include <type_traits>
#include <vector>
#include <ranges>

#include <gtest/gtest.h>

#include "../quicksort.hpp"

TEST(ScanTest, Map) {
    std::vector<int32_t> arr(4);
    std::vector<int32_t> expected = {0, 1, 2, 3};

    Map(arr, [&](int32_t i) {
        arr[i] = i;
    });

    ASSERT_EQ(arr, expected);
}

template <typename Sort>
class QuicksortTest : public ::testing::Test {};

template <auto... Sorts>
using SortFunctions =
    ::testing::Types<std::integral_constant<decltype(Sorts), Sorts>...>;

using QuicksortImplementations =
    SortFunctions<QuicksortSequential, QuicksortParallel>;
TYPED_TEST_SUITE(QuicksortTest, QuicksortImplementations);

TYPED_TEST(QuicksortTest, Stress) {
  std::mt19937 input_rng(42);
  std::uniform_int_distribution<std::int32_t> distribution(-100, 100);
  for (int it = 0; it < 1000; it++) {
    std::vector<std::int32_t> data(8*kSequentialFallback + (distribution(input_rng) + 101));
    for (auto &value : data) {
      value = distribution(input_rng);
    }
    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
  }
}

TYPED_TEST(QuicksortTest, Empty) {
  std::vector<std::int32_t> data(0);
  auto expected = data;

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, OneElement) {
  std::vector<std::int32_t> data(1, 42);
  auto expected = data;

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, TwoElementsSorted) {
  std::vector<std::int32_t> data = {1, 2};
  auto expected = data;
  std::sort(expected.begin(), expected.end());

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, TwoElements) {
  std::vector<std::int32_t> data = {2, 1};
  auto expected = data;
  std::sort(expected.begin(), expected.end());

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}


TYPED_TEST(QuicksortTest, Duplicates) {
    std::vector<std::int32_t> data = {3, 1, 2, 3, 1, 2, 3, 1};
    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, ManyDuplicates) {
  std::mt19937 input_rng(42);
  std::uniform_int_distribution<std::int32_t> distribution(-1, 1);
  std::vector<std::int32_t> data(8 * kSequentialFallback +
                                 (distribution(input_rng) + 101));
  for (auto &value : data) {
    value = distribution(input_rng);
  }

  auto expected = data;
  std::sort(expected.begin(), expected.end());

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, AlreadySorted) {
    std::vector<std::int32_t> data = {-10, -5, 0, 5, 10};
    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, AlreadySortedMany) {
    std::vector<std::int32_t> data(8 * kSequentialFallback);
    for (auto&& [i, el] : std::ranges::views::enumerate(data)) {
        el = static_cast<std::int32_t>(i) - 100;
    }

    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, ReverseSorted) {
    std::vector<std::int32_t> data = {10, 5, 0, -5, -10};
    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, ReverseSortedMany) {
    std::vector<std::int32_t> data(8 * kSequentialFallback);
    for (auto&& [i, el] : std::ranges::views::enumerate(data)) {
        el = static_cast<std::int32_t>(data.size() - i) - 100;
    }

    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, AllEqual) {
    std::vector<std::int32_t> data = {3, 3, 3, 3, 3, 3};
    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, AllEqualMany) {
    std::vector<std::int32_t> data(8 * kSequentialFallback);
    for (auto& el : data) {
        el = 3;
    }

    auto expected = data;
    std::sort(expected.begin(), expected.end());

    TypeParam::value(data);

    ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, RandomBelowFallback) {
  std::mt19937 input_rng(42);
  std::uniform_int_distribution<std::int32_t> distribution(-100, 100);

  std::vector<std::int32_t> data(kSequentialFallback - 1);
  for (auto &el : data) {
      el = distribution(input_rng);
  }

  auto expected = data;
  std::sort(expected.begin(), expected.end());

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, RandomEqualToFallback) {
  std::mt19937 input_rng(42);
  std::uniform_int_distribution<std::int32_t> distribution(-100, 100);

  std::vector<std::int32_t> data(kSequentialFallback);
  for (auto &el : data) {
      el = distribution(input_rng);
  }

  auto expected = data;
  std::sort(expected.begin(), expected.end());

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}

TYPED_TEST(QuicksortTest, RandomAboveFallback) {
  std::mt19937 input_rng(42);
  std::uniform_int_distribution<std::int32_t> distribution(-100, 100);

  std::vector<std::int32_t> data(kSequentialFallback + 1);
  for (auto &el : data) {
      el = distribution(input_rng);
  }

  auto expected = data;
  std::sort(expected.begin(), expected.end());

  TypeParam::value(data);

  ASSERT_EQ(data, expected);
}
