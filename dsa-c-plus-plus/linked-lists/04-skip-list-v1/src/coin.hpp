/** A coin to toss when deciding how many levels a new node is on. */
#ifndef COIN_HPP
#define COIN_HPP

/** A tiny xorshift generator: the same seed always tosses the same coins. Seed 0 is an unlucky coin: always tails. */
class Coin {
public:
    explicit Coin(unsigned seed) : state(seed) {
    }

    bool heads() {
        state ^= state << 13;               /* scramble the bits three ways; 0 stays 0 */
        state ^= state >> 17;
        state ^= state << 5;
        return (state & 1) == 1;
    }

private:
    unsigned state;
};

#endif
