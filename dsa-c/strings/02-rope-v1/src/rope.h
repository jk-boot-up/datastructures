/**
 * A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.
 *
 * Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of
 * a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.
 */
#ifndef ROPE_H
#define ROPE_H

typedef enum {
    STATUS_OK,
    STATUS_NO_SUCH_PLACE,
    STATUS_NO_MEMORY
} Status;

/** At the bottom a piece of the text, and above that a joint with two nodes below it. */
struct node {
    const char *letters;            /* a piece is a window on some text that was typed once */
    int length;                     /* the letters of the piece, or of all pieces below the joint */
    int pieces;
    struct node *left;              /* NULL in a piece */
    struct node *right;
    struct node *above;
};

/** A text that was typed. It stays as it is until the rope is destroyed. */
struct typed {
    struct typed *next;
    char letters[];
};

typedef struct {
    struct node *top;               /* NULL when there is no text */
    struct typed *typed;
    struct node *spare;             /* nodes that are not in use, a list through right */
} Rope;

void   create(Rope *rope);
void   destroy(Rope *rope);
int    length(const Rope *rope);
int    leans(const struct node *joint);         /* whether one side has more than about two thirds of the pieces */
char   letter_at(const Rope *rope, int place);                  /* '\0' outside the text */
Status insert_text(Rope *rope, int place, const char *text);
Status delete_text(Rope *rope, int from, int to);
void   copy_text(const Rope *rope, char *text);                 /* needs room for length + 1 letters */

#endif
