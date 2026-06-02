#include "aria.h"

Level levels[] = {
    { "Emergency Boot",      "Navigation and filesystem basics",
      "Emergency power restored. I am ARIA, the ship intelligence. The Helix-7 is stranded in deep space. The crew is in cryo-sleep. This terminal is your only tool. I will show you the commands you need — then you will use them.",
      ch1_lessons, 4 },
    { "The Manifest",        "File inspection and manipulation",
      NULL,
      ch2_lessons, 8 },
    { "Life Support",        "Log analysis and grep",
      NULL,
      ch3_lessons, 3 },
    { "Sensor Array",        "Log analysis and pipelines",
      "The sensor array is flooding us with raw data — thousands of lines per minute. The readings are too large to read manually. I will show you how to pipe and filter them.",
      ch4_lessons, 6 },
    { "Life Support",        "Processes and disk diagnostics",
      "Life support is consuming power abnormally. O2 recyclers are at 34 percent. Something on this ship is draining us. I will show you how to inspect processes and disk usage.",
      ch5_lessons, 6 },
    { "Navigation Computer", "vi — repair the warp coordinates",
      "The navigation charts were partially overwritten by the power surge. The warp coordinates are in a plain text file. You must edit it by hand using vi — the only editor available.",
      ch6_lessons, 7 },
    { "Engage Warp",         "Advanced pipelines and final checks",
      "All systems are back online. One final diagnostic sweep before we jump. The warp drive is charged. Earth is 4.2 light years away. Do not fail now.",
      ch7_lessons, 6 },
};

int main(int argc, char *argv[]) {
    signal(SIGINT, handle_sigint);
    show_splash();

    if (argc < 2) {
        printf(DIM "\n  Usage:\n"
               "    masterji play     begin from lesson 1\n"
               "    masterji resume   continue from last save\n"
               "    masterji status   show your progress\n\n" RESET);
        return 0;
    }

    if (strcmp(argv[1], "quiz") == 0) {
        setup_workspace();
        if (!load_progress()) prog = (Progress){0, 0, 0};
        aria_quiz();
        return 0;
    }

    if (strcmp(argv[1], "ch3") == 0) {
        setup_workspace();
        prog = (Progress){0, 2, 0};
        save_progress();
        char flag[600];
        snprintf(flag, sizeof(flag), "%s/masterji_workspace/.ch3_seeded", getenv("HOME"));
        unlink(flag);
        run_level(2);
        return 0;
    }

    if (strcmp(argv[1], "ch2") == 0) {
        setup_workspace();
        prog = (Progress){0, 1, 0};
        save_progress();
        /* remove seed flag so ch2 always re-seeds fresh in debug mode */
        char flag[600];
        snprintf(flag, sizeof(flag), "%s/masterji_workspace/.ch2_seeded", getenv("HOME"));
        unlink(flag);
        run_level(1);
        return 0;
    }

    if (strcmp(argv[1], "play") == 0 || strcmp(argv[1], "start") == 0) {
        setup_workspace();
        prog = (Progress){0, 0, 0};
        save_progress();
        for (int i = 0; i < TOTAL_LEVELS; i++) {
            run_level(i);
            if (i < TOTAL_LEVELS - 1) {
                printf(DIM "  Press Enter to continue..." RESET);
                fflush(stdout);
                int c; while ((c = getchar()) != '\n' && c != EOF);
            }
        }
        show_ending(prog.xp);
        return 0;
    }

    if (strcmp(argv[1], "resume") == 0) {
        setup_workspace();
        if (!load_progress()) {
            printf(YELLOW "\n  No save found. Starting fresh.\n" RESET);
            prog = (Progress){0, 0, 0};
        } else {
            typewrite(CYAN, "Welcome back. Continue your lesson.");
            pause_ms(2000);
            show_status();
        }
        if (prog.level >= TOTAL_LEVELS) {
            printf(GREEN "  All levels already complete. XP: %d\n\n" RESET, prog.xp);
            return 0;
        }
        for (int i = prog.level; i < TOTAL_LEVELS; i++) {
            run_level(i);
            if (i < TOTAL_LEVELS - 1) {
                printf(DIM "  Press Enter to continue..." RESET);
                fflush(stdout);
                int c; while ((c = getchar()) != '\n' && c != EOF);
            }
        }
        show_ending(prog.xp);
        return 0;
    }

    if (strcmp(argv[1], "status") == 0) {
        if (!load_progress()) {
            printf(YELLOW "\n  No progress found. Run: masterji start\n\n" RESET);
            return 1;
        }
        show_status();
        return 0;
    }

    printf(RED "\n  Unknown command: %s\n" RESET
           DIM "  Try: masterji start | resume | status\n\n" RESET, argv[1]);
    return 1;
}
