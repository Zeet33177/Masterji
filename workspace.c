#include "aria.h"

char     workspace[512];
Progress prog;
int      cur_level = 0;

static void seed_file(const char *name, const char *txt) {
    int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) { write(fd, txt, strlen(txt)); close(fd); }
}

void setup_workspace(void) {
    const char *home = getenv("HOME");
    snprintf(workspace, sizeof(workspace), "%s/masterji_workspace", home);

    struct stat st;
    int is_new = !(stat(workspace, &st) == 0 && S_ISDIR(st.st_mode));
    if (!is_new) {
        chdir(workspace);
        char crew_check[600];
        snprintf(crew_check, sizeof(crew_check), "%s/crew", workspace);
        if (stat(crew_check, &st) == 0 && S_ISDIR(st.st_mode))
            return;
    } else {
        mkdir(workspace, 0755);
        chdir(workspace);
    }

    chdir(workspace);

    mkdir("crew",       0755);
    mkdir("sensors",    0755);
    mkdir("reports",    0755);
    mkdir("nav",        0755);
    mkdir("ship_data",  0755);
    chdir("ship_data");
    mkdir("nav",              0755);
    mkdir("comms",            0755);
    mkdir("life_support",     0755);
    mkdir("old_sensor_cache", 0755);
    chdir(workspace);

    seed_file("ship_map.txt",
        "\033[2m  ╔══════════════════════════════════════════════════════════════════╗\n"
        "  ║           HELIX-7  —  SHIP DIRECTORY MAP  (ARIA v1.0)           ║\n"
        "  ╚══════════════════════════════════════════════════════════════════╝\n"
        "\n"
        "               /_\\       /_\\       /_\\\n"
        "              /|||\\ [A] /|||\\ [B] /|||\\ [C]\n"
        "             |-|||-|   |-|||-|   |-|||-|\n"
        "         ____|_|||_|___|_|||_|___|_|||_|____[======]_______---___-===-----.\n"
        "  __   __//---|     |---|     |---|     |----~~~~~~~------~~~~~~---\\==/~~~\\ \\\n"
        ">>[()]=|OOO---<=\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m>-[|====|]-----[|====|]>  \033[0m\033[34mNASA\033[0m\033[2m[ ] | >\n"
        "  ~~   ~~\\\\---|_____|---|_____|---|_____|----_______------______---/==\\___/ /\n"
        "             |-|||-|   |-|||-|   |-|||-|\n"
        "              \\|||/     \\|||/     \\|||/\n"
        "               \\-/       \\-/       \\-/\033[0m\n"
        "\n"
        "  \033[2m[A]\033[0m Engineering pod    \033[2m[B]\033[0m Crew quarters    \033[2m[C]\033[0m Sensor array\n"
        "  \033[2m[>]\033[0m Bridge / cockpit    \033[2m[=]\033[0m Warp drive core  \033[2m[ ]\033[0m Airlock\n"
        "  \033[31mXX\033[0m \033[2m= damaged section (needs repair)\033[0m\n"
        "\n"
        "\033[2m  Tip: use  cd <dir>  to move,  pwd  to see where you are.\033[0m\n");

    seed_file("readme.txt",
        "=== A.R.I.A — Autonomous Repair Intelligence Assistant ===\n"
        "Ship: Helix-7 Deep Space Research Vessel\n"
        "Status: Emergency power only. Crew in cryo-sleep.\n"
        "Mission: Restore all systems. Navigate back to Earth.\n"
        "This terminal is your only interface. Learn to use it.\n"
        "Your survival depends on it.\n"
        "Note: Full supply inventory is stored in a hidden manifest file.\n"
        "\033[43m\033[30mNote: ARIA system metadata is stored in a hidden file called .aria_metadata\033[0m\n"
        "\033[43m\033[30m      It contains diagnostic info and system origin records.\033[0m\n");

    seed_file(".aria_metadata",
        "=== A.R.I.A SYSTEM METADATA ===\n"
        "Model       : ARIA-1 Autonomous Repair Intelligence\n"
        "Version     : 1.0.4-stable\n"
        "Ship        : Helix-7 Deep Space Research Vessel\n"
        "Boot sector : /sys/aria/core\n"
        "Creator     : Z33T\n"
        "Clearance   : DELTA-CLASS\n"
        "Status      : DEGRADED — running on emergency routines\n"
        "Last backup : 2157-03-13 21:44:02\n"
        "Note        : If you are reading this, ARIA is online. Trust the system.\n");

    seed_file(".ship_manifest",
        "=== HELIX-7 SUPPLY MANIFEST (HIDDEN COPY) ===\n"
        "oxygen_canisters: 14\n"
        "ration_packs: 88\n"
        "fuel_cells: 3\n"
        "med_kits: 7\n"
        "warp_crystals: 1 (damaged)\n");

    seed_file("aria_history.txt",
        "=== ARIA COMMAND HISTORY ===\n"
        "Commands ARIA has taught you so far:\n"
        "(none yet — complete lessons to unlock)\n");

    seed_file("TEST_aria_history.txt",
        "=== ARIA COMMAND HISTORY — FULL COURSE REFERENCE ===\n"
        "Commands taught across all 7 chapters:\n\n"
        "CHAPTER 1 — Navigation & Filesystem Basics\n"
        "  pwd              — print working directory (shows where you are)\n"
        "  ls               — list files in current directory\n"
        "  ls -a            — show hidden files (dot files like .aria_metadata)\n"
        "  ls -l            — long format: shows permissions, size, date\n"
        "  cat <file>       — print file contents to screen\n\n"
        "CHAPTER 2 — File Manipulation\n"
        "  rm <file>        — delete a file permanently (no trash bin)\n"
        "  mv <old> <new>   — rename or move a file\n"
        "  cd <dir>         — change into a directory\n"
        "  cd ..            — go up one directory level\n"
        "  mkdir <dir>      — create a new directory\n\n"
        "CHAPTER 3 — Log Analysis & grep\n"
        "  wc -l <file>     — count number of lines in a file\n"
        "  grep <pat> <file>       — search for lines matching a pattern\n"
        "  grep -i <pat> <file>    — case-insensitive search\n"
        "  grep -c <pat> <file>    — count matching lines instead of printing them\n\n"
        "CHAPTER 4 — Pipelines & Filters\n"
        "  grep -n <pat> <file>    — show line numbers with matches\n"
        "  sort <file>             — sort lines alphabetically\n"
        "  sort | uniq             — remove duplicate lines\n"
        "  diff <file1> <file2>    — show differences between two files\n"
        "  tee <file>              — write output to file AND print to screen\n"
        "  cmd1 | cmd2             — pipe: send output of cmd1 into cmd2\n\n"
        "CHAPTER 5 — Processes & Disk\n"
        "  ps -ef              — list all running processes\n"
        "  df -h               — show disk space usage (human readable)\n"
        "  du -sh <dir>        — show size of a directory\n"
        "  stat <file>         — detailed file metadata (size, permissions, timestamps)\n"
        "  cut -d' ' -f1 <file>— extract first column from a space-delimited file\n\n"
        "CHAPTER 6 — vi Editor\n"
        "  vi <file>   — open file in vi editor\n"
        "  i           — enter INSERT mode (start typing)\n"
        "  ESC         — return to NORMAL mode\n"
        "  :wq         — save and quit\n"
        "  :x          — save and quit (shorthand)\n"
        "  dd          — delete current line\n"
        "  /<pattern>  — search forward for pattern\n\n"
        "CHAPTER 7 — Advanced Pipelines\n"
        "  grep -i offline crew.txt | wc -l   — count offline crew members\n"
        "  paste <f1> <f2>                    — merge two files side by side\n"
        "  comm <(sort f1) <(sort f2)         — compare two sorted files\n"
        "  chmod +x <file>                    — make a file executable\n"
        "  sort f | uniq | wc -l              — count unique lines\n");

    seed_file("notes.txt", "");

    seed_file("cargo_log.txt",
        "ITEM              QTY   STATUS\n"
        "oxygen_canisters  14    OK\n"
        "ration_packs      88    OK\n"
        "fuel_cells         3    CRITICAL\n"
        "med_kits           7    OK\n"
        "warp_crystals      1    DAMAGED\n"
        "coolant_tanks      9    OK\n"
        "spare_parts       42    OK\n"
        "water_reserves    60L   OK\n"
        "emergency_suits    6    OK\n"
        "data_cores         5    2 CORRUPTED\n"
        "solar_panels       8    3 OFFLINE\n"
        "backup_comms       1    OFFLINE\n"
        "fire_suppression   4    OK\n"
        "tools_kit          1    OK\n"
        "nav_charts         1    DAMAGED\n"
        "cryo_pods         12    11 ACTIVE\n"
        "reactor_rods       4    1 CRACKED\n"
        "life_support_ai    1    DEGRADED\n"
        "hull_patches      20    OK\n"
        "black_box          1    RECORDING\n");

    seed_file("system.log",
        "[2157-03-14 00:01:02] INFO  Boot sequence initiated\n"
        "[2157-03-14 00:01:05] INFO  ARIA online\n"
        "[2157-03-14 00:01:09] INFO  Life support nominal\n"
        "[2157-03-14 00:02:11] WARN  Reactor rod 3 temperature elevated\n"
        "[2157-03-14 00:03:44] INFO  Navigation system loaded\n"
        "[2157-03-14 00:04:01] ERROR Core memory parity failure\n"
        "[2157-03-14 00:04:03] INFO  Retrying memory init\n"
        "[2157-03-14 00:05:17] WARN  Hull sensor array degraded\n"
        "[2157-03-14 00:06:30] INFO  Cryo monitoring active\n"
        "[2157-03-14 00:07:02] ERROR Navigation database checksum mismatch\n"
        "[2157-03-14 00:08:15] INFO  Emergency comms relay online\n"
        "[2157-03-14 00:09:44] WARN  Fuel cell 2 output low\n"
        "[2157-03-14 00:10:00] INFO  Sensor array partial restore\n"
        "[2157-03-14 00:11:11] ERROR Warp drive initialisation failed\n"
        "[2157-03-14 00:12:03] INFO  Switching to backup power\n"
        "[2157-03-14 00:13:50] WARN  O2 recycler at 34 percent capacity\n"
        "[2157-03-14 00:14:22] INFO  Manual override enabled\n"
        "[2157-03-14 00:15:00] INFO  Awaiting operator input\n");

    seed_file("alerts.txt",
        "ALERT: hull_temperature_high\n"
        "ALERT: o2_recycler_degraded\n"
        "ALERT: hull_temperature_high\n"
        "ALERT: reactor_rod_3_temp\n"
        "ALERT: hull_temperature_high\n"
        "ALERT: warp_drive_offline\n"
        "ALERT: o2_recycler_degraded\n"
        "ALERT: fuel_cell_2_low\n"
        "ALERT: reactor_rod_3_temp\n"
        "ALERT: hull_temperature_high\n"
        "ALERT: nav_database_error\n"
        "ALERT: warp_drive_offline\n"
        "ALERT: o2_recycler_degraded\n"
        "ALERT: fuel_cell_2_low\n"
        "ALERT: hull_temperature_high\n"
        "ALERT: reactor_rod_3_temp\n"
        "ALERT: nav_database_error\n"
        "ALERT: warp_drive_offline\n"
        "ALERT: o2_recycler_degraded\n"
        "ALERT: hull_temperature_high\n");

    seed_file("pre_warp.conf",
        "warp_drive=disabled\n"
        "nav_lock=false\n"
        "reactor_output=40\n"
        "shield_level=0\n"
        "cryo_pods=active\n"
        "life_support=nominal\n"
        "comms=standby\n"
        "autopilot=off\n"
        "dest_coords=EARTH_47.23N_12.11E\n"
        "clearance=NONE\n");

    seed_file("warp_ready.conf",
        "warp_drive=enabled\n"
        "nav_lock=true\n"
        "reactor_output=100\n"
        "shield_level=5\n"
        "cryo_pods=active\n"
        "life_support=nominal\n"
        "comms=standby\n"
        "autopilot=on\n"
        "dest_coords=EARTH_47.23N_12.11E\n"
        "clearance=DELTA-7-OMEGA\n");

    seed_file("warp_authorization.txt",
        "=== WARP AUTHORIZATION RECORD ===\n"
        "ISSUED_BY: Earth Command\n"
        "VESSEL: Helix-7\n"
        "CLEARANCE: DELTA-7-OMEGA\n"
        "VALID_UNTIL: 2157-12-31\n");

    chdir("crew");
    seed_file("crew_status.txt",
        "Chen_Wei         ONLINE\n"  "Yara_Okafor      OFFLINE\n"
        "Dmitri_Volkov    ONLINE\n"  "Priya_Nair       offline\n"
        "James_Obi        OFFLINE\n" "Leila_Haddad     ONLINE\n"
        "Tomas_Reyes      Offline\n" "Suki_Tanaka      OFFLINE\n"
        "Erik_Hansen      ONLINE\n"  "Amara_Diallo     offline\n"
        "Marco_Russo      OFFLINE\n" "Fatima_Al-Sayed  ONLINE\n"
        "Zhen_Liu         Offline\n" "Olga_Petrov      OFFLINE\n"
        "Kwame_Asante     ONLINE\n"  "Nia_Williams     offline\n"
        "Hiroshi_Kato     OFFLINE\n" "Sofia_Mendez     ONLINE\n"
        "Raj_Patel        Offline\n" "Aisha_Kamara     OFFLINE\n"
        "Viktor_Berg      ONLINE\n"  "Mei_Zhang        offline\n"
        "Carlos_Gomez     OFFLINE\n" "Ingrid_Larsen    ONLINE\n"
        "Bashir_Hassan    Offline\n" "Nadia_Ivanova    OFFLINE\n"
        "Tom_Okafor       ONLINE\n"  "Soo_Jin_Park     offline\n"
        "Andre_Dubois     OFFLINE\n" "Lena_Weber       ONLINE\n");

    seed_file("duty_roster.txt",
        "Chen_Wei         Bridge     Alpha\n"
        "Yara_Okafor      Cargo      Beta\n"
        "Dmitri_Volkov    Engineering Alpha\n"
        "Priya_Nair       Medical    Gamma\n"
        "James_Obi        Sensors    Beta\n"
        "Leila_Haddad     Navigation Alpha\n"
        "Tomas_Reyes      Security   Delta\n"
        "Suki_Tanaka      Medical    Gamma\n"
        "Erik_Hansen      Bridge     Alpha\n"
        "Amara_Diallo     Cargo      Beta\n");

    seed_file("access_log.txt",
        "2157-03-13 22:01 Chen_Wei      LOGIN  Bridge\n"
        "2157-03-13 22:15 Leila_Haddad  LOGIN  Navigation\n"
        "2157-03-13 22:30 Dmitri_Volkov LOGIN  Engineering\n"
        "2157-03-13 23:00 Yara_Okafor   LOGIN  Cargo\n"
        "2157-03-13 23:45 James_Obi     LOGIN  Sensors\n"
        "2157-03-14 00:01 ARIA          BOOT   System\n"
        "2157-03-14 00:04 ARIA          ERROR  Memory\n"
        "2157-03-14 00:11 ARIA          ERROR  Navigation\n");

    chdir(workspace);
    chdir("sensors");
    seed_file("sensor_data.txt",
        "# Helix-7 Sensor Array — Raw Dump\n"
        "# Format: timestamp sensor_id value unit\n"
        "# Generated: 2157-03-14 00:15:00\n"
        "00:01 HULL_TEMP  312 K\n"  "00:01 O2_LEVEL   20.9 pct\n"
        "00:01 PRESSURE   101.3 kPa\n"
        "# WARNING: hull_temperature_high threshold exceeded\n"
        "00:02 HULL_TEMP  318 K\n"  "00:02 O2_LEVEL   20.7 pct\n"
        "00:02 PRESSURE   101.1 kPa\n"
        "00:03 HULL_TEMP  315 K\n"
        "# WARN reactor_rod_3_temp\n"
        "00:03 REACTOR_T  940 K\n"  "00:03 O2_LEVEL   20.5 pct\n"
        "00:04 HULL_TEMP  316 K\n"  "00:04 REACTOR_T  945 K\n"
        "# INFO sensor calibration tick\n"
        "00:05 O2_LEVEL   20.3 pct\n" "00:05 HULL_TEMP  317 K\n"
        "00:05 PRESSURE   100.9 kPa\n" "00:06 REACTOR_T  950 K\n"
        "# WARN o2_recycler_degraded\n"
        "00:06 O2_LEVEL   19.8 pct\n" "00:07 HULL_TEMP  319 K\n"
        "00:07 O2_LEVEL   19.5 pct\n" "00:07 REACTOR_T  955 K\n"
        "00:08 PRESSURE   100.7 kPa\n"
        "# INFO data flush\n"
        "00:08 HULL_TEMP  320 K\n"  "00:09 O2_LEVEL   19.2 pct\n"
        "00:09 REACTOR_T  960 K\n"  "00:10 HULL_TEMP  321 K\n"
        "# WARNING: warp_drive_offline\n"
        "00:10 O2_LEVEL   18.9 pct\n" "00:11 REACTOR_T  965 K\n"
        "00:11 HULL_TEMP  322 K\n"  "00:12 O2_LEVEL   18.6 pct\n"
        "00:12 PRESSURE   100.4 kPa\n"
        "# INFO end of snapshot\n"
        "00:13 REACTOR_T  970 K\n"  "00:13 HULL_TEMP  323 K\n"
        "00:14 O2_LEVEL   18.3 pct\n" "00:14 REACTOR_T  975 K\n"
        "00:15 HULL_TEMP  324 K\n");

    {
        int fd = open("radiation_log.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0) {
            char line[64];
            for (int h = 0; h < 4; h++)
                for (int m = 0; m < 60; m++) {
                    snprintf(line, sizeof(line), "%02d:%02d:00 RAD NORMAL 0.12 mSv\n", h, m);
                    write(fd, line, strlen(line));
                }
            const char *anomaly = "03:47:12 RAD ANOMALY 8.74 mSv\n";
            write(fd, anomaly, strlen(anomaly));
            for (int m = 48; m < 60; m++) {
                snprintf(line, sizeof(line), "03:%02d:00 RAD NORMAL 0.12 mSv\n", m);
                write(fd, line, strlen(line));
            }
            close(fd);
        }
    }

    chdir(workspace);
    chdir("reports");
    seed_file("report_mission_001.dat", "Mission 001: Earth-Mars transit. Status: COMPLETE.\n");
    seed_file("report_mission_002.dat", "Mission 002: Asteroid survey. Status: COMPLETE.\n");
    seed_file("report_corrupted_3f7a.dat", "Mission 3f7a: Deep space probe. Status: DATA CORRUPTED.\n");
    seed_file("report_mission_004.dat", "Mission 004: Helix-7 launch. Status: IN PROGRESS.\n");

    chdir(workspace);
    chdir("ship_data/old_sensor_cache");
    for (int i = 1; i <= 12; i++) {
        char fname[32];
        snprintf(fname, sizeof(fname), "cache_%03d.bin", i);
        int fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0) {
            char buf[1024];
            memset(buf, 0x55, sizeof(buf));
            for (int b = 0; b < 50; b++) write(fd, buf, sizeof(buf));
            close(fd);
        }
    }

    chdir(workspace);
    chdir("nav");
    seed_file("nav_coords.txt",
        "=== HELIX-7 NAVIGATION COORDINATES ===\n"
        "CURRENT_POS: 47.23N 182.44E (Deep Space Sector 9)\n"
        "DEST_PLANET: Erth\n"
        "DEST_COORDS: 47.23N 12.11E\n"
        "WARP_FACTOR: 7.2\n"
        "ETA: 14 days\n");

    seed_file("warp_table.txt",
        "=== WARP DESTINATION TABLE ===\n"
        "MARS_COORD:    4.56N 137.44E\n"
        "LUNA_COORD:    0.67N 23.47E\n"
        "EARTH_COORD:   XXXXX\n"
        "JUPITER_COORD: 11.36N 209.12E\n"
        "HOME_BASE:     47.23N 12.11E\n");

    chdir(workspace);
}

static const struct { int level; int lesson; const char *entry; } history_entries[] = {
    { 0, 0, "  pwd          — print working directory\n" },
    { 0, 1, "  ls           — list directory contents\n"
            "    ls -a       — show hidden files (dot files)\n"
            "    ls -l       — long format with permissions and sizes\n" },
    { 0, 2, "  cat <file>   — print file contents to screen\n" },
    { -1, -1, NULL }
};

void update_history(int level, int lesson) {
    char path[600];
    snprintf(path, sizeof(path), "%s/masterji_workspace/aria_history.txt", getenv("HOME"));

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return;

    const char *header =
        "=== ARIA COMMAND HISTORY ===\n"
        "Commands ARIA has taught you so far:\n\n";
    write(fd, header, strlen(header));

    int wrote_any = 0;
    for (int i = 0; history_entries[i].entry; i++) {
        int el = history_entries[i].level;
        int es = history_entries[i].lesson;
        if (el < level || (el == level && es <= lesson)) {
            write(fd, history_entries[i].entry, strlen(history_entries[i].entry));
            wrote_any = 1;
        }
    }
    if (!wrote_any) {
        const char *none = "(none yet — complete lessons to unlock)\n";
        write(fd, none, strlen(none));
    }
    close(fd);
}

#define VIRUS_ART \
    "\033[31m⠀⠀⠀⠀⠀⣀⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⣰⡾⠛⠛⠉⠻⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⢀⣿⠀⠀⠀⠀⠀⠈⠻⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠸⣧⡀⠀⠀⠀⠀⠀⠀⠈⠻⣦⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠈⠻⣦⡀⠀⠀⠀⠀⠀⢸⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠈⠻⣦⣀⣀⣀⣠⣾⠷⣦⣄⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣠⣤⡤⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠈⠛⠉⠉⠙⣷⣴⠟⠛⣷⣄⠀⠀⠀⠀⢿⡟⠛⠉⠉⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠻⣦⡾⠋⢙⣷⣄⠀⠀⢸⡇⠀⢠⡶⣶⣦⣤⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠻⣶⡟⠉⣹⣷⣄⠘⣿⢀⣿⠁⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠻⣿⡏⢀⣿⢷⣿⣾⠃⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠻⣿⣁⣴⠟⣿⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠻⣿⡿⠷⢶⣾⣿⣷⣴⠟⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣨⣿⣾⠛⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⠀⠀⠙⣷⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀\n" \
    "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠛⠀⠀⠀⠈⠛⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀\n\033[0m"

void seed_ch2_workspace(void) {
    chdir(workspace);

    seed_file("virus.txt", VIRUS_ART);
    seed_file("dummy.txt", "This file is a placeholder. It serves no purpose yet.\n");

    /* update ship_map with XX labels */
    seed_file("ship_map.txt",
        "\033[2m               /_\\       /_\\       /_\\\n"
        "              /|||\\     /|||\\     /|||\\\n"
        "             |-|||-|   |-|||-|   |-|||-|\n"
        "         ____|_|||_|___|_|||_|___|_|||_|____[======]_______---___-===-----.\n"
        "  __   __//---| \033[0m\033[31mXX3\033[0m\033[2m |---| \033[0m\033[31mXX2\033[0m\033[2m |---| \033[0m\033[31mXX1\033[0m\033[2m |----~~~~~~~------~~~~~~---\\==/~~~\\ \\\n"
        ">>[()]=|OOO---<=\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m>-[|====|]-----[|====|]>  \033[0m\033[34mNASA\033[0m\033[2m[ ] | >\n"
        "  ~~   ~~\\\\---|_____|---|_____|---|_____|----_______------______---/==\\___/ /\n"
        "             |-|||-|   |-|||-|   |-|||-|\n"
        "              \\|||/     \\|||/     \\|||/\n"
        "               \\-/       \\-/       \\-/\033[0m\n"
        "\n"
        "\033[31m  [ CRITICAL ALERTS ]\033[0m\n"
        "\033[2m  XX1 = Admin Subsystem\n"
        "  XX2 = Navigation Array\n"
        "  XX3 = Life Support\033[0m\n");

    /* admin directory with puzzle files */
    struct stat st;
    if (!(stat("admin", &st) == 0 && S_ISDIR(st.st_mode)))
        mkdir("admin", 0755);
    chdir("admin");
    seed_file("virus1.txt", VIRUS_ART);
    seed_file("virus2.txt",
        "=== ADMIN OVERRIDE CODES ===\n"
        "STATUS: SAFE\n"
        "AUTH_KEY: DELTA-ADMIN-7\n"
        "SECTOR: XX1 — Admin Subsystem\n"
        "NOTE: This file contains legitimate admin credentials.\n");
    chdir(workspace);
}

void seed_ch3_workspace(void) {
    chdir(workspace);

    /* ship map: XX1 fixed (green), XX3 still red */
    seed_file("ship_map.txt",
        "\033[2m               /_\\       /_\\       /_\\\n"
        "              /|||\\     /|||\\     /|||\\\n"
        "             |-|||-|   |-|||-|   |-|||-|\n"
        "         ____|_|||_|___|_|||_|___|_|||_|____[======]_______---___-===-----.\n"
        "  __   __//---| \033[0m\033[31mXX3\033[0m\033[2m |---| \033[0m\033[31mXX2\033[0m\033[2m |---| \033[0m\033[32mOK1\033[0m\033[2m |----~~~~~~~------~~~~~~---\\==/~~~\\ \\\n"
        ">>[()]=|OOO---<=\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m===\033[0m\033[31mXX\033[0m\033[2m>-[|====|]-----[|====|]>  \033[0m\033[34mNASA\033[0m\033[2m[ ] | >\n"
        "  ~~   ~~\\\\---|_____|---|_____|---|_____|----_______------______---/==\\___/ /\n"
        "             |-|||-|   |-|||-|   |-|||-|\n"
        "              \\|||/     \\|||/     \\|||/\n"
        "               \\-/       \\-/       \\-/\033[0m\n"
        "\n"
        "\033[31m  [ CRITICAL ALERTS ]\033[0m\n"
        "\033[32m  OK1 = Admin Subsystem  — RESTORED\033[0m\n"
        "\033[2m  XX2 = Navigation Array\033[0m\n"
        "\033[31m  XX3 = Life Support     — CRITICAL\033[0m\n");

    /* cryo_status.log in ship_data/life_support/ */
    chdir("ship_data/life_support");
    {
        /* problem statement the user must read themselves */
        seed_file("problem.txt",
            "=== LIFE SUPPORT EMERGENCY — AUTOMATED TRIAGE REPORT ===\n"
            "\n"
            "SYSTEM    : Cryo-pod power distribution grid\n"
            "STATUS    : CRITICAL\n"
            "LOGGED    : 2157-03-14 00:15:00\n"
            "\n"
            "DESCRIPTION:\n"
            "  The power surge corrupted the cryo status log formatting.\n"
            "  Pod failure markers appear as ERROR, Error, or error inconsistently.\n"
            "  Standard grep will miss entries. Case-insensitive search required.\n"
            "\n"
            "TASK:\n"
            "  1. Determine the total number of failing pods in cryo_status.log\n"
            "     (all lines containing 'error' in any capitalisation)\n"
            "  2. Transmit that count to the power relay: route_power <number>\n"
            "\n"
            "WARNING: Do not use cat on cryo_status.log — file exceeds 10,000 lines.\n");
        int fd = open("cryo_status.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0) {
            char line[64];
            for (int i = 1; i <= 10000; i++) {
                snprintf(line, sizeof(line), "[%05d] POD-%04d STATUS OK\n", i, i);
                write(fd, line, strlen(line));
            }
            const char *fails[] = {
                "[10001] POD-0042 STATUS ERROR cryo_temp_high\n",
                "[10002] POD-0117 STATUS error cryo_temp_high\n",
                "[10003] POD-0203 STATUS Error cryo_power_loss\n",
                "[10004] POD-0298 STATUS ERROR cryo_power_loss\n",
                "[10005] POD-0341 STATUS error cryo_temp_high\n",
                "[10006] POD-0456 STATUS Error cryo_seal_breach\n",
                "[10007] POD-0512 STATUS ERROR cryo_seal_breach\n",
                "[10008] POD-0601 STATUS error cryo_power_loss\n",
                "[10009] POD-0734 STATUS Error cryo_temp_high\n",
                "[10010] POD-0821 STATUS ERROR cryo_power_loss\n",
                "[10011] POD-0905 STATUS error cryo_temp_high\n",
                "[10012] POD-1003 STATUS Error cryo_seal_breach\n",
                "[10013] POD-1087 STATUS ERROR cryo_power_loss\n",
                "[10014] POD-1142 STATUS error cryo_temp_high\n",
            };
            for (int i = 0; i < 14; i++)
                write(fd, fails[i], strlen(fails[i]));
            close(fd);
        }
    }
    chdir(workspace);
}
