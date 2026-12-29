/**
 * Tells about how many different elements there were, from one small number in each of a few drawers.
 *
 * The hash of an element is like a row of coin tosses. Its first bits pick a drawer. Then the zeros before the first
 * one are counted, and the drawer keeps the largest place of a first one that it has seen. Many zeros in a row are rare,
 * so a large number tells that many different elements have come. An element that comes again changes nothing.
 *
 * The element type needs a function hash_of(element).
 */
#ifndef HYPERLOGLOG_HPP
#define HYPERLOGLOG_HPP

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "hash.hpp"

template <typename V>
class HyperLogLog {
public:
    /** From 4 to 16 bits; there are 2 to the power of bits drawers. */
    explicit HyperLogLog(int bits) : bits(bits) {
        if (bits < 4 || bits > 16) {
            throw std::invalid_argument("4 to 16 bits");
        }
        places.resize(size_t{1} << bits);
    }

    int drawers() const {
        return static_cast<int>(places.size());
    }

    int drawer(int number) const {
        return places[static_cast<size_t>(number)];
    }

    /** Notes an element. O(1). */
    void add(const V &element) {
        std::uint32_t hash = mixed_hash(element), rest = hash << bits;
        unsigned char &drawer = places[hash >> (32 - bits)];
        int place = 1;                      /* the place of the first one behind the bits for the drawer */
        while (place <= 32 - bits && rest >> 31 == 0) {
            rest <<= 1;
            place++;
        }
        drawer = std::max(drawer, static_cast<unsigned char>(place));
    }

    /** About how many different elements there were. O(m) for m drawers. */
    long estimate() const {
        int m = drawers(), empty = 0;
        double sum = 0;
        for (unsigned char place : places) {
            sum += 1.0 / static_cast<double>(std::uint64_t{1} << place);
            empty += place == 0;
        }
        double alpha = m == 16 ? 0.673 : m == 32 ? 0.697 : m == 64 ? 0.709 : 0.7213 / (1 + 1.079 / m);
        double estimate = alpha * m * m / sum;
        if (estimate <= 2.5 * m && empty > 0) {
            estimate = 0;                   /* only few elements: the empty drawers tell more */
            for (int left = empty + 1; left <= m; left++) {
                estimate += static_cast<double>(m) / left;      /* to fill one more when so many are empty takes about m / left */
            }
        }
        return static_cast<long>(estimate + 0.5);
    }

    /** Takes over all that another one has seen: the larger number of each pair of drawers. O(m). */
    void merge(const HyperLogLog &other) {
        if (other.bits != bits) {
            throw std::invalid_argument("both need the same number of drawers");
        }
        for (size_t i = 0; i < places.size(); i++) {
            places[i] = std::max(places[i], other.places[i]);
        }
    }

    /** The hash of an element, with all bits mixed well, so that each looks like the toss of a coin. */
    std::uint32_t mixed_hash(const V &element) const {
        std::uint32_t h = hash_of(element);
        h = (h ^ h >> 16) * 0x7feb352du;
        h = (h ^ h >> 15) * 0x846ca68bu;
        return h ^ h >> 16;
    }

private:
    int bits;                               /* so many bits of the hash pick the drawer */
    std::vector<unsigned char> places;      /* one for each drawer */
};

#endif
