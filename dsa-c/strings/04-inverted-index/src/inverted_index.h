/**
 * An index as at the back of a book: for each word, the list of the pages it is on.
 *
 * The words are kept in a hash table, so each one is found at once. The pages are added in order, so every list is
 * sorted, and two lists can be walked side by side to find the pages with both words.
 */
#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

typedef enum {
    STATUS_OK,
    STATUS_NO_MEMORY
} Status;

/** A word of the index, and the numbers of all pages it is on. */
struct entry {
    char *word;                     /* a copy of our own */
    int *pages;
    int count;
    int capacity;
    struct entry *next;             /* the next word in the same bucket of the hash table */
};

typedef struct {
    struct entry **buckets;
    int bucket_count;
    int words;
    int pages;
} InvertedIndex;

Status create(InvertedIndex *index);
void   destroy(InvertedIndex *index);
Status add_page(InvertedIndex *index, const char *text);        /* the pages are numbered from 1 */
const struct entry *find_word(const InvertedIndex *index, const char *word);            /* or NULL */

/* Writes the pages with both words to found, which needs room for the shorter list, and returns their number. */
int    pages_with_both(const InvertedIndex *index, const char *word, const char *other, int *found);

/* Writes all words to all, in the order of the alphabet. */
void   sort_words(const InvertedIndex *index, const struct entry **all);

#endif
