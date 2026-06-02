#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <termios.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/select.h>
#include <curl/curl.h>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define MAGENTA "\033[35m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define BLACK   "\033[90m"

typedef struct {
    const char *setup;
    const char *dialogue[8];
    const char *accepted[10];
    const char *hint;
    const char *tip;
    int         xp;
    int         free_explore;
    int         demo;
    void      (*custom_fn)(void);   /* optional: replaces normal lesson logic */
} Lesson;

typedef struct {
    const char *name;
    const char *tagline;
    const char *intro;
    Lesson     *lessons;
    int         count;
} Level;

typedef struct {
    int xp;
    int level;
    int lesson;
} Progress;

extern char     workspace[512];
extern Progress prog;
extern int      cur_level;

/* chapters */
extern Lesson ch1_lessons[];
extern Lesson ch2_lessons[];
extern Lesson ch3_lessons[];
extern Lesson ch4_lessons[];
extern Lesson ch5_lessons[];
extern Lesson ch6_lessons[];
extern Lesson ch7_lessons[];
extern Level  levels[];

#define TOTAL_LEVELS 3

/* workspace.c */
void setup_workspace(void);
void seed_ch2_workspace(void);
void seed_ch3_workspace(void);
void update_history(int level, int lesson);

/* ai.c */
void aria_hint(const char *bad_cmd, const char *lesson_goal);
void aria_quiz(void);

/* progress.c */
void save_progress(void);
int  load_progress(void);

/* ui.c */
void show_splash(void);
void show_face(void);
void typewrite(const char *color, const char *msg);
int  typewrite_skippable(const char *color, const char *msg);
void print_remaining_dialogue(const char *color, const char *dialogue[], int from);
void wait_enter(void);
void pause_ms(int ms);
void trim(char *s);
void print_xp_bar(int prev_xp, int xp);

/* engine.c */
void handle_sigint(int sig);
void run_setup(const char *cmd);
int  execute_command(const char *cmd);
int  check_answer(const char *input, const char *accepted[]);
void run_lesson(Lesson *l);
void run_level(int idx);
void show_status(void);
void show_ending(int xp);
