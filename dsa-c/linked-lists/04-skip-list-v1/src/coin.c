/** A coin that tosses the same sequence for the same seed. */
#include "coin.h"

int heads(Coin *coin) {
    *coin ^= *coin << 13;                   /* scramble the bits three ways; 0 stays 0 */
    *coin ^= *coin >> 17;
    *coin ^= *coin << 5;
    return (int) (*coin & 1);
}
