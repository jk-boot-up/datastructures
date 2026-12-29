/** The hash function for strings. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. */
inline unsigned hash_of(const std::string &element) {
    unsigned hash = 0;
    for (char letter : element) {
        hash = 31 * hash + static_cast<unsigned char>(letter);
    }
    return hash;
}

#endif
