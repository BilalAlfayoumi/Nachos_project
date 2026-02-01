#include "syscall.h"

static void worker(void *arg)
{
    char c = (char)(int)arg;
    int i;
    for (i = 0; i < 5; ++i) {
        PutChar(c);
    }
    ThreadExit();
}

int main()
{
    ThreadCreate(worker, (void *)'M');
    ThreadExit(); /* let the created thread terminate */
    return 0;
}

