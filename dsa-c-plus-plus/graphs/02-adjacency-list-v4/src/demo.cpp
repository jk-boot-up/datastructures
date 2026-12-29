/** Follows a car through a city where every street is a one-way street. */
#include <iostream>
#include <string>

#include "adjacency_list.hpp"
#include "child.hpp"
#include "costs.hpp"

using City = AdjacencyList<std::string>;

enum { STATION, MARKET, MUSEUM, PARK, HARBOUR, CASTLE, PLACES };

/** A place in the city: a type of our own. */
struct Place {
    std::string name;
    int visitors = 0;
};

static std::ostream &operator<<(std::ostream &out, const Place &place) {
    return out << place.name << " (" << place.visitors << " visitors)";
}

static void print_drive(const City &city) {
    int order[PLACES];
    int n = city.reachable_from(STATION, order);
    for (int i = 0; i < n; i++) {
        std::cout << (i == 0 ? "" : ", ") << city.vertex(order[i]);
    }
    std::cout << '\n';
}

/** Looking for a street, the list is read from the front up to it. */
static int looks_to_find(const City &city, int from, int to) {
    int looks = 0;
    for (const City::Edge *e = city.first_edge(from); e != nullptr; e = e->next) {
        looks++;
        if (e->to == to) {
            break;
        }
    }
    return looks;
}

/** On a drive, the list of each place that is reached is read once. */
static int looks_to_drive(const City &city, int *order) {
    int looks = 0, n = city.reachable_from(0, order);
    for (int i = 0; i < n; i++) {
        looks += looks_to_find(city, order[i], -1);
    }
    return looks;
}

static void drive_down_a_long_road() {
    City road;
    road.add_vertex("a long road");
    for (int i = 1; i < 1000000; i++) {
        road.add_vertex("");
        road.add_edge(i - 1, i);
    }
    int *order = new int[road.size()];
    road.reachable_from(0, order);
    delete[] order;
}

int main() {
    std::cout << "One-way streets\n";
    City city;
    for (const char *name : {"Station", "Market", "Museum", "Park", "Harbour", "Castle"}) {
        city.add_vertex(name);
    }
    const int streets[][2] = {{STATION, MARKET}, {STATION, MUSEUM}, {MARKET, PARK}, {MUSEUM, PARK}, {PARK, STATION}, {PARK, HARBOUR},
                              {CASTLE, STATION}};
    for (auto [from, to] : streets) {
        city.add_edge(from, to);
    }
    std::cout << "  each place has a list of the streets that begin there\n";
    for (int i = 0; i < city.size(); i++) {
        std::cout << "    " << city.vertex(i) << ':';
        for (const City::Edge *e = city.first_edge(i); e != nullptr; e = e->next) {
            std::cout << " -> " << city.vertex(e->to);
        }
        std::cout << '\n';
    }
    std::cout << "  " << city.edges() << " streets, and " << city.edges() << " entries; a table would have 36 cells\n";

    std::cout << "\nIs there a street\n";
    std::cout << "  from the Station to the Museum? " << (city.has_edge(STATION, MUSEUM) ? "yes" : "no") << ", after "
              << looks_to_find(city, STATION, MUSEUM) << " looks into the list of the Station\n";
    std::cout << "  and back? " << (city.has_edge(MUSEUM, STATION) ? "yes" : "no") << ", because these are one-way streets\n";

    std::cout << "\nWhere can I drive\n";
    int order[PLACES];
    std::cout << "  from the Station, always straight on, and back only at a dead end: ";
    print_drive(city);
    std::cout << "  each street is looked at once: " << looks_to_drive(city, order) << " looks\n";
    std::cout << "  the Castle is not there: a street begins at it, but none leads to it\n";

    std::cout << "\nHow far is it\n";
    int distances[PLACES];
    city.distances_from(STATION, distances);
    std::cout << "  first all places one street away, then two, then three: ";
    for (int i = 0; i < city.size(); i++) {
        std::cout << (i > 0 ? ", " : "") << city.vertex(i) << ' ' << (distances[i] == -1 ? "never" : std::to_string(distances[i]));
    }

    std::cout << "\n\nA street is closed\n";
    city.remove_edge(MARKET, PARK);
    std::cout << "  no way from the Market to the Park now, so the drive is ";
    print_drive(city);

    std::cout << "\nAny type of vertex\n";
    AdjacencyList<Place> places;
    places.add_vertex({"Castle", 900});
    places.add_vertex({"Harbour", 400});
    places.add_edge(0, 1);
    std::cout << "  AdjacencyList<Place>: " << places.vertex(0) << " -> " << places.vertex(places.first_edge(0)->to) << '\n';

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    static int all[n];
    static long costs[3 * n];
    City big;
    for (int i = 0; i < n; i++) {
        big.add_vertex("crossing " + std::to_string(i));
    }
    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int step : {1, 10, 100}) {
            big.add_edge(i, (i + step) % n);
            costs[k++] = looks_to_find(big, i, (i + step) % n);
        }
    }
    print_costs("1,000 crossings with 3 streets each: is there a street?", costs, 3 * n, "looks");
    std::cout << "  a drive to all of them: " << looks_to_drive(big, all) / 1000 << ",000 looks, where a table needs 1,000,000\n";
    std::cout << "  call stack: one call for each crossing on the way, 1,000 deep here\n";
    for (int i = 1; i < n; i++) {
        big.add_edge(500, i);
    }
    std::cout << "  a square where a street begins to every other crossing: " << looks_to_find(big, 500, n - 1) << " looks for the last one\n";
    std::cout << "  add_vertex: O(1) on average; add_edge, has_edge and remove_edge: best O(1), worst O(d) for d streets that begin there\n";
    std::cout << "  reachable_from and distances_from: O(n + e), for n places and e streets\n";
    std::cout << "  one road through 1,000,000 crossings: " << run_in_child(drive_down_a_long_road) << '\n';
    std::cout << "  space: O(n + e), only for streets that exist\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
