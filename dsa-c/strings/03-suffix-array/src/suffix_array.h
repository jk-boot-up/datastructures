/**
 * All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly.
 *
 * An ending begins at one place and goes on to the end of the text. Only the places are stored. A phrase can begin
 * anywhere, and then it is the beginning of an ending. All endings that begin with it stand next to each other.
 */
#ifndef SUFFIX_ARRAY_H
#define SUFFIX_ARRAY_H

typedef enum {
    STATUS_OK,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    const char *text;               /* the caller keeps the text */
    int size;
    int *starts;                    /* the place where each ending begins, in the order of the alphabet */
} SuffixArray;

Status create(SuffixArray *endings, const char *text);
void   destroy(SuffixArray *endings);
int    count_phrase(const SuffixArray *endings, const char *phrase);

/* The rank of the first ending with the phrase; the others follow, and count_phrase says how many there are. */
int    first_with(const SuffixArray *endings, const char *phrase);

/* Returns the length of the longest phrase that is there at least twice, and one place where it begins. */
int    longest_repeated(const SuffixArray *endings, int *place);

#endif
