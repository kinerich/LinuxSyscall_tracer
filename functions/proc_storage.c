#include <ctype.h>
#include <stdio.h>
#include <proc.h>
#include <dirent.h>
#include <stdlib.h>
#include <strings.h>
int Hfunc(int key) {
    return (unsigned int) key % T_SIZE;
}

static Htable *table[T_SIZE] = {0};

void kvStore() {
    proc process;
    DIR *dir = opendir("/proc");
    struct dirent *entry;

    if(dir == NULL) {
        perror("opendir");
        return;
    }

    while((entry = readdir(dir)) != NULL) {
        int i = 0;
        int j = 0;

        while(entry->d_name[i] != '\0') {
            if(!isdigit((unsigned char)entry->d_name[i])) {
                j = 1;
                break;
            }


        }
        i++;

        if(j == 0) {
            int pid = atoi(entry->d_name);
            int probing = 0;

            int index = Hfunc(pid);

            while(table[index]->slot && table[index]->key != pid && probing < T_SIZE) {
                index = (index + 1) % T_SIZE;
                probing++;
            }

            if(probing < T_SIZE) {
                table[index]->value = process;

            }
        }



    }

    closedir(dir);
}
