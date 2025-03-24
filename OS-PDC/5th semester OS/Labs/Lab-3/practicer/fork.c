#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid = fork(); // fork is a system call that creates a new process. so there are two processes, one is started when we execute the C file, the other is manually created through fork
    
    if (pid < 0) {
        // Fork failed
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        printf("This is the child process with PID %d\n", getpid());
        // sleep(5);
        // printf("Sleeping\n");
    } else {
        // Parent process
        printf("This is the parent process with PID %d\n", getpid());
        // sleep(5);
        // printf("Sleeping\n");
    }
    // sleep(1000);
    // printf("big sleep\n");
    return 0;
}

// gcc <file name> // to compile a file
// ./a.out // for output file execution