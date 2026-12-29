/** Working with the bits of a set. */
#include "bit_set.hpp"

#include <stdexcept>

BitSet::BitSet(int size) : count_of_numbers(size) {
    if (size < 0) {
        throw std::invalid_argument("a size cannot be negative");
    }
    words.resize((static_cast<size_t>(size) + 63) / 64);
}

void BitSet::check(int number) const {
    if (number < 0 || number >= count_of_numbers) {
        throw std::out_of_range("no such number in the set");
    }
}

void BitSet::check_size(const BitSet &other) const {
    if (other.count_of_numbers != count_of_numbers) {
        throw std::invalid_argument("the sets need the same size");
    }
}

/** O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. */
bool BitSet::contains(int number) const {
    check(number);
    return words[static_cast<size_t>(number) / 64] >> number % 64 & 1;
}

/** Turns the bit on. O(1). */
void BitSet::add(int number) {
    check(number);
    words[static_cast<size_t>(number) / 64] |= std::uint64_t{1} << number % 64;
}

/** Turns the bit off. O(1). */
void BitSet::remove(int number) {
    check(number);
    words[static_cast<size_t>(number) / 64] &= ~(std::uint64_t{1} << number % 64);
}

/** How many bits are on. O(n / 64 + k) for k bits that are on. */
int BitSet::count() const {
    int count = 0;
    for (std::uint64_t word : words) {
        for (; word != 0; word &= word - 1) {           /* turns the last bit that is on off */
            count++;
        }
    }
    return count;
}

/** The bits of a word turned around, and off behind the end of the set. */
std::uint64_t BitSet::free_bits(size_t w) const {
    std::uint64_t free = ~words[w];
    bool last = w == static_cast<size_t>(count_of_numbers) / 64;
    return last ? free & ((std::uint64_t{1} << count_of_numbers % 64) - 1) : free;
}

static int lowest(std::uint64_t word) {
    int place = 0;
    while ((word >> place & 1) == 0) {
        place++;
    }
    return place;
}

/** The first number from here on that is not in the set. O(n / 64) at worst: a full word is one step. */
int BitSet::next_free(int from) const {
    size_t first = static_cast<size_t>(from) / 64;
    for (size_t w = first; w < words.size(); w++) {
        std::uint64_t free = free_bits(w);
        if (w == first) {
            free &= ~std::uint64_t{0} << from % 64;     /* leave out what comes before */
        }
        if (free != 0) {
            return 64 * static_cast<int>(w) + lowest(free);
        }
    }
    return -1;
}

/** The first number that is not in the set, and neither is the next one. O(n / 64) at worst. */
int BitSet::first_free_pair() const {
    for (size_t w = 0; w < words.size(); w++) {
        std::uint64_t free = free_bits(w), next = free >> 1;            /* everybody looks at the neighbour */
        if (w + 1 < words.size()) {
            next |= free_bits(w + 1) << 63;
        }
        if ((free & next) != 0) {
            return 64 * static_cast<int>(w) + lowest(free & next);
        }
    }
    return -1;
}

/** Adds all numbers of another set of the same size. O(n / 64). */
void BitSet::add_all(const BitSet &other) {
    check_size(other);
    for (size_t w = 0; w < words.size(); w++) {
        words[w] |= other.words[w];
    }
}

/** Keeps only the numbers that are in both sets. O(n / 64). */
void BitSet::keep_common(const BitSet &other) {
    check_size(other);
    for (size_t w = 0; w < words.size(); w++) {
        words[w] &= other.words[w];
    }
}
