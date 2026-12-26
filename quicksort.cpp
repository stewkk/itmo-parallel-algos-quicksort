#include "quicksort.hpp"

#include <ranges>
#include <random>

#include <parlay/parallel.h>

namespace {

thread_local std::mt19937 pivot_rnd(228);

void QuicksortParallelImpl(std::span<int32_t> data, std::span<int32_t> scratch, std::span<int32_t> counters, bool scratch_in_data) {
  if (data.size() <= kSequentialFallback) {
      if (scratch_in_data) {
          for (size_t i = 0; i < data.size(); i++) {
              scratch[i] = data[i];
          }
          QuicksortSequential(scratch);
          return;
      }
      QuicksortSequential(data);
      return;
  }
  auto pivot_value = data[std::uniform_int_distribution<std::int32_t>(0, data.size()-1)(pivot_rnd)];
  auto blocks = (data.size() + kBlockSize - 1) / kBlockSize;

  auto less = counters.first(blocks);
  auto greater = counters.subspan(blocks, blocks);

  Map(less, [&](int32_t block) {
      auto l = block * kBlockSize;
      auto r = std::min(l + kBlockSize, data.size());
      auto less_count = 0;
      auto greater_count = 0;
      for (auto i = l; i < r; i++) {
        auto value = data[i];
        less_count += value < pivot_value;
        greater_count += value > pivot_value;
      }
      less[block] = less_count;
      greater[block] = greater_count;
  }, 0, 1);

  auto left = 0, right = 0;
  for (size_t i = 0; i < blocks; i++) {
    left += less[i];
    right += greater[i];
    less[i] = left;
    greater[i] = right;
  }

  Map(less, [&](int32_t block) {
      auto l = block * kBlockSize;
      auto r = std::min(l + kBlockSize, data.size());

      auto prev_less = block ? less[block-1] : 0;
      auto prev_greater = block ? greater[block-1] : 0;

      auto suffix = data.size() - right + greater[block]-1;
      auto prefix = prev_less;

      size_t i = l;
      for (; i < r && prefix < less[block] && suffix >= data.size() - right + prev_greater; i++) {
          auto value = data[i];
          scratch[suffix] = value;
          scratch[prefix] = value;
          suffix -= value > pivot_value;
          prefix += value < pivot_value;
      }

      for (; i < r; i++) {
          auto value = data[i];
          if (value < pivot_value) {
              scratch[prefix++] = value;
          }

          if (value > pivot_value) {
              scratch[suffix--] = value;
          }
      }
  }, 0, 1);

  auto mid = data.size() - left - right;

  std::span<int32_t> mid_span;
  if (scratch_in_data) {
      mid_span = scratch.subspan(left, mid);
  } else {
      mid_span = data.subspan(left, mid);
  }
  Map(mid_span, [mid_span, pivot_value](int32_t i) {
      mid_span[i] = pivot_value;
    }, 0, kBlockSize);

  parlay::par_do(
      [=] {
        QuicksortParallelImpl(
            scratch.first(left), data.first(left), counters.first(4 * left / kBlockSize), !scratch_in_data);
      },
      [=] {
        QuicksortParallelImpl(
            scratch.subspan(left + mid), data.subspan(left + mid),
            counters.subspan(4 * left / kBlockSize),
            !scratch_in_data);
      });
}

} // namespace
 
void Map(std::span<int32_t> target, std::function<void(int)> func, int l,
         size_t block_size) {
    if (target.size() <= block_size) {
        for (auto [i, _] : target | std::views::enumerate) {
            func(l+i);
        }
        return;
    }
    int32_t m = target.size() / 2;
    parlay::par_do([=] {
        Map(target.first(m), func, l, block_size);
    }, [=] {
        Map(target.subspan(m), func, l+m, block_size);
    });
}

void QuicksortSequential(std::span<int32_t> data) {
  if (data.size() <= 1) {
    return;
  }
  auto pivot_value = data[std::uniform_int_distribution<std::int32_t>(0, data.size()-1)(pivot_rnd)];

  size_t prefix = 0;
  size_t suffix = data.size()-1;
  for (int i = 0; i < data.size() && i <= suffix;) {
    if (data[i] < pivot_value) {
      std::swap(data[i], data[prefix]);
      prefix++;
      i++;
    } else
    if (data[i] > pivot_value) {
      std::swap(data[i], data[suffix]);
      suffix--;
    } else {
        i++;
    }
  }

  QuicksortSequential(data.first(prefix));
  QuicksortSequential(data.subspan(suffix + 1));
}

void QuicksortParallel(std::span<int32_t> data) {
    auto* buffer = new int32_t[data.size() + 4 * data.size() / kBlockSize];

    std::span<int32_t> scratch(buffer, data.size());
    std::span<int32_t> counters(buffer + data.size(), 4 * data.size() / kBlockSize);
    bool scratch_in_data = false;
    QuicksortParallelImpl(data, scratch, counters, scratch_in_data);

    delete[] buffer;
}

