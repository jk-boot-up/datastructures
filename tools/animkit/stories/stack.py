"""The stack: undo in a text editor."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Stack"
SUBTITLE = "Undo in a text editor: the last edit made is the first one taken back, so edits are kept on a pile."
PLACE = {"type (": 0, "type a": 1, "bold": 1, "type ]": 2}


def story(v):
    def pile(*edits, marks=None, title=None):
        names = ["%s at %d" % (e, PLACE[e]) if v.generic else e for e in edits]
        p = dict(type="stack", width=230, cells=names or [""], marks={str(edits.index(k)): m for k, m in (marks or {}).items()})
        return dict(p, title=title) if title else p

    EDITS = ("type (", "type a", "bold", "type ]")
    steps = [
        step("An editor that undoes the wrong thing", "Which edit comes back first?",
             """Somebody writes in a text editor. They type a bracket, type the letter a, make it bold, and type another
             bracket. The last one was a mistake, so they press undo. Which edit must be taken back? Not the oldest one, but
             the newest. Undo always works backwards.""",
             dict(type="array", index=False, cells=list(EDITS), marks={"0": "bad", "3": "ok"}, pointers=[[0, "oldest"], [3, "undo this one"]]),
             "the newest edit must be undone first"),
        step("Keeping the edits on a stack", "A pile of edits",
             """So the edits are kept like a pile of plates. A new edit goes on top, and only the top one can be taken. This
             is a stack. Putting something on top is called push. Inside, it is an array with five places, and one
             number that says where the top is. A push writes one value and moves the top. That is one step.""",
             pile(*EDITS, marks={"type ]": "new"}), "push: put it on top"),
        step("Undo, and undo again", "Taking from the top",
             """Undo takes the edit from the top. That is called pop. The wrong bracket is gone, and with a second undo,
             bold is gone too. Sometimes we only want to look at the top, and leave it where it is. That is called
             peek. Each of them is one step, because nothing below the top is ever touched.""",
             pile("type (", "type a", marks={"type a": "hi"}), "pop: take the top one away"),
        step("Changing your mind: redo", "A second pile",
             """And what if the user changes their mind again? Nothing is lost, because each undone edit was put on a second
             stack. Redo takes bold from the top there, and puts it back here. Two piles are enough for undo and
             redo.""",
             side(pile("type (", "type a", "bold", marks={"bold": "new"}, title="undo"), pile("type ]", title="redo")), "redo: from one pile to the other"),
        step("Nothing left to undo, and no room for more", "Empty and full",
             """Two things can go wrong. When the stack is empty, there is nothing to pop. This is called underflow. When all
             five places are taken, a push has no room. This is called overflow. The stack must notice both, and say so, instead
             of reading or writing outside its array.""",
             side(dict(type="stack", width=170, cells=["nothing here"], marks={"0": "bad"}, title="underflow"),
                  dict(type="stack", width=170, cells=["1", "2", "3", "4", "5"], marks={"4": "bad"}, title="overflow")), "both must be noticed"),
        step("Are the brackets in the document right?", "Checking brackets",
             """A stack can do more. Are all brackets in a text closed in the right order? Go through the text. Each opening
             bracket is pushed. At each closing one, the top of the stack must be its partner, and is popped. At the end the stack
             must be empty. The last bracket opened is the first one to be closed, and that is just what a stack does.""",
             side(dict(type="array", index=False, cells=["(", "a", "[", "1", "]", "+", "b", ")"], marks={"0": "hi", "2": "ok", "4": "ok", "7": "hi"}),
                  dict(type="stack", width=70, cells=["(", "["], marks={"1": "ok"})), "the last one opened is closed first"),
    ]
    if v.generic:
        steps.append(step("One stack, any type", "Edits, letters, anything",
                          """The editor needs a stack of edits, and the bracket checker a stack of letters. The pushing and
                          popping is the same, so the stack is written once, for any type. """ + generic(v),
                          side(pile("type (", "type a", title="edits"), dict(type="stack", width=70, cells=["(", "["], title="letters")), "written once, used for both"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Push, pop and peek take one step, in the best, the average and the worst case. That is O of
             one. Searching for something deep in the pile is O of n, and a stack is not made for that. The space is O of n: one
             array, as long as the largest number of edits we allow. To sum up: last in, first out. You find stacks wherever
             something must go back the way it came, from undo to the calls of a running program. Thanks for watching.""",
             side(costs("push, pop and peek", "best 1", "average 1", "worst 1"), costs("search among 1,000", "best 1", "average 500.5", "worst 1,000"), vertical=True),
             "O(1) at the top", ["push", "pop: best|pop and", "search", "space", "already in"]))
    return pile("type (", "type a", "bold"), steps
