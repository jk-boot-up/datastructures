package com.jk.explore.stackgeneric;

/**
 * Checks that brackets are balanced, with a stack: push every opening bracket; every closing
 * bracket must match the one on top, which is popped. The last one opened is the first one closed.
 */
public final class Brackets {

    private Brackets() {
    }

    /** True if every bracket in {@code text} is closed by the right kind, in the right order. O(n). */
    public static boolean balanced(String text) {
        GenericStack<Character> open = new GenericStack<>(text.length() + 1);
        for (int i = 0; i < text.length(); i++) {
            char ch = text.charAt(i);
            if (ch == '(' || ch == '[' || ch == '{') {
                open.push(ch);
            } else if (ch == ')' || ch == ']' || ch == '}') {
                if (open.isEmpty()) {
                    return false;                   // a closing bracket with nothing open
                }
                char opened = open.pop();
                if (!pair(opened, ch)) {
                    return false;                   // closed by the wrong kind
                }
            }
        }
        return open.isEmpty();                      // anything still open was never closed
    }

    private static boolean pair(char open, char close) {
        return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
    }
}
