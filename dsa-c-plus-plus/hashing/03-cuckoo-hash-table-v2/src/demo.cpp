/** Follows a cloakroom where every guest's coat has two possible lockers, so it is found in two looks. */
#include <iostream>

#include "costs.hpp"
#include "cuckoo_hash_table.hpp"

/** A coat: a type of our own, to show that the values can be any type. */
struct Coat {
    std::string colour;
    int pegs = 1;
};

static std::ostream &operator<<(std::ostream &out, const Coat &c) {
    return out << c.colour << " coat";
}

using Room = CuckooHashTable<std::string, Coat>;

static Coat coat(const char *colour) {
    return Coat{colour, 1};
}

static void show(const Room &room) {
    for (int row = 0; row < 2; row++) {
        std::cout << (row == 0 ? "    row A:" : "    row B:");
        for (int i = 0; i < room.capacity(); i++) {
            std::cout << ' ' << (room.slot(row, i).taken ? room.slot(row, i).key : "-");
        }
        std::cout << '\n';
    }
}

static void lockers(const Room &room, const std::string &guest) {
    std::cout << "  " << guest << " has locker A" << room.slot_of(0, guest) << " or B" << room.slot_of(1, guest) << '\n';
}

/** Follows the path an insertion will take, from outside, and counts the coats it will push out. */
static int moves_to_put(const Room &room, std::string guest) {
    int moves = 0;
    while (moves <= Room::MOST_MOVES) {
        const Room::Slot &locker = room.slot(moves % 2, room.slot_of(moves % 2, guest));
        if (!locker.taken) {
            break;
        }
        guest = locker.key;
        moves++;
    }
    return moves;
}

int main() {
    std::cout << "A quick table with slow days\n";
    std::cout << "  in an ordinary hash table, unlucky keys pile up, and one search may walk past them all\n";
    std::cout << "  this cloakroom promises more: any coat is in one of two lockers, so two looks always settle it\n";

    std::cout << "\nTwo lockers for every guest\n";
    Room room;
    lockers(room, "Ann");
    lockers(room, "Cat");
    room.put("Ann", coat("red"));
    room.put("Cat", coat("blue"));
    std::cout << "  both row A lockers are free, so the coats go in:\n";
    show(room);

    std::cout << "\nPushed out, like an egg from a nest\n";
    lockers(room, "Dan");
    int moves = moves_to_put(room, "Dan");
    room.put("Dan", coat("grey"));
    std::cout << "  Dan's coat takes A1, and Ann's moves to its other locker: " << moves << " move\n";
    show(room);
    lockers(room, "Leo");
    moves = moves_to_put(room, "Leo");
    room.put("Leo", coat("green"));
    std::cout << "  Leo's takes A6, Cat's moves to B2, Ann's back to A1, and Dan's to B0: " << moves << " moves\n";
    show(room);
    std::cout << "  get(Dan) = " << *room.get("Dan") << ": locker A" << room.slot_of(0, "Dan") << ", then B" << room.slot_of(1, "Dan")
              << ": 2 looks, and never more\n";

    std::cout << "\nThree coats, two lockers\n";
    lockers(room, "Ida");
    std::cout << "  so have Leo and Cat: the three would push each other round for ever\n";
    room.put("Ida", coat("white"));
    std::cout << "  after 32 moves the cloakroom gives up and doubles its rows, and then once more, to " << room.capacity() << " lockers:\n";
    show(room);
    std::cout << "  with more lockers the three have different ones, and " << room.size() << " coats hang safely\n";
    room.remove("Cat");
    std::cout << "  remove(Cat), and get(Cat) finds " << (room.get("Cat") == nullptr ? "nothing" : "a coat") << '\n';
    Room odd;
    odd.put("AaAa", coat("red"));
    odd.put("AaBB", coat("red"));
    try {
        odd.put("BBBB", coat("red"));
    } catch (const std::length_error &e) {
        std::cout << "  but no number of lockers can part three names with one hash: " << e.what() << '\n';
    }

    std::cout << "\nAny key with a hash\n";
    CuckooHashTable<int, std::string> tickets;
    for (int ticket = 100; ticket < 110; ticket++) {
        tickets.put(ticket, "locker for " + std::to_string(ticket));
    }
    std::cout << "  CuckooHashTable<int, std::string>, by ticket number: " << *tickets.get(107) << '\n';
    std::cout << "  both slots are worked out from the one hash_of, so a key type needs nothing extra\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static long move_costs[n], looks[n];
    Room big;
    for (int i = 0; i < n; i++) {
        std::string guest = "guest " + std::to_string(i);
        move_costs[i] = moves_to_put(big, guest);
        big.put(guest, coat("black"));
    }
    for (int i = 0; i < n; i++) {
        std::string guest = "guest " + std::to_string(i);
        const Room::Slot &a = big.slot(0, big.slot_of(0, guest));
        looks[i] = a.taken && a.key == guest ? 1 : 2;
    }
    print_costs("get among 1,000", looks, n, "looks");
    print_costs("put, 1,000 times", move_costs, n, "moves before it fits or the rows grow");
    std::cout << "  get and remove: O(1) even in the worst case; put: O(1) on average, O(n) at worst\n";
    std::cout << "  space: O(n), with " << 2 * big.capacity() << " lockers for 1,000 coats: more than half must stay empty, or the moves never end\n";
    std::cout << "  already in C++: nothing; std::unordered_map uses chains\n";
    return 0;
}
