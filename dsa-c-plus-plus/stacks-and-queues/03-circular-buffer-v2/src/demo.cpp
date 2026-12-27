/** Follows a dashcam that keeps only its last few clips, up to the moment they are needed. */
#include <iostream>

#include "circular_buffer.hpp"

/** One second of video: a type of our own, to show that the buffer holds any type. */
struct Clip {
    std::string time;
    int speed = 0;
};

static std::ostream &operator<<(std::ostream &out, const Clip &clip) {
    return out << clip.time << '@' << clip.speed;
}

/** The clip recorded this many seconds after eight o'clock. */
static Clip clip(int second) {
    return {"8:0" + std::to_string(second), 40 + second};
}

int main() {
    std::cout << "A memory card that fills up\n";
    std::cout << "  one clip a second is 3600 clips an hour, and nearly all are never watched\n";
    std::cout << "  keeping only the last 60 by shifting an array: 3600 x 59 = " << 3600 * 59 << " shifts an hour\n";

    std::cout << "\nJoining the end to the beginning\n";
    CircularBuffer<Clip> camera(5);
    for (int s = 1; s <= 5; s++) {
        camera.write(clip(s));
    }
    std::cout << "  five clips in five places: ";
    camera.display_places(std::cout);
    std::cout << "\n  head = " << camera.head_index() << " (the oldest), and the next write goes to (0 + 5) % 5 = "
              << camera.tail_index() << '\n';

    std::cout << "\nOne more clip than there is room for\n";
    for (int s = 6; s <= 7; s++) {
        std::cout << "  write(" << clip(s) << ") replaces " << camera.get(0) << ": 1 write, 0 shifts\n";
        camera.write(clip(s));
    }
    std::cout << "  in memory: ";
    camera.display_places(std::cout);
    std::cout << "\n  in order:  ";
    camera.display(std::cout);
    std::cout << ", starting at head = " << camera.head_index() << '\n';

    std::cout << "\nA bump in the road\n";
    std::cout << "  what happened just before? get(" << camera.size() - 1 << ") = " << camera.get(camera.size() - 1) << '\n';
    std::cout << "  and first? get(0) = " << camera.get(0) << ", at index (" << camera.head_index() << " + 0) % 5\n";

    std::cout << "\nSaving the clips\n  read() takes the oldest first:";
    while (!camera.is_empty()) {
        std::cout << ' ' << camera.read();
    }
    std::cout << '\n';
    try {
        camera.read();
    } catch (const std::underflow_error &e) {
        std::cout << "  read() again: " << e.what() << '\n';
    }

    std::cout << "\nOne buffer, any type\n";
    CircularBuffer<int> speeds(3);
    for (int v = 48; v <= 52; v++) {
        speeds.write(v);
    }
    std::cout << "  CircularBuffer<int> keeps the last three speeds: ";
    speeds.display(std::cout);
    std::cout << "\n  the type must have a default value: new T[capacity] fills every place before anything is written\n";

    std::cout << "\nGood days and bad days\n";
    std::cout << "  write, read and get: 1 step in the best, average and worst case, empty or full\n";
    std::cout << "  space: the places it began with, O(capacity), however much is written\n";
    std::cout << "  already in C++: no circular buffer in the standard library yet; Boost has one\n";
    return 0;
}
