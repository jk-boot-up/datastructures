"""The splay tree: contacts on a phone, some called much more often than others."""

from animkit import step
from stories.common import OVERFLOW, costs, generic, side, tree

TITLE = "Splay Tree"
SUBTITLE = "Contacts on a phone: whoever you call moves to the top of the tree, so the people you call often are found at once."
LINE = "((((((Ann Ben -) Cat -) Dan -) Eve -) Fay -) Gus -)"


def people(t, marks=None, title=None, **more):
    return tree(t, marks, title, r=27, **more)


def story(v):
    steps = [
        step("Some contacts are called more than others", "Ann, and the plumber",
             """You call Ann every day, and the plumber once a year. A tree that keeps all its sides even makes both of them
             equally hard to find. The splay tree has another idea. It keeps nothing even. It simply puts the person you have
             just called at the top.""",
             dict(type="array", index=False, cells=["Ann: every day", "plumber: once a year"], marks={"0": "ok", "1": "dim"}), "not everyone is needed equally often"),
        step("Seven contacts", "Seven contacts",
             """Seven contacts are typed in, from Ann to Gus. Each new one goes to the top as well. So they make one long
             line, with Gus at the top and Ann at the bottom. That looks bad, but wait.""",
             people(LINE, dy=62), "one long line, for now"),
        step("Calling Ann", "Calling Ann",
             """You call Ann. The search goes down the whole line, and looks at seven contacts. Then Ann is brought to the top by turns. These turns do
             more than that: they fold the long line together. Now Ann is found at once. And Ben, who was
             sixth, needs only four looks. The whole path became shorter.""",
             people("(- Ann (((- Ben Cat) Dan Eve) Fay Gus))", {"Ann": "ok", "Ben": "hi"}), "Ann is at the top, and the line is folded"),
        step("Calling two others", "Those called lately stay near",
             """Next you call Dan, and then Ann again. Each time, the one you call comes to the top. The people you called
             lately are always near the top, and the others sink slowly. The tree learns your habits, without counting
             anything.""",
             people("(- Ann ((- Ben Cat) Dan (Eve Fay Gus)))", {"Ann": "ok", "Dan": "hi"}), "Ann, and Dan just below"),
        step("Someone who is not there", "Bob is not there",
             """You look for Bob, who is not there. The last contact on the way, Cat, comes to the top instead. Cat is a neighbour of Bob in the
             alphabet. So when Bob is put in, he can go right at the top, with the smaller names on the left, and the larger ones
             on the right.""".replace("he can go", "the new contact can go"),
             people("((Ann Ben -) Bob (- Cat (- Dan (Eve Fay Gus))))", {"Bob": "new", "Cat": "hi"}), "Bob goes right at the top"),
        step("A contact deleted", "A contact deleted",
             """To delete Bob, bring Bob to the top and take the top off. Two trees are left. All names in the left one are
             smaller than all in the right one. So bring the largest of the left tree to its top, and hang the right tree below
             it.""",
             side(people("(Ann Ben -)", {"Ben": "hi"}, title="smaller names"), people("(- Cat (- Dan (Eve Fay Gus)))", {"Cat": "hi"}, title="larger names")), "two parts, joined again"),
    ]
    if v.generic:
        steps.append(step("Any key with an order", "Names with numbers",
             """Real contacts have a telephone number. Here a key is a name and a number together, ordered by the name. Dan was
             added last, and so is at the top. """ + generic(v),
             people("(Ann Dan Gus)", {"Dan": "hi"}), "ordered by name, the newest at the top"))
    steps += [
        step("Good days and bad days", "One slow call, many quick ones",
             """How fast is it? In a line of one thousand, calling the first person looks at all one thousand. But calling the same
             one again looks at one. A single call can be slow, O of n. But each slow call folds the tree, so over many calls the average
             is O of log n.""",
             costs("calling everyone once, in a mixed order", "best few", "average about 14", "worst 214"), "O(n) for one call, O(log n) on average", ["make a line", "the same one again", "calling everyone once"]),
        step("Good days and bad days", "Where it shines",
             """And when nine calls in ten go to the same five people, the average is less than four looks. There, it beats a tree with even
             sides. """ + (OVERFLOW + "So the recursive form should not be used for a very long line. " if v.recursive else "") +
             """There is one thing to remember. Even a search changes the tree, so two parts of a program must not search at
             the same time. The space is O of n. To sum up: what you use often is always close at hand. Thanks for watching.""",
             costs("nine calls in ten to the same five people", "best 1", "average below 4", "worst 19"), "often used, quickly found", ["nine in ten", "space", "the price", "already in"]),
    ]
    return people("(- Ann ((- Ben Cat) Dan (Eve Fay Gus)))"), steps
