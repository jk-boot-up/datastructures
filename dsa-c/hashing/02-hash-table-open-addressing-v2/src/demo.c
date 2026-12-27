/** Follows a car park where a number plate gives the bay, and a driver whose bay is taken tries the next. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "hash_table.h"

/** A parking permit: a key type of our own, with a hash and a comparison that use the same members. */
typedef struct {
    const char *street;
    int number;
} Permit;

static unsigned hash_permit(const void *key) {
    const Permit *p = key;
    return 31 * hash_string(p->street) + (unsigned) p->number;
}

static int equal_permits(const void *a, const void *b) {
    const Permit *x = a, *y = b;
    return x->number == y->number && strcmp(x->street, y->street) == 0;
}

static void open_park(HashTable *park) {
    create(park, hash_string, equal_strings);
}

static void show(const HashTable *park) {
    printf("  bays:");
    for (int i = 0; i < park->capacity; i++) {
        const Slot *bay = &park->slots[i];
        printf(" %d=%s", i, bay->state == SLOT_TAKEN ? (const char *) bay->key : bay->state == SLOT_LEFT ? "(left)" : "-");
    }
    printf("\n");
}

static void arrive(HashTable *park, const char *plate, const char *driver) {
    put(park, plate, driver);
    int home = home_of(park, plate), bay = slot_of(park, plate);
    if (home == bay) {
        printf("  %s belongs in bay %d, which is free\n", plate, home);
    } else {
        printf("  %s belongs in bay %d, which is taken: it parks in bay %d\n", plate, home, bay);
    }
}

/** The bays a search looks at: from the home bay to the car, or to the first bay never used. */
static int bays_looked_at(const HashTable *park, const char *plate) {
    int i = home_of(park, plate), n = 1;
    while (park->slots[i].state != SLOT_EMPTY
            && (park->slots[i].state == SLOT_LEFT || strcmp(park->slots[i].key, plate) != 0)) {
        i = (i + 1) % park->capacity;
        n++;
    }
    return n;
}

static const char *driver_of(const HashTable *park, const char *plate) {
    const void *driver;
    return get(park, plate, &driver) == STATUS_OK ? driver : "not found";
}

/** What n searches cost, for plates that are there or not: each plate is a row of the table. */
static void costs(const char *what, const HashTable *park, const char plates[][21], int n) {
    static long looks[2048];
    for (int i = 0; i < n; i++) {
        looks[i] = bays_looked_at(park, plates[i]);
    }
    print_costs(what, looks, n, "bays looked at");
}

/** Seven letters worked out from i, different for every i and with no pattern to them. */
static void make_plate(char plate[21], int i) {
    unsigned x = ((unsigned) i + 1) * 2654435769u;
    x ^= x >> 15;
    for (int letter = 0; letter < 7; letter++) {
        plate[letter] = (char) ('A' + x % 26);
        x /= 26;
    }
    plate[7] = '\0';
}

int main(void) {
    printf("Where did I park?\n");
    printf("  with cars left anywhere, finding one means walking past half of them on average\n");
    printf("  here the plate decides the bay: its hash, divided by the number of bays, and the remainder\n");

    printf("\nThe next bay along\n");
    HashTable park;
    open_park(&park);
    arrive(&park, "KAB7", "Ann");
    arrive(&park, "FOX1", "Ben");
    arrive(&park, "RED4", "Cat");
    arrive(&park, "SUN8", "Dan");
    show(&park);
    printf("  get SUN8: %s, after %d bays looked at, from bay 4 onwards\n", driver_of(&park, "SUN8"), bays_looked_at(&park, "SUN8"));
    printf("  get ZIP3: %s, after %d bay%s looked at, because a car would not have driven past an empty one\n",
           driver_of(&park, "ZIP3"), bays_looked_at(&park, "ZIP3"), bays_looked_at(&park, "ZIP3") == 1 ? "" : "s");

    printf("\nA car leaves\n");
    delete_key(&park, "RED4");
    printf("  RED4 drives off from bay 4, where the search for SUN8 begins\n");
    printf("  if bay 4 looked empty, that search would stop there and never reach SUN8 in bay 5\n");
    printf("  so the bay is marked as left, and searches walk on past it\n");
    show(&park);
    printf("  get SUN8: %s\n", driver_of(&park, "SUN8"));
    arrive(&park, "OWL0", "Eve");
    show(&park);

    printf("\nGetting full\n");
    put(&park, "OWL2", "Fay");
    put(&park, "OWL3", "Gus");
    printf("  with 6 of 8 bays taken, the free ones are hard to find\n");
    int before = park.size;
    put(&park, "RED4", "Cat");
    printf("  one more car, and there are %d bays: %d cars are parked again, and no markers are left\n", park.capacity, before);
    show(&park);
    destroy(&park);

    printf("\nAny key with a hash\n");
    static const Permit TWELVE = {"Mill Lane", 12}, FOURTEEN = {"Mill Lane", 14};
    HashTable permits;
    create(&permits, hash_permit, equal_permits);
    put(&permits, &TWELVE, "KAB7");
    put(&permits, &FOURTEEN, "FOX1");
    const Permit wanted = {"Mill Lane", 14};
    const void *plate = NULL;
    get(&permits, &wanted, &plate);
    printf("  a struct with a street and a number as the key: the car for Mill Lane 14 is %s\n", (const char *) plate);
    printf("  the table is given a hash function and a comparison, and both use the street and the number\n");
    destroy(&permits);

    printf("\nGood days and bad days\n");
    static char car[1536][21], stranger[1000][21], numbered[1000][21], same_hash[1024][21];
    HashTable half, alike, piled;
    open_park(&half);
    open_park(&alike);
    open_park(&piled);
    for (int i = 0; i < 1536; i++) {
        make_plate(car[i], i);
    }
    for (int i = 0; i < 1000; i++) {
        make_plate(stranger[i], 5000 + i);
        snprintf(numbered[i], sizeof numbered[i], "car %d", i);
        put(&alike, numbered[i], "someone");
        put(&half, car[i], "someone");
    }
    costs("1,000 cars in 2,048 bays, finding one", &half, car, 1000);
    for (int i = 1000; i < 1536; i++) {
        put(&half, car[i], "someone");
    }
    costs("1,536 cars in 2,048 bays, finding one", &half, car, 1536);
    costs("1,536 cars, looking for one that is not there", &half, stranger, 1000);
    printf("  cars grow into rows, and every car in a row slows the next: that is why it stops at 3 in 4\n");
    costs("1,000 plates that look alike, car 0 to car 999", &alike, numbered, 1000);
    printf("  their hashes are neighbours, so they make long rows even when half the bays are free\n");
    for (int i = 0; i < 1024; i++) {        /* "Aa" and "BB" count the same, so all of these have one hash */
        for (int bit = 0; bit < 10; bit++) {
            strcat(same_hash[i], (i >> bit) % 2 == 0 ? "Aa" : "BB");
        }
        put(&piled, same_hash[i], "someone");
    }
    costs("1,024 plates chosen to have one hash", &piled, same_hash, 1024);
    printf("  get, put and delete: O(1) on average, O(n) at worst\n");
    printf("  space: O(n), all of it in one array, with no pointer for each entry\n");
    printf("  already in C: nothing in the standard library; POSIX has a fixed-size one, hsearch\n");
    destroy(&half);
    destroy(&alike);
    destroy(&piled);
    return 0;
}
