#include <stdio.h>  // default library for c
#include <stdlib.h> // another default library for c
#include <unistd.h> // getting the system call commands like fork, which is a system call
#include <sys/wait.h>
#include <sys/types.h>



int main() {
pid_t pid = fork();

if (pid < 0) {
} 
else if (pid == 0) {
printf("The LS command is executed below so the file contents are shown there, and the Child process PID is: %d\n", getpid());
execl("/bin/ls", "ls", (char *)NULL);
perror("execl failed");
} 
else {
printf("Parent Process PID: %d\n", getpid());
wait(NULL); // making the parent process wait for the child process execution to be completed
}
return 0;
}
