#ifdef CHANGED

#include "thread.h"

extern int processCount;
extern int do_ForkExec(const char *filename);
extern int do_Exec(const char *filename);
int do_Join(int pid);
void do_Exit();
void NotifyProcessExit(Thread *thread, int status);
#endif
