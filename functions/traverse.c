#include <stdio.h>
#include "proc.h"
#include <string.h>
int traverse(int pid, proc *PROCESS) {
    char path[64];
    char buffer[256];

    PROCESS->id = pid;

    snprintf(path, sizeof(path), "/proc/%d/status", pid);

    FILE *file = fopen(path, "r");

    if(file == NULL) {
        perror("fopen");
        return 1;
    }

    while(fgets(buffer, sizeof(buffer), file) != NULL) {
        if(strncmp(buffer, "Name:", 5) == 0) {
            sscanf(buffer, "Name:\t%255s", PROCESS->proc_name );
        }else if(strncmp(buffer, "Pid:", 4) == 0) {
            sscanf(buffer, "Pid:\t%d", &PROCESS->id);
        }else if(strncmp(buffer, "State:", 6) == 0) {
            sscanf(buffer, "Pid:\t%c", &PROCESS->state);
        }else if(strncmp(buffer, "VMRSS:", 6) == 0) {
            sscanf(buffer, "Pid:\t%lu", &PROCESS->VMRSS);
        }
    }


    fclose(file);
    return 0;
};
