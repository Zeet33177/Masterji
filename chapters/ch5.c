#include "../aria.h"

Lesson ch5_lessons[] = {
    {
        NULL,
        { "ps -ef lists every running process on the system with full detail.", NULL },
        { "ps -ef | head -8", NULL },
        NULL,
        "ps -ef is your process map. pipe it to grep to find specific ones.",
        10, 0, 1
    },
    {
        NULL,
        { "df -h shows disk usage across all mounted filesystems.",
          "The -h flag makes sizes human-readable: KB, MB, GB.", NULL },
        { "df -h", NULL },
        NULL,
        "df tells you how much space you have left before things break.",
        10, 0, 1
    },
    {
        NULL,
        { "du -sh summarises disk usage of a directory or file.",
          "Combine with a glob to compare multiple targets at once.", NULL },
        { "du -sh ship_data/*", NULL },
        NULL,
        "du -sh * reveals which directories are eating your disk.",
        10, 0, 1
    },
    {
        NULL,
        { "stat gives complete file metadata: size, inode, permissions, all timestamps.", NULL },
        { "stat cargo_log.txt", NULL },
        NULL,
        "stat sees everything about a file that ls does not show.",
        10, 0, 1
    },
    {
        NULL,
        { "cut extracts specific columns from text.",
          "-d sets the delimiter, -f selects which field to keep.", NULL },
        { "cut -d' ' -f1 crew/crew_status.txt", NULL },
        NULL,
        "cut is the scalpel for structured text.",
        10, 0, 1
    },
    {
        NULL,
        { "One subdirectory inside ship_data/ is consuming most of our disk space.",
          "It contains cached sensor data from before the incident — thousands of stale files.",
          "We need to identify it before we can purge it.",
          "What is the name of the largest subdirectory inside ship_data/?  check <dirname>", NULL },
        { "old_sensor_cache", NULL },
        NULL,
        NULL,
        50, 1, 0
    },
};
