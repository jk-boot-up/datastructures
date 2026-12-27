/** The hash functions: one for each type of node or key. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &s) {
    unsigned h = 0;
    for (char c : s) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}

/** A whole number is its own hash. */
inline unsigned hash_of(int n) {
    return static_cast<unsigned>(n);
}

/** Where on the ring a hash lands, from 0 to 2^32 - 1. The mixing sends similar hashes far apart. */
inline unsigned position_of(unsigned h) {
    h ^= h >> 16;
    h *= 0x85ebca6bu;
    h ^= h >> 13;
    h *= 0xc2b2ae35u;
    h ^= h >> 16;
    return h;
}

#endif
