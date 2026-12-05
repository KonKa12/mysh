#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    char line[1024];
    while (1) {
        printf("mysh ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        if ( line[0] == '\0')
            continue;

        char *args[64];
        int i = 0;
        char *word = strtok(line, " ");
        while (word != NULL && i < 63) {
            args[i] = word;
            i++;
            word = strtok(NULL, " ");
        }
        args[i] = NULL;
        if (strcmp(args[0], "exit") == 0) {
            break;
        }
        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL)
                fprintf(stderr, "cd: missing folder\n");
            else if (chdir(args[1]) != 0)
                perror("cd");
            continue;
        }
        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror("exec");
            return 1;
        }
        wait(NULL);
    }

    return 0;
}
