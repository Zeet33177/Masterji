#include "../aria.h"

static void restore_virus2(void) {
    int fd = open("virus2.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        const char *content =
            "=== ADMIN OVERRIDE CODES ===\n"
            "STATUS: SAFE\n"
            "AUTH_KEY: DELTA-ADMIN-7\n"
            "SECTOR: XX1 — Admin Subsystem\n"
            "NOTE: This file contains legitimate admin credentials.\n";
        write(fd, content, strlen(content));
        close(fd);
    }
}

static int only_virus2_remains(void) {
    return access("virus1.txt", F_OK) != 0
        && access("major.txt",  F_OK) != 0
        && access("virus2.txt", F_OK) == 0;
}

/* Admin puzzle: rm the two infected files, then mv the safe one to major.txt */
static void run_admin_puzzle(void) {
    /* failsafe on entry */
    if (access("virus2.txt", F_OK) != 0) {
        show_face();
        typewrite(MAGENTA, "The safe record was missing. Restoring from backup.");
        restore_virus2();
        pause_ms(600);
        printf("\n");
    }

    printf(DIM "  [free explore — read files, rm the infected ones, keep the SAFE one]\n\n" RESET);

    int rename_phase = 0;

    char input[512];
    while (1) {
        printf(BOLD "  aria > " RESET);
        fflush(stdout);
        if (!fgets(input, sizeof(input), stdin)) { save_progress(); exit(0); }
        input[strcspn(input, "\n")] = '\0';
        trim(input);
        if (input[0] == '\0') continue;

        /* failsafe: user tried to delete the safe file */
        if (strcmp(input, "rm virus2.txt") == 0) {
            execute_command(input);
            pause_ms(300);
            show_face();
            typewrite(MAGENTA, "Warning. That was the only safe file in this directory.");
            typewrite(MAGENTA, "Restoring it from the backup archive.");
            restore_virus2();
            pause_ms(500);
            printf("\n");
            continue;
        }

        execute_command(input);

        /* after every command, re-check if safe file got wiped somehow */
        if (access("virus2.txt", F_OK) != 0 && !rename_phase) {
            show_face();
            typewrite(MAGENTA, "The safe record was removed. Reinstating it now.");
            restore_virus2();
            pause_ms(500);
            printf("\n");
        }

        /* check if both infected files are gone — trigger rename phase */
        if (!rename_phase && only_virus2_remains()) {
            rename_phase = 1;
            printf("\n");
            show_face();
            typewrite(MAGENTA, "Both infected files are gone. This directory is clean.");
            pause_ms(600);
            typewrite(MAGENTA, "That safe file needs a permanent name. Rename it:");
            printf(DIM "  mv virus2.txt major.txt\n\n" RESET);
        }

        /* check if rename is done */
        if (rename_phase && access("major.txt", F_OK) == 0 && access("virus2.txt", F_OK) != 0) {
            printf("\n");
            printf(GREEN BOLD "  +30 XP\n" RESET);
            prog.xp += 30;
            pause_ms(500);
            show_face();
            typewrite(MAGENTA, "Admin record secured. XX1 sector restored.");
            printf(DIM "\n  [ press enter to continue ]" RESET);
            fflush(stdout);
            { int c; while ((c = getchar()) != '\n' && c != EOF); }
            return;
        }
    }
}

Lesson ch2_lessons[] = {
    /* Lesson 0: ls to spot the virus */
    {
        NULL,
        { "Something was uploaded during the power surge.",
          "Scan this directory to see what is here:  ls", NULL },
        { "ls", NULL },
        "ls",
        "ls lists the files in your current directory.",
        10, 0, 1
    },
    /* Lesson 1: cat virus.txt to see what it is */
    {
        "cp admin/virus1.txt virus.txt",
        { "There is an unknown file — virus.txt.",
          "Before we act, read it:  cat virus.txt", NULL },
        { "cat virus.txt", NULL },
        "cat virus.txt",
        "Always inspect a file before deleting it. Know what you are dealing with.",
        10, 0, 1
    },
    /* Lesson 2: delete virus.txt */
    {
        "cp admin/virus1.txt virus.txt",
        { "Now you have seen it. That file is corrupted beyond recovery.",
          "Remove it permanently:  rm virus.txt", NULL },
        { "rm virus.txt", NULL },
        "rm virus.txt",
        "rm deletes permanently. No trash bin. No undo.",
        10, 0, 1
    },
    /* Lesson 3: mv — rename a file */
    {
        NULL,
        { "Before we go deeper, learn one more tool.",
          "There is a file called dummy.txt here — rename it to useful.txt using mv.", NULL },
        { "mv dummy.txt useful.txt", NULL },
        "mv dummy.txt useful.txt",
        "mv renames a file in place. You will need this again soon.",
        10, 0, 1
    },
    /* Lesson 4: cat ship_map.txt — see remaining damage */
    {
        NULL,
        { "Good. Now let us assess the full damage to the ship.",
          "Pull up the layout:  cat ship_map.txt", NULL },
        { "cat ship_map.txt", NULL },
        "cat ship_map.txt",
        "Every XX on that map is a compromised sector. We will fix them one by one.",
        10, 0, 1
    },
    /* Lesson 4: cd admin — enter the first damaged sector */
    {
        NULL,
        { "You can see sector XX1 — the Admin Subsystem — is still flagged.",
          "That is where the infected files are hiding.",
          "Move in:  cd admin", NULL },
        { "cd admin", NULL },
        "cd admin",
        "cd changes your working directory. Use pwd to confirm where you are.",
        10, 0, 1
    },
    /* Lesson 5: admin puzzle with custom_fn */
    {
        NULL,
        { "Three files are inside this directory. Two are infected.",
          "One is legitimate — its STATUS field reads SAFE.",
          "Read each file. Delete the two infected ones. Leave the safe one.",
          NULL },
        { "DELTA-ADMIN-7", NULL },
        NULL,
        NULL,
        30, 0, 0,
        run_admin_puzzle
    },
    /* Lesson 7: cd .. — plain demo, returns to workspace root */
    {
        NULL,
        { "Admin sector is clean. Navigate back to the ship root:  cd ..", NULL },
        { "cd ..", NULL },
        "cd ..",
        "cd .. moves up one directory level. Always know where you are.",
        10, 0, 1
    },
};
