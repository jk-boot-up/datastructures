/** Push every opening bracket; every closing bracket must match the one on top, which is popped. */
#include "brackets.hpp"

#include "stack.hpp"

static bool pair(char open, char close) {
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}

bool balanced(const std::string &text) {
    Stack open(static_cast<int>(text.size()) + 1);
    for (char ch : text) {
        if (ch == '(' || ch == '[' || ch == '{') {
            open.push(std::string(1, ch));
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (open.is_empty() || !pair(open.pop()[0], ch)) {
                return false;               /* nothing open, or closed by the wrong kind */
            }
        }
    }
    return open.is_empty();                 /* anything still open was never closed */
}
