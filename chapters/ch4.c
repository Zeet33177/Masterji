#include "../aria.h"

Lesson ch4_lessons[] = {
    {
        NULL,
        { "grep -c counts matching lines instead of printing them.", NULL },
        { "grep -c WARN sensors/sensor_data.txt", NULL },
        NULL,
        "grep -c is faster than piping to wc -l for simple counts.",
        10, 0, 1
    },
    {
        NULL,
        { "grep -n shows line numbers alongside each match.",
          "Lets you pinpoint exactly where in a file something appears.", NULL },
        { "grep -n ERROR system.log", NULL },
        NULL,
        "grep -n gives you coordinates inside a file.",
        10, 0, 1
    },
    {
        NULL,
        { "Piping sort into uniq removes duplicate lines.",
          "sort must come first — uniq only removes adjacent duplicates.", NULL },
        { "sort alerts.txt | uniq", NULL },
        NULL,
        "sort | uniq is one of the most common Unix idioms.",
        10, 0, 1
    },
    {
        NULL,
        { "diff shows line-by-line differences between two files.",
          "Lines with < are from file1, lines with > are from file2.", NULL },
        { "diff pre_warp.conf warp_ready.conf", NULL },
        NULL,
        "diff is the definitive config comparison tool.",
        10, 0, 1
    },
    {
        NULL,
        { "tee splits output: displays it AND saves to a file simultaneously.", NULL },
        { "grep WARN sensors/sensor_data.txt | tee /tmp/warnings.txt", NULL },
        NULL,
        "tee lets you log and watch at the same time.",
        10, 0, 1
    },
    {
        NULL,
        { "The radiation sensors logged one anomalous spike — a reading far outside normal range.",
          "It is marked ANOMALY in sensors/radiation_log.txt.",
          "The exact timestamp of that event is needed to reconstruct the incident timeline.",
          "Report the timestamp:  check <HH:MM:SS>", NULL },
        { "03:47:12", NULL },
        NULL,
        NULL,
        50, 1, 0
    },
};
