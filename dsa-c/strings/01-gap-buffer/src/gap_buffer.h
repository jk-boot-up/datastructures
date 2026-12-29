/**
 * A text that is being typed: one array of letters, with a gap of free places at the cursor.
 *
 * A new letter goes into the gap, so nothing has to make room for it. When the cursor moves, the letters it passes
 * jump over the gap to the other side. When the gap is full, the array is doubled.
 */
#ifndef GAP_BUFFER_H
#define GAP_BUFFER_H

typedef enum {
    STATUS_OK,
    STATUS_NO_SUCH_PLACE,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    char *letters;
    int capacity;
    int gap_start;                  /* the cursor: the text before it stands in front of the gap */
    int gap_end;                    /* the text after the cursor begins here */
} GapBuffer;

Status create(GapBuffer *page, int capacity);
void   destroy(GapBuffer *page);
int    length(const GapBuffer *page);
Status type_letter(GapBuffer *page, char letter);
Status type_text(GapBuffer *page, const char *text);
Status delete_before(GapBuffer *page);          /* STATUS_NO_SUCH_PLACE at the beginning */
Status delete_after(GapBuffer *page);           /* STATUS_NO_SUCH_PLACE at the end */
Status move_to(GapBuffer *page, int place);
char   letter_at(const GapBuffer *page, int place);             /* '\0' outside the text */
void   copy_text(const GapBuffer *page, char *text);            /* needs room for length + 1 letters */

#endif
