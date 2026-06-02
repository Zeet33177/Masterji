#include "../aria.h"

/* free explore — user navigates to life_support, reads problem.txt, solves puzzle */
static void run_life_support_explore(void) {
    show_face();
    typewrite(MAGENTA, "The triage system flagged a critical failure in Life Support.");
    pause_ms(500);
    typewrite(MAGENTA, "I have stored the full problem report in a file inside that sector.");
    pause_ms(500);
    typewrite(MAGENTA, "Find it. Read it. Solve it.");
    printf("\n");
    printf(DIM "  [free explore — navigate the ship, find the problem file, solve it]\n\n" RESET);

    char input[512];
    while (1) {
        printf(BOLD "  aria > " RESET);
        fflush(stdout);
        if (!fgets(input, sizeof(input), stdin)) { save_progress(); exit(0); }
        input[strcspn(input, "\n")] = '\0';
        trim(input);
        if (input[0] == '\0') continue;

        if (strncmp(input, "route_power ", 12) == 0) {
            char *num = input + 12;
            while (*num == ' ') num++;
            if (strcmp(num, "14") == 0) {
                printf("\n");
                printf(GREEN BOLD "  +40 XP\n" RESET);
                prog.xp += 40;
                pause_ms(400);
                show_face();
                typewrite(MAGENTA, "Power routed. All 14 failing pods are back online.");
                pause_ms(600);
                typewrite(MAGENTA, "Cryo-pod integrity restored. The crew is safe.");
                pause_ms(600);
                typewrite(MAGENTA, "Check the ship map — XX3 should be green now.");
                printf("\n");
                /* update map and show it */
                chdir(workspace);
                seed_ch3_workspace();
                execute_command("cat ship_map.txt");
                printf("\n");
                printf(DIM "\n  [ press enter to continue ]" RESET);
                fflush(stdout);
                { int c; while ((c = getchar()) != '\n' && c != EOF); }
                return;
            } else {
                pause_ms(300);
                show_face();
                typewrite(MAGENTA, "That count does not match. Check the log again.");
                typewrite(MAGENTA, "Hint: grep -i -c error cryo_status.log");
                printf("\n");
            }
            continue;
        }

        execute_command(input);
    }
}

Lesson ch3_lessons[] = {
    /* Lesson 0: cat ship_map.txt — see XX1 now green */
    {
        NULL,
        { "Admin sector is restored. Let us confirm the current ship status.",
          "Check the map:  cat ship_map.txt", NULL },
        { "cat ship_map.txt", NULL },
        "cat ship_map.txt",
        "XX1 is green. But XX3 — Life Support — is still critical.",
        10, 0, 1
    },
    /* Lesson 1: wc -l demo — new tool before the puzzle */
    {
        NULL,
        { "Before we go in, you need one more tool.",
          "wc -l counts the number of lines in a file.",
          "Try it on the crew status file:  wc -l crew/crew_status.txt", NULL },
        { "wc -l crew/crew_status.txt", NULL },
        "wc -l crew/crew_status.txt",
        "wc -l is how you measure a file before deciding how to read it.",
        10, 0, 1
    },
    /* Lesson 2: free explore — find problem.txt, solve the cryo puzzle */
    {
        NULL,
        { NULL },
        { "14", NULL },
        NULL,
        NULL,
        40, 0, 0,
        run_life_support_explore
    },
};
