/** Checks that brackets are balanced, with a stack. */
#ifndef BRACKETS_HPP
#define BRACKETS_HPP

#include <string>

/** True if every bracket in text is closed by the right kind, in the right order. O(n). */
bool balanced(const std::string &text);

#endif
