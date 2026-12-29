/** Reading the pages of a book, and looking words up. */
#include "inverted_index.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

Status create(InvertedIndex *index) {
    index->bucket_count = 8;
    index->words = index->pages = 0;
    index->buckets = calloc((size_t) index->bucket_count, sizeof *index->buckets);
    return index->buckets == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(InvertedIndex *index) {
    for (int b = 0; b < index->bucket_count; b++) {
        while (index->buckets[b] != NULL) {
            struct entry *gone = index->buckets[b];
            index->buckets[b] = gone->next;
            free(gone->word);
            free(gone->pages);
            free(gone);
        }
    }
    free(index->buckets);
    index->buckets = NULL;
    index->bucket_count = index->words = index->pages = 0;
}

/** Compares a word of the index with the letters of a page, where capital letters count as small ones. */
static int same_word(const char *word, const char *letters, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if (word[i] != tolower((unsigned char) letters[i])) {
            return 0;
        }
    }
    return word[length] == '\0';
}

static struct entry **bucket_of(const InvertedIndex *index, const char *letters, size_t length) {
    unsigned hash = 0;
    for (size_t i = 0; i < length; i++) {
        hash = 31 * hash + (unsigned) tolower((unsigned char) letters[i]);
    }
    return &index->buckets[(hash & 0x7fffffff) % (unsigned) index->bucket_count];
}

static Status grow(InvertedIndex *index) {
    InvertedIndex more = *index;
    more.bucket_count = 2 * index->bucket_count;
    more.buckets = calloc((size_t) more.bucket_count, sizeof *more.buckets);
    if (more.buckets == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int b = 0; b < index->bucket_count; b++) {
        for (struct entry *e = index->buckets[b]; e != NULL; ) {
            struct entry *next = e->next, **bucket = bucket_of(&more, e->word, strlen(e->word));
            e->next = *bucket;
            *bucket = e;
            e = next;
        }
    }
    free(index->buckets);
    *index = more;
    return STATUS_OK;
}

/** Makes an entry for a new word at the front of its bucket, or returns NULL when there is no memory. */
static struct entry *new_entry(InvertedIndex *index, const char *letters, size_t length) {
    if (index->words == index->bucket_count && grow(index) != STATUS_OK) {
        return NULL;
    }
    struct entry *e = calloc(1, sizeof *e);
    char *word = malloc(length + 1);
    if (e == NULL || word == NULL) {
        free(e);
        free(word);
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        word[i] = (char) tolower((unsigned char) letters[i]);
    }
    word[length] = '\0';
    struct entry **bucket = bucket_of(index, letters, length);
    e->word = word;
    e->next = *bucket;
    *bucket = e;
    index->words++;
    return e;
}

static Status add(InvertedIndex *index, const char *letters, size_t length) {
    struct entry *e = *bucket_of(index, letters, length);
    while (e != NULL && !same_word(e->word, letters, length)) {
        e = e->next;
    }
    if (e == NULL && (e = new_entry(index, letters, length)) == NULL) {
        return STATUS_NO_MEMORY;
    }
    if (e->count > 0 && e->pages[e->count - 1] == index->pages) {
        return STATUS_OK;           /* the pages come in order, so only the last one has to be checked */
    }
    if (e->count == e->capacity) {
        int more = e->capacity == 0 ? 2 : 2 * e->capacity;
        int *pages = realloc(e->pages, (size_t) more * sizeof *pages);
        if (pages == NULL) {
            return STATUS_NO_MEMORY;
        }
        e->pages = pages;
        e->capacity = more;
    }
    e->pages[e->count++] = index->pages;
    return STATUS_OK;
}

/** Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. */
Status add_page(InvertedIndex *index, const char *text) {
    Status status = STATUS_OK;
    index->pages++;
    while (*text != '\0' && status == STATUS_OK) {
        size_t length = 0;
        while (isalpha((unsigned char) text[length])) {
            length++;
        }
        if (length > 0) {
            status = add(index, text, length);
            text += length;
        } else {
            text++;
        }
    }
    return status;
}

/** The entry of a word, or NULL when it is nowhere in the book. Average O(1). */
const struct entry *find_word(const InvertedIndex *index, const char *word) {
    const struct entry *e = *bucket_of(index, word, strlen(word));
    while (e != NULL && strcmp(e->word, word) != 0) {
        e = e->next;
    }
    return e;
}

/** Always goes on in the list whose page has the smaller number. O(a + b) for a and b pages. */
int pages_with_both(const InvertedIndex *index, const char *word, const char *other, int *found) {
    const struct entry *a = find_word(index, word), *b = find_word(index, other);
    int n = 0;
    if (a == NULL || b == NULL) {
        return n;
    }
    for (int i = 0, k = 0; i < a->count && k < b->count; ) {
        int difference = a->pages[i] - b->pages[k];
        if (difference == 0) {
            found[n++] = a->pages[i];
        }
        i += difference <= 0;
        k += difference >= 0;
    }
    return n;
}

static void sink(const struct entry **all, int place, int end) {
    const struct entry *e = all[place];
    while (2 * place + 1 < end) {
        int below = 2 * place + 1;
        if (below + 1 < end && strcmp(all[below + 1]->word, all[below]->word) > 0) {
            below++;
        }
        if (strcmp(all[below]->word, e->word) <= 0) {
            break;
        }
        all[place] = all[below];
        place = below;
    }
    all[place] = e;
}

/** A heap sort, as the words are printed at the back of the book. O(w log w) for w words. */
void sort_words(const InvertedIndex *index, const struct entry **all) {
    int n = 0;
    for (int b = 0; b < index->bucket_count; b++) {
        for (const struct entry *e = index->buckets[b]; e != NULL; e = e->next) {
            all[n++] = e;
        }
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        sink(all, i, n);
    }
    for (int last = n - 1; last > 0; last--) {
        const struct entry *e = all[0];
        all[0] = all[last];
        all[last] = e;
        sink(all, 0, last);
    }
}
