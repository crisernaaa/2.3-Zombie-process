#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <errno.h>
#include <string.h>

#define LOGFILE "/tmp/daemon.log"
#define WORKER_INTERVAL 5 // seconds

static volatile sig_atomic_t running = 1;

/* ---------------------------------------------------------
 * Helper: log message to /tmp/daemon.log with timestamp
 * --------------------------------------------------------- */
void log_message(const char *msg) {
    FILE *fp = fopen(LOGFILE, "a");
    if (!fp) return;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    fprintf(fp, "[%02d:%02d:%02d] %s\n",
            t->tm_hour, t->tm_min, t->tm_sec, msg);
    fclose(fp);
}

/* ---------------------------------------------------------
 * SIGCHLD handler: reap dead workers (no zombies)
 * --------------------------------------------------------- */
void sigchld_handler(int sig) {
    int saved_errno = errno;
    pid_t pid;
    int status;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        char buf[128];
        snprintf(buf, sizeof(buf),
                 "Reaped worker PID %d (exit %d)",
                 pid, WIFEXITED(status) ? WEXITSTATUS(status) : -1);
        log_message(buf);
    }

    errno = saved_errno;
}

/* ---------------------------------------------------------
 * SIGTERM handler: stop daemon gracefully
 * --------------------------------------------------------- */
void sigterm_handler(int sig) {
    (void)sig;
    running = 0;
    log_message("Received SIGTERM, shutting down daemon...");
}

/* ---------------------------------------------------------
 * Daemonize process - become background daemon
 * --------------------------------------------------------- */
void daemonize(void) {
    pid_t pid;

    // 1️⃣ Fork and exit parent
    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    // 2️⃣ Create new session and detach from terminal
    if (setsid() < 0) exit(EXIT_FAILURE);

    // 3️⃣ Fork again to ensure we cannot reacquire a terminal
    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    // 4️⃣ Change working directory and file mask
    umask(0);
    chdir("/");

    // 5️⃣ Close standard file descriptors
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    // 6️⃣ Redirect stdio to /dev/null
    int fd = open("/dev/null", O_RDWR);
    if (fd != -1) {
        dup2(fd, STDIN_FILENO);
        dup2(fd, STDOUT_FILENO);
        dup2(fd, STDERR_FILENO);
        if (fd > 2) close(fd);
    }

    log_message("Daemon started successfully.");
}

/* ---------------------------------------------------------
 * Worker simulation: does some short "work"
 * --------------------------------------------------------- */
void worker_job(void) {
    srand(getpid());
    int work_time = rand() % 4 + 1; // 1–4 seconds
    sleep(work_time);
}

/* ---------------------------------------------------------
 * Spawn worker processes periodically
 * --------------------------------------------------------- */
void spawn_workers(void) {
    log_message("Starting worker spawner loop...");

    while (running) {
        pid_t pid = fork();

        if (pid == 0) {
            // --- Child process ---
            worker_job();
            _exit(EXIT_SUCCESS);
        } else if (pid > 0) {
            // --- Parent process ---
            char buf[128];
            snprintf(buf, sizeof(buf), "Spawned worker PID %d", pid);
            log_message(buf);
        } else {
            log_message("fork() failed while spawning worker!");
        }

        sleep(WORKER_INTERVAL);
    }

    log_message("Exiting worker spawner loop.");
}

/* ---------------------------------------------------------
 * Main daemon process
 * --------------------------------------------------------- */
int main(void) {
    // Setup signal handlers before daemonizing
    struct sigaction sa_chld;
    sa_chld.sa_handler = sigchld_handler;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa_chld, NULL);

    struct sigaction sa_term;
    sa_term.sa_handler = sigterm_handler;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = 0;
    sigaction(SIGTERM, &sa_term, NULL);

    // Turn into a daemon
    daemonize();

    // Start worker loop
    spawn_workers();

    log_message("Daemon exited cleanly.");
    return 0;
}


