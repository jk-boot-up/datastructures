/** Follows a car park where a number plate gives the bay, and a driver whose bay is taken tries the next. */
#include <iostream>

#include "costs.hpp"
#include "open_hash_table.hpp"

using Park = OpenHashTable<std::string, std::string>;

/** A parking permit: a key type of our own, with == and a hash that uses the same members. */
struct Permit {
    std::string street;
    int number = 0;

    bool operator==(const Permit &) const = default;
};

static unsigned hash_of(const Permit &p) {
    return 31 * hash_of(p.street) + static_cast<unsigned>(p.number);
}

static void show(const Park &park) {
    std::cout << "  bays:";
    for (int i = 0; i < park.capacity(); i++) {
        const Park::Slot &bay = park.slot(i);
        std::cout << ' ' << i << '=' << (bay.state == State::TAKEN ? bay.key : bay.state == State::LEFT ? "(left)" : "-");
    }
    std::cout << '\n';
}

static void arrive(Park &park, const std::string &plate, const std::string &driver) {
    park.put(plate, driver);
    int home = park.home_of(plate), bay = park.slot_of(plate);
    std::cout << "  " << plate << " belongs in bay " << home;
    if (home == bay) {
        std::cout << ", which is free\n";
    } else {
        std::cout << ", which is taken: it parks in bay " << bay << '\n';
    }
}

/** The bays a search looks at: from the home bay to the car, or to the first bay never used. */
static int bays_looked_at(const Park &park, const std::string &plate) {
    int i = park.home_of(plate), n = 1;
    for (; park.slot(i).state != State::EMPTY && park.slot(i).key != plate; i = (i + 1) % park.capacity()) {
        n++;
    }
    return n;
}

/** One of 1,024 different plates that all have the same hash: "Aa" and "BB" count the same. */
static std::string unlucky_plate(int i) {
    std::string s;
    for (int bit = 0; bit < 10; bit++) {
        s += (i >> bit) % 2 == 0 ? "Aa" : "BB";
    }
    return s;
}

/** Seven letters worked out from i, different for every i and with no pattern to them. */
static std::string car(int i) {
    unsigned x = (static_cast<unsigned>(i) + 1) * 2654435769u;
    x ^= x >> 15;
    std::string s;
    for (int letter = 0; letter < 7; letter++) {
        s += static_cast<char>('A' + x % 26);
        x /= 26;
    }
    return s;
}

static std::string stranger(int i) {
    return car(5000 + i);
}

static std::string numbered(int i) {
    return "car " + std::to_string(i);
}

static void costs(const char *what, const Park &park, std::string (*plate)(int), int n) {
    static long looks[2048];
    for (int i = 0; i < n; i++) {
        looks[i] = bays_looked_at(park, plate(i));
    }
    print_costs(what, looks, n, "bays looked at");
}

int main() {
    std::cout << "Where did I park?\n";
    std::cout << "  with cars left anywhere, finding one means walking past half of them on average\n";
    std::cout << "  here the plate decides the bay: its hash, divided by the number of bays, and the remainder\n";

    std::cout << "\nThe next bay along\n";
    Park park;
    arrive(park, "KAB7", "Ann");
    arrive(park, "FOX1", "Ben");
    arrive(park, "RED4", "Cat");
    arrive(park, "SUN8", "Dan");
    show(park);
    std::cout << "  get(SUN8) = " << *park.get("SUN8") << ": " << bays_looked_at(park, "SUN8") << " bays looked at, from bay 4 onwards\n";
    std::cout << "  get(ZIP3) finds " << (park.get("ZIP3") == nullptr ? "nothing" : "a car") << ": " << bays_looked_at(park, "ZIP3")
              << " bay" << (bays_looked_at(park, "ZIP3") == 1 ? "" : "s") << " looked at, because a car would not have driven past an empty one\n";

    std::cout << "\nA car leaves\n";
    park.remove("RED4");
    std::cout << "  RED4 drives off from bay 4, where the search for SUN8 begins\n";
    std::cout << "  if bay 4 looked empty, that search would stop there and never reach SUN8 in bay 5\n";
    std::cout << "  so the bay is marked as left, and searches walk on past it\n";
    show(park);
    std::cout << "  get(SUN8) = " << *park.get("SUN8") << '\n';
    arrive(park, "OWL0", "Eve");
    show(park);

    std::cout << "\nGetting full\n";
    park.put("OWL2", "Fay");
    park.put("OWL3", "Gus");
    std::cout << "  with 6 of 8 bays taken, the free ones are hard to find\n";
    int before = park.size();
    park.put("RED4", "Cat");
    std::cout << "  one more car, and there are " << park.capacity() << " bays: " << before
              << " cars are parked again, and no markers are left\n";
    show(park);

    std::cout << "\nAny key with a hash\n";
    OpenHashTable<Permit, std::string> permits;
    permits.put({"Mill Lane", 12}, "KAB7");
    permits.put({"Mill Lane", 14}, "FOX1");
    std::cout << "  OpenHashTable<Permit, std::string>: the car for Mill Lane 14 is " << *permits.get({"Mill Lane", 14}) << '\n';
    std::cout << "  Permit has its own hash_of and ==, and both use the street and the number\n";

    std::cout << "\nGood days and bad days\n";
    Park half, piled;
    for (int i = 0; i < 1000; i++) {
        half.put(car(i), "someone");
    }
    costs("1,000 cars in 2,048 bays, finding one", half, car, 1000);
    for (int i = 1000; i < 1536; i++) {
        half.put(car(i), "someone");
    }
    costs("1,536 cars in 2,048 bays, finding one", half, car, 1536);
    costs("1,536 cars, looking for one that is not there", half, stranger, 1000);
    std::cout << "  cars grow into rows, and every car in a row slows the next: that is why it stops at 3 in 4\n";
    Park alike;
    for (int i = 0; i < 1000; i++) {
        alike.put(numbered(i), "someone");
    }
    costs("1,000 plates that look alike, car 0 to car 999", alike, numbered, 1000);
    std::cout << "  their hashes are neighbours, so they make long rows even when half the bays are free\n";
    for (int i = 0; i < 1024; i++) {
        piled.put(unlucky_plate(i), "someone");
    }
    costs("1,024 plates chosen to have one hash", piled, unlucky_plate, 1024);
    std::cout << "  get, put and remove: O(1) on average, O(n) at worst\n";
    std::cout << "  space: O(n), all of it in one array, with no pointer for each entry\n";
    std::cout << "  already in C++: nothing; std::unordered_map uses chains\n";
    return 0;
}
