"""The disjoint set: islands that get more and more bridges."""

from animkit import step
from stories.common import calls, costs, family, generic, side

TITLE = "Disjoint Set (Union-Find)"
SUBTITLE = "Islands get bridges, and we want to know at once: can I walk from this one to that one?"
EIGHT = "Ash(Bay Cove(Dale) Elm(Fern Glen(Hill)))"


def islands(shape, marks=None, title=None):
    return family(shape, marks, title, r=31, dx=74)


def story(v):
    steps = [
        step("Eight islands without a bridge", "Eight islands",
             """Here are eight islands, and there is no bridge yet. So each island is a group of its own. Bridges will be built, one after another, and people will ask again and again: can I walk from this island to
             that one?""",
             islands("Ash | Bay | Cove | Dale | Elm | Fern | Glen | Hill"), "eight groups of one"),
        step("Bridges are built", "The first bridge",
             """Ash and Bay get a bridge. Now they are one group. We show that by letting Bay point at Ash. Ash is at the top, and it stands for the whole group.""",
             islands("Ash(Bay) | Cove | Dale | Elm | Fern | Glen | Hill", {"Ash": "ok", "Bay": "new"}), "Bay points at Ash"),
        step("Bridges are built", "Two groups become one",
             """Cove and Dale get a bridge too, with Cove at the top. Then there is a bridge between these two groups. We do not touch every island. Only the top of the one group is put below the top of the other one. That is
             a single step, even for very large groups.""",
             islands("Ash(Bay Cove(Dale)) | Elm | Fern | Glen | Hill", {"Ash": "ok", "Cove": "new"}), "only the tops are connected"),
        step("Can I walk there", "Can I walk there?",
             """Can I walk from Bay to Dale? From both, we go up to the top. From Bay we get to Ash, and from Dale over Cove also to Ash. It is the same top, so yes. And from Bay to Elm? Elm is a top of its own, so
             no.""",
             islands("Ash(Bay Cove(Dale)) | Elm | Fern | Glen | Hill", {"Ash": "ok", "Bay": "hi", "Dale": "hi", "Cove": "hi", "Elm": "bad"}), "the same top means the same group"),
        step("The smaller group goes below", "The smaller group goes below",
             """Now there is a bridge from Elm to Bay. Which top goes below the other one? Elm is alone, and the other group has four islands. So Elm goes below Ash. If it were the other way round, four islands would get further away
             from the top. This way, it is only one.""",
             islands("Ash(Bay Cove Dale Elm) | Fern | Glen | Hill", {"Ash": "ok", "Elm": "new"}), "the first rule: small below large"),
        step("The way gets shorter", "The longest way",
             """The longest ways come up when both groups always have the same size. Here are the same eight islands, joined like that. From Hill to the top it is three steps, over Glen and Elm to Ash. With eight islands, it
             can never be more than that.""",
             islands(EIGHT, {"Hill": "hi", "Glen": "hi", "Elm": "hi", "Ash": "ok"}), "three steps from Hill to the top"),
        step("The way gets shorter", "The way gets shorter",
             """But we have just walked this way, so now we know the top. Hill, Glen and Elm may all point straight at Ash. We write that down, and the next time it is only one step. So every
             search makes the later ones quicker.""",
             islands("Ash(Bay Cove(Dale) Elm(Fern) Glen Hill)", {"Hill": "new", "Glen": "new", "Elm": "new", "Ash": "ok"}), "the second rule: point straight at the top"),
    ]
    if v.recursive:
        steps.append(step("Good days and bad days", "The search calls itself",
             """Here the search calls itself. Hill asks Glen for the top, Glen asks Elm, and Elm asks Ash. Ash is the top, and gives the answer. On the way back, each one writes it down. So the second rule needs no extra loop. With one
             thousand islands, there were eleven calls at most, so the call stack cannot overflow.""",
             calls("find Hill", "find Glen", "find Elm", "find Ash"), "each one asks the one above", show=["11 deep at most"]))
    if v.generic:
        steps.append(step("Any type of element", "Any type of island",
             """The elements can be of any type, because the groups only work with their numbers. Here each island has a name and a number of beaches. """ + generic(v),
             islands("Ash(Bay)", {"Ash": "ok"}), "Ash with 3 beaches, Bay with 7"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? We joined one thousand and twenty-four islands in the worst possible way. Then each one looked for its top. That took two steps on average, and ten at worst. When they all did it once more, it was
             one step at most. So over many questions, it is almost O of one, and for a single one at worst it is O of log n. The space is O of n, two numbers for each island. There is one thing it cannot do: take a bridge away again. To
             sum up: put the small below the large, and remember what you have found. Thanks for watching.""",
             side(costs("steps up, the first time", "best 0", "average 2.0", "worst 10"), costs("steps up, once more", "best 0", "average 1.0", "worst 1"), vertical=True),
             "almost O(1) on average", show=["average 2.0, worst 10", "average 1.0, worst 1"]))
    return islands(EIGHT, {"Ash": "ok"}), steps
