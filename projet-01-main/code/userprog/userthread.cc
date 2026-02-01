#ifdef CHANGED
#include "system.h"
#include "userthread.h"
#include "addrspace.h"
#include "userprocessus.h"

struct UserThreadArgs {
    int func;
    int arg;
    int wrapper;
    int stackAddr;
    int stackSlot;
};

static void StartUserThread(void *schmurtz);

int do_ThreadCreate(int f, int arg, int wrapper) {
    if (wrapper == 0) {
        return -1;
    }

    Thread *newThread = new Thread("UserThread");
    if (newThread == NULL) {
        return -1;
    }

    int stackSlot = -1;
    int stackAddr = currentThread->space->AllocateUserStack(&stackSlot);
    if (stackAddr < 0) {
        delete newThread;
        return -1;
    }

    UserThreadArgs *args = new UserThreadArgs;
    if (args == NULL) {
        currentThread->space->FreeUserStack(stackSlot);
        delete newThread;
        return -1;
    }
    args->func = f;
    args->arg = arg;
    args->wrapper = wrapper;
    args->stackAddr = stackAddr;
    args->stackSlot = stackSlot;

    newThread->space = currentThread->space;
    currentThread->space->ThreadCreated();
    currentThread->space->RegisterThread(newThread);

    newThread->Start(StartUserThread, (void *)args);
    return 0;
}

void do_ThreadExit() {
    int slot = currentThread->GetUserStackSlot();
    AddrSpace *space = currentThread->space;

#ifdef CHANGED
    if (consoledriver != NULL) {
        consoledriver->ReleaseForThread(currentThread);
    }
#endif
    
    if (space != NULL) {
        space->UnregisterThread(currentThread);
    }

    if (space != NULL && slot >= 0) {
        space->FreeUserStack(slot);
    }
    currentThread->SetUserStackSlot(-1);
    
    bool wasLastThread = space->ThreadExited();
    
    // Si c'était le dernier thread du processus, libérer l'espace d'adressage
    // et décrémenter processCount (AVANT de finir le thread)
    if (wasLastThread && space != NULL) {
        NotifyProcessExit(currentThread, 0);
        delete space;
        currentThread->space = NULL;  
        
        processCount--;
        
        // Si c'était le dernier processus, arrêter la machine
        if (processCount <= 0) {
            interrupt->Powerdown();
        }
    }
    
    currentThread->Finish();
}

static void StartUserThread(void *schnurtz) {
    UserThreadArgs *args = (UserThreadArgs *)schnurtz;
    int func = args->func;
    int arg = args->arg;
    int wrapper = args->wrapper;
    int stackAddr = args->stackAddr;
    int stackSlot = args->stackSlot;
    delete args;

    currentThread->space->RestoreState();
    currentThread->SetUserStackSlot(stackSlot);

    machine->WriteRegister(PCReg, wrapper);
    machine->WriteRegister(NextPCReg, wrapper + 4);
    machine->WriteRegister(StackReg, stackAddr);
    machine->WriteRegister(4, func);
    machine->WriteRegister(5, arg);
    
    machine->DumpMem("threads.svg");
    machine->Run();
    ASSERT(FALSE);
}

#endif
