"""The hash table with chains: a library where the title names the shelf."""

from animkit import step
from stories.common import calls, costs, generic, side

TITLE = "Hash Table with Separate Chaining"
SUBTITLE = "A library where a small sum with the letters of the title names the shelf, so nobody has to search."


def shelves(books, n=8, marks=None):
    return dict(type="buckets", buckets=[books.get(i, []) for i in range(n)], marks=marks or {})


FIVE = {0: ["Ulysses"], 2: ["Dracula"], 4: ["Emma"], 6: ["Middlemarch"], 7: ["Persuasion"]}
SIX = {**FIVE, 4: ["Ivanhoe", "Emma"]}


def story(v):
    steps = [
        step("Looking along every shelf", "Looking along every shelf",
             """A library has one thousand books, in the order they arrived. To find one, somebody walks along the shelves and
             reads titles, five hundred of them on average. Sorting the books helps, but then each new book must be
             squeezed into its place. Could the title itself tell us the shelf?""",
             costs("titles read, among 1,000 books", "average 500.5"), "must we really search?"),
        step("A sum that names the shelf", "From letters to a number",
             """It can. Inside a computer, each letter is a number. We take the first letter's number, multiply it by thirty one,
             add the next letter, and go on like that. For Emma, this gives a little more than two million. This
             number is called the hash. Now divide it by the number of shelves, which is eight, and keep the remainder. It is four, so Emma
             goes on shelf four.""",
             dict(type="array", index=False, cells=["E 69", "m 109", "m 109", "a 97", "2,163,804", "shelf 4"], marks={"4": "hi", "5": "ok"}), "2,163,804 divided by 8 leaves 4", ["Emma", "divided by 8"]),
        step("A sum that names the shelf", "Each book on its own shelf",
             """The same sum is done for every book. When somebody asks for Dracula, the sum is done again, and it leads
             straight to shelf two. No searching at all, whether the library has five books or five million. This is a
             hash table.""",
             shelves(FIVE, marks={"2:0": "ok"}), "the sum leads straight to the shelf", ["five books", "shelf"]),
        step("Two books, one shelf", "Two books, one shelf",
             """But Ivanhoe leads to shelf four too, where Emma already is. This is called a collision. It cannot be avoided, because there are
             far more titles than shelves. So each shelf holds a chain: a small linked list. Emma now takes two
             comparisons. And a book on an empty shelf is known to be missing at once.""",
             shelves(SIX, marks={"4:0": "new", "4:1": "hi"}), "books with the same shelf make a chain", ["Ivanhoe", "Emma)|Emma:", "Walden"]),
    ]
    if v.recursive:
        steps.append(step("Two books, one shelf", "One call for each book in the chain",
                          """Here the chain is searched by a function that calls itself. Is this the book? If not, ask the same question
                          for the rest of the chain. If the chain is at its end, the book is not here. For Emma, that is two
                          calls. Chains are short, so the calls stay few.""",
                          calls("Ivanhoe? no: the rest", "Emma? yes"), "two calls for two books", ["Emma)|Emma:"]))
    steps += [
        step("More shelves", "More shelves",
             """If books keep coming, the chains grow, and the table gets slow. So there is a rule: at most three books for
             every four shelves. A seventh book would be too many, so the number of shelves is doubled to sixteen. Now every sum is divided by sixteen
             instead of eight, and each book goes to its new shelf. Emma and Ivanhoe are no longer together.""",
             side(shelves(SIX, marks={"4:0": "hi", "4:1": "hi"}) | dict(title="8 shelves"),
                  dict(type="array", index=False, cells=["4: Ivanhoe", "12: Emma"], marks={"0": "ok", "1": "ok"}, title="of 16 shelves")), "twice the shelves, and every book is placed again"),
        step("Changed and taken away", "Changed and taken away",
             """Putting Emma in a second time does not add a book. The table finds the old one and changes its author. To take
             Dracula away, go to its shelf, and take it out of the chain. Every operation begins in the same way: do the
             sum, go to the shelf, and look only there.""",
             dict(type="array", index=False, cells=["do the sum", "go to the shelf", "look only there"], marks={"0": "hi", "1": "hi", "2": "ok"}), "always the same three steps"),
    ]
    if v.generic:
        steps.append(step("Any key with a hash|Any key with a hashCode", "Any key with a hash",
                          """The key does not have to be a title. Here it is an edition, with a title and a year. Two things
                          are needed for a new kind of key: a way to work out its hash, and a way to compare two of them.
                          And they must agree. Equal keys must always have the same hash, or they are sent to different shelves, and never found. """ + generic(v),
                          dict(type="array", index=False, cells=["Emma, 1815", "hash", "shelf", "basement"], marks={"0": "hi", "3": "ok"}), "equal keys, equal hashes"))
    steps += [
        step("Good days and bad days", "A good day",
             """How fast is it? Among one thousand books, one comparison is the best case, the average is one point four, and the
             worst is three. Ten times as many books would not change that, because the shelves grow with them. So getting,
             putting and taking away are O of one on average.""",
             costs("comparisons among 1,000 books", "best 1", "average 1.4", "worst 3"), "O(1) on average", ["ordinary titles|1,000", "get, put"]),
        step("Good days and bad days", "A very bad day",
             """And the worst case? If all keys had the same hash, they would all be in one chain, and the table would be only a
             slow list: O of n. This hardly ever happens by itself, but such keys can be chosen on purpose. """ +
             ("The recursive search would then also need one waiting call for each of them. " if v.recursive else "") +
             """The space is O of n, with some empty shelves. To sum up: a hash table works out where a thing is,
             instead of looking for it. It is one of the most useful structures there are. Thanks for watching.""",
             costs("1,024 titles with the same hash", "best 1", "average 512.5", "worst 1,024"), "O(n) at worst", ["chosen to have one hash", "Aa", "space", "already in"]),
    ]
    return shelves(FIVE), steps
