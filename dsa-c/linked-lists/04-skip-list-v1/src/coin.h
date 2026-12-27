/** A coin to toss when deciding how many levels a new node is on. */
#ifndef COIN_H
#define COIN_H

/** The state of a tiny xorshift generator. The same seed always tosses the same coins; 0 is always tails. */
typedef unsigned Coin;

int heads(Coin *coin);      /* one toss: 1 for heads, 0 for tails */

#endif
