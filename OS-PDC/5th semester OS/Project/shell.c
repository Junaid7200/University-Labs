#include <stdio.h>       // For standard I/O functions like printf(), fgets()
#include <stdlib.h>      // For exit(), EXIT_FAILURE, etc.
#include <string.h>      // For string manipulation functions like strtok(), strcmp()
#include <unistd.h>      // For Unix system calls like fork(), execvp()
#include <sys/types.h>   // For data types like pid_t (process IDs)
#include <sys/wait.h>    // For wait() to wait for the child process to finish
#include <dirent.h>  // For directory traversal functions (like opendir(), readdir(), and closedir()).
#include <string.h>  // For string manipulation functions like strncmp() and strlen().
#include <fcntl.h>  // For open() and file handling functions



#define BLACK "\033[30m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define RESET "\033[0m"


#define RESET "\033[0m"
#define BOLD "\033[1m"
#define ITALIC "\033[3m"
#define UNDERLINE "\033[4m"
#define STRIKETHROUGH "\033[9m"
#define BOLD_OFF "\033[22m"
#define ITALIC_OFF "\033[23m"
#define UNDERLINE_OFF "\033[24m"
#define STRIKETHROUGH_OFF "\033[29m"

#define BUFFER_SIZE 1024



// Modify the execute_command function to handle output redirection
void execute_command(char *args[]) {
    pid_t pid;
    int fd;
    int i = 0;

    // Check if there is output redirection
    while (args[i] != NULL) {
        if (strcmp(args[i], ">") == 0) {
            args[i] = NULL;  // Remove '>' from arguments
            fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);  // Open the file for writing
            if (fd < 0) {
                perror("open");
                return;
            }
            break;
        }
        i++;
    }

    pid = fork();  // Create a child process
    if (pid == 0) {
        // Handle output redirection
        if (fd != -1) {
            dup2(fd, STDOUT_FILENO);  // Redirect stdout to file
            close(fd);
        }

        // Child process: Execute the command
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);  // Exit child process
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // Parent process: Wait for the child to finish
        wait(NULL);
    }
}

int main() {
    char input[BUFFER_SIZE];   // Buffer to hold the user input (where we store the command the user gives)
    char *args[10];            // To hold the parsed command and arguments
    char *token;               // Pointer for tokenizing the input
    char cwd[BUFFER_SIZE];  // To hold the current working directory
    
    while (1) { // an infinite while loop to repeatedly prompt the user

        // Get the current working directory
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd() error");
        }
        // Print shell prompt
        printf(BOLD BLUE"my_shell:~"MAGENTA"%s" YELLOW ITALIC "(%s)> "GREEN, cwd, getenv("USER"));

        fgets(input, BUFFER_SIZE, stdin);  // fgets read a line of input including the \n character
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;    //strcspn is used to find the \n character here in the input array and remove it
        
        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        // Tokenize input into command and arguments
        int i = 0;
        token = strtok(input, " ");  // Split input according to blank space
        while (token != NULL) {     // we process the tokens we made, all of them
            args[i++] = token;  // put the tokens into the args array
            token = strtok(NULL, " "); 
        }
        args[i] = NULL;  // The last element should be NULL to indicate the end of the array


              // Handle 'cd' as a built-in command
        if (args[0] != NULL) {
            if (strcmp(args[0], "cd") == 0) {
                if (args[1] == NULL) {
                    fprintf(stderr, "cd: expected argument\n");
                } else {
                    if (chdir(args[1]) != 0) {
                        perror("cd");
                    }
                }
            } else {
                execute_command(args);  // Call the function to execute other commands
            }
        }
    }
    
    return 0;
}