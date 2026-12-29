/** Runs work that may overflow the call stack, without losing the demo. */
#ifndef CHILD_HPP
#define CHILD_HPP

/**
 * Runs work() in a child process and says how the child ended. A stack overflow cannot be caught:
 * the operating system stops the process. So the child is allowed to crash, and the demo goes on.
 */
const char *run_in_child(void (*work)(void));

#endif
