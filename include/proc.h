#ifndef PROCESS_h
#define PROCESS_h

#define T_SIZE 256
typedef struct {
    int id;
    char proc_name[64];
    char state;
    unsigned long VMRSS;
}proc;

typedef struct {
    int key;
    proc value;
    int slot;
}Htable;

int Hfunc(int key);
void kvStore();
int traverse(int pid, proc *PROCESS);
int enumerate();

#endif
