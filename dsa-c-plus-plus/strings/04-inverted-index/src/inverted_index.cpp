/** Reading the pages of a book, and looking words up. */
#include "inverted_index.hpp"

#include <cctype>

InvertedIndex::~InvertedIndex() {
    for (int b = 0; b < room; b++) {
        while (buckets[b] != nullptr) {
            Entry *gone = buckets[b];
            buckets[b] = gone->next;
            delete[] gone->pages;
            delete gone;
        }
    }
    delete[] buckets;
}

int InvertedIndex::bucket_of(const std::string &word) const {
    unsigned hash = 0;
    for (char letter : word) {
        hash = 31 * hash + static_cast<unsigned char>(letter);
    }
    return static_cast<int>((hash & 0x7fffffff) % static_cast<unsigned>(room));
}

/** Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. */
int InvertedIndex::add_page(const std::string &text) {
    page_count++;
    std::string word;
    for (char letter : text + ' ') {
        int small = std::tolower(static_cast<unsigned char>(letter));
        if (small >= 'a' && small <= 'z') {
            word += static_cast<char>(small);
        } else if (!word.empty()) {
            add(word);
            word.clear();
        }
    }
    return page_count;
}

/** The entry of a word, or nullptr when it is nowhere in the book. Average O(1). */
const InvertedIndex::Entry *InvertedIndex::find(const std::string &word) const {
    const Entry *e = buckets[bucket_of(word)];
    while (e != nullptr && e->word != word) {
        e = e->next;
    }
    return e;
}

/** Always goes on in the list whose page has the smaller number. O(a + b) for a and b pages. */
int InvertedIndex::pages_with_both(const std::string &word, const std::string &other, int *found) const {
    const Entry *a = find(word), *b = find(other);
    int n = 0;
    if (a == nullptr || b == nullptr) {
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

static void sink(const InvertedIndex::Entry **all, int place, int end) {
    const InvertedIndex::Entry *e = all[place];
    while (2 * place + 1 < end) {
        int below = 2 * place + 1;
        if (below + 1 < end && all[below + 1]->word > all[below]->word) {
            below++;
        }
        if (all[below]->word <= e->word) {
            break;
        }
        all[place] = all[below];
        place = below;
    }
    all[place] = e;
}

/** A heap sort, as the words are printed at the back of the book. O(w log w) for w words. */
void InvertedIndex::sorted(const Entry **all) const {
    int n = 0;
    for (int b = 0; b < room; b++) {
        for (const Entry *e = buckets[b]; e != nullptr; e = e->next) {
            all[n++] = e;
        }
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        sink(all, i, n);
    }
    for (int last = n - 1; last > 0; last--) {
        const Entry *e = all[0];
        all[0] = all[last];
        all[last] = e;
        sink(all, 0, last);
    }
}

void InvertedIndex::add(const std::string &word) {
    Entry *e = buckets[bucket_of(word)];
    while (e != nullptr && e->word != word) {
        e = e->next;
    }
    if (e == nullptr) {
        if (word_count == room) {
            grow();
        }
        int b = bucket_of(word);
        e = new Entry;
        e->word = word;
        e->next = buckets[b];
        buckets[b] = e;
        word_count++;
    }
    if (e->count > 0 && e->pages[e->count - 1] == page_count) {
        return;                     /* the pages come in order, so only the last one has to be checked */
    }
    if (e->count == e->capacity) {
        e->capacity = e->capacity == 0 ? 2 : 2 * e->capacity;
        int *more = new int[e->capacity];
        for (int i = 0; i < e->count; i++) {
            more[i] = e->pages[i];
        }
        delete[] e->pages;
        e->pages = more;
    }
    e->pages[e->count++] = page_count;
}

void InvertedIndex::grow() {
    Entry **old = buckets;
    int old_room = room;
    room *= 2;
    buckets = new Entry *[room]();
    for (int i = 0; i < old_room; i++) {
        for (Entry *e = old[i]; e != nullptr; ) {
            Entry *next = e->next;
            int b = bucket_of(e->word);
            e->next = buckets[b];
            buckets[b] = e;
            e = next;
        }
    }
    delete[] old;
}
