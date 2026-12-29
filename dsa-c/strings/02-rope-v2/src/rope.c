/** The edits of a rope, written recursively. */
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
    return piece;
}

/** Hangs two nodes below a joint, and adds up what is there. */
static void hang(struct node *joint, struct node *left, struct node *right) {
    joint->left = left;
    joint->right = right;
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
    if (node != NULL) {
        discard(rope, node->left);
        discard(rope, node->right);
        give_back(rope, node);
    }
}

static char find_letter(const struct node *node, int place) {
    if (is_piece(node)) {
        return node->letters[place];
    }
    return place < node->left->length ? find_letter(node->left, place) : find_letter(node->right, place - node->left->length);
}

/** Writes down all pieces from left to right, and the joint behind each of them. Returns how many pieces there are so far. */
static int gather(struct node *node, struct node **pieces, struct node **joints, int n) {
    if (is_piece(node)) {
        pieces[n] = node;
        return n + 1;
    }
    n = gather(node->left, pieces, joints, n);
    joints[n - 1] = node;
    return gather(node->right, pieces, joints, n);
}

static struct node *hang_in_halves(struct node **pieces, struct node **joints, int from, int to) {
    if (to - from == 1) {
        return pieces[from];
    }
    int middle = from + (to - from) / 2;
    struct node *joint = joints[middle - 1];
    struct node *left = hang_in_halves(pieces, joints, from, middle);
    hang(joint, left, hang_in_halves(pieces, joints, middle, to));
    return joint;
}

/** Hangs the pieces below a joint anew when it leans to one side. Without memory for that, it is left as it is. */
static struct node *settled(struct node *node) {
    int n = node->pieces;
    struct node **pieces = leans(node) ? malloc(2 * (size_t) n * sizeof *pieces) : NULL;
    if (pieces == NULL) {
        return node;
    }
    gather(node, pieces, pieces + n, 0);
    node = hang_in_halves(pieces, pieces + n, 0, n);
    free(pieces);
    return node;
}

/** Returns what stands in the place of the node now. */
static struct node *put_in(Rope *rope, struct node *node, int place, struct node *piece) {
    if (node == NULL) {
        return piece;
    }
    if (is_piece(node)) {
        if (place == 0) {
            return new_joint(rope, piece, node);
        }
        if (place == node->length) {
            return new_joint(rope, node, piece);
        }
        struct node *rest = cut(rope, node, place);
        return new_joint(rope, new_joint(rope, node, piece), rest);
    }
    if (place < node->left->length) {
        hang(node, put_in(rope, node->left, place, piece), node->right);
    } else {
        hang(node, node->left, put_in(rope, node->right, place - node->left->length, piece));
    }
    return settled(node);
}

/** The places are counted from the first letter of the node. Returns what is left of the node, or NULL. */
static struct node *take_out(Rope *rope, struct node *node, int from, int to) {
    if (node == NULL || from >= node->length || to <= 0 || from == to) {
        return node;
    }
    if (from <= 0 && to >= node->length) {
        discard(rope, node);
        return NULL;
    }
    if (is_piece(node)) {
        struct node *rest = to < node->length ? cut(rope, node, to) : NULL;
        if (from <= 0) {
            give_back(rope, node);
            return rest;
        }
        node->length = from;
        return rest == NULL ? node : new_joint(rope, node, rest);
    }
    int before = node->left->length;
    struct node *left = take_out(rope, node->left, from, to);
    struct node *right = take_out(rope, node->right, from - before, to - before);
    if (left == NULL || right == NULL) {
        give_back(rope, node);
        return left == NULL ? right : left;
    }
    hang(node, left, right);
    return settled(node);
}

/** Returns the place behind the last letter. */
static char *write_letters(const struct node *node, char *text) {
    if (node == NULL) {
        return text;
    }
    if (is_piece(node)) {
        memcpy(text, node->letters, (size_t) node->length);
        return text + node->length;
    }
    return write_letters(node->right, write_letters(node->left, text));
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
    return find_letter(rope->top, place);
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
    rope->top = put_in(rope, rope->top, place, piece);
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
    rope->top = take_out(rope, rope->top, from, to);
    return STATUS_OK;
}

/** The whole text. O(n) for the letters, and the way through all the pieces. */
void copy_text(const Rope *rope, char *text) {
    *write_letters(rope->top, text) = '\0';
}
