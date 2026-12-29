/** The edits of a gap buffer. */
#include "gap_buffer.h"

#include <stdlib.h>

Status create(GapBuffer *page, int capacity) {
    page->capacity = capacity > 0 ? capacity : 1;
    page->gap_start = 0;
    page->gap_end = page->capacity;
    page->letters = malloc((size_t) page->capacity);
    return page->letters == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(GapBuffer *page) {
    free(page->letters);
    page->letters = NULL;
    page->capacity = page->gap_start = page->gap_end = 0;
}

int length(const GapBuffer *page) {
    return page->capacity - (page->gap_end - page->gap_start);
}

static Status grow(GapBuffer *page) {
    int room = page->capacity, after = room - page->gap_end;
    char *more = malloc(2 * (size_t) room);
    if (more == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < page->gap_start; i++) {
        more[i] = page->letters[i];
    }
    for (int i = 1; i <= after; i++) {
        more[2 * room - i] = page->letters[room - i];
    }
    free(page->letters);
    page->letters = more;
    page->capacity = 2 * room;
    page->gap_end = page->capacity - after;
    return STATUS_OK;
}

/** Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. */
Status type_letter(GapBuffer *page, char letter) {
    if (page->gap_start == page->gap_end && grow(page) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    page->letters[page->gap_start++] = letter;
    return STATUS_OK;
}

Status type_text(GapBuffer *page, const char *text) {
    Status status = STATUS_OK;
    for (; *text != '\0' && status == STATUS_OK; text++) {
        status = type_letter(page, *text);
    }
    return status;
}

/** Deletes the letter before the cursor: the gap gets one place larger. O(1). */
Status delete_before(GapBuffer *page) {
    if (page->gap_start == 0) {
        return STATUS_NO_SUCH_PLACE;
    }
    page->gap_start--;
    return STATUS_OK;
}

/** Deletes the letter after the cursor. O(1). */
Status delete_after(GapBuffer *page) {
    if (page->gap_end == page->capacity) {
        return STATUS_NO_SUCH_PLACE;
    }
    page->gap_end++;
    return STATUS_OK;
}

/** Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. */
Status move_to(GapBuffer *page, int place) {
    if (place < 0 || place > length(page)) {
        return STATUS_NO_SUCH_PLACE;
    }
    while (page->gap_start > place) {
        page->letters[--page->gap_end] = page->letters[--page->gap_start];
    }
    while (page->gap_start < place) {
        page->letters[page->gap_start++] = page->letters[page->gap_end++];
    }
    return STATUS_OK;
}

/** One letter of the text, wherever the cursor is. O(1). */
char letter_at(const GapBuffer *page, int place) {
    if (place < 0 || place >= length(page)) {
        return '\0';
    }
    return page->letters[place < page->gap_start ? place : place + page->gap_end - page->gap_start];
}

/** The whole text without the gap. O(n). */
void copy_text(const GapBuffer *page, char *text) {
    int n = length(page);
    for (int i = 0; i < n; i++) {
        text[i] = letter_at(page, i);
    }
    text[n] = '\0';
}
