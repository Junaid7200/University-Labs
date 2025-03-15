int execl(const char *path, const char *arg, ...)
#include <stdio.h>  // standard input and output library in C language
#include <stdlib.h> // another standard C library for memory management and process control
#include <unistd.h> // unix standard library, has the fork, excel commands etc
#include <sys/wait.h>   // for making processes wait and handling process termination, commands like wait() and waitpid()
#include <sys/types.h>  // this has the data types that are used in OS, like the pid_t data type

int main() {
pid_t pid = fork();
if (pid < 0) {
// Fork failed
perror("Fork failed");
exit(EXIT_FAILURE);
} else if (pid == 0) {
// Child process
printf("This is the child process with PID %d\n", getpid());
execl("/bin/ls", "ls", "-l", (char *)NULL);
// then
// execl("/bin/top", "top", (char *)NULL);
// If execl returns, it must have failed
perror("execl failed");
exit(EXIT_FAILURE);
} else {
// Parent process
printf("This is the parent process with PID %d\n", getpid());
wait(NULL); // Wait for child process to finish
}
wait(NULL);
return 0;
}
