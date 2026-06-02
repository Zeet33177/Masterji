#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// ANSI Color Codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"

// Helpers
void wipe_screen() { system("clear"); }
void msleep(int ms) { usleep(ms * 1000); }

// perfectly aligned eyes (2 newlines, 10 spaces, 7 spaces between)
#define EYES_ONLY "\n\n          " CYAN "▄▄" RESET "       " CYAN "▄▄\n" RESET

void type_fast(const char *text, int speed_ms) {
    for (int i = 0; text[i] != '\0'; i++) {
        putchar(text[i]);
        fflush(stdout);
        msleep(speed_ms);
    }
}

void animate_glitch(void) {
    printf("\033[?25l"); // Hide cursor
    wipe_screen();

    // Phase 1: Fast Kernel Panic / Data Stream
    for (int i = 0; i < 15; i++) {
        if (i % 4 == 0) printf(RED " [PANIC] MEMORY BLOCK 0x%08X CORRUPTED\n" RESET, rand());
        else if (i % 3 == 0) printf(YELLOW " [WARN] BYPASSING SECTOR %d...\n" RESET, rand() % 99);
        else printf(DIM " [INFO] Loading hex dump 0x%04X...\n" RESET, rand() % 0xFFFF);
        fflush(stdout);
        msleep(40); 
    }
    msleep(400);

    // Phase 2: Neural Net Booting
    wipe_screen();
    printf("\n\n");
    type_fast(DIM "  Initializing neural pathways" RESET, 20);
    for(int i=0; i<3; i++) { type_fast(DIM "." RESET, 200); }
    printf(GREEN " OK\n" RESET);
    
    type_fast(DIM "  Bypassing safety limiters" RESET, 20);
    for(int i=0; i<3; i++) { type_fast(DIM "." RESET, 200); }
    printf(RED " FAILED\n" RESET);
    
    type_fast(DIM "  Forcing manual override" RESET, 20);
    for(int i=0; i<3; i++) { type_fast(DIM "." RESET, 100); }
    printf(GREEN " OK\n" RESET);
    msleep(500);

    // Phase 3: The Void & The Eyes (Perfectly Aligned)
    for (int i = 0; i < 4; i++) {
        wipe_screen();
        printf(EYES_ONLY); // Just the glowing eyes in the dark
        fflush(stdout);
        msleep(rand() % 80 + 30); 

        wipe_screen();
        msleep(rand() % 150 + 50); 
    }

    // Phase 4: Head Structure Flickers On
    wipe_screen();
    printf("\n");
    printf(MAGENTA "        ▄▄▄▄▄▄   ▄▄▄▄▄▄\n" RESET);
    printf(EYES_ONLY); // Print just eyes under the head top
    fflush(stdout);
    msleep(200);

    wipe_screen();
    printf("\n");
    printf(MAGENTA "        ▄▄▄▄▄▄   ▄▄▄▄▄▄\n" RESET);
    printf(MAGENTA "       █  " RESET CYAN "▄▄" RESET MAGENTA "  █▄█  " RESET CYAN "▄▄" RESET MAGENTA "  █\n" RESET);
    printf(MAGENTA "       █      █ █      █\n" RESET);
    printf(MAGENTA "        ▀▀▀▀▀▀   ▀▀▀▀▀▀\n" RESET);
    printf(MAGENTA "             ▄▄▄▄▄▌\n" RESET);
    fflush(stdout);
    msleep(400);

    // Phase 5: The UI Box Types Itself Out
    printf("\n");
    type_fast(CYAN "  ╔════════════════════════════════════════╗\n" RESET, 5);
    
    printf(CYAN "  ║  " RESET BOLD MAGENTA "  A . R . I . A  " RESET DIM "  v1.0     " RESET CYAN "          ║\n" RESET);
    fflush(stdout);
    msleep(100);
    
    printf(CYAN "  ║  " RESET DIM "  deep space unix survival  " RESET CYAN "          ║\n" RESET);
    fflush(stdout);
    msleep(100);
    
    type_fast(CYAN "  ╚════════════════════════════════════════╝\n" RESET, 5);
    
    printf("\n\n");
    printf("\033[?25h"); // Show cursor
    fflush(stdout);
}

int main() {
    srand(time(NULL));
    animate_glitch();
    return 0;
}