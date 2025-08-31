#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>

#define REQUESTS 1000000

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid;
    char buf = 'x';
    struct timeval start, end;

    // Create two pipes
    pipe(pipe1); // parent -> child
    pipe(pipe2); // child -> parent

    pid = fork();

    if (pid == 0) {
        // Child process
        for (int i = 0; i < REQUESTS; i++) {
            read(pipe1[0], &buf, 1);   // Read from parent
            write(pipe2[1], &buf, 1);  // Send response back
        }
    }
    else {
        // Parent process
        gettimeofday(&start, NULL);

        for (int i = 0; i < REQUESTS; i++) {
            write(pipe1[1], &buf, 1);  // Send request
            read(pipe2[0], &buf, 1);   // Wait for response
        }

        gettimeofday(&end, NULL);

        long seconds = end.tv_sec - start.tv_sec;
        long microseconds = end.tv_usec - start.tv_usec;
        double total_time = seconds + microseconds * 1e-6;

        printf("Total time for %d requests: %f seconds\n", REQUESTS, total_time);
    }

    return 0;
}
