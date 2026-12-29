/** Follows the planning of a cable that runs along the roads and reaches five villages. */
#include <iostream>
#include <string>

#include "costs.hpp"
#include "edge_list.hpp"
#include "mixed.hpp"

using Map = EdgeList<std::string>;

enum { ASH, BAY, COVE, DALE, ELM };

/** A village: a type of our own. */
struct Village {
    std::string name;
    int people = 0;
};

static std::ostream &operator<<(std::ostream &out, const Village &village) {
    return out << village.name << " (" << village.people << " people)";
}

static void print_road(const Map &map, const Edge &e) {
    std::cout << map.vertex(e.a) << '-' << map.vertex(e.b) << ' ' << e.length;
}

static void print_roads(const Map &map) {
    for (int i = 0; i < map.edges(); i++) {
        std::cout << (i > 0 ? ", " : "");
        print_road(map, map.edge(i));
    }
    std::cout << '\n';
}

int main() {
    std::cout << "Every road with its length\n";
    Map map(5);
    for (const char *name : {"Ash", "Bay", "Cove", "Dale", "Elm"}) {
        map.add_vertex(name);
    }
    map.add_edge(ASH, BAY, 5);
    map.add_edge(COVE, ELM, 9);
    map.add_edge(BAY, COVE, 4);
    map.add_edge(COVE, DALE, 8);
    map.add_edge(DALE, ELM, 6);
    map.add_edge(ASH, COVE, 3);
    map.add_edge(BAY, DALE, 7);
    std::cout << "  five villages and " << map.edges() << " roads, each with its length in kilometres, just one after another:\n  ";
    print_roads(map);

    std::cout << "\nIs there a road\n";
    int place = map.find(ELM, DALE);
    std::cout << "  from Elm to Dale? yes, at place " << place << ", after " << place + 1 << " looks from the front\n";
    std::cout << "  from Ash to Elm? " << (map.find(ASH, ELM) == -1 ? "no" : "yes") << ", and to be sure, all " << map.edges()
              << " have to be looked at\n";

    std::cout << "\nThe shortest road first\n";
    map.sort_by_length();
    std::cout << "  now the list is sorted by the length: ";
    print_roads(map);

    std::cout << "\nThe cable gets planned\n";
    std::cout << "  each village needs the cable, and it should be as short as possible\n";
    std::cout << "  so take the shortest road first, and leave out each road between two that are connected already\n";
    Edge network[4];
    int n = map.shortest_network(network), total = 0, next = 0;
    for (int i = 0; i < map.edges(); i++) {
        const Edge &road = map.edge(i);
        bool taken = next < n && network[next].a == road.a && network[next].b == road.b;
        if (taken) {
            total += network[next++].length;
        }
        std::cout << "    ";
        print_road(map, road);
        std::cout << ": " << (taken ? "take it" : "leave it out") << '\n';
    }
    std::cout << "  " << n << " roads connect five villages, with " << total << " km of cable\n";

    std::cout << "\nA road is closed\n";
    map.remove_edge(ASH, COVE);
    std::cout << "  the road from Ash to Cove is taken out, and the last one in the list goes to its place\n  ";
    print_roads(map);
    n = map.shortest_network(network);
    total = 0;
    for (int i = 0; i < n; i++) {
        total += network[i].length;
    }
    std::cout << "  sorted and planned again: " << total << " km\n";

    std::cout << "\nAny type of vertex\n";
    EdgeList<Village> villages(2);
    villages.add_vertex({"Ash", 300});
    villages.add_vertex({"Bay", 120});
    villages.add_edge(0, 1, 5);
    std::cout << "  EdgeList<Village>: " << villages.vertex(villages.edge(0).a) << " and " << villages.vertex(villages.edge(0).b) << ", "
              << villages.edge(0).length << " km\n";

    std::cout << "\nGood days and bad days\n";
    const int many = 1000;
    static int order[many];
    static long costs[many];
    mixed_order(order, many);
    Map land(many + 1);
    for (int i = 0; i <= many; i++) {
        land.add_vertex("village " + std::to_string(i));
    }
    for (int i = 0; i < many; i++) {
        land.add_edge(i, i + 1, 1 + order[i]);
    }
    for (int i = 0; i < many; i++) {
        costs[i] = land.find(i, i + 1) + 1;
    }
    print_costs("1,000 roads, and each is looked for once", costs, many, "looks");
    land.sort_by_length();
    std::cout << "  sorted, the first one has length " << land.edge(0).length << " and the last one " << land.edge(many - 1).length << '\n';
    std::cout << "  add_edge: O(1) on average, for the entry goes to the end\n";
    std::cout << "  find, remove_edge and all roads of one village: best O(1), average and worst O(e) for e roads\n";
    std::cout << "  sort_by_length: O(e log e); shortest_network: O(e log e + n squared) for n villages\n";
    std::cout << "  space: O(n + e), just one entry for each road, and nothing is simpler\n";
    std::cout << "  good when all roads are needed one after another, and bad when somebody asks about a single one\n";
    std::cout << "  already in C++: nothing\n";
    return 0;
}
