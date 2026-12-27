/** Follows a music playlist from its first song to a long one: it grows, is searched, reordered and shortened. */
#include <stdio.h>

#include "child.h"
#include "costs.h"
#include "elements.h"
#include "generic_dynamic_array.h"

typedef GenericDynamicArray Playlist;

static const Song SONGS[] = {{"Sunrise", 180}, {"Rainfall", 215}, {"Midnight", 242}, {"Harbour", 199},
    {"Lanterns", 201}, {"Fireflies", 188}};

/** A new array of an element size, with room for 4, which doubles when it is full. */
static int create_playlist(Playlist *a) {
    return create(a, sizeof(Song));
}

static void show(const char *label, const Playlist *a) {
    printf("  %s", label);
    traverse(a, print_song);
}

/** Appends a million songs: every resize copies one song per call. */
static void append_a_million(void) {
    Playlist big;
    create_playlist(&big);
    for (int i = 0; i < 1000000; i++) {
        append(&big, &SONGS[0]);
    }
    destroy(&big);
}

int main(void) {
    printf("A playlist with a fixed length\n");
    printf("  a plain array of 4 songs is full after 4, and the fifth has nowhere to go\n");
    printf("  room for 10,000 songs would nearly always be empty\n");

    printf("\nSongs are added\n");
    Playlist playlist;
    if (!create_playlist(&playlist)) {
        return 1;
    }
    printf("  a new playlist: size %d, capacity %d\n", playlist.size, playlist.capacity);
    for (int i = 0; i < 4; i++) {
        append(&playlist, &SONGS[i]);
    }
    show("four songs: ", &playlist);
    printf("  size %d, capacity %d: full\n", playlist.size, playlist.capacity);

    printf("\nThe fifth song\n");
    int before = playlist.size;
    append(&playlist, &SONGS[4]);
    printf("  appending Lanterns: a new array of %d, %d songs copied, 1 written\n", playlist.capacity, before);
    before = playlist.capacity;
    append(&playlist, &SONGS[5]);
    printf("  appending Fireflies: capacity still %d, so nothing is copied\n", playlist.capacity);

    printf("\nFinding and moving songs\n");
    int at = linear_search(&playlist, &SONGS[3], compare_song);
    printf("  linear_search for Harbour: index %d, %d comparisons\n", at, at + 1);
    Song moved;
    delete_at(&playlist, at, &moved);
    printf("  delete_at %d: %d shifts left\n", at, playlist.size - at);
    insert_at(&playlist, 0, &moved);
    printf("  insert_at 0: %d shifts right\n", playlist.size - 1);
    show("", &playlist);

    printf("\nSongs are taken off\n");
    before = playlist.capacity;
    while (playlist.capacity == before) {
        delete_at_end(&playlist, &moved);
    }
    printf("  down to %d songs in %d places: only a quarter full, so the array halves to %d\n",
           playlist.size, before, playlist.capacity);
    while (delete_at_end(&playlist, &moved) == STATUS_OK) {
    }
    printf("  delete_at_end on an empty playlist: %s\n",
           delete_at_end(&playlist, &moved) == STATUS_UNDERFLOW ? "underflow" : "ok");
    destroy(&playlist);

    printf("\nOne dynamic array, any type\n");
    GenericDynamicArray lengths;
    create(&lengths, sizeof(int));
    for (int i = 0; i < 3; i++) {
        append(&lengths, &SONGS[i].seconds);
    }
    printf("  the same array for lengths in seconds: ");
    traverse(&lengths, print_int);
    printf("  a song is %zu bytes and a length %zu: the size is all the array knows about its elements\n",
           sizeof(Song), lengths.elem_size);
    destroy(&lengths);

    printf("\nHow deep the calls go\n");
    printf("  copying one song per call works for a playlist; for 1,000,000 songs %s\n", run_in_child(append_a_million));
    printf("  each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none\n");

    printf("\nGood days and bad days\n");
    enum { N = 1025 };
    static long cost[N], looks[N];
    Playlist big;
    create_playlist(&big);
    for (int i = 0; i < N; i++) {
        cost[i] = 1 + (big.size == big.capacity ? big.size : 0);    /* the write, and any copies */
        append(&big, &SONGS[0]);
        looks[i] = i + 1;                   /* a song at index i is found after i + 1 comparisons */
    }
    print_costs("append, 1,025 times", cost, N, "copies and writes");
    printf("  the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised\n");
    print_costs("search", looks, N, "comparisons");
    printf("  insert or delete at the beginning: every song shifts, O(n); at the end: none\n");
    printf("  space: O(n), with %d songs in %d places just after doubling: the most waste there is while growing\n",
           big.size, big.capacity);
    destroy(&big);
    printf("  already in C: only the parts; malloc and realloc make room, and the rest is written by hand\n");
    return 0;
}
