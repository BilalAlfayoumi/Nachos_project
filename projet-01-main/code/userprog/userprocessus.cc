#ifdef CHANGED
#include "system.h"
#include "userprocessus.h"
#include "addrspace.h"
#include "synch.h"
#include "userthread.h"

static void StartUserProc(void *dummy);

int processCount = 0;

#define MAX_PROCESSES 64

struct ProcessControlBlock {
    bool used;
    Thread *thread;
    Semaphore *joinSem;
    bool finished;
    int exitStatus;
};

static ProcessControlBlock processTable[MAX_PROCESSES];

static ProcessControlBlock *GetProcessEntry(int pid)
{
    if (pid <= 0 || pid >= MAX_PROCESSES)
        return NULL;
    if (!processTable[pid].used)
        return NULL;
    return &processTable[pid];
}

static void ReleaseProcessEntry(int pid)
{
    ProcessControlBlock *pcb = GetProcessEntry(pid);
    if (pcb == NULL)
        return;
    pcb->used = false;
    pcb->thread = NULL;
    pcb->finished = false;
    pcb->exitStatus = 0;
    if (pcb->joinSem != NULL) {
        delete pcb->joinSem;
        pcb->joinSem = NULL;
    }
}

static int AllocateProcessEntry(Thread *thread)
{
    for (int i = 1; i < MAX_PROCESSES; ++i) {
        if (!processTable[i].used) {
            processTable[i].used = true;
            processTable[i].thread = thread;
            processTable[i].joinSem = new Semaphore("proc join", 0);
            processTable[i].finished = false;
            processTable[i].exitStatus = 0;
            thread->SetProcessId(i);
            return i;
        }
    }
    return -1;
}

static Thread *CreateProcessThread(const char *filename, int *pidOut)
{
    OpenFile *executable = fileSystem->Open(filename);
    if (executable == NULL) {
        return NULL;
    }

    processCount++;
    AddrSpace *newSpace;
    try {
        newSpace = new AddrSpace(executable);
    } catch (std::bad_alloc &) {
        delete executable;
        processCount--;
        return NULL;
    }
    if (newSpace == NULL) {
        delete executable;
        processCount--;
        return NULL;
    }

    char threadName[64];
    snprintf(threadName, sizeof(threadName), "proc:%s", filename);
    Thread *newThread = new Thread(threadName);
    if (newThread == NULL) {
        delete newSpace;
        delete executable;
        processCount--;
        return NULL;
    }

    newThread->space = newSpace;
    newSpace->RegisterThread(newThread);

    if (pidOut != NULL) {
        int pid = AllocateProcessEntry(newThread);
        if (pid < 0) {
            newSpace->UnregisterThread(newThread);
            newThread->space = NULL;
            delete newSpace;
            delete newThread;
            delete executable;
            processCount--;
            return NULL;
        }
        *pidOut = pid;
    }

    newThread->Start(StartUserProc, 0);

    delete executable;
    return newThread;
}

int do_ForkExec(const char *filename)
{
    Thread *thread = CreateProcessThread(filename, NULL);
    if (thread == NULL) {
        return -1;
    }
    return 0;
}

int do_Exec(const char *filename)
{
    int pid = -1;
    Thread *thread = CreateProcessThread(filename, &pid);
    if (thread == NULL) {
        return -1;
    }
    return pid;
}

int do_Join(int pid)
{
    ProcessControlBlock *pcb = GetProcessEntry(pid);
    if (pcb == NULL) {
        return -1;
    }
    pcb->joinSem->P();
    int status = pcb->exitStatus;
    ReleaseProcessEntry(pid);
    return status;
}

static void StartUserProc(void *dummy) {
    (void)dummy;  
    
    currentThread->space->InitRegisters();
    currentThread->space->RestoreState();
    
    machine->Run();
    ASSERT(FALSE);  
}

// gestion de terminaison des processus 
void do_Exit() {
#ifdef CHANGED
    AddrSpace *space = currentThread->space;
    if (space != NULL) {
        space->RequestProcessTermination(currentThread);
    }
    do_ThreadExit();
#else
    if (currentThread->space != NULL) {
        delete currentThread->space;
        currentThread->space = NULL;
    }

    processCount--;

    if (processCount <= 0) {
        interrupt->Powerdown();
    } else {
        currentThread->Finish();
    }
#endif
}

void NotifyProcessExit(Thread *thread, int status)
{
    if (thread == NULL)
        return;
    int pid = thread->GetProcessId();
    if (pid <= 0)
        return;
    ProcessControlBlock *pcb = GetProcessEntry(pid);
    if (pcb == NULL)
        return;
    pcb->exitStatus = status;
    pcb->finished = true;
    pcb->joinSem->V();
    thread->SetProcessId(-1);
}
#endif
