"""The rope: editing a whole novel without copying it each time."""

from animkit import step
from stories.common import costs, family, side

TITLE = "Rope"
SUBTITLE = "A long text in many pieces: an edit changes a few nodes and never moves a letter."


def story(v):
    recursive = v.recursive

    def text(shape, marks=None, title=None):
        return family(shape, marks or {}, title, wide=True, dx=96)

    def row(*cells, marks=None, title=None):
        p = dict(type="array", index=False, cells=list(cells), cell_w=150, marks={str(k): m for k, m in (marks or {}).items()})
        return dict(p, title=title) if title else p

    first = "30(8(The_ old_) fox_ran_home_at_night.)"
    later = "25(8(The_ old_) 17(fox_ran_ at_night.))"
    steps = [
        step("A word is missing in a novel", "A word is missing in a novel",
             """A writer has finished a novel, and finds that a word is missing on the first page. When the text is one long row of letters, the new word pushes all letters of the novel on. That is a hundred thousand moves for one word. Can
             we do it without moving a single letter?""",
             row("The", "fox ran home", "at night.", "...", marks={0: "new", 1: "hi", 2: "hi", 3: "hi"}), "all of it would have to move"),
        step("A text in pieces", "A text in pieces",
             """Let us look at one sentence: The fox ran home at night. The fox is old, so the word old has to go in before fox. We cut the text there, and put the new word between the two pieces. The pieces hang below a small tree.
             Each joint of the tree knows how many letters are below it. No letter has moved.""",
             text(first, {"old_": "new"}), "three pieces and two joints"),
        step("Finding a letter", "Finding a letter",
             """But now the letters are spread over many pieces. What is at place eight? We begin at the top. On the left there are eight letters, that is the places zero to seven. So place eight is on the right, and there it is the first letter:
             an F. """ + ("""The search calls itself for the right side, and that call has only that side to think about.""" if recursive else """The numbers at the joints show us the way."""),
             text(first, {"30": "hi", "fox_ran_home_at_night.": "ok"}), "8 letters on the left, so go to the right"),
        step("Deleting a word", "Deleting a word",
             """Now the word home shall go. It is in the middle of a piece. So this piece is cut in two, and the word is just left out. Again, nothing is moved.""",
             text(later, {"fox_ran_": "new", "at_night.": "new", "17": "new"}), "one piece becomes two"),
        step("Deleting a word", "Pieces are windows",
             """What has happened to the letters of the word home? They are still there. A piece is only a window on a text that was typed once. It knows where it begins, and how long it is. So a cut only changes these two numbers.""",
             side(row("The", "fox ran", "home", "at night.", marks={0: "ok", 1: "ok", 2: "dim", 3: "ok"}, title="typed first, and never changed"),
                  row("old", marks={0: "ok"}, title="typed later"), vertical=True), "home is outside of all windows"),
        step("Never leaning to one side", "Never leaning to one side",
             """The writer goes on, and puts in one word after another at the end. Then all the new pieces are on the right, and the ways get long there. So each joint looks after its two sides. When one side has more than about two thirds of
             the pieces, they are hung anew, in halves. No letter moves here either, only the joints.""",
             side(text("6(a 5(b 4(c 3(d 2(e f)))))", {"6": "bad", "5": "bad"}, "leaning"), text("6(3(a 2(b c)) 3(d 2(e f)))", {"6": "ok", "3": "ok"}, "in halves")),
             "six pieces: five steps before, three steps after"),
        step("Good days and bad days", "What it costs",
             """What does it cost? In a novel of a hundred thousand letters, a few words are put in one thousand times. After that there are about two thousand pieces, and a letter is found after eleven steps on average, and fifteen at most. So
             putting in and deleting are O of log P on average, for P pieces, however long the text is. When all pieces are hung anew, it is O of P, but that is rare. The best case is O of one, with a single piece. In a plain text, reading
             one letter is always O of one, so that is the price. The space is the letters that were typed, and two nodes for each piece. """
             + ("""The calls are only as deep as the tree, so the call stack cannot overflow. """ if recursive else "")
             + """To sum up: do not move the text, move the borders. Thanks for watching.""",
             costs("steps to find a letter in the novel", "best 9", "average 11.4", "worst 15"), "O(log p) for p pieces"),
    ]
    return text(first), steps
