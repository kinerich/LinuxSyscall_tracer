#include <stdio.h>
#include <proc.h>
#include <unistd.h>
int main() {
    int pid = getpid();
    proc PROCESS;
   traverse(pid,&PROCESS);

   printf("Pid:%d\n", PROCESS.id);
   printf("name:%s\n", PROCESS.proc_name);
   printf("VMRSS:%lu\n", PROCESS.VMRSS);

   printf("-----------------all process------------------\n");

    enumerate();

}
