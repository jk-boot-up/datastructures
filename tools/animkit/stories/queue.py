"""The queue: documents waiting for a printer."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Queue"
SUBTITLE = "Documents wait for a printer: the first one in is the first one out, and nobody else has to move."
PAGES = dict(report=12, poster=1, invoice=2, ticket=1)


def story(v):
    def line(names, marks=None):
        names = names.split()
        ends = [[0, "front"], [len(names) - 1, "rear"]] if len(names) > 1 else [[0, "front and rear"]]
        return dict(type="linked", nodes=["%s %dp" % (n, PAGES[n]) if v.generic else n for n in names],
                    marks={str(names.index(k)): m for k, m in (marks or {}).items()}, pointers=ends)

    steps = [
        step("A line where everyone keeps moving up", "Everybody moves up",
             """Documents wait for a printer. The one that came first is printed first. If they stand in an array, then
             after each printed document, all the others move up one place. With one thousand documents, nine hundred and ninety nine move for
             the first one alone, and nearly half a million for all of them.""",
             dict(type="array", cells=["printed", "poster", "invoice", "ticket"], marks={"0": "dim", "1": "hi", "2": "hi", "3": "hi"}), "in an array, everyone moves up"),
        step("Documents joining at the rear", "Joining at the rear",
             """A queue does it better. Here each document only points at the one behind it. The queue remembers two
             places: the front, where documents leave, and the rear, where they join. A new one is linked behind the
             rear. This is called enqueue, and it is one step.""",
             line("report poster invoice", {"invoice": "new"}), "enqueue: join at the rear"),
        step("Printing from the front", "Leaving at the front",
             """The printer takes the report from the front. This is called dequeue. The front moves on to the poster, and
             nobody else moves. Meanwhile a ticket arrives, and joins at the rear. First in, first out: that is fair, and
             it is the whole idea of a queue.""",
             line("poster invoice ticket", {"poster": "hi", "ticket": "new"}), "dequeue: the front moves on"),
        step("How long until mine?", "How long until mine?",
             """Somebody asks how long it will take until the ticket is printed. The queue has to be walked from the front,
             document by document. There are two ahead of it. This is slower, but a queue does not have to do it often.""",
             line("poster invoice ticket", {"poster": "dim", "invoice": "dim", "ticket": "ok"}), "two documents are ahead"),
        step("The last document prints", "The last one",
             """The poster, the invoice and the ticket are printed. When the last one leaves, there is one thing to
             remember. Not only the front is empty now, but the rear too. If the rear still pointed at the old ticket, the next document
             would be lost. From an empty queue, nothing can be taken, and the queue says so.""",
             line("ticket", {"ticket": "bad"}), "both ends must be emptied"),
    ]
    if v.generic:
        steps.append(step("One queue, any type", "The ticket machine",
                          """The same office has a ticket machine, where the numbers of the visitors wait in line. It is the
                          same queue, but with numbers instead of documents. """ + generic(v),
                          dict(type="linked", nodes=[41, 42, 43], pointers=[[0, "front"], [2, "rear"]]), "the same queue, now with numbers"))
    steps.append(step("Good days and bad days", "What it costs",
             """What does it cost? Enqueue and dequeue take one step each, in the best, the average and the worst case: O
             of one. Searching is O of n. The space is one node for each document that waits, and nothing is kept in
             reserve. To sum up: first in, first out. Queues are found wherever work arrives faster than it can be
             done, in printers, in web servers, and at every counter. Thanks for watching.""",
             side(costs("enqueue and dequeue", "best 1", "average 1", "worst 1"), costs("search among 1,000", "best 1", "average 500.5", "worst 1,000"), vertical=True),
             "O(1) at both ends", ["enqueue", "search", "space", "already in"]))
    return line("report poster invoice"), steps
