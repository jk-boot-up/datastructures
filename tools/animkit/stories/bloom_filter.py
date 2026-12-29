"""The Bloom filter: has this web address already been visited by the crawler?"""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Bloom Filter"
SUBTITLE = "A row of bits that remembers what it has seen, without storing any of it."
CATS, CAKE, BOOK = [2, 22, 6], [11, 3, 13], [4, 3, 0]


def story(v):
    def bits(on=(), marks=None, title=None):
        m = {i: "ok" for i in on}
        m.update(marks or {})
        p = dict(type="grid", rows=[[1 if 8 * row + i in on else 0 for i in range(8)] for row in range(3)], row_labels=["0 to 7", "8 to 15", "16 to 23"],
                 cell_w=56, cell_h=48, marks={"%d,%d" % divmod(i, 8): how for i, how in m.items()})
        return dict(p, title=title) if title else p

    def new(places):
        return {i: "new" for i in places}

    seen = CATS + CAKE + BOOK
    steps = [
        step("Been there already?", "Been there already?",
             """A crawler is a program that reads one web page after another. On each page it finds links to other pages, and it goes there too. But it must not read a page twice. So for each link it asks: have I been there already? A list of a
             billion addresses would take fifty gigabytes. That is too much. Can it be done with less?""",
             dict(type="graph", directed=True, nodes=[["news", 0, 1], ["cats", 2, 0], ["cake", 2, 2], ["book", 4, 1]],
                  edges=[["news", "cats"], ["news", "cake"], ["cats", "book"], ["cake", "book"], ["book", "news"]], marks={"book": "hi"}),
             "two links lead to the same page"),
        step("A row of bits", "A row of bits",
             """We only take a row of bits, and all of them are off. That is a zero. There are twenty-four of them here.""",
             bits(), "24 bits, all off"),
        step("A row of bits", "Three places for each address",
             """The crawler reads cats dot org. From the hash of this address come three places: two, twenty-two and six. We turn these three bits on. That is all. The address itself is not stored anywhere.""",
             bits(CATS, new(CATS)), "cats.org turns on three bits"),
        step("A row of bits", "Two more addresses",
             """Then it reads cake dot org, and book dot org. Each one gets its own three places. Place three belongs to both, and that is fine. The bit is on already, and it stays on.""",
             bits(seen, {**new(CAKE + BOOK), 3: "hi"}), "place 3 belongs to two addresses"),
        step("The answer is no", "The answer is no",
             """Has the crawler been at dogs dot org? Its places are one, fifteen and sixteen. We look at place one, and the bit is off. If the crawler had been there, this bit would be on. So the answer is: certainly not. One look is enough.""",
             bits(seen, {1: "bad"}), "one bit is off: certainly not"),
        step("The answer is yes, probably", "The answer is yes, probably",
             """And food dot org? Its places are twenty-two, six and zero, and all three are on. So the answer is: probably yes. But the crawler has never been there! Cats dot org and book dot org have turned these bits on. This answer is wrong.""",
             bits(seen, {22: "bad", 6: "bad", 0: "bad"}), "all three are on, but because of others"),
        step("The answer is yes, probably", "Which mistakes can happen?",
             """So a yes can be wrong, and then the crawler leaves out a page. That is a pity, but not a disaster. A no is never wrong. So no page is ever read twice. And nothing can be taken out again, because a bit may be needed by several
             addresses.""",
             side(dict(type="array", index=False, cells=["certainly not"], cell_w=170, marks={"0": "ok"}, title="always right"),
                  dict(type="array", index=False, cells=["probably"], cell_w=170, marks={"0": "hi"}, title="seldom wrong")), "a no is always right"),
        step("How many bits", "How many bits do we need?",
             """How often is the answer wrong? That depends on how many bits we take. We remember one thousand addresses, and ask for ten thousand others. With five bits for each address, about one thousand answers are wrong. With ten bits, it
             is only eighty, and with twenty bits it is none at all. With ten bits each, a billion addresses take little more than one gigabyte.""",
             dict(type="grid", rows=[["1026"], ["80"], ["0"]], row_labels=["5 bits", "10 bits", "20 bits"], col_labels=["wrong, of 10,000"], cell_w=170, cell_h=46,
                  marks={"0,0": "bad", "1,0": "hi", "2,0": "ok"}), "more bits, fewer mistakes", show=["1026|1,026", "80 wrong"]),
    ]
    if v.generic:
        steps.append(step("Any element with a hash", "Any element with a hash",
                          """The filter works for other things too, for example for a page with a site and a number. It never looks at the element itself. It only needs its hash. """ + generic(v),
                          dict(type="buckets", names=["page 1", "page 2"], buckets=[["probably"], ["certainly not"]], marks={"probably": "ok"}),
                          "it only needs a hash", show=["page 1 of cats.org? probably"]))
    steps.append(
        step("Good days and bad days", "What it costs",
             """What does it cost? Adding an element takes K looks for K places, so that is always O of K. Here K is seven. For an address that is new, the first bit that is off ends the search. So the best case is one look, the average is two,
             and the worst is seven. It does not matter how many addresses there are. The space is O of M, for M bits, and nothing for the addresses themselves. To sum up: when a small mistake now and then is fine, a few bits are enough.
             Thanks for watching.""",
             costs("looks for a new address", "best 1", "average 2.0", "worst 7"), "O(k) for k places"))
    return bits(seen), steps
