#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>

/**
 * Scans /proc filesystem for zombie processes
 * Returns: number of zombies found
 */
int find_zombies(int *zombie_pids, int max_zombies);

/**
 * Prints information about a zombie process
 */
void print_zombie_info(int pid);

// Helper: checks if a string is numeric (PID directories)
int is_number(const char *s) {
    for (int i = 0; s[i]; i++)
        if (!isdigit(s[i]))
            return 0;
    return 1;
}

// Helper: get formatted uptime string from system boot time
char *get_uptime_string(void) {
    static char buf[64];
    FILE *f = fopen("/proc/uptime", "r");
    if (!f) return "unknown";
    double uptime;
    fscanf(f, "%lf", &uptime);
    fclose(f);
    int h = ((int)uptime / 3600);
    int m = (((int)uptime % 3600) / 60);
    int s = ((int)uptime % 60);
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, s);
    return buf;
}

int find_zombies(int *zombie_pids, int max_zombies) {
    DIR *proc = opendir("/proc");
    if (!proc) {
        perror("opendir /proc failed");
        return -1;
    }

    struct dirent *entry;
    int count = 0;

    while ((entry = readdir(proc)) != NULL) {
        if (!is_number(entry->d_name))
            continue; // skip non-numeric entries

        char path[256];
        snprintf(path, sizeof(path), "/proc/%s/stat", entry->d_name);

        FILE *fp = fopen(path, "r");
        if (!fp)
            continue; // process might have exited

        int pid, ppid;
        char comm[64], state;

        // Fields from /proc/[pid]/stat:
        // pid (comm) state ppid ...
        if (fscanf(fp, "%d %63s %c %d", &pid, comm, &state, &ppid) != 4) {
            fclose(fp);
            continue;
        }
        fclose(fp);

        if (state == 'Z') {
            if (count < max_zombies)
                zombie_pids[count] = pid;
            count++;
        }
    }

    closedir(proc);
    return count;
}

void print_zombie_info(int pid) {
    char path[256], comm[64] = "unknown";
    int ppid = -1;
    char state = '?';

    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    FILE *fp = fopen(path, "r");
    if (!fp) {
        perror("fopen stat");
        return;
    }

    if (fscanf(fp, "%*d %63s %c %d", comm, &state, &ppid) != 3) {
        fclose(fp);
        return;
    }
    fclose(fp);

    // Remove parentheses around command name
    if (comm[0] == '(') {
        memmove(comm, comm + 1, strlen(comm)); // remove '('
        char *end = strchr(comm, ')');
        if (end) *end = '\0';
    }

    printf("%-8d %-8d %-15s %-6c %-8s\n", pid, ppid, comm, state, get_uptime_string());
}

int main(void) {
    const int MAX_ZOMBIES = 1024;
    int zombie_pids[MAX_ZOMBIES];

    int num = find_zombies(zombie_pids, MAX_ZOMBIES);
    if (num < 0) {
        fprintf(stderr, "Error scanning for zombies\n");
        return EXIT_FAILURE;
    }

    printf("=== Zombie Process Report ===\n");
    printf("Total Zombies: %d\n\n", num);
    printf("PID     PPID    Command         State   Time\n");
    printf("-----   -----   -------------   -----   --------\n");

    for (int i = 0; i < num && i < MAX_ZOMBIES; i++) {
        print_zombie_info(zombie_pids[i]);
    }

    if (num == 0)
        printf("No zombies found.\n");

    return EXIT_SUCCESS;
}
