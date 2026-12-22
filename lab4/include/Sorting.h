#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

template <typename RandomIt, typename Compare = std::less<>>
void shellSort(RandomIt first, RandomIt last, Compare comp = Compare{}) {
    auto n = last - first;

    for (auto gap = n / 2; gap > 0; gap /= 2) {
        for (auto i = gap; i < n; ++i) {
            auto value = std::move(first[i]);
            auto j = i;

            while (j >= gap && comp(value, first[j - gap])) {
                first[j] = std::move(first[j - gap]);
                j -= gap;
            }
            first[j] = std::move(value);
        }
    }
}

template <typename T, typename Compare = std::less<>>
void shellSort(std::vector<T>& values, Compare comp = Compare{}) {
    shellSort(values.begin(), values.end(), comp);
}

template <typename T, std::size_t N, typename Compare = std::less<>>
void shellSort(T (&values)[N], Compare comp = Compare{}) {
    shellSort(values, values + N, comp);
}

template <typename RandomIt, typename KeyFunction>
void lsdRadixSort(RandomIt first, RandomIt last, KeyFunction keyFunction) {
    using Value = typename std::iterator_traits<RandomIt>::value_type;
    using Key = std::decay_t<decltype(keyFunction(std::declval<Value>()))>;

    static_assert(std::is_integral_v<Key> && !std::is_same_v<Key, bool>,
                  "Radix sort requires an integral key other than bool.");

    using Unsigned = std::make_unsigned_t<Key>;
    constexpr std::size_t bytes = sizeof(Unsigned);
    constexpr Unsigned signMask =
        std::is_signed_v<Key> ? (Unsigned(1) << (bytes * 8 - 1)) : 0;

    if (last - first < 2) return;

    std::vector<Value> buffer(first, last);

    for (std::size_t byte = 0; byte < bytes; ++byte) {
        std::size_t positions[256] = {};
        const unsigned shift = static_cast<unsigned>(byte * 8);

        for (auto it = first; it != last; ++it) {
            Unsigned key = static_cast<Unsigned>(keyFunction(*it)) ^ signMask;
            ++positions[(key >> shift) & 0xFF];
        }

        std::size_t total = 0;
        for (auto& position : positions) {
            auto frequency = position;
            position = total;
            total += frequency;
        }

        for (auto it = first; it != last; ++it) {
            Unsigned key = static_cast<Unsigned>(keyFunction(*it)) ^ signMask;
            buffer[positions[(key >> shift) & 0xFF]++] = *it;
        }

        std::copy(buffer.begin(), buffer.end(), first);
    }
}

template <typename T, typename KeyFunction>
void lsdRadixSort(std::vector<T>& values, KeyFunction keyFunction) {
    lsdRadixSort(values.begin(), values.end(), keyFunction);
}

template <typename T, std::size_t N, typename KeyFunction>
void lsdRadixSort(T (&values)[N], KeyFunction keyFunction) {
    lsdRadixSort(values, values + N, keyFunction);
}

} // namespace lab4
