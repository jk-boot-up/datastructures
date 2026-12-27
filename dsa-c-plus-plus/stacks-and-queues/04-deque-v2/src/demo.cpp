/** Follows a hospital waiting room through an evening: most people join at the back, urgent cases at the front. */
#include <iostream>

#include "costs.hpp"
#include "deque.hpp"

/** Someone waiting to be seen: a type of our own, to show that the deque holds any type. */
struct Patient {
    std::string name;
    int age = 0;
};

static std::ostream &operator<<(std::ostream &out, const Patient &p) {
    return out << p.name << " (" << p.age << ')';
}

static Patient patient(const char *name, int age) {
    return {name, age};
}

int main() {
    std::cout << "Someone urgent arrives\n";
    std::cout << "  waiting: Ann, Ben, Cara; then Dev arrives and cannot wait\n";
    std::cout << "  a queue only lets people join at the rear: Dev would be seen last\n";
    std::cout << "  in a plain array, Dev at index 0 shifts everyone: 3 shifts here, 1,000 in a room of 1,000\n";

    std::cout << "\nA line with two open ends\n";
    Deque<Patient> room(4);
    room.insert_rear(patient("Ann", 34));
    room.insert_rear(patient("Ben", 61));
    room.insert_rear(patient("Cara", 8));
    std::cout << "  three join at the rear: ";
    room.display_places(std::cout);
    std::cout << ", front at index " << room.front_index() << '\n';
    room.insert_front(patient("Dev", 70));
    std::cout << "  Dev joins at the front: ";
    room.display_places(std::cout);
    std::cout << ", front at index " << room.front_index() << '\n';
    std::cout << "  1 write and no shifts: the place before index 0 is the last place\n  in order: ";
    room.display(std::cout);
    std::cout << '\n';

    std::cout << "\nThe room is full\n";
    int before = room.size();
    room.insert_rear(patient("Eve", 45));
    std::cout << "  Eve needs a fifth place: " << before << " copies into an array of " << room.capacity() << "\n  ";
    room.display_places(std::cout);
    std::cout << '\n';

    std::cout << "\nSeen, and gone home\n";
    std::cout << "  delete_front() = " << room.delete_front() << ": the doctor calls the next patient\n";
    std::cout << "  delete_rear() = " << room.delete_rear() << ": the last to arrive decides to go home\n";
    std::cout << "  front() = " << room.front() << ", rear() = " << room.rear() << ", " << room.size() << " still waiting\n";
    while (!room.is_empty()) {
        room.delete_front();
    }
    try {
        room.delete_rear();
    } catch (const std::underflow_error &e) {
        std::cout << "  delete_rear() when nobody is left: " << e.what() << '\n';
    }

    std::cout << "\nA stack and a queue in one\n";
    Deque<int> both(4);
    for (int i = 1; i <= 3; i++) {
        both.insert_rear(i);
    }
    std::cout << "  insert_rear with delete_rear is a stack: 1, 2, 3 go in and " << both.delete_rear() << " comes out\n";
    std::cout << "  insert_rear with delete_front is a queue: now " << both.delete_front() << " comes out\n";
    std::cout << "  that one was a Deque<int>; the room was a Deque<Patient>: one template for both\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1024;
    long insert[n];
    Deque<int> big(1);
    for (int i = 0; i < n; i++) {
        insert[i] = 1 + (big.size() == big.capacity() ? big.size() : 0);    /* the write, and any copies */
        if (i % 2 == 0) {
            big.insert_front(i);
        } else {
            big.insert_rear(i);
        }
    }
    print_costs("1,024 inserts at both ends, from room for 1", insert, n, "writes and copies");
    std::cout << "  the worst one doubled the array; doubling is so rare that the average stays about 2\n";
    std::cout << "  delete, front and rear: 1 step in the best, average and worst case\n";
    std::cout << "  space: O(n), with at most about half of the places empty while it only grows\n";
    std::cout << "  already in C++: std::deque, which uses several small arrays instead of one circular one\n";
    return 0;
}
