"""The sparse matrix: who follows whom among a million users, mostly nobody."""

from animkit import step
from stories.common import costs, side

TITLE = "Sparse Matrix"
SUBTITLE = "A huge table that is nearly all zeros, so only the other numbers are stored."
USERS = ["Ann", "Ben", "Cat", "Dan", "Eve", "Fay"]
FOLLOWS = {(0, 1): 1, (0, 4): 2, (1, 2): 1, (2, 0): 1, (2, 4): 1, (4, 0): 2, (5, 1): 1, (5, 4): 1}
STARTS = [0, 2, 3, 5, 5, 6, 8]


def story(v):
    def table(marks=None, title=None, turned=False):
        at = {(c, r): n for (r, c), n in FOLLOWS.items()} if turned else FOLLOWS
        p = dict(type="grid", rows=[[at.get((r, c), "") for c in range(6)] for r in range(6)], row_labels=USERS, col_labels=USERS, cell_w=58, cell_h=42,
                 marks={"%d,%d" % k: m for k, m in (marks or {}).items()})
        return dict(p, title=title) if title else p

    def everywhere(how, row=None, column=None):
        return {k: how for k in FOLLOWS if row in (None, k[0]) and column in (None, k[1])}

    def entries(marks=None):
        return dict(type="array", cells=["%s %d" % (USERS[c], n) for (_, c), n in sorted(FOLLOWS.items())], cell_w=74, title="the entries, one row after another",
                    marks={str(i): m for i, m in (marks or {}).items()})

    def starts(marks=None):
        return dict(type="array", index=False, cells=STARTS, cell_w=56, title="where each row begins: Ann, Ben, Cat, Dan, Eve, Fay, and the end", marks={str(i): m for i, m in (marks or {}).items()})

    steps = [
        step("Who follows whom", "Who follows whom",
             """A social network stores who follows whom. Here is a table with a row for each user, and a column for each one they may follow. A one means following. A two means following with the bell on, so each post also comes as a message. Only
             eight of the thirty-six places are used. And with a million users, there would be a million times a million places. Nearly all of them would be zero.""",
             table(everywhere("hi")), "8 of 36 places are used"),
        step("Store only what is there", "Store only what is there",
             """So we do not store the zeros at all. We write down only the entries, one row after another. For each entry we need its column and its number. First come the two of Ann, then the one of Ben, and so on.""",
             side(table(everywhere("hi", row=0)), entries({0: "hi", 1: "hi"}), vertical=True), "Ann follows Ben, and Eve with the bell on"),
        step("Store only what is there", "Where does each row begin?",
             """But where does a row begin? That is the second list. Ann begins at zero, Ben at two, Cat at three. Dan begins at five, and the next row begins at five too. So the row of Dan is empty, and Dan follows nobody. These two lists
             are the whole matrix.""",
             side(starts({3: "hi", 4: "hi"}), entries(), vertical=True), "Dan's row has no entries"),
        step("Whom does Fay follow?", "Whom does Fay follow?",
             """Whom does Fay follow? Her row begins at six, and ends before eight. So there are two entries: Ben and Eve. And does Fay follow Cat? The columns in a row are in order, so we search by halves in this short row. There is no Cat, so
             the answer is no.""",
             side(starts({5: "hi", 6: "hi"}), entries({6: "ok", 7: "ok"}), vertical=True), "from 6 up to 8", show=["from 6 up to 8: Ben, Eve"]),
        step("Who follows Eve?", "Who follows Eve?",
             """The other way round is harder. Who follows Eve? Her column is spread all over the list. So we change over the rows and the columns, once, for the whole matrix. In the new one, Eve has a row of her own: Ann, Cat and Fay.""",
             side(table(everywhere("hi", column=4), "who follows whom"), table({(4, 0): "ok", (4, 2): "ok", (4, 5): "ok"}, "who is followed by whom", turned=True)), "a column becomes a row"),
        step("How much is there to read?", "How much is there to read?",
             """How many posts does each user get in a day? Ben writes one, and Eve writes two. Ann follows Ben, and Eve with the bell on. So Ann gets one, plus two times two, that is five. In the same way we go through all rows. A zero would
             add nothing, so we never miss it. That takes eight steps, one for each entry, and not thirty-six.""",
             side(table(everywhere("hi", row=0)), dict(type="grid", rows=[[3], [1], [4], [9], [2], [5]], row_labels=USERS, col_labels=["posts"], cell_w=66, cell_h=42, marks={"1,0": "hi", "4,0": "hi"}),
                  dict(type="grid", rows=[[5], [4], [5], [0], [6], [3]], row_labels=USERS, col_labels=["reads"], cell_w=66, cell_h=42, marks={"0,0": "ok"})), "1 times 1, plus 2 times 2", show=["Ann 5, Ben 4"]),
        step("Good days and bad days", "What it costs",
             """What does it cost? To ask for one place, we search in one row. That is O of one at best, and O of log K on average and at worst, for K entries in the row. Here it was about four looks. In a full table it would be just one, so this
             is slower. But to go through everything is O of R plus E, for R rows and E entries, and a full table would need a million steps. The space is O of R plus E too, and nothing for the zeros. The price: one more entry would move all
             that come behind it. So the matrix is made anew from time to time. To sum up: do not store what is not there. Thanks for watching.""",
             costs("looks to ask for one place", "best 0", "average 4.2", "worst 6"), "nothing is spent on zeros"),
    ]
    return table(everywhere("hi")), steps
