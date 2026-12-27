/**
 * Follows one document in a text editor: typing, undoing, redoing, and checking its brackets.
 */
#include <iostream>

#include "brackets.hpp"
#include "costs.hpp"
#include "stack.hpp"

/** One change made in the editor: a type of our own, to show that the stack holds any type. */
struct Edit {
    std::string action;
    int position = 0;

    bool operator==(const Edit &) const = default;
};

static std::ostream &operator<<(std::ostream &out, const Edit &e) {
    return out << e.action << " at " << e.position;
}

static const Edit EDITS[] = {{"type (", 0}, {"type a", 1}, {"bold", 1}, {"type ]", 2}};

template <typename T>
static void show(const char *label, const Stack<T> &s) {
    std::cout << "  " << label;
    s.display(std::cout);
    std::cout << '\n';
}

int main() {
    std::cout << "An editor that undoes the wrong thing\n";
    std::cout << "  edits so far: " << EDITS[0] << ", " << EDITS[1] << ", " << EDITS[2] << ", " << EDITS[3] << '\n';
    std::cout << "  taking the oldest edit first would undo \"" << EDITS[0] << "\"\n";
    std::cout << "  undo has to take back the newest edit first: \"" << EDITS[3] << "\"\n";

    std::cout << "\nKeeping the edits on a stack\n";
    Stack<Edit> undo(5);
    std::cout << "  an empty stack: top = " << undo.top_index() << ", capacity " << undo.capacity() << '\n';
    for (const auto &edit : EDITS) {
        undo.push(edit);
    }
    show("after 4 pushes: ", undo);
    std::cout << "  top = " << undo.top_index() << ": the index of the newest edit\n";

    std::cout << "\nUndo, and undo again\n";
    Stack<Edit> redo(5);
    redo.push(undo.pop());
    std::cout << "  pop() = " << redo.peek() << ": top is now " << undo.top_index() << '\n';
    redo.push(undo.pop());
    std::cout << "  peek() = " << undo.peek() << ": nothing is removed\n";
    show("undo stack: ", undo);

    std::cout << "\nChanging your mind: redo\n";
    show("each undone edit was pushed on a second stack: ", redo);
    undo.push(redo.pop());
    show("redo pops it there and pushes it back here: ", undo);

    std::cout << "\nNothing left to undo, and no room for more\n";
    while (!undo.is_empty()) {
        undo.pop();
    }
    try {
        undo.pop();
    } catch (const std::underflow_error &e) {
        std::cout << "  pop() on an empty stack: " << e.what() << '\n';
    }
    try {
        for (int i = 0; i <= undo.capacity(); i++) {
            undo.push(Edit{"type x", i});
        }
    } catch (const std::overflow_error &e) {
        std::cout << "  push() with " << undo.size() << " of " << undo.capacity() << " in use: " << e.what() << '\n';
    }

    std::cout << "\nAre the brackets in the document right?\n";
    for (const char *text : {"(a[1] + b)", "(a]", "((a)", "a)"}) {
        std::cout << "  " << text << " balanced: " << (balanced(text) ? "true" : "false") << '\n';
    }
    std::cout << "  the last bracket opened must be the first one closed: a stack again\n";

    std::cout << "\nOne stack, any type\n";
    std::cout << "  the editor used Stack<Edit>; the bracket checker used Stack<char>\n";
    std::cout << "  pushing a string on a Stack<Edit> does not compile: the mistake never runs\n";
    std::cout << "  the compiler writes one class per type, so each char takes " << sizeof(char)
              << " byte and nothing is boxed\n";

    std::cout << "\nGood days and bad days\n";
    const int n = 1000;
    Stack<int> big(n);
    for (int i = 0; i < n; i++) {
        big.push(i);
    }
    long looks[n];
    for (int i = 0; i < n; i++) {
        looks[i] = big.search(i) + 1;     /* 0 below the top took 1 look, and so on */
    }
    std::cout << "  push, pop and peek: 1 step in the best, average and worst case\n";
    print_costs("search among 1,000", looks, n, "looks; a stack is not made for searching");
    std::cout << "  space: one array of the capacity, O(n), whether the stack is full or empty\n";
    std::cout << "  already in C++: std::stack, with push, pop and top\n";
    return 0;
}
