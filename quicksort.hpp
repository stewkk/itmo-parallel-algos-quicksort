#pragma once

#include <cstdint>
#include <span>
#include <functional>

constexpr size_t kBlockSize = 16384;
constexpr size_t kSequentialFallback = 16384;

void Map(std::span<int32_t> target, std::function<void(int)> func, int l = 0,
         size_t block_size = kBlockSize);

void QuicksortSequential(std::span<std::int32_t> data);

void QuicksortParallel(std::span<int32_t> data);
