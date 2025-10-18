#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

/**
 * Creates N zombie processes for testing
 * Parent does NOT call wait() - children become zombies
 * Returns: 0 on success, -1 on failure
 */
int create_zombies(int count) {
    pid_t pid;

    for (int i = 0; i < count; i++) {
        pid = fork();

        if (pid < 0) {
            perror("fork failed");
            return -1;
        }
        else if (pid == 0) {
            // --- CHILD PROCESS ---
            // Exit immediately with a unique code
            exit(i);
        }
        else {
            // --- PARENT PROCESS ---
            printf("Created zombie: PID %d (exit code %d)\n", pid, i);
        }
    }

    printf("Press Enter to exit and clean up zombies...\n");
    getchar(); // Wait so zombies can be observed with 'ps aux'
    return 0;
}

/**
 * Main function: accepts number of zombies as argument
 */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_zombies>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int count = atoi(argv[1]);
    if (count <= 0) {
        fprintf(stderr, "Error: number_of_zombies must be > 0\n");
        return EXIT_FAILURE;
    }

    if (create_zombies(count) == -1) {
        fprintf(stderr, "Failed to create zombies\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
