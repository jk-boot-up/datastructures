/** Follows a hospital waiting room through an evening: most people join at the back, urgent cases at the front. */
#include <stdio.h>

#include "costs.h"
#include "deque.h"

/** Someone waiting to be seen: a type of our own, to show that the deque holds any type. */
typedef struct {
    const char *name;
    int age;
} Patient;

static const Patient PEOPLE[] = {{"Ann", 34}, {"Ben", 61}, {"Cara", 8}, {"Dev", 70}, {"Eve", 45}};

static void print_patient(const void *element) {
    const Patient *p = element;
    printf("%s (%d)", p->name, p->age);
}

static void show(const char *label, const void *patient, const char *after) {
    printf("%s", label);
    print_patient(patient);
    printf("%s", after);
}

int main(void) {
    printf("Someone urgent arrives\n");
    printf("  waiting: Ann, Ben, Cara; then Dev arrives and cannot wait\n");
    printf("  a queue only lets people join at the rear: Dev would be seen last\n");
    printf("  in a plain array, Dev at index 0 shifts everyone: 3 shifts here, 1,000 in a room of 1,000\n");

    printf("\nA line with two open ends\n");
    Deque room;
    if (!create(&room, 4)) {
        return 1;
    }
    for (int i = 0; i < 3; i++) {
        insert_rear(&room, &PEOPLE[i]);
    }
    printf("  three join at the rear: ");
    display_places(&room, print_patient);
    printf(", front at index %d\n", room.front);
    insert_front(&room, &PEOPLE[3]);
    printf("  Dev joins at the front: ");
    display_places(&room, print_patient);
    printf(", front at index %d\n", room.front);
    printf("  1 write and no shifts: the place before index 0 is the last place\n  in order: ");
    display(&room, print_patient);
    printf("\n");

    printf("\nThe room is full\n");
    int before = room.size;
    insert_rear(&room, &PEOPLE[4]);
    printf("  Eve needs a fifth place: %d copies into an array of %d\n  ", before, room.capacity);
    display_places(&room, print_patient);
    printf("\n");

    printf("\nSeen, and gone home\n");
    const void *patient;
    delete_front(&room, &patient);
    show("  delete_front gives ", patient, ": the doctor calls the next patient\n");
    delete_rear(&room, &patient);
    show("  delete_rear gives ", patient, ": the last to arrive decides to go home\n");
    get_front(&room, &patient);
    show("  the front is ", patient, "");
    get_rear(&room, &patient);
    show(", the rear is ", patient, "");
    printf(", %d still waiting\n", room.size);
    while (delete_front(&room, &patient) == STATUS_OK) {
    }
    printf("  delete_rear when nobody is left: %s\n",
           delete_rear(&room, &patient) == STATUS_UNDERFLOW ? "underflow" : "ok");
    destroy(&room);

    printf("\nA stack and a queue in one\n");
    static const int NUMBERS[] = {1, 2, 3};
    Deque both;
    if (!create(&both, 4)) {
        return 1;
    }
    for (int i = 0; i < 3; i++) {
        insert_rear(&both, &NUMBERS[i]);
    }
    const void *number;
    delete_rear(&both, &number);
    printf("  insert_rear with delete_rear is a stack: 1, 2, 3 go in and %d comes out\n", *(const int *) number);
    delete_front(&both, &number);
    printf("  insert_rear with delete_front is a queue: now %d comes out\n", *(const int *) number);
    printf("  that deque held addresses of ints and the room addresses of Patients: one type, void *, for both\n");
    destroy(&both);

    printf("\nGood days and bad days\n");
    enum { N = 1024 };
    static long insert[N];
    Deque big;
    if (!create(&big, 1)) {
        return 1;
    }
    for (int i = 0; i < N; i++) {
        insert[i] = 1 + (big.size == big.capacity ? big.size : 0);      /* the write, and any copies */
        if (i % 2 == 0) {
            insert_front(&big, "x");
        } else {
            insert_rear(&big, "x");
        }
    }
    destroy(&big);
    print_costs("1,024 inserts at both ends, from room for 1", insert, N, "writes and copies");
    printf("  the worst one doubled the array; doubling is so rare that the average stays about 2\n");
    printf("  delete, front and rear: 1 step in the best, average and worst case\n");
    printf("  space: O(n), with at most about half of the places empty while it only grows\n");
    printf("  already in C: nothing; the standard library has no deque\n");
    return 0;
}
