#include "../aria.h"

Lesson ch7_lessons[] = {
    {
        NULL,
        { "Counting matches: pipe grep into wc -l to get a number directly.", NULL },
        { "grep -i offline crew/crew_status.txt | wc -l", NULL },
        NULL,
        "grep | wc -l is the counting idiom. Commit it to memory.",
        10, 0, 1
    },
    {
        NULL,
        { "paste merges files side by side, column by column.",
          "Each file becomes one column in the output.", NULL },
        { "paste crew/duty_roster.txt crew/duty_roster.txt | head -5", NULL },
        NULL,
        "paste is the horizontal equivalent of cat.",
        10, 0, 1
    },
    {
        NULL,
        { "comm compares two sorted files and shows lines unique to each.",
          "Column 1: only in file1. Column 2: only in file2. Column 3: in both.", NULL },
        { "comm <(sort pre_warp.conf) <(sort warp_ready.conf)", NULL },
        NULL,
        "comm requires sorted input. Always sort first.",
        10, 0, 1
    },
    {
        NULL,
        { "chmod +x grants execute permission to a file.",
          "Without it, scripts cannot run even if the content is valid.", NULL },
        { "chmod +x notes.txt && ls -l notes.txt", NULL },
        NULL,
        "chmod +x is how you arm a script.",
        10, 0, 1
    },
    {
        NULL,
        { "sort | uniq | wc -l — three commands chained to count unique values.",
          "A classic Unix pipeline.", NULL },
        { "sort alerts.txt | uniq | wc -l", NULL },
        NULL,
        "Pipelines are how Unix commands become greater than the sum of their parts.",
        10, 0, 1
    },
    {
        NULL,
        { "The warp authorization file contains a multi-word clearance code.",
          "It is on the line beginning with CLEARANCE:.",
          "Earth Command requires this exact code to grant warp permission.",
          "Find it and transmit it:  check <code>", NULL },
        { "DELTA-7-OMEGA", NULL },
        NULL,
        NULL,
        60, 1, 0
    },
};
