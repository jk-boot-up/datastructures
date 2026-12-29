/** Sorting the endings of a text, and searching in them. */
#include "suffix_array.hpp"

#include <algorithm>

/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
SuffixArray::SuffixArray(const std::string &text) : text(text), n(static_cast<int>(text.size())), starts(new int[n]) {
    int *merged = new int[n];
    for (int i = 0; i < n; i++) {
        starts[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {        /* sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ... */
        for (int left = 0; left < n; left += 2 * width) {
            int middle = std::min(left + width, n), right = std::min(left + 2 * width, n);
            int a = left, b = middle;
            for (int i = left; i < right; i++) {
                bool take_left = b == right || (a < middle && ends_before(starts[a], starts[b]));
                merged[i] = take_left ? starts[a++] : starts[b++];
            }
        }
        std::swap(starts, merged);
    }
    delete[] merged;
}

SuffixArray::~SuffixArray() {
    delete[] starts;
}

/** How often a phrase is in the text. O(m log n) for a phrase of m letters. */
int SuffixArray::count(const std::string &phrase) const {
    return first_from(phrase, true) - first_from(phrase, false);
}

/**
 * The longest phrase that is there at least twice. Two endings that share it are neighbours, so it is enough to
 * compare each ending with the next one.
 */
std::string SuffixArray::longest_repeated() const {
    int place = 0, longest = 0;
    for (int rank = 1; rank < n; rank++) {
        int same = shared_letters(starts[rank - 1], starts[rank]);
        if (same > longest) {
            longest = same;
            place = starts[rank];
        }
    }
    return text.substr(static_cast<size_t>(place), static_cast<size_t>(longest));
}

/** The rank of the first ending that begins with the phrase or comes after it; or, with after, only comes after it. */
int SuffixArray::first_from(const std::string &phrase, bool after) const {
    int low = 0, high = n;
    while (low < high) {
        int middle = (low + high) / 2;
        int order = compare(starts[middle], phrase);
        if (order < 0 || (after && order == 0)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}

/** Below 0, 0 or above 0 when the ending comes before the phrase, begins with it, or comes after it. */
int SuffixArray::compare(int start, const std::string &phrase) const {
    return text.compare(static_cast<size_t>(start), phrase.size(), phrase);
}

bool SuffixArray::ends_before(int a, int b) const {
    int same = shared_letters(a, b);
    return std::max(a, b) + same == n ? a > b : text[a + same] < text[b + same];
}

int SuffixArray::shared_letters(int a, int b) const {
    int same = 0;
    while (std::max(a, b) + same < n && text[a + same] == text[b + same]) {
        same++;
    }
    return same;
}
