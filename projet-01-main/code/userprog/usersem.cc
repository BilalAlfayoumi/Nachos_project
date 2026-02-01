#ifdef CHANGED

#include "system.h"
#include "usersem.h"
#include "addrspace.h"

static AddrSpace *CurrentSpace()
{
    return currentThread->space;
}

int do_SemCreate(int initialValue)
{
    AddrSpace *space = CurrentSpace();
    if (space == NULL) {
        return -1;
    }
    return space->CreateSemaphore(initialValue);
}

static Semaphore *GetSemaphoreFromSpace(AddrSpace *space, int id)
{
    if (space == NULL) {
        return NULL;
    }
    return space->GetSemaphore(id);
}

int do_SemP(int semId)
{
    AddrSpace *space = CurrentSpace();
    Semaphore *sem = GetSemaphoreFromSpace(space, semId);
    if (sem == NULL) {
        return -1;
    }
    sem->P();
    return 0;
}

int do_SemV(int semId)
{
    AddrSpace *space = CurrentSpace();
    Semaphore *sem = GetSemaphoreFromSpace(space, semId);
    if (sem == NULL) {
        return -1;
    }
    sem->V();
    return 0;
}

int do_SemDestroy(int semId)
{
    AddrSpace *space = CurrentSpace();
    if (space == NULL) {
        return -1;
    }
    return space->DestroySemaphore(semId);
}

#endif
