/** Follows an office printer through a morning: documents arrive, wait their turn, and print. */
#include <stdio.h>
#include <string.h>

#include "costs.h"
#include "queue.h"

static const char REPORT[] = "report", POSTER[] = "poster", INVOICE[] = "invoice", TICKET[] = "ticket";

static void print_job(const char *job) {
    printf("%s", job);
}

/** The front leaves a line kept in an array: everyone behind shifts one place. Returns the shifts. */
static long leave_array_line(int *line, int *n) {
    long shifts = 0;
    for (int i = 0; i < *n - 1; i++) {
        line[i] = line[i + 1];
        shifts++;
    }
    (*n)--;
    return shifts;
}

static void show(const char *label, const Queue *q) {
    printf("  %s", label);
    display(q);
    printf("\n");
}

int main(void) {
    printf("A line where everyone keeps moving up\n");
    static int line[1000];
    int waiting = 1000;
    long shifts = leave_array_line(line, &waiting);
    printf("  1,000 documents in an array, and the first one prints: %ld shifts\n", shifts);
    while (waiting > 0) {
        shifts += leave_array_line(line, &waiting);
    }
    printf("  by the time all have printed: %ld shifts\n", shifts);

    printf("\nDocuments joining at the rear\n");
    Queue printer;
    create(&printer);
    enqueue(&printer, REPORT);
    enqueue(&printer, POSTER);
    enqueue(&printer, INVOICE);
    show("after three enqueues: ", &printer);

    printf("\nPrinting from the front\n");
    const char *job;
    dequeue(&printer, &job);
    printf("  dequeue gives ");
    print_job(job);
    printf(": one pointer moves, and nobody shifts\n");
    enqueue(&printer, TICKET);
    show("a ticket arrives and waits its turn: ", &printer);

    printf("\nHow long until mine?\n");
    printf("  search for the ticket: %d ahead of it\n", search(&printer, TICKET));

    printf("\nThe last document prints\n");
    while (dequeue(&printer, &job) == STATUS_OK) {
        printf("  dequeue gives ");
        print_job(job);
        printf("\n");
    }
    show("", &printer);
    printf("  dequeue again: %s\n", dequeue(&printer, &job) == STATUS_UNDERFLOW ? "underflow" : "ok");

    printf("\nGood days and bad days\n");
    enum { N = 1000 };
    static char names[N][8];
    static long visited[N];
    Queue big;
    create(&big);
    for (int i = 0; i < N; i++) {
        snprintf(names[i], sizeof names[i], "%d", i);
        enqueue(&big, names[i]);
    }
    for (int i = 0; i < N; i++) {
        visited[i] = search(&big, names[i]) + 1;    /* those ahead, and the match */
    }
    destroy(&big);
    printf("  enqueue and dequeue: 1 step in the best, average and worst case\n");
    print_costs("search among 1,000", visited, N, "nodes visited");
    printf("  space: one node for each document waiting, O(n), and nothing kept in reserve\n");
    printf("  already in C: nothing; the standard library has no queue\n");
    return 0;
}
