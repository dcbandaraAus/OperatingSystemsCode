#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

#define ITERATIONS 10000

// Function to measure system call cost
void measure_syscall_cost() {
    fflush(stdout);
    struct timeval start, end;
    int i;
    gettimeofday(&start, NULL);
    for (i = 0; i < ITERATIONS; i++) {
        read(STDIN_FILENO, NULL, 0); // 0-byte read system call
    }
    gettimeofday(&end, NULL);
    
    double elapsed = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec);
    printf("System call cost: %.2f microseconds per call\n", elapsed / ITERATIONS);
}

// Function to measure context switch cost
void measure_context_switch_cost() {
    int pipe1[2], pipe2[2];
    pid_t pid;
    struct timeval start, end;

    // Create pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork process
    pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child process
        for (int i = 0; i < ITERATIONS; i++) {
            write(pipe1[1], "x", 1);
            read(pipe2[0], NULL, 1);
        }
        exit(0);
    } else { // Parent process
        gettimeofday(&start, NULL);
        for (int i = 0; i < ITERATIONS; i++) {
            read(pipe1[0], NULL, 1);
            write(pipe2[1], "x", 1);
        }
        gettimeofday(&end, NULL);
        wait(NULL); // Wait for child process to finish

        double elapsed = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec);
        printf("Context switch cost: %.2f microseconds per switch\n", elapsed / (ITERATIONS * 2));
    }
}

int main() {
    measure_syscall_cost();
    measure_context_switch_cost();
    return 0;
}
