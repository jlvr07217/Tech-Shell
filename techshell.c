// Name(s): Josh Ramachandran, Brent Hardesty
// Description: Project for CSC 222 - creating our own Unix Powershell
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h> // Required for open() and file constants

#define TechShell_BUFSIZE 100 // buffer size must be 100 otherwise the vm is gonna yell at you for some reason, even though it should be 1024. I have no idea why this is the case but it is what it is. If you change it to 1024, the vm will yell at you and say "Segmentation fault (core dumped)" when you try to run the shell. So just keep it at 100 and everything will work fine. I have no idea why this is the case but it is what it is.
#define MAX_ARGS 64


//////// Some function ideas: ////////////
// Note: Some code is reflected in main that represents these functions,
// but it is up to you to determine how you want to organize your code.

// define the shell command struct
struct shellCommand {
    char *args[MAX_ARGS]; // Array to hold the command and its arguments, null-terminated
    char *inputFilename; // Filename for input redirection (if < is present)
    char *outputFilename; // Filename for output redirection (if > is present)
    int inputRedirect;  // Flag: 1 if < is present
    int outputRedirect; // Flag: 1 if > is present
};

// function prototypes
void displayPrompt();
char* getInput();
struct shellCommand parseInput(char* input);
void executeCommand(struct shellCommand command);


/* 
    A function that causes the prompt to 
    display in the terminal
*/
void displayPrompt() {
    char cwd[TechShell_BUFSIZE]; // buffer to hold the current working directory
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s$ ", cwd); // display the prompt with the current working directory
    } else {
        perror("getcwd() error"); // error if getcwd fails
    }
}

/*
    A function that takes input from the user.
    It may return return the input to the calling statement or 
    store it at some memory location using a pointer.
*/ 
char* getInput() {
    char* input = malloc(100 *sizeof(char)); // allocate the memory for inputs
    // if the input is NULL, print an error message and exit with an error code
    if (!input) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1); // exit with error code if malloc fails
    } // error handling for malloc failure


    // read the user input using fgets and store it in the allocated memory
    // fgets arguements: 1. the buffer to store the input, 2. the size of the buffer, 3. the file stream to read from (in this case, stdin)
    if (fgets(input, TechShell_BUFSIZE, stdin) == NULL) {
        free(input); // free allocated memory if fgets fails
        exit(0);
    }

    return input; // return the user input
}

/*
    A function that parses through the user input.
    Consider having this function return a struct that stores vital
    information about the parsed instruction such as:
    - The command itself
    - The arguments that come after the command 
        Hint: When formatting your data, 
        look into execvp and how it takes in args.
    - Information about if a redirect was detected such as >, <, or |
    - Information about whether or not a new file 
        needs to be created and what that filename may be.
    

    Some helpful functions when doing this come from string.h and stdlib.h, such as
    strtok, strcmp, strcpy, calloc, malloc, realloc, free, and more

    Be sure to consider/test for situations when a backslash is used to escape the space char
    and when quotes are used to group together various tokens.
*/
struct shellCommand parseInput(char* input) {
    struct shellCommand cmd;
    // initialize the struct with default values
    cmd.inputRedirect = 0;
    cmd.outputRedirect = 0;
    cmd.inputFilename = NULL;
    cmd.outputFilename = NULL;

    int i = 0; // index for args
    char* token = strtok(input, " \t\r\n"); // tokenize the input based on whitespace
    
    while (token != NULL && i < MAX_ARGS - 1) {
        // check for input redirection
        if (strcmp(token, "<") == 0) {
            cmd.inputRedirect = 1; // set input redirect flag
            token = strtok(NULL, " \t\r\n"); // get the next token which will be the filename
            cmd.inputFilename = token; // set the filename for input redirection
        }

        // check for output redirection
        else if (strcmp(token, ">") == 0) {
            cmd.outputRedirect = 1; // set the output redirect flag
            token = strtok(NULL, " \t\r\n"); // get next token (the filename)
            cmd.outputFilename = token; // set the filename for output redirection
        }

        // if there's no redirection, add the token to the args array
        else {
            cmd.args[i] = token; // add the token to args array
            i++; // increment the index for args
        }
        token = strtok(NULL, " \t\r\n"); // get the next token
    }
    cmd.args[i] = NULL; // null-terminate the args array
    return cmd; // return the parsed command struct
}

/*
    A function that executes the command. 
    This function might take in a struct that represents the shell command.

    Be sure to consider each of the following:
    1. The execvp() function. 
        This can execute commands that already exist, that is, 
        you don't need to recreate the functionality of 
        the commands on your computer, just the shell.
        Keep in mind that execvp takes over the current process.
    2. The fork() function. 
        This can create a process for execvp to take over.
    3. cd is not a command like ls and mkdir. 
        cd is a toold provided by the shell, 
        so you WILL need to recreate the functionality of cd.
    4. Be sure to handle standard output redirect and standard input redirects here 
        That is, there symbols: > and <. 
        Pipe isn't required but could be a nice addition.
*/
void executeCommand(struct shellCommand command) {
    if (command.args[0] == NULL) {
        return; // if no command, do nothing
    }

    // handle exit command (built into the shell)
    if (strcmp(command.args[0], "exit") == 0) {
        exit(0); // exit the shell
    }

    // handle the cd command (built into the shell)
    if (strcmp(command.args[0], "cd") == 0) {
        if (command.args[1] == NULL) {
            // if no argument is provided, change to home directory
            chdir(getenv("HOME"));
        } else {
            // change to the specified directory
            if (chdir(command.args[1]) != 0) {
                fprintf(stderr, "Error %d (%s)\n", errno, strerror(errno)); // print error message if chdir fails
            }
        }
        return; // return after handling cd command
    }

    // for other commands, fork a child process to execute the command
    pid_t pid = fork();

    // child process
    if (pid == 0) {
        // handle the input redirection
        if (command.inputRedirect) {
            int fd = open(command.inputFilename, O_RDONLY); // open the input file (read only)
            if (fd < 0) {
                fprintf(stderr, "Error %d (%s)\n", errno, strerror(errno)); // print error message if file opening failed
                exit(1); // exit with error code if file opening failed
            }
            dup2(fd, STDIN_FILENO); // redirect standard input to the file
            close(fd); // close the file descriptor after redirecting
        }

        // handle output redirection
        if (command.outputRedirect) {
            int fd = open(command.outputFilename, O_WRONLY | O_CREAT | O_TRUNC, 0644); // open the output file (write only, create if it doesn't exist, truncate if it does)
            if (fd < 0) {
                fprintf(stderr, "Error %d (%s)\n", errno, strerror(errno)); // print error message if file opening failed
                exit(1); // exit with error code if file opening failed
            }
            dup2(fd, STDOUT_FILENO); // redirect standard output to the file
            close(fd); // close the file descriptor after redirecting
        }

        // execute the command using execvp
        execvp(command.args[0], command.args);
        // If execvp returns, it failed 
        fprintf(stderr, "Error %d (%s)\n", errno, strerror(errno));
        exit(1);
    } else if (pid > 0) {
        // parent process waits for child to finish
        wait(NULL);
    } else {
        // fork failed
        perror("fork failed");
    }


}


int main() // MAIN
{
	char* input;
	struct shellCommand command;
		
	// repeatedly prompt the user for input
	for (;;)
	{
        // display the prompt
        displayPrompt();

	    // get the user's input
	    input = getInput();
	    
	    // parse the command line
	    command = parseInput(input);
	    
	    // execute the command
	    executeCommand(command);

        // clean up memory
        free(input);
	}

	exit(0);
}

