/** The edits of a rope, written with loops. */
#include "rope.h"

#include <stdlib.h>
#include <string.h>

void create(Rope *rope) {
    rope->top = NULL;
    rope->typed = NULL;
    rope->spare = NULL;
}

int length(const Rope *rope) {
    return rope->top == NULL ? 0 : rope->top->length;
}

static int is_piece(const struct node *node) {
    return node->left == NULL;
}

int leans(const struct node *joint) {
    int more = joint->left->pieces > joint->right->pieces ? joint->left->pieces : joint->right->pieces;
    return 3 * more > 2 * joint->pieces + 3;
}

/* ---- nodes: an edit first makes sure that there are enough of them, so it never stops halfway ---- */

static void give_back(Rope *rope, struct node *node) {
    node->right = rope->spare;
    rope->spare = node;
}

static struct node *take(Rope *rope) {
    struct node *node = rope->spare;
    rope->spare = node->right;
    return node;
}

static Status keep_ready(Rope *rope, int count) {
    for (struct node *node = rope->spare; node != NULL && count > 0; node = node->right) {
        count--;
    }
    while (count-- > 0) {
        struct node *node = malloc(sizeof *node);
        if (node == NULL) {
            return STATUS_NO_MEMORY;
        }
        give_back(rope, node);
    }
    return STATUS_OK;
}

static struct node *new_piece(Rope *rope, const char *letters, int length) {
    struct node *piece = take(rope);
    piece->letters = letters;
    piece->length = length;
    piece->pieces = 1;
    piece->left = piece->right = NULL;
    piece->above = NULL;
    return piece;
}

/** Hangs two nodes below a joint, and adds up what is there. */
static void hang(struct node *joint, struct node *left, struct node *right) {
    joint->left = left;
    joint->right = right;
    left->above = right->above = joint;
    joint->length = left->length + right->length;
    joint->pieces = left->pieces + right->pieces;
}

static struct node *new_joint(Rope *rope, struct node *left, struct node *right) {
    struct node *joint = take(rope);
    joint->letters = NULL;
    hang(joint, left, right);
    return joint;
}

/** Cuts a piece in two: it keeps the first letters, and the rest is returned. */
static struct node *cut(Rope *rope, struct node *piece, int letters) {
    struct node *rest = new_piece(rope, piece->letters + letters, piece->length - letters);
    piece->length = letters;
    return rest;
}

static void discard(Rope *rope, struct node *node) {
    while (node != NULL) {
        struct node *next = node->left;
        if (next == NULL) {
            next = node->right;
            give_back(rope, node);
        } else {                    /* turn the left one up, until nothing is on the left */
            node->left = next->right;
            next->right = node;
        }
        node = next;
    }
}

/** The piece with the letter at a place; the end of the text belongs to the last piece. */
static struct node *find(const Rope *rope, int place) {
    struct node *node = rope->top;
    while (!is_piece(node)) {
        if (place < node->left->length) {
            node = node->left;
        } else {
            place -= node->left->length;
            node = node->right;
        }
    }
    return node;
}

/** How many letters of the text come before a piece: on the way up, all that hangs to the left. */
static int letters_before(const struct node *piece) {
    int letters = 0;
    for (const struct node *node = piece; node->above != NULL; node = node->above) {
        if (node == node->above->right) {
            letters += node->above->left->length;
        }
    }
    return letters;
}

static void replace(Rope *rope, struct node *above, struct node *old, struct node *node) {
    node->above = above;
    if (above == NULL) {
        rope->top = node;
    } else if (above->left == old) {
        above->left = node;
    } else {
        above->right = node;
    }
}

/** Hangs the pieces below a joint anew, in halves. Without memory for that, they are left as they are. */
static void hang_anew(struct node *node) {
    int n = node->pieces, found = 0, joined = 0, count = 0, used = 1;
    struct node **pieces = malloc(3 * (size_t) n * sizeof *pieces), **joints = pieces + n, **waiting = joints + n;
    int *first = malloc((size_t) n * sizeof *first);
    if (pieces == NULL || first == NULL) {
        free(pieces);
        free(first);
        return;
    }
    waiting[count++] = node;
    while (count > 0) {                             /* write down all pieces from left to right */
        struct node *next = waiting[--count];
        if (is_piece(next)) {
            pieces[found++] = next;
        } else {
            joints[joined++] = next;
            waiting[count++] = next->right;
            waiting[count++] = next->left;
        }
    }
    first[0] = 0;                                   /* each joint gets a row of pieces, and shares it out in halves */
    for (int i = 0; i < used; i++) {
        int half = joints[i]->pieces / 2, rest = joints[i]->pieces - half, middle = first[i] + half;
        joints[i]->left = half == 1 ? pieces[first[i]] : joints[used];
        if (half > 1) {
            first[used] = first[i];
            joints[used++]->pieces = half;
        }
        joints[i]->right = rest == 1 ? pieces[middle] : joints[used];
        if (rest > 1) {
            first[used] = middle;
            joints[used++]->pieces = rest;
        }
    }
    for (int i = used - 1; i >= 0; i--) {           /* from the bottom to the top */
        hang(joints[i], joints[i]->left, joints[i]->right);
    }
    free(pieces);
    free(first);
}

/** Adds up anew on the way to the top, and hangs the pieces anew below the highest joint that leans to one side. */
static void settle(struct node *node) {
    struct node *leaning = NULL;
    for (; node != NULL; node = node->above) {
        hang(node, node->left, node->right);
        if (leans(node)) {
            leaning = node;
        }
    }
    if (leaning != NULL) {
        hang_anew(leaning);
    }
}

/** Takes a whole piece out. The joint above it is not needed any more, and its other side takes its place. */
static void remove_piece(Rope *rope, struct node *piece) {
    struct node *joint = piece->above;
    if (joint == NULL) {
        rope->top = NULL;
    } else {
        struct node *above = joint->above;
        replace(rope, above, joint, joint->left == piece ? joint->right : joint->left);
        give_back(rope, joint);
        settle(above);
    }
    give_back(rope, piece);
}

void destroy(Rope *rope) {
    discard(rope, rope->top);
    while (rope->spare != NULL) {
        free(take(rope));
    }
    while (rope->typed != NULL) {
        struct typed *gone = rope->typed;
        rope->typed = gone->next;
        free(gone);
    }
    rope->top = NULL;
}

/** One letter of the text. O(log p) for p pieces. */
char letter_at(const Rope *rope, int place) {
    if (place < 0 || place >= length(rope)) {
        return '\0';
    }
    const struct node *piece = find(rope, place);
    return piece->letters[place - letters_before(piece)];
}

/** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the rope is. */
Status insert_text(Rope *rope, int place, const char *text) {
    size_t letters = strlen(text);
    if (place < 0 || place > length(rope)) {
        return STATUS_NO_SUCH_PLACE;
    }
    if (letters == 0) {
        return STATUS_OK;
    }
    struct typed *typed = malloc(sizeof *typed + letters + 1);
    if (typed == NULL || keep_ready(rope, 4) != STATUS_OK) {
        free(typed);
        return STATUS_NO_MEMORY;
    }
    memcpy(typed->letters, text, letters + 1);
    typed->next = rope->typed;
    rope->typed = typed;
    struct node *piece = new_piece(rope, typed->letters, (int) letters);
    if (rope->top == NULL) {
        rope->top = piece;
        return STATUS_OK;
    }
    struct node *old = find(rope, place), *above = old->above, *joint;
    int inside = place - letters_before(old);
    if (inside == 0) {
        joint = new_joint(rope, piece, old);
    } else if (inside == old->length) {
        joint = new_joint(rope, old, piece);
    } else {
        struct node *rest = cut(rope, old, inside);
        joint = new_joint(rope, new_joint(rope, old, piece), rest);
    }
    replace(rope, above, old, joint);
    settle(above);
    return STATUS_OK;
}

/** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
Status delete_text(Rope *rope, int from, int to) {
    if (from < 0 || to < from || to > length(rope)) {
        return STATUS_NO_SUCH_PLACE;
    }
    if (keep_ready(rope, 2) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    while (from < to) {                             /* one piece after another */
        struct node *piece = find(rope, from), *above = piece->above;
        int inside = from - letters_before(piece);
        int gone = to - from < piece->length - inside ? to - from : piece->length - inside;
        if (gone == piece->length) {
            remove_piece(rope, piece);
        } else if (inside > 0 && inside + gone < piece->length) {
            struct node *rest = cut(rope, piece, inside + gone);        /* from the middle: a piece on each side is left */
            piece->length = inside;
            replace(rope, above, piece, new_joint(rope, piece, rest));
            settle(above);
        } else {
            piece->letters += inside == 0 ? gone : 0;                   /* from an end: the window gets smaller */
            piece->length -= gone;
            settle(above);
        }
        to -= gone;
    }
    return STATUS_OK;
}

/** The whole text. O(n) for the letters, and the way through all the pieces. */
void copy_text(const Rope *rope, char *text) {
    int n = 0;
    while (n < length(rope)) {
        const struct node *piece = find(rope, n);
        memcpy(text + n, piece->letters, (size_t) piece->length);
        n += piece->length;
    }
    text[n] = '\0';
}
