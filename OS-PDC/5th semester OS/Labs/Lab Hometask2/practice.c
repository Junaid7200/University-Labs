#include <stdio.h> // Standard IO
#include <stdlib.h> // Standard library
#include <unistd.h> // For POSIX API (fork, exec, etc.)
#include <pthread.h> // For thread operations
#include <sys/wait.h> // for the wait command


#define RESET "\033[0m"
#define BOLD "\033[1m"
#define ITALIC "\033[3m"
#define UNDERLINE "\033[4m"
#define STRIKETHROUGH "\033[9m"
#define BOLD_OFF "\033[22m"
#define ITALIC_OFF "\033[23m"
#define UNDERLINE_OFF "\033[24m"
#define STRIKETHROUGH_OFF "\033[29m"


#define BLACK "\033[30m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define RESET "\033[0m"


// Function for thread execution
void* thread_func(void* arg) {
    printf("Thread is running, ID: %ld\n", pthread_self()); // Print thread ID
    return NULL;
}

int main() {
    pid_t pid; // Process ID
    pthread_t thread_id; // Thread ID

    // Create a process
    pid = fork(); // Forks a new process
    if (pid == 0) {
        // Child process
        printf("In child process, PID: %d\n", getpid()); // Print child process ID
        execlp("/bin/ls", "ls", NULL); // Execute a command (ls)
    } 
    else if (pid > 0) {
        // Parent process
        printf("In parent process, PID: %d\n", getpid()); // Print parent process ID
        wait(NULL); // Wait for child process to complete
    }
    else {
        // Fork failed
        printf("Fork failed!\n");
        exit(1);
    }

    // Create a thread
    pthread_create(&thread_id, NULL, thread_func, NULL); // Create a new thread
    pthread_join(thread_id, NULL); // Wait for thread to finish

    printf(RED ITALIC"Main program completed\n" RESET);
    return 0;
}