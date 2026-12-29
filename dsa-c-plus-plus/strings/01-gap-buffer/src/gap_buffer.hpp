/**
 * A text that is being typed: one array of letters, with a gap of free places at the cursor.
 *
 * A new letter goes into the gap, so nothing has to make room for it. When the cursor moves, the letters it passes
 * jump over the gap to the other side. When the gap is full, the array is doubled.
 */
#ifndef GAP_BUFFER_HPP
#define GAP_BUFFER_HPP

#include <string>

class GapBuffer {
public:
    explicit GapBuffer(int capacity);
    ~GapBuffer();

    GapBuffer(const GapBuffer &) = delete;
    GapBuffer &operator=(const GapBuffer &) = delete;

    int length() const {
        return room - (gap_end - gap_start);
    }

    int capacity() const {
        return room;
    }

    int cursor() const {
        return gap_start;
    }

    void type(char letter);
    void type(const std::string &text);
    bool delete_before();           /* false at the beginning */
    bool delete_after();            /* false at the end */
    void move_to(int place);
    char at(int place) const;
    std::string text() const;

private:
    void grow();

    int room;
    char *letters;
    int gap_start = 0;              /* the cursor: the text before it stands in front of the gap */
    int gap_end;                    /* the text after the cursor begins here */
};

#endif
