/** Follows a cloakroom where every guest's coat has two possible lockers, so it is found in two looks. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "cuckoo_hash_table.h"

/** A coat: a type of our own, to show that the values can be any type. */
typedef struct {
    const char *colour;
    int pegs;
} Coat;

static const Coat RED = {"red coat", 1}, BLUE = {"blue coat", 1}, GREY = {"grey coat", 2}, GREEN = {"green coat", 1},
    WHITE = {"white coat", 1};
#define COAT(name) (&(name))

static unsigned hash_int(const void *key) {
    return (unsigned) *(const int *) key;
}

static int equal_ints(const void *a, const void *b) {
    return *(const int *) a == *(const int *) b;
}

static void open_room(CuckooHashTable *room) {
    create(room, hash_string, equal_strings);
}

static void show(const CuckooHashTable *room) {
    for (int row = 0; row < 2; row++) {
        printf(row == 0 ? "    row A:" : "    row B:");
        for (int i = 0; i < room->capacity; i++) {
            const char *guest = room->rows[row][i].key;
            printf(" %s", guest == NULL ? "-" : guest);
        }
        printf("\n");
    }
}

static void lockers(const CuckooHashTable *room, const char *guest) {
    printf("  %s has locker A%d or B%d\n", guest, slot_of(room, 0, guest), slot_of(room, 1, guest));
}

static const char *coat_of(const CuckooHashTable *room, const char *guest) {
    const void *coat;
    return get(room, guest, &coat) == STATUS_OK ? ((const Coat *) coat)->colour : "not found";
}

/** Follows the path an insertion will take, from outside, and counts the coats it will push out. */
static int moves_to_put(const CuckooHashTable *room, const char *guest) {
    int moves = 0;
    while (moves <= MOST_MOVES) {
        const char *there = room->rows[moves % 2][slot_of(room, moves % 2, guest)].key;
        if (there == NULL) {
            break;
        }
        guest = there;
        moves++;
    }
    return moves;
}

int main(void) {
    printf("A quick table with slow days\n");
    printf("  in an ordinary hash table, unlucky keys pile up, and one search may walk past them all\n");
    printf("  this cloakroom promises more: any coat is in one of two lockers, so two looks always settle it\n");

    printf("\nTwo lockers for every guest\n");
    CuckooHashTable room;
    open_room(&room);
    lockers(&room, "Ann");
    lockers(&room, "Cat");
    put(&room, "Ann", COAT(RED));
    put(&room, "Cat", COAT(BLUE));
    printf("  both row A lockers are free, so the coats go in:\n");
    show(&room);

    printf("\nPushed out, like an egg from a nest\n");
    lockers(&room, "Dan");
    int moves = moves_to_put(&room, "Dan");
    put(&room, "Dan", COAT(GREY));
    printf("  Dan's coat takes A1, and Ann's moves to its other locker: %d move\n", moves);
    show(&room);
    lockers(&room, "Leo");
    moves = moves_to_put(&room, "Leo");
    put(&room, "Leo", COAT(GREEN));
    printf("  Leo's takes A6, Cat's moves to B2, Ann's back to A1, and Dan's to B0: %d moves\n", moves);
    show(&room);
    printf("  get Dan: %s, from locker A%d, then B%d: 2 looks, and never more\n",
           coat_of(&room, "Dan"), slot_of(&room, 0, "Dan"), slot_of(&room, 1, "Dan"));

    printf("\nThree coats, two lockers\n");
    lockers(&room, "Ida");
    printf("  so have Leo and Cat: the three would push each other round for ever\n");
    put(&room, "Ida", COAT(WHITE));
    printf("  after 32 moves the cloakroom gives up and doubles its rows, and then once more, to %d lockers:\n", room.capacity);
    show(&room);
    printf("  with more lockers the three have different ones, and %d coats hang safely\n", room.size);
    delete_key(&room, "Cat");
    printf("  delete Cat, and get Cat: %s\n", coat_of(&room, "Cat"));
    destroy(&room);
    CuckooHashTable odd;
    open_room(&odd);
    put(&odd, "AaAa", COAT(RED));
    put(&odd, "AaBB", COAT(RED));
    printf("  but no number of lockers can part three names with one hash: the third is %s\n",
           put(&odd, "BBBB", COAT(RED)) == STATUS_SAME_HASH ? "refused" : "taken");
    destroy(&odd);

    printf("\nAny key with a hash\n");
    static int ticket[10];
    CuckooHashTable tickets;
    create(&tickets, hash_int, equal_ints);
    for (int i = 0; i < 10; i++) {
        ticket[i] = 100 + i;
        put(&tickets, &ticket[i], i % 2 == 0 ? "left wall" : "right wall");
    }
    const int wanted = 107;
    const void *wall = NULL;
    get(&tickets, &wanted, &wall);
    printf("  whole numbers as keys, by ticket number: 107 hangs on the %s\n", (const char *) wall);
    printf("  both slots are worked out from the one hash function, so a key type needs nothing extra\n");
    destroy(&tickets);

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static char guest[N][12];
    static long move_costs[N], looks[N];
    CuckooHashTable big;
    open_room(&big);
    for (int i = 0; i < N; i++) {
        snprintf(guest[i], sizeof guest[i], "guest %d", i);
        move_costs[i] = moves_to_put(&big, guest[i]);
        put(&big, guest[i], COAT(GREY));
    }
    for (int i = 0; i < N; i++) {
        const char *first = big.rows[0][slot_of(&big, 0, guest[i])].key;
        looks[i] = first != NULL && strcmp(first, guest[i]) == 0 ? 1 : 2;
    }
    print_costs("get among 1,000", looks, N, "looks");
    print_costs("put, 1,000 times", move_costs, N, "moves before it fits or the rows grow");
    printf("  get and delete: O(1) even in the worst case; put: O(1) on average, O(n) at worst\n");
    printf("  space: O(n), with %d lockers for 1,000 coats: more than half must stay empty, or the moves never end\n", 2 * big.capacity);
    printf("  already in C: nothing\n");
    destroy(&big);
    return 0;
}
