### Project TechShell CSC 222 002 - Systems Programing ###

``` Description ```
* TechShell is a C program that behaves similarly to a bash shell. It repeatedly prompts a user to enter an input that will be readand interpreted like a shell command. The general flow of processing input:
    - 1. The program will display a prompt that shows the current working directory followed by a '$'
    - 2. It will then wait for the user to enter a command a long with additional arguments
    - 3. Program will then parse the command line the user entered - it will check for special characters such as '>' for outputting to a file or '<' for inputting to a file
    - 4. Command is executed in a forked child process that uses an exec call

``` Group Members ```
* Josh Ramachandran
    - Implemented the parseInput, getInput, executeCommand, and the command struct
    - Handled functional prototyping
    - Handled testing and debugging
 
* Brent Hardesty
    - Implemented the parseInput, getInput, executeCommand, and the command struct
    - Handled testing and debugging

* Note: Both of us worked on our own individual version of TechShell and discussed with each other if there were any problems with our code

```Instructions on How to Compile and Run```
* Step 1. Send your file through your shared folder and into your Virtual Machine
    - If you do not have a virtual machine installed, instructions for how to install one can be found here:
    https://csc222.jcor.dev/

    - For windows users: It is highly recommended that you use the mint version of Linux, it is most similar to windows as far as UI
    
    - A step by step guide can be found under Section 1 'Linux' on the left side of your screen
    - Once there, click "VM Install" and the instructions will be there
    - Online Compilers for C and its variants can be found online through your browser as well, For example: https://www.onlinegdb.com/online_c_compiler

* Step 2. Once you've booted up your Virtual Machine, Extract the Source Code file
    - Open the shared folder inside your file explorer and extract the techshell.c file
    - You can move it to any location of your choosing - It is recommended that you place it inside of your Desktop for easy access
    - Once you've placed the file in the desired location, open a command terminal and navigate to the directory holding your file (eg. cd "Desktop")

* Step 3 - Compile the program inside the Terminal and Execute
    - Once you've navigated to the file's location via the terminal, type this command 'gcc techshell.c -o techshell'
    - gcc is the command for compiling C files
    - '-o [filename]' is optional
    - To execute the code, enter './techshell' - this only applies if you included '-o techshell' when compiling
        - if you did not include '-o techshell' use './a.out' instead

* Step 4 - Have fun with TechShell
    - To quit the program enter 'exit'

```Instructions on How to Clone Our Repository```
* This will be done via a command Terminal
    - Enter this command into the terminal: 'git clone [Repisitory URL]'
    - To naviagate to the directory: 'cd [Repository Folder Name]'

``` Additional Notes ```
* The buffsize was intended to be 1024, but due to an error message ("Segmentation fault (core dumped)") it was reduced to 100
* The cause of this issue remains unknown, but when the buffsize was changed to 100, the program ran with no issues
