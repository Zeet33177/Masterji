#include "aria.h"

void show_splash(void) {
    write(STDOUT_FILENO, "\033[2J\033[H", 7);
    printf("\n\n");

    /* big ASCII title */
    printf(BOLD MAGENTA "  ███╗   ███╗ █████╗ ███████╗████████╗███████╗██████╗      ██╗██╗\n" RESET);
    printf(BOLD MAGENTA "  ████╗ ████║██╔══██╗██╔════╝╚══██╔══╝██╔════╝██╔══██╗     ██║██║\n" RESET);
    printf(BOLD MAGENTA "  ██╔████╔██║███████║███████╗   ██║   █████╗  ██████╔╝     ██║██║\n" RESET);
    printf(BOLD MAGENTA "  ██║╚██╔╝██║██╔══██║╚════██║   ██║   ██╔══╝  ██╔══██╗██   ██║██║\n" RESET);
    printf(BOLD MAGENTA "  ██║ ╚═╝ ██║██║  ██║███████║   ██║   ███████╗██║  ██║╚█████╔╝██║\n" RESET);
    printf(BOLD MAGENTA "  ╚═╝     ╚═╝╚═╝  ╚═╝╚══════╝   ╚═╝   ╚══════╝╚═╝  ╚═╝ ╚════╝ ╚═╝\n" RESET);

    printf("\n");
    printf(DIM "                   powered by  " RESET CYAN "A . R . I . A" RESET DIM "  —  Autonomous Repair Intelligence Assistant\n" RESET);
    printf(CYAN "                          Learning Unix the fun way\n" RESET);
    printf("\n");
    printf(DIM "  ─────────────────────────────────────────────────────────────────────\n\n" RESET);

    /* quick reference */
    printf(DIM "  HOW TO PLAY\n\n" RESET);
    printf("  " YELLOW "Tab" RESET DIM "          skip to end of ARIA's dialogue\n" RESET);
    printf("  " YELLOW "masterji play" RESET DIM "    start from chapter 1\n" RESET);
    printf("  " YELLOW "masterji resume" RESET DIM "  continue from your last save\n" RESET);
    printf("  " YELLOW "masterji status" RESET DIM "  view your XP and progress\n" RESET);
    printf("  " YELLOW "check <answer>" RESET DIM "   submit your answer in a puzzle\n" RESET);
    printf("  " YELLOW "man <command>" RESET DIM "    read the Unix manual for any command\n" RESET);
    printf("  " YELLOW "Ctrl+C" RESET DIM "           save and exit at any time\n" RESET);

    printf("\n");
    printf(DIM "  ─────────────────────────────────────────────────────────────────────\n\n" RESET);
    printf(DIM "                      Press  " RESET BOLD "Enter" RESET DIM "  to begin...\n\n" RESET);

    fflush(stdout);
    { char buf[4]; if (!fgets(buf, sizeof(buf), stdin)) {} }

    write(STDOUT_FILENO, "\033[2J\033[H", 7);
}

void show_face(void) {
    write(STDOUT_FILENO, "\033[2J\033[H", 7);
    printf(MAGENTA "  ▄▄▄▄▄▄   ▄▄▄▄▄▄\n" RESET);
    printf(MAGENTA " █  " RESET CYAN "▄▄" RESET MAGENTA "  █▄█  " RESET CYAN "▄▄" RESET MAGENTA "  █\n" RESET);
    printf(MAGENTA " █      █ █      █\n" RESET);
    printf(MAGENTA "  ▀▀▀▀▀▀   ▀▀▀▀▀▀\n" RESET);
    printf(MAGENTA "       ▄▄▄▄▌\n" RESET);
    printf(DIM "  ─────────────────────────────\n\n" RESET);
    fflush(stdout);
}

void typewrite(const char *color, const char *msg) {
    printf("%s  ARIA: " RESET, color);
    struct termios orig, raw;
    tcgetattr(STDIN_FILENO, &orig);
    raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    for (int i = 0; msg[i]; i++) {
        putchar(msg[i]);
        fflush(stdout);
        fd_set fds;
        struct timeval tv = {0, 0};
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0) {
            char c;
            if (read(STDIN_FILENO, &c, 1) == 1 && c == '\t') {
                printf("%s", msg + i + 1);
                fflush(stdout);
                break;
            }
        }
        usleep(60000);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &orig);
    putchar('\n');
}

int typewrite_skippable(const char *color, const char *msg) {
    printf("%s  ARIA: " RESET, color);
    struct termios orig, raw;
    tcgetattr(STDIN_FILENO, &orig);
    raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    int skipped = 0;
    for (int i = 0; msg[i]; i++) {
        putchar(msg[i]);
        fflush(stdout);
        fd_set fds;
        struct timeval tv = {0, 0};
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0) {
            char c;
            if (read(STDIN_FILENO, &c, 1) == 1 && c == '\t') {
                printf("%s", msg + i + 1);
                fflush(stdout);
                skipped = 1;
                break;
            }
        }
        usleep(60000);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &orig);
    putchar('\n');
    return skipped;
}

void print_remaining_dialogue(const char *color, const char *dialogue[], int from) {
    for (int i = from; dialogue[i]; i++)
        printf("%s  ARIA: " RESET "%s\n", color, dialogue[i]);
}

void wait_enter(void) {
    printf(DIM "  ─────────────────────────── [enter to continue]\n" RESET);
    fflush(stdout);
    char buf[4];
    if (!fgets(buf, sizeof(buf), stdin)) { /* eof */ }
}

void pause_ms(int ms) {
    usleep(ms * 1000);
}

void trim(char *s) {
    int start = 0;
    while (s[start] == ' ' || s[start] == '\t') start++;
    if (start) memmove(s, s + start, strlen(s + start) + 1);
    int end = (int)strlen(s) - 1;
    while (end >= 0 && (s[end] == ' ' || s[end] == '\t')) s[end--] = '\0';
}

void print_xp_bar(int prev_xp, int xp) {
    int total = 0;
    for (int i = 0; i < TOTAL_LEVELS; i++)
        for (int j = 0; j < levels[i].count; j++)
            total += levels[i].lessons[j].xp;
    int prev_filled = (prev_xp * 20) / total;
    int filled      = (xp     * 20) / total;
    if (prev_filled > 20) prev_filled = 20;
    if (filled      > 20) filled      = 20;
    printf(DIM "  [" RESET);
    for (int i = 0; i < 20; i++) {
        if (i < prev_filled) {
            printf(GREEN "█" RESET);
        } else if (i < filled) {
            fflush(stdout);
            usleep(120000);
            printf(GREEN "█" RESET);
        } else {
            printf(DIM "░" RESET);
        }
    }
    printf(DIM "]  " RESET GREEN "%d" RESET DIM "/%d XP\n" RESET, xp, total);
}
