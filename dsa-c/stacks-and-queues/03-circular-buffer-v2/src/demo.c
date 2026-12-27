/** Follows a dashcam that keeps only its last few clips, up to the moment they are needed. */
#include <stdio.h>

#include "circular_buffer.h"

/** One second of video: a type of our own, to show that the buffer holds any type. */
typedef struct {
    char time[8];
    int speed;
} Clip;

static const Clip CLIPS[] = {{"8:01", 41}, {"8:02", 42}, {"8:03", 43}, {"8:04", 44}, {"8:05", 45}, {"8:06", 46}, {"8:07", 47}};

static void print_clip(const void *element) {
    const Clip *clip = element;
    printf("%s@%d", clip->time, clip->speed);
}

static void print_int(const void *element) {
    printf("%d", *(const int *) element);
}

static void show(const char *label, const Clip *clip, const char *after) {
    printf("%s", label);
    print_clip(clip);
    printf("%s", after);
}

int main(void) {
    printf("A memory card that fills up\n");
    printf("  one clip a second is 3600 clips an hour, and nearly all are never watched\n");
    printf("  keeping only the last 60 by shifting an array: 3600 x 59 = %d shifts an hour\n", 3600 * 59);

    printf("\nJoining the end to the beginning\n");
    CircularBuffer camera;
    if (!create(&camera, 5, sizeof(Clip))) {
        return 1;
    }
    for (int s = 0; s < 5; s++) {
        write_element(&camera, &CLIPS[s]);
    }
    printf("  five clips in five places: ");
    display_places(&camera, print_clip);
    printf("\n  head = %d (the oldest), and the next write goes to (0 + 5) %% 5 = %d\n",
           camera.head, (camera.head + camera.size) % camera.capacity);

    printf("\nOne more clip than there is room for\n");
    Clip clip;
    for (int s = 5; s < 7; s++) {
        get(&camera, 0, &clip);
        show("  writing ", &CLIPS[s], "");
        show(" replaces ", &clip, ": 1 write, 0 shifts\n");
        write_element(&camera, &CLIPS[s]);
    }
    printf("  in memory: ");
    display_places(&camera, print_clip);
    printf("\n  in order:  ");
    display(&camera, print_clip);
    printf(", starting at head = %d\n", camera.head);

    printf("\nA bump in the road\n");
    get(&camera, camera.size - 1, &clip);
    show("  what happened just before? get 4 gives ", &clip, "\n");
    get(&camera, 0, &clip);
    show("  and first? get 0 gives ", &clip, "");
    printf(", at index (%d + 0) %% 5\n", camera.head);

    printf("\nSaving the clips\n  reading takes the oldest first:");
    while (read_element(&camera, &clip) == STATUS_OK) {
        show(" ", &clip, "");
    }
    printf("\n  reading again: %s\n", read_element(&camera, &clip) == STATUS_UNDERFLOW ? "underflow" : "ok");
    destroy(&camera);

    printf("\nOne buffer, any type\n");
    CircularBuffer speeds;
    if (!create(&speeds, 3, sizeof(int))) {
        return 1;
    }
    for (int v = 48; v <= 52; v++) {
        write_element(&speeds, &v);         /* the same v each time: the buffer keeps copies */
    }
    printf("  elem_size %zu for clips, %zu for speeds; the last three speeds: ", sizeof(Clip), sizeof(int));
    display(&speeds, print_int);
    printf("\n  the buffer copies elem_size bytes and never knows what they mean\n");
    destroy(&speeds);

    printf("\nGood days and bad days\n");
    printf("  write, read and get: 1 step in the best, average and worst case, empty or full\n");
    printf("  space: the places it began with, O(capacity), however much is written\n");
    printf("  already in C: nothing in the standard library, though many C programs contain one\n");
    return 0;
}
