#include "zombie.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

// Internal counters
static zombie_stats_t stats = {0};

// ----------------------------------------------------------
// SIGCHLD handler for auto-reaping
// ----------------------------------------------------------
static void sigchld_handler(int sig) {
    (void)sig;
    int saved_errno = errno;
    pid_t pid;
    int status;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        stats.zombies_reaped++;
        stats.zombies_active--;
    }

    errno = saved_errno;
}

// ----------------------------------------------------------
// Initialize zombie prevention (install SIGCHLD handler)
// ----------------------------------------------------------
void zombie_init(void) {
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    stats.zombies_created = 0;
    stats.zombies_reaped = 0;
    stats.zombies_active = 0;
}

// ----------------------------------------------------------
// Fork wrapper with automatic zombie tracking
// ----------------------------------------------------------
pid_t zombie_safe_fork(void) {
    pid_t pid = fork();

    if (pid == 0) {
        // Child: do nothing special
        return 0;
    } else if (pid > 0) {
        // Parent: track new child
        stats.zombies_created++;
        stats.zombies_active++;
        return pid;
    } else {
        perror("fork");
        return -1;
    }
}

// ----------------------------------------------------------
// Spawn command safely (no zombies)
// ----------------------------------------------------------
int zombie_safe_spawn(const char *command, char *args[]) {
    pid_t pid = zombie_safe_fork();
    if (pid == 0) {
        // Child
        execvp(command, args);
        perror("execvp");
        _exit(1);
    } else if (pid > 0) {
        // Parent continues
        return pid;
    }
    return -1;
}

// ----------------------------------------------------------
// Get zombie statistics snapshot
// ----------------------------------------------------------
void zombie_get_stats(zombie_stats_t *out) {
    if (out) {
        memcpy(out, &stats, sizeof(zombie_stats_t));
    }
}
