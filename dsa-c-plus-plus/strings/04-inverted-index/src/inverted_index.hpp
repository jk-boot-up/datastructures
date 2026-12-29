/**
 * An index as at the back of a book: for each word, the list of the pages it is on.
 *
 * The words are kept in a hash table, so each one is found at once. The pages are added in order, so every list is
 * sorted, and two lists can be walked side by side to find the pages with both words.
 */
#ifndef INVERTED_INDEX_HPP
#define INVERTED_INDEX_HPP

#include <string>

class InvertedIndex {
public:
    /** A word of the index, and the numbers of all pages it is on. */
    struct Entry {
        std::string word;
        int *pages = nullptr;
        int count = 0;
        int capacity = 0;
        Entry *next = nullptr;      /* the next word in the same bucket of the hash table */
    };

    InvertedIndex() = default;
    ~InvertedIndex();

    InvertedIndex(const InvertedIndex &) = delete;
    InvertedIndex &operator=(const InvertedIndex &) = delete;

    int words() const {
        return word_count;
    }

    int pages() const {
        return page_count;
    }

    int bucket_count() const {
        return room;
    }

    const Entry *bucket(int number) const {
        return buckets[number];
    }

    int add_page(const std::string &text);                      /* returns its number */
    const Entry *find(const std::string &word) const;           /* or nullptr */

    /** Writes the pages with both words to found, which needs room for the shorter of the two lists. */
    int pages_with_both(const std::string &word, const std::string &other, int *found) const;

    /** Writes all words to all, in the order of the alphabet. */
    void sorted(const Entry **all) const;

private:
    int bucket_of(const std::string &word) const;
    void add(const std::string &word);
    void grow();

    int room = 8;
    Entry **buckets = new Entry *[8]();
    int word_count = 0;
    int page_count = 0;
};

#endif
