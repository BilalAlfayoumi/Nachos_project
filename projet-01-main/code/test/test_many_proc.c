#include "syscall.h"

#define NUM_PROCESSES 12

main()
{
    int i;
    
    for (i = 0; i < NUM_PROCESSES; i++) {
        ForkExec("../test/many_proc_threads");
    }
    
    while(1) {
        Yield();
    }
}

