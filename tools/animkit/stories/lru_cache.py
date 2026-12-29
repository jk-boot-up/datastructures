"""The LRU cache: a desk with room for three books."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "LRU Cache"
SUBTITLE = "A desk with room for three books: when a fourth is needed, the one unread for longest goes back to the library."


def desk(books, marks=None):
    books = books.split()
    return dict(type="linked", double=True, nodes=books, marks={str(books.index(k)): m for k, m in (marks or {}).items()},
                pointers=[[0, "newest"], [len(books) - 1, "oldest"]] if len(books) > 1 else [[0, "newest and oldest"]], null_end=False)


def story(v):
    steps = [
        step("The library is far away", "The library is far away",
             """Every book is in the library, but fetching one takes a long walk. The desk is close, but it has room for only
             three. Which three should lie on it? A book that was just read is likely to be read again. So when space is needed, the one that has
             not been read for the longest time goes back. In English that is: least recently used. The three first letters give the L R U cache its name.""",
             side(dict(type="array", index=False, cells=["", "", ""], size=0, title="the desk: close, but small"), dict(type="array", index=False, cells=["every book"], title="the library: far away")), "which three books stay close?"),
        step("Three books on the desk", "Three books are fetched",
             """Emma is read, then Dracula, then Ulysses. Each of them has to be fetched, because the desk was empty. On the desk they lie in the order in which they
             were read: the newest in front, the oldest at the back.""",
             desk("Ulysses Dracula Emma", {"Ulysses": "new"}), "newest in front, oldest at the back"),
        step("Reading one again", "Reading one again",
             """Now Emma is wanted again, and it is on the desk. No walk this time. Emma was the oldest, and now it is the
             newest. It is taken out of its place and put in front. No other book is moved.""",
             desk("Emma Ulysses Dracula", {"Emma": "ok"}), "Emma moves to the front"),
        step("A fourth book", "A fourth book",
             """Persuasion is fetched, and the desk is full. The book at the back goes: that is Dracula, unread for longest. Emma stays,
             because it was read again. This is a guess about the future. Sometimes it is wrong, and here it is:
             Dracula is wanted next, and has to be fetched again.""",
             desk("Persuasion Emma Ulysses", {"Persuasion": "new"}), "Dracula was at the back, and goes"),
        step("Two structures, one set of books", "Two structures together",
             """How can all this be quick? A hash table alone finds any book in one step, but it does not know which one is the oldest. A
             linked list alone knows the oldest, but finding a book means walking along it. So every book is in both. The
             table finds it, and the list, with pointers in both directions, moves it. Each of these is one step.""",
             side(dict(type="buckets", buckets=[["Emma"], [], ["Ulysses"], ["Persuasion"]], title="the hash table finds a book"),
                  dict(desk("Persuasion Emma Ulysses"), title="the list knows the order"), vertical=True), "the same books, in both"),
    ]
    if v.generic:
        steps.append(step("Any key, any value", "Any key, any value",
                          """The desk can hold anything that is found by a key. Here the key is a number, and the value is a whole
                          book with its title and pages. """ + generic(v),
                          dict(type="array", index=False, cells=["101", "Emma, 474 pages"], marks={"0": "hi", "1": "ok"}), "from a number to a book"))
    steps += [
        step("Good days and bad days", "Does the desk help?",
             """Does the small desk really help? The demo reads one thousand times, mostly two favourite books. Seven hundred and
             forty eight times, the book is on the desk. That is a good day. On a bad day, four books are read in turn, again and again. The
             desk has room for three, and each book goes back just before it is wanted. It never helps, not even once. With
             one more place, it would help nearly every time.""",
             side(dict(type="array", index=False, cells=["found 748 times"], marks={"0": "ok"}, title="mostly two favourites, 3 places"),
                  dict(type="array", index=False, cells=["found 0 times"], marks={"0": "bad"}, title="four books in turn, 3 places"),
                  dict(type="array", index=False, cells=["found 996 times"], marks={"0": "ok"}, title="four books in turn, 4 places"), vertical=True),
             "it depends on what is read", ["1,000 reads", "each book is dropped"]),
        step("Good days and bad days", "What it costs",
             """What does one read cost? Finding a book takes little more than one comparison, and moving it to the front is one step. So getting and
             putting are O of one on average, and O of n if every key had the same hash. The space depends only on the
             size of the desk, never on the size of the library. To sum up: keep close what was used last. Web
             browsers, databases and processors all do it. Thanks for watching.""",
             costs("comparisons to find one of 1,000", "best 1", "average 1.3", "worst 2"), "O(1) on average", ["finding one", "get and put", "space", "already in"]),
    ]
    return desk("Emma Ulysses Dracula"), steps
