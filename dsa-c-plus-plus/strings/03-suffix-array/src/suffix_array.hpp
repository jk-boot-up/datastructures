/**
 * All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly.
 *
 * An ending begins at one place and goes on to the end of the text. Only the places are stored. A phrase can begin
 * anywhere, and then it is the beginning of an ending. All endings that begin with it stand next to each other.
 */
#ifndef SUFFIX_ARRAY_HPP
#define SUFFIX_ARRAY_HPP

#include <string>

class SuffixArray {
public:
    explicit SuffixArray(const std::string &text);
    ~SuffixArray();

    SuffixArray(const SuffixArray &) = delete;
    SuffixArray &operator=(const SuffixArray &) = delete;

    int size() const {
        return n;
    }

    /** The place where the ending with this rank begins, and rank 0 is the first in the alphabet. */
    int start(int rank) const {
        return starts[rank];
    }

    std::string ending(int rank) const {
        return text.substr(static_cast<size_t>(starts[rank]));
    }

    int count(const std::string &phrase) const;

    /** The rank of the first ending with the phrase; the others follow, and count says how many there are. */
    int first(const std::string &phrase) const {
        return first_from(phrase, false);
    }

    std::string longest_repeated() const;

private:
    int first_from(const std::string &phrase, bool after) const;
    int compare(int start, const std::string &phrase) const;
    bool ends_before(int a, int b) const;
    int shared_letters(int a, int b) const;

    std::string text;
    int n;
    int *starts;                    /* the place where each ending begins, in the order of the alphabet */
};

#endif
