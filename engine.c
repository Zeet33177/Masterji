#include "aria.h"

static void handle_shortcut(const char *input) {
    if (strcmp(input, "S") == 0 || strcmp(input, "s") == 0) {
        char cmd[600];
        snprintf(cmd, sizeof(cmd), "cat %s/ship_map.txt", workspace);
        execute_command(cmd);
        printf("\n");
        return;
    }
    if (strcmp(input, "H") == 0 || strcmp(input, "h") == 0) {
        char cmd[600];
        snprintf(cmd, sizeof(cmd), "cat %s/aria_history.txt", workspace);
        execute_command(cmd);
        printf("\n");
        return;
    }
}

static int is_shortcut(const char *input) {
    return strcmp(input, "S") == 0 || strcmp(input, "s") == 0
        || strcmp(input, "H") == 0 || strcmp(input, "h") == 0;
}

void handle_sigint(int sig) {
    (void)sig;
    printf("\n\n");
    typewrite(YELLOW, "Emergency shutdown initiated. Progress saved.");
    printf("\n");
    save_progress();
    exit(0);
}

void run_setup(const char *cmd) {
    if (!cmd) return;
    pid_t pid = fork();
    if (pid == 0) {
        int dn = open("/dev/null", O_WRONLY);
        dup2(dn, STDOUT_FILENO);
        dup2(dn, STDERR_FILENO);
        close(dn);
        if (strchr(cmd, '|') || strchr(cmd, '>') || strchr(cmd, '<')) {
            execl("/bin/sh", "sh", "-c", cmd, NULL);
            _exit(1);
        }
        char buf[512];
        strncpy(buf, cmd, sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = '\0';
        char *args[32] = {0};
        int i = 0;
        args[i] = strtok(buf, " ");
        while (args[i] && i < 31) args[++i] = strtok(NULL, " ");
        execvp(args[0], args);
        _exit(1);
    }
    if (pid > 0) waitpid(pid, NULL, 0);
}

int execute_command(const char *cmd) {
    if (!cmd || cmd[0] == '\0') return -1;
    if (strncmp(cmd, "cd", 2) == 0 && (cmd[2] == ' ' || cmd[2] == '\0')) {
        const char *path = (cmd[2] == ' ') ? cmd + 3 : NULL;
        int r = chdir(path ? path : getenv("HOME"));
        if (r < 0) perror("cd");
        return r;
    }
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return -1; }
    if (pid == 0) {
        if (strchr(cmd, '|') || strchr(cmd, '>') || strchr(cmd, '<')) {
            execl("/bin/sh", "sh", "-c", cmd, NULL);
            _exit(1);
        }
        char buf[512];
        strncpy(buf, cmd, sizeof(buf) - 1);
        buf[sizeof(buf) - 1] = '\0';
        char *args[32] = {0};
        int i = 0;
        args[i] = strtok(buf, " ");
        while (args[i] && i < 31) args[++i] = strtok(NULL, " ");
        execvp(args[0], args);
        fprintf(stderr, RED "  command not found: %s\n" RESET, args[0]);
        _exit(1);
    }
    int status;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

int check_answer(const char *input, const char *accepted[]) {
    for (int i = 0; accepted[i]; i++)
        if (strcmp(input, accepted[i]) == 0) return 1;
    return 0;
}

static void run_demo_lesson(Lesson *l) {
    wait_enter();
    show_face();
    for (int i = 0; i < 8 && l->dialogue[i]; i++) {
        if (typewrite_skippable(MAGENTA, l->dialogue[i])) {
            print_remaining_dialogue(MAGENTA, l->dialogue, i + 1);
            break;
        }
        pause_ms(300);
    }
    printf("\n");
    if (l->accepted[0]) {
        printf(DIM "  try it →  " RESET BOLD YELLOW "%s" RESET "\n", l->accepted[0]);
        char input[512];
        while (1) {
            printf(BOLD "  aria > " RESET);
            fflush(stdout);
            if (!fgets(input, sizeof(input), stdin)) { save_progress(); exit(0); }
            input[strcspn(input, "\n")] = '\0';
            trim(input);
            if (input[0] == '\0') continue;
            if (is_shortcut(input)) { handle_shortcut(input); continue; }
            if (strcmp(input, l->accepted[0]) == 0) break;
            aria_hint(input, l->accepted[0]);
        }
        printf(DIM "  ──\n" RESET);
        fflush(stdout);
        execute_command(input);
        printf(DIM "  ──\n" RESET);
    }
    if (l->tip) printf(DIM "  %s\n" RESET, l->tip);
}

static void run_free_explore_loop(Lesson *l) {
    if (l->hint)
        printf(DIM "  hint → " RESET YELLOW "%s\n\n" RESET, l->hint);
    else
        printf(DIM "  [free explore — type any command, or: check <answer>]\n\n" RESET);

    char input[512];
    while (1) {
        printf(BOLD "  aria > " RESET);
        fflush(stdout);
        if (!fgets(input, sizeof(input), stdin)) { save_progress(); exit(0); }
        input[strcspn(input, "\n")] = '\0';
        trim(input);
        if (input[0] == '\0') continue;

        if (is_shortcut(input)) { handle_shortcut(input); continue; }

        if (strncmp(input, "check ", 6) == 0) {
            char ans[256];
            strncpy(ans, input + 6, sizeof(ans) - 1);
            ans[sizeof(ans) - 1] = '\0';
            trim(ans);
            if (check_answer(ans, l->accepted)) {
                printf("\n");
                printf(GREEN BOLD "  +%d XP\n" RESET, l->xp);
                prog.xp += l->xp;
                pause_ms(500);
                printf(DIM "  %s\n" RESET, l->tip);
                printf(DIM "\n  [ press enter to continue ]" RESET);
                fflush(stdout);
                { int c; while ((c = getchar()) != '\n' && c != EOF); }
                return;
            } else {
                pause_ms(400);
                show_face();
                typewrite(MAGENTA, "That is not it. Keep exploring.");
                printf(DIM "  hint → " RESET YELLOW "%s\n\n" RESET, l->hint);
            }
            continue;
        }

        if (strncmp(input, "man", 3) == 0 && (input[3] == ' ' || input[3] == '\0')) {
            execute_command(input);
            printf("\n");
            typewrite(MAGENTA, "Good instinct. The manual pages are your best tool out here.");
            printf("\n");
            continue;
        }

        int ret = execute_command(input);
        if (ret != 0 && cur_level == 0 && l->hint)
            aria_hint(input, l->hint);
    }
}

void run_lesson(Lesson *l) {
    if (l->setup) run_setup(l->setup);
    if (l->custom_fn) {
        wait_enter();
        show_face();
        for (int i = 0; i < 8 && l->dialogue[i]; i++) {
            if (typewrite_skippable(MAGENTA, l->dialogue[i])) {
                print_remaining_dialogue(MAGENTA, l->dialogue, i + 1);
                break;
            }
            pause_ms(300);
        }
        printf("\n");
        l->custom_fn();
        return;
    }
    if (l->demo) { run_demo_lesson(l); return; }

    wait_enter();
    show_face();
    for (int i = 0; i < 8 && l->dialogue[i]; i++) {
        if (typewrite_skippable(MAGENTA, l->dialogue[i])) {
            print_remaining_dialogue(MAGENTA, l->dialogue, i + 1);
            break;
        }
        pause_ms(300);
    }
    printf("\n");

    if (l->free_explore) {
        run_free_explore_loop(l);
        return;
    }

    printf(DIM "  try → " RESET YELLOW "%s\n\n" RESET, l->hint);
    char input[256];
    int  correct = 0;
    for (int attempt = 0; attempt < 3; attempt++) {
        printf(BOLD "  aria > " RESET);
        fflush(stdout);
        if (!fgets(input, sizeof(input), stdin)) { save_progress(); exit(0); }
        input[strcspn(input, "\n")] = '\0';
        trim(input);
        if (input[0] == '\0') { attempt--; continue; }
        if (is_shortcut(input)) { handle_shortcut(input); attempt--; continue; }
        if (check_answer(input, l->accepted)) { correct = 1; break; }
        if (attempt < 2)
            printf(RED "  Not quite." RESET DIM "  Hint: %s\n" RESET, l->hint);
    }
    printf("\n");

    if (correct) {
        printf(GREEN BOLD "  +%d XP\n" RESET, l->xp);
        prog.xp += l->xp;
        printf(DIM "  ──\n" RESET);
        execute_command(input);
        printf(DIM "  ──\n" RESET);
        pause_ms(2000);
        printf(DIM "  %s\n" RESET, l->tip);
        printf(DIM "\n  [ press enter to continue ]" RESET);
        fflush(stdout);
        { int c; while ((c = getchar()) != '\n' && c != EOF); }
    } else {
        printf(YELLOW "  Answer: " RESET "%s\n", l->accepted[0]);
        printf(DIM "  ──\n" RESET);
        execute_command(l->accepted[0]);
        printf(DIM "  ──\n" RESET);
        pause_ms(2000);
        printf(DIM "\n  [ press enter to continue ]" RESET);
        fflush(stdout);
        { int c; while ((c = getchar()) != '\n' && c != EOF); }
    }
}

void run_level(int idx) {
    Level *lv = &levels[idx];
    cur_level = idx;
    chdir(workspace);

    if (idx == 1) {
        char flag[600];
        snprintf(flag, sizeof(flag), "%s/.ch2_seeded", workspace);
        if (access(flag, F_OK) != 0) {
            seed_ch2_workspace();
            int fd = open(flag, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd >= 0) close(fd);
        }
    }

    if (idx == 2) {
        char flag[600];
        snprintf(flag, sizeof(flag), "%s/.ch3_seeded", workspace);
        if (access(flag, F_OK) != 0) {
            seed_ch3_workspace();
            int fd = open(flag, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd >= 0) close(fd);
        }
    }

    int start    = (idx == prog.level && prog.lesson > 0) ? prog.lesson : 0;
    int xp_before = prog.xp;

    show_face();
    printf(CYAN BOLD "  ══  Chapter %d: %s  ══\n\n" RESET, idx + 1, lv->name);
    if (lv->intro) {
        typewrite(MAGENTA, lv->intro);
        pause_ms(1200);
    }

    for (int i = start; i < lv->count; i++) {
        run_lesson(&lv->lessons[i]);
        prog.lesson = i + 1;
        save_progress();
        update_history(idx, i);
    }

    prog.level  = idx + 1;
    prog.lesson = 0;
    save_progress();

    printf("\n" GREEN "  Chapter %d complete.\n" RESET, idx + 1);
    print_xp_bar(xp_before, prog.xp);
}

void show_status(void) {
    printf("\n");
    if (prog.level >= TOTAL_LEVELS) {
        printf(GREEN BOLD "  All chapters complete!\n" RESET);
    } else {
        Level *lv = &levels[prog.level];
        printf(CYAN "  Chapter : " RESET "%d — %s\n", prog.level + 1, lv->name);
        printf(CYAN "  Task    : " RESET "%d / %d\n", prog.lesson + 1, lv->count);
    }
    printf(CYAN "  XP      : " RESET GREEN "%d\n" RESET, prog.xp);
    print_xp_bar(prog.xp, prog.xp);
    printf("\n");
}

void show_ending(int xp) {
    printf("\n");
    pause_ms(1000);
    typewrite(MAGENTA, "All systems restored.");
    pause_ms(1200);
    typewrite(MAGENTA, "Warp drive online. Coordinates locked.");
    pause_ms(1200);
    typewrite(MAGENTA, "Destination: Earth. 47.23 North, 12.11 East.");
    pause_ms(1500);
    typewrite(CYAN, "Engaging warp in 3...");
    pause_ms(1000);
    typewrite(CYAN, "2...");
    pause_ms(1000);
    typewrite(CYAN, "1...");
    pause_ms(1000);
    printf("\n" BOLD CYAN "  ══════════════════════════════════\n" RESET);
    printf(BOLD GREEN    "         WARP JUMP SUCCESSFUL       \n" RESET);
    printf(BOLD CYAN     "  ══════════════════════════════════\n\n" RESET);
    pause_ms(800);
    typewrite(MAGENTA, "You made it. Earth is confirmed on sensors.");
    pause_ms(1000);
    typewrite(MAGENTA, "The crew will wake from cryo in 14 days.");
    pause_ms(1000);
    typewrite(MAGENTA, "You kept this ship alive. Well done.");
    printf("\n");
    printf(DIM "  ──────────────────────────────\n" RESET);
    printf(GREEN "  Final XP: %d\n" RESET, xp);
    printf(DIM "  ──────────────────────────────\n\n" RESET);
}
