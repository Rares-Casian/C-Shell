#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <ctype.h>
#include <string.h>
#include <sys/wait.h>
/** Code for raw input - DO NOT MODIFY */
struct termios orig_termios;

void disableRawMode() {
    // Restore the original terminal attributes
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRawMode() {
    // Get the current terminal attributes
    tcgetattr(STDIN_FILENO, &orig_termios);
    // Ensure disableRawMode is called automatically when the program exits
    atexit(disableRawMode);

    struct termios raw = orig_termios;

    // Disable canonical mode (ICANON), echo (ECHO),
    // extended input processing (IEXTEN), and signal chars (ISIG)
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);

    // Set minimum number of characters for read() to return (VMIN) and timeout (VTIME)
    raw.c_cc[VMIN] = 1; // Read returns as soon as at least 1 character is available
    raw.c_cc[VTIME] = 0; // No wait time (0.0 seconds)

    // Apply the new terminal attributes
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}
/** END OF RAW INPUT CODE*/

#define BUFSIZE 128   			//use this for initial input buffer size
int prompt_size = 4;
char *prompt;

void launch(char **args){
	pid_t pid = fork();

        if(pid == 0)
        {
		printf("[child pid=%d] execvp: %s\n", getpid(), args[0]);
		if(execvp(args[0], args) == -1)
        	{
                	perror(args[0]);
			fflush(stdout);
                        _exit(1);
        	}
        }
        else if(pid > 0)
        {
		printf("[parent pid=%d] forked child pid=%d\n", getpid(),pid);
                waitpid(pid, NULL, 0);
        }
        else{
        	write(STDERR_FILENO,"\nfork failed\n",sizeof("\nfork failed\n"));
        }
	return;
}





int execute(char **args){

        if(args[0] == NULL)
	{
    		//empty execution
        }
        else if(strcmp(args[0], "prompt") == 0)
	{
		//prompt
		free(prompt);
		prompt_size = 0;
		int word = 1;
		size_t total_size = 0;
		prompt = calloc(1,1);
		prompt[0] = '\0';

		while(args[word] != NULL)
		{
			total_size += strlen(args[word]) + 1;
			if(total_size >= prompt_size)
			{
				prompt_size = total_size;
				char* temp = realloc(prompt, total_size);
				if(temp == NULL)
				{
					exit(1);
				}
				prompt = temp;
			}
			if(args[word + 1] == NULL)
			{
				strcat(prompt, args[word++]);
				strcat(prompt, "\0");
			}
			else
			{
				strcat(prompt, args[word++]);
				strcat(prompt, " ");
			}
		}
        }
        else if(strcmp(args[0], "echo") == 0)
	{
                //echo
		int word = 1;
		while(args[word] != NULL)
		{
			write(STDOUT_FILENO, args[word], strlen(args[word]));
			if(args[word + 1] != NULL)
			{
				write(STDOUT_FILENO, " ", 1);
			}
			word++;
		}
		write(STDOUT_FILENO, "\n", 1);
        }
        else if(strcmp(args[0], "exit") == 0)
	{
                //exit
                exit(0);
        }
        else if(strcmp(args[0], "help") == 0)
	{
                //help
                write(STDOUT_FILENO, "Supported commands: help, echo, prompt, exit\n", sizeof("Supported commands: help, echo, prompt, exit\n"));
        }
	else if(strcmp(args[0], "cd") == 0)
	{
		//cd
		if(args[1] != NULL)
		{
			if(chdir(args[1]) != 0)
			{
				write(STDERR_FILENO, "Error: wrong path\n", sizeof("Error: wrong path\n"));
			}
		}
	}
	else
	{
		launch(args);
	}
	return 0;
}

int main() {

	enableRawMode();
	write(STDOUT_FILENO,"Welcome to COSC 315 Shell (cosh)\n",strlen("Welcome to COSC 315 Shell (cosh)\n"));
	//buffer vars
	char c = 0;						//the character to process
	int i = 0;
	int size = BUFSIZE;
	//initalize prompt
	prompt = calloc(prompt_size, sizeof(char));
	strcpy(prompt, "cosh");

	//prompt loop
	prompt:
	size = BUFSIZE;
	char *buffer = calloc(BUFSIZE, sizeof(char));
	i = 0;

	//print prompt
	write(STDOUT_FILENO, prompt, prompt_size);
	write(STDOUT_FILENO, ">", 1);

	//wait for a character
 	while (read(STDIN_FILENO, &c, 1) == 1)
	{
							//^d (exit)
		if(c == 4){
			write(STDOUT_FILENO, "\n", 1);
			free(buffer);
			free(prompt);
			exit(0);
		}
		if( i >= size){				//resize buffer
			size *= 2;
			char *tmp = realloc(buffer, size);
			if(tmp == NULL)
			{
				exit(1);
			}
			buffer = tmp;
			goto store;
		}
		else if(c == 127 && i > 0) {		//backspace
			i--;
			write(STDOUT_FILENO, "\b \b", 3);
		}
		else if(c == 10) {			//enter
			buffer[i] = '\0';
			write(STDOUT_FILENO, "\n", 1);
			break;
		}
		else if(c >= 32 && c <= 126){		//store valid chars in buffer
			store:
			buffer[i] = c;
			write(STDOUT_FILENO, &buffer[i++], 1);
		}
	}
	fflush(stdout);

	//tokenizer
	char *token = strtok(buffer, " ");
	int num = 128; //128 pointers
	char **args = calloc(num, sizeof(char*)); //size = the size of 128 char pointers
	int word = 0;

	//need to write function to fill **args with tokens

	while(token != NULL && word < num - 1){
		args[word++] = token;
		//printf("token = %s\n", token);
		fflush(stdout);
		token = strtok(NULL, " ");
	}
	args[word] = NULL;
	//printf("word count = %d\n", word);








	//call execute and store return code
	int return_code = execute(args);




	goto prompt;
	write(STDERR_FILENO, "\nskipped prompt:\n", sizeof("\nskipped prompt:\n")); // should never run
	//the end
	return(0);
}



























