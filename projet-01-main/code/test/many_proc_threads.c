#include "syscall.h"

void thread_func(void *arg)
{
    PutString("hello\n");
    ThreadExit();
}

int main()
{
    int i;
    
    for (i = 0; i < 12; i++) {
        ThreadCreate(thread_func, 0);
    }
    
    PutString("hello\n");
    
    ThreadExit();
}
