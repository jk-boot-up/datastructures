"""The hash table with open addressing: a car park where a taken bay means the next one along."""

from animkit import step
from stories.common import costs, generic, side

TITLE = "Hash Table with Open Addressing"
SUBTITLE = "A car park where the number plate names the bay, and a car whose bay is taken drives on to the next free one."


def bays(marks=None, pointers=(), n=8, **cars):
    cells = [cars.get("b%d" % i, "") for i in range(n)]
    return dict(type="array", cells=[c or "-" for c in cells], marks=marks or {}, pointers=[list(p) for p in pointers])


FOUR = dict(b2="FOX1", b3="KAB7", b4="RED4", b5="SUN8")


def story(v):
    steps = [
        step("Where did I park?", "Where did I park?",
             """In a big car park, cars are left anywhere. To find one, you walk past half of the bays on average. Here it is
             done in another way. The plate decides the bay. A sum is made from its letters and digits, which is called the hash, it is
             divided by the number of bays, and the remainder is the bay.""",
             bays({"3": "ok"}, [(3, "KAB7 belongs here")], b3="KAB7"), "the plate names the bay"),
        step("The next bay along", "The bay is taken",
             """The first two cars find their bays free. Then comes one whose bay is number three, but another car is standing
             there. It simply drives on, and takes the next free bay, number four. The next car belongs in
             bay four, which is now taken as well, and so it parks in bay five. This is called open addressing, or probing.""",
             bays({"4": "new", "5": "new"}, [(3, "taken"), (5, "SUN8 parks here")], **FOUR), "taken? then the next one along", ["belongs in"]),
        step("The next bay along", "Finding a car",
             """To find a car, do the same. Go to its bay, and walk on until you see it. Here the last car is found at the
             second bay. And if you come to an empty bay, you can stop. The car is not here, because it would not have driven past
             an empty bay.""",
             bays({"4": "hi", "5": "ok", "6": "bad"}, [(4, "start"), (6, "empty: stop")], **FOUR), "an empty bay ends the search", ["SUN8", "ZIP3"]),
        step("A car leaves", "A gap would mislead us",
             """Now the car in bay four drives off. If the bay just looked empty, a search for the car in bay five would begin at
             bay four, see nothing, and stop. The car would be there, and never be found. So the bay gets a mark, which says:
             somebody left, walk on. A new car may park there.""",
             bays({"4": "bad", "5": "ok"}, [(4, "marked, so walk on")], b2="FOX1", b3="KAB7", b4="(left)", b5="SUN8"), "a left bay is marked, not empty"),
        step("Getting full", "Getting full",
             """The fuller the car park, the longer the walk. So it never gets quite full. When three quarters of the bays would be taken, it
             is made twice as large, with sixteen bays. All cars are parked again, by the new sum, and the marks are gone.""",
             bays({"3": "ok", "11": "ok", "12": "ok", "13": "ok", "14": "ok", "15": "ok"}, n=16, b3="RED4", b11="KAB7", b12="OWL0", b13="SUN8", b14="OWL2", b15="OWL3"), "16 bays, and everyone parks again"),
    ]
    if v.generic:
        steps.append(step("Any key with a hash|Any key with a hashCode", "Any key with a hash",
                          """The key can be something else than a plate. Here it is a parking permit, with a street and a house
                          number. A new kind of key needs a hash, and a way to compare two of them, and equal keys must have equal
                          hashes. """ + generic(v),
                          dict(type="array", index=False, cells=["Mill Lane 14", "hash", "bay", "FOX1"], marks={"0": "hi", "3": "ok"}), "from a permit to a car"))
    steps += [
        step("Good days and bad days", "How full is it?",
             """How fast is it? When half of the bays are taken, finding a car takes one point four looks on average. When three quarters are
             taken, it is two point four. Looking for a car that is not there takes longer, seven on average. Taken bays
             grow into rows, and each new car makes a row longer. That is why it stops at three quarters.""",
             side(costs("half full", "best 1", "average 1.4", "worst 14"), costs("three quarters full", "best 1", "average 2.4", "worst 33"),
                  costs("three quarters full, and the car is not there", "best 1", "average 7.3", "worst 59"), vertical=True), "the fuller, the slower", ["1,000 cars", "1,536 cars", "cars grow"]),
        step("Good days and bad days", "Unlucky plates",
             """Plates that look alike get neighbouring bays, and make long rows, even when half of the car park is empty. And
             if all plates had the same hash, every search would walk along all of them: O of n. On average, getting,
             putting and taking away are O of one. The space is O of n. There are no pointers and no
             chains, only arrays, which a computer reads very quickly. To sum up: work out the
             place, and if it is taken, walk on. Thanks for watching.""",
             side(costs("plates that look alike", "best 1", "average 9.8", "worst 181"), costs("plates with one hash", "best 1", "average 512.5", "worst 1,024"), vertical=True),
             "O(1) on average, O(n) at worst", ["look alike", "neighbours", "one hash", "get, put", "space", "already in"]),
    ]
    return bays(**FOUR), steps
