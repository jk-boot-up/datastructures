/** The edits of a gap buffer. */
#include "gap_buffer.hpp"

#include <stdexcept>

GapBuffer::GapBuffer(int capacity) : room(capacity > 0 ? capacity : 1), letters(new char[room]), gap_end(room) {
}

GapBuffer::~GapBuffer() {
    delete[] letters;
}

/** Types a letter at the cursor. Average O(1), worst O(n) when the gap is full. */
void GapBuffer::type(char letter) {
    if (gap_start == gap_end) {
        grow();
    }
    letters[gap_start++] = letter;
}

void GapBuffer::type(const std::string &text) {
    for (char letter : text) {
        type(letter);
    }
}

/** Deletes the letter before the cursor: the gap gets one place larger. O(1). */
bool GapBuffer::delete_before() {
    if (gap_start == 0) {
        return false;
    }
    gap_start--;
    return true;
}

/** Deletes the letter after the cursor. O(1). */
bool GapBuffer::delete_after() {
    if (gap_end == room) {
        return false;
    }
    gap_end++;
    return true;
}

/** Moves the cursor to a place between 0 and the length. O(d) for a distance of d letters. */
void GapBuffer::move_to(int place) {
    if (place < 0 || place > length()) {
        throw std::out_of_range("no such place in the text");
    }
    while (gap_start > place) {
        letters[--gap_end] = letters[--gap_start];
    }
    while (gap_start < place) {
        letters[gap_start++] = letters[gap_end++];
    }
}

/** One letter of the text, wherever the cursor is. O(1). */
char GapBuffer::at(int place) const {
    if (place < 0 || place >= length()) {
        throw std::out_of_range("no such place in the text");
    }
    return letters[place < gap_start ? place : place + gap_end - gap_start];
}

/** The whole text without the gap. O(n). */
std::string GapBuffer::text() const {
    return std::string(letters, letters + gap_start) + std::string(letters + gap_end, letters + room);
}

void GapBuffer::grow() {
    char *more = new char[2 * room];
    int after = room - gap_end;
    for (int i = 0; i < gap_start; i++) {
        more[i] = letters[i];
    }
    for (int i = 1; i <= after; i++) {
        more[2 * room - i] = letters[room - i];
    }
    delete[] letters;
    letters = more;
    room *= 2;
    gap_end = room - after;
}
