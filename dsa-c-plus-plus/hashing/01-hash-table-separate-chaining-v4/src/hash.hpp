/** The hash functions: one for each type of key. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &key) {
    unsigned h = 0;
    for (char c : key) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}

/** A whole number is its own hash. */
inline unsigned hash_of(int key) {
    return static_cast<unsigned>(key);
}

#endif
