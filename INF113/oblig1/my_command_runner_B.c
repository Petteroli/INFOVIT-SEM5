#include <stdio.h>   // getline, printf
#include <stdlib.h>  // exit
#include <string.h>  // strtok
#include <unistd.h>  // execvp, fork
#include <sys/wait.h> // wait

#define MAX_ARGS 256

size_t n = 0;
char *line = NULL;
char *args[MAX_ARGS];

void parse_command_from_user()
{
    int rc = getline(&line, &n, stdin);
    if (rc < 0) 
        exit(0);

    int i = 0;
    args[i++] = strtok(line, " \n");
    while (i < MAX_ARGS && args[i - 1] != NULL)
        args[i++] = strtok(NULL, " \n");
}

int main()
{
    while (1) {
        printf(" ");
        fflush(stdout);

        parse_command_from_user();

        if (args[0] == NULL) 
            continue; 

        if (strcmp(args[0], "withdraw") == 0) 
            break;

        pid_t pid = fork();

        if (pid == 0) {
            execvp(args[0], args);
            perror("execvp"); 
            exit(1);
        }
        else if (pid > 0) {
            wait(NULL); 
        }
        else {
            perror("fork");
            exit(1);
        }
    }

    return 0;
}
