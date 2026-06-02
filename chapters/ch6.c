#include "../aria.h"

Lesson ch6_lessons[] = {
    {
        NULL,
        { "The navigation charts were overwritten by the power surge.",
          "The warp coordinates are in a plain text file. You must edit it by hand.",
          "To open a file in vi, type:  vi nav/nav_coords.txt", NULL },
        { "vi nav/nav_coords.txt", NULL },
        "vi nav/nav_coords.txt",
        "vi is a modal editor. You start in NORMAL mode.",
        10, 0, 0
    },
    {
        NULL,
        { "You are in vi normal mode. To type text you must enter insert mode.",
          "What single key takes you into insert mode?", NULL },
        { "i", NULL },
        "i",
        "i enters insert mode. Your keystrokes now edit the file.",
        10, 0, 0
    },
    {
        NULL,
        { "You are editing in insert mode. You need to get back to normal mode.",
          "What key returns you to normal mode?", NULL },
        { "ESC", "Escape", NULL },
        "ESC",
        "ESC is your escape hatch. Press it whenever you are lost in vi.",
        10, 0, 0
    },
    {
        NULL,
        { "In vi normal mode — what command saves the file and exits vi?", NULL },
        { ":wq", ":x", NULL },
        ":wq",
        ":w writes (saves). :q quits. :wq does both. :q! quits without saving.",
        15, 0, 0
    },
    {
        NULL,
        { "In vi normal mode — what command deletes an entire line?", NULL },
        { "dd", NULL },
        "dd",
        "dd deletes. yy yanks (copies). p pastes.",
        15, 0, 0
    },
    {
        NULL,
        { "In vi, how do you search forward for a pattern?",
          "Type the search command for the word DEST.", NULL },
        { "/DEST", NULL },
        "/DEST",
        "/ searches forward. n jumps to the next match.",
        10, 0, 0
    },
    {
        NULL,
        { "The warp table nav/warp_table.txt has a corrupted Earth coordinate.",
          "The line currently reads:  EARTH_COORD: XXXXX",
          "The correct value is 47.23N.",
          "Fix it using vi, then verify and report:  check 47.23N", NULL },
        { "47.23N", NULL },
        "vi nav/warp_table.txt — find the EARTH_COORD line, press i, fix it, ESC then :wq",
        "In vi, /EARTH jumps straight to the line. i to edit, ESC to stop, :wq to save.",
        60, 1, 0
    },
};
