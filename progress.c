#include "aria.h"

void save_progress(void) {
    char path[600];
    snprintf(path, sizeof(path), "%s/.masterji_progress", getenv("HOME"));
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("save"); return; }
    char buf[64];
    int  n = snprintf(buf, sizeof(buf), "xp %d\nlevel %d\nlesson %d\n",
                      prog.xp, prog.level, prog.lesson);
    write(fd, buf, n);
    close(fd);
}

int load_progress(void) {
    char path[600];
    snprintf(path, sizeof(path), "%s/.masterji_progress", getenv("HOME"));
    int fd = open(path, O_RDONLY);
    if (fd < 0) return 0;
    char buf[128] = {0};
    int  n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return 0;
    sscanf(buf, "xp %d\nlevel %d\nlesson %d", &prog.xp, &prog.level, &prog.lesson);
    return 1;
}
