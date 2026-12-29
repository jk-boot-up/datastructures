/**
 * A row of bits that remembers which elements it has seen, without storing a single one of them.
 *
 * Each element has a few places in the row, and they come from its hash. Adding it turns the bits there on. If one of
 * its bits is off, the element has certainly never been added. If all are on, it probably has been, but the bits may
 * also have been turned on by others.
 *
 * The element type needs a function hash_of(element).
 */
#ifndef BLOOM_FILTER_HPP
#define BLOOM_FILTER_HPP

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "hash.hpp"

template <typename V>
class BloomFilter {
public:
    /** So many bits, and so many places for each element. */
    BloomFilter(int size, int hashes) : count_of_bits(size), count_of_hashes(hashes) {
        if (size < 1 || hashes < 1) {
            throw std::invalid_argument("a filter needs bits and places");
        }
        words.resize((static_cast<size_t>(size) + 63) / 64);
    }

    int size() const {
        return count_of_bits;
    }

    int hashes() const {
        return count_of_hashes;
    }

    bool is_on(int place) const {
        return words[static_cast<size_t>(place) / 64] >> place % 64 & 1;
    }

    /** Turns the bits of an element on. O(k) for k places. */
    void add(const V &element) {
        for (int i = 0; i < count_of_hashes; i++) {
            int bit = place(element, i);
            words[static_cast<size_t>(bit) / 64] |= std::uint64_t{1} << bit % 64;
        }
    }

    /** False: certainly never added. True: probably added. Best O(1), worst O(k) for k places. */
    bool might_contain(const V &element) const {
        for (int i = 0; i < count_of_hashes; i++) {
            if (!is_on(place(element, i))) {
                return false;
            }
        }
        return true;
    }

    /** One of the places of an element. The hash is mixed well, and in another way for each number, so it looks like chance. */
    int place(const V &element, int number) const {
        std::uint32_t h = hash_of(element) + static_cast<std::uint32_t>(number) * 0x9e3779b9u;
        h = (h ^ h >> 16) * 0x7feb352du;
        h = (h ^ h >> 15) * 0x846ca68bu;
        return static_cast<int>((h ^ h >> 16) % static_cast<std::uint32_t>(count_of_bits));
    }

private:
    int count_of_bits;
    int count_of_hashes;
    std::vector<std::uint64_t> words;           /* the bits, 64 in each number */
};

#endif
