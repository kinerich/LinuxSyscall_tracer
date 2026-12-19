#include <stdio.h>
#include <dirent.h>
#include <proc.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

int enumerate() {
    DIR *dir = opendir("/proc");
    struct dirent *process;
    proc lists;
    if(dir == NULL) {
        return 1;
    }

    while((process = readdir(dir)) != NULL) {
        int i = 0;
        int j = 0;

        while(process->d_name[i] != '\0') {
            if(!isdigit(process->d_name[i])) {
                j = 1;
                break;
            }

            i++;
        }

        if(j == 0) {
            int pid = atoi(process->d_name);

            if(traverse(pid, &lists) != 0) {
                perror("traversal error");
                return 1;
            }

            printf("%d\n", pid);

        }
    }

    closedir(dir);
    return 0;
}
