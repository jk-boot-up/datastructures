/** Follows an office printer through a morning: documents arrive, wait their turn, and print. */
#include <iostream>

#include "costs.hpp"
#include "queue.hpp"

/** A document waiting to be printed: a type of our own, to show that the queue holds any type. */
struct PrintJob {
    std::string name;
    int pages = 0;

    bool operator==(const PrintJob &) const = default;
};

static std::ostream &operator<<(std::ostream &out, const PrintJob &job) {
    return out << job.name << " (" << job.pages << "p)";
}

static const PrintJob JOBS[] = {{"report", 12}, {"poster", 1}, {"invoice", 2}};
static const PrintJob TICKET = {"ticket", 1};

template <typename T>
static void show(const char *label, const Queue<T> &q) {
    std::cout << "  " << label;
    q.display(std::cout);
    std::cout << '\n';
}

/** The front leaves a line kept in an array: everyone behind shifts one place. Returns the shifts. */
static long leave_array_line(int *line, int &n) {
    long shifts = 0;
    for (int i = 0; i < n - 1; i++) {
        line[i] = line[i + 1];
        shifts++;
    }
    n--;
    return shifts;
}

int main() {
    std::cout << "A line where everyone keeps moving up\n";
    int line[1000] = {};
    int waiting = 1000;
    long shifts = leave_array_line(line, waiting);
    std::cout << "  1,000 documents in an array, and the first one prints: " << shifts << " shifts\n";
    while (waiting > 0) {
        shifts += leave_array_line(line, waiting);
    }
    std::cout << "  by the time all have printed: " << shifts << " shifts\n";

    std::cout << "\nDocuments joining at the rear\n";
    Queue<PrintJob> printer;
    for (const auto &job : JOBS) {
        printer.enqueue(job);
    }
    show("after three enqueues: ", printer);
    std::cout << "  front() = " << printer.front() << ", rear() = " << printer.rear() << '\n';

    std::cout << "\nPrinting from the front\n";
    std::cout << "  dequeue() = " << printer.dequeue() << ": one pointer moves, and nobody shifts\n";
    printer.enqueue(TICKET);
    show("a ticket arrives and waits its turn: ", printer);

    std::cout << "\nHow long until mine?\n";
    std::cout << "  search(ticket): " << printer.search(TICKET) << " ahead of it\n";

    std::cout << "\nThe last document prints\n";
    while (!printer.is_empty()) {
        std::cout << "  dequeue() = " << printer.dequeue() << '\n';
    }
    show("", printer);
    try {
        printer.dequeue();
    } catch (const std::underflow_error &e) {
        std::cout << "  dequeue() again: " << e.what() << '\n';
    }

    std::cout << "\nOne queue, any type\n";
    Queue<int> tickets;
    for (int i = 41; i <= 43; i++) {
        tickets.enqueue(i);
    }
    show("Queue<int> for the ticket machine: ", tickets);
    std::cout << "  the same enqueue and dequeue; only the type written in the angle brackets changes\n";
    std::cout << "  a PrintJob put on the ticket queue does not compile\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    Queue<int> big;
    long visited[n];
    for (int i = 0; i < n; i++) {
        big.enqueue(i);
    }
    for (int i = 0; i < n; i++) {
        visited[i] = big.search(i) + 1;    /* those ahead, and the match itself */
    }
    std::cout << "  enqueue and dequeue: 1 step in the best, average and worst case\n";
    print_costs("search among 1,000", visited, n, "nodes visited");
    std::cout << "  space: one node for each document waiting, O(n), and nothing kept in reserve\n";
    std::cout << "  already in C++: std::queue, with push, pop, front and back\n";
    return 0;
}
