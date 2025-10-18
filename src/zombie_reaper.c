#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <time.h>
#include <errno.h>

/**
 * Reaps all child processes explicitly
 */
void reap_explicit(void);

/**
 * Sets up SIGCHLD handler to auto-reap
 */
void setup_auto_reaper(void);
void sigchld_handler(int sig);

/**
 * Uses signal(SIGCHLD, SIG_IGN) for automatic reaping
 */
void setup_ignore_reaper(void);

// ==========================================================
// Strategy 1: Explicit wait (manual reaping)
// ==========================================================
void reap_explicit(void) {
    int status;
    pid_t pid;

    printf("[Strategy 1] Explicit wait: Reaping all children...\n");

    // Wait for all children until none left
    while ((pid = waitpid(-1, &status, 0)) > 0) {
        if (WIFEXITED(status)) {
            printf("Reaped child PID %d (exit code %d)\n", pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Reaped child PID %d (killed by signal %d)\n", pid, WTERMSIG(status));
        }
    }

    printf("[Strategy 1] All children reaped.\n");
}

// ==========================================================
// Strategy 2: SIGCHLD handler
// ==========================================================

void sigchld_handler(int sig) {
    int saved_errno = errno; // preserve errno
    int status;
    pid_t pid;

    // Reap all dead children
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("[SIGCHLD handler] Reaped PID %d (exit %d)\n", pid, WEXITSTATUS(status));
        }
    }

    errno = saved_errno; // restore errno
}

void setup_auto_reaper(void) {
    printf("[Strategy 2] Setting up SIGCHLD handler (auto reaper)...\n");

    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;

    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}

// ==========================================================
// Strategy 3: Ignore SIGCHLD
// ==========================================================

void setup_ignore_reaper(void) {
    printf("[Strategy 3] Ignoring SIGCHLD (auto-reap by kernel)...\n");

    // When SIGCHLD is ignored, kernel automatically reaps children.
    if (signal(SIGCHLD, SIG_IGN) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }
}

// ==========================================================
// Test program (as given in the assignment)
// ==========================================================

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <strategy_number>\n", argv[0]);
        fprintf(stderr, "  1 = Explicit wait\n  2 = SIGCHLD handler\n  3 = Ignore SIGCHLD\n");
        return EXIT_FAILURE;
    }

    int strategy = atoi(argv[1]);
    srand(time(NULL));

    printf("Creating 10 child processes...\n");
    for (int i = 0; i < 10; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            // --- Child ---
            sleep(rand() % 3);
            exit(i);
        }
    }

    switch (strategy) {
        case 1:
            reap_explicit();
            break;
        case 2:
            setup_auto_reaper();
            break;
        case 3:
            setup_ignore_reaper();
            break;
        default:
            fprintf(stderr, "Invalid strategy: %d\n", strategy);
            return EXIT_FAILURE;
    }

    // Let children terminate and handler run
    sleep(5);

    printf("\n[Verification] Checking for zombies:\n");
    system("ps aux | grep Z | grep -v grep");

    printf("\nDone.\n");
    return EXIT_SUCCESS;
}
