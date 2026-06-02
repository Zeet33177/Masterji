#include "../aria.h"

Lesson ch1_lessons[] = {
    /* 0 — pwd demo */
    {
        NULL,
        { "Emergency power on. I am ARIA.",
          "Your terminal has no map. This command shows where you are.",
          NULL },
        { "pwd", NULL },
        NULL,
        "pwd — print working directory. Always know where you stand.",
        10, 0, 1
    },
    /* 1 — ls demo */
    {
        NULL,
        { "Now survey what is around you.",
          "ls lists the contents of the current directory.",
          NULL },
        { "ls", NULL },
        NULL,
        "ls flags worth knowing:\n"
        "    ls -a   shows hidden files (names starting with a dot)\n"
        "    ls -l   long format — permissions, owner, size, date",
        10, 0, 1
    },
    /* 2 — aria_history intro */
    {
        NULL,
        { "I keep a record of every command I teach you.",
          "It is stored in a file called aria_history.txt in this directory.",
          "Read it now to see what you have learned so far.",
          NULL },
        { "cat aria_history.txt", NULL },
        NULL,
        "aria_history.txt will grow as you progress. Check it any time.",
        10, 0, 1
    },
    /* 3 — challenge: find .aria_metadata */
    {
        NULL,
        { "readme.txt mentions a hidden file with my full system metadata.",
          "Hidden files are not visible with a plain ls.",
          "Find the file, read it, and tell me: who is my creator?",
          "\033[43m\033[30m When you have the name:  check <name> \033[0m",
          NULL },
        { "Z33T", NULL },
        "Hidden files start with a dot. You know a flag that reveals them.",
        "ls -a reveals dot files. Then cat the one that looks like metadata.",
        30, 1, 0
    },
};
