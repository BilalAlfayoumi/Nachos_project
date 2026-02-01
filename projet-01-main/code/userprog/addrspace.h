// addrspace.h
//      Data structures to keep track of executing user programs
//      (address spaces).
//
//      For now, we don't keep any information about address spaces.
//      The user level CPU state is saved and restored in the thread
//      executing the user program (see thread.h).
//
// Copyright (c) 1992-1993 The Regents of the University of California.
// All rights reserved.  See copyright.h for copyright notice and limitation
// of liability and disclaimer of warranty provisions.

#ifndef ADDRSPACE_H
#define ADDRSPACE_H

#include "copyright.h"
#include "filesys.h"
#include "translate.h"
#include "noff.h"
#include "list.h"
#include "bitmap.h"

class Thread;
class Semaphore;

#define UserStacksAreaSize		2048	// increase this as necessary!
#define UserStackSlotSize      256
#define UserSemaphoreSlots     32

class AddrSpace:public dontcopythis
{
  public:
    AddrSpace (OpenFile * executable); // Create an address space,
    // initializing it with the program
    // stored in the file "executable"
    ~AddrSpace ();              // De-allocate an address space
    void ThreadCreated();     //  pour nouveaux threads
    bool ThreadExited();      //pour threads qui se terminent, retourne true si c'était le dernier
    int GetThreadCount() const { return threadCount; }  // obtenir le nombre de threads


    void InitRegisters (void);  // Initialize user-level CPU registers,
    // before jumping to user code

    void SaveState (void);      // Save/restore address space-specific
    void RestoreState (void);   // info on a context switch

    int AllocateUserStack(int *slotOut = NULL);
    void FreeUserStack(int slot);
    int CreateSemaphore(int initialValue);
    Semaphore *GetSemaphore(int id);
    int DestroySemaphore(int id);
#ifdef CHANGED
    void RegisterThread(Thread *thread);
    void UnregisterThread(Thread *thread);
    void RequestProcessTermination(Thread *requester);
#endif

    unsigned Dump(FILE *output, unsigned addr_s, unsigned sections_x, unsigned virtual_x, unsigned virtual_width,
                    unsigned physical_x, unsigned virtual_y, unsigned y,
                    unsigned blocksize);
                                // Dump program layout as SVG
    unsigned NumPages(void) { return numPages; }

  private:
    NoffHeader noffH;           // Program layout

    TranslationEntry * pageTable; // Page table
    unsigned int numPages;      // Number of pages in the page table
    int threadCount ;
    BitMap *stackBitmap;
    int stackSlotCount;
    BitMap *userSemaphoreBitmap;
    Semaphore **userSemaphores;
#ifdef CHANGED
    List *threadList;
    bool exitRequested;
#endif
};

extern List AddrspaceList;

#endif // ADDRSPACE_H
