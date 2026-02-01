// progtest.cc
//      Test routines for demonstrating that Nachos can load
//      a user program and execute it.
//
//      Also, routines for testing the Console hardware device.
//
// Copyright (c) 1992-1993 The Regents of the University of California.
// All rights reserved.  See copyright.h for copyright notice and limitation
// of liability and disclaimer of warranty provisions.

#include "copyright.h"
#include "system.h"
#include "console.h"
#include "addrspace.h"
#include "synch.h"
#include "consoledriver.h"
#ifdef CHANGED
#include "userprocessus.h"
#endif
//----------------------------------------------------------------------
// StartProcess
//      Run a user program.  Open the executable, load it into
//      memory, and jump to it.
//----------------------------------------------------------------------

void StartProcess(char *filename)
{
    OpenFile *executable = fileSystem->Open(filename);
    AddrSpace *space;

    if (executable == NULL)
    {
        SetColor(stdout, ColorRed);
        SetBold(stdout);
        printf("Unable to open file %s\n", filename);
        ClearColor(stdout);
        return;
    }
    space = new AddrSpace(executable);
    currentThread->space = space;
#ifdef CHANGED
    space->RegisterThread(currentThread);
    currentThread->SetProcessId(0);
#endif

    delete executable; // close file

#ifdef CHANGED
    // Initialiser le compteur de processus pour le processus principal
    processCount = 1;
#endif

    space->InitRegisters(); // set the initial register values
    space->RestoreState();  // load page table register

    machine->DumpMem("memory.svg");
    machine->Run();                                  // jump to the user progam
    ASSERT_MSG(FALSE, "Machine->Run returned???\n"); // machine->Run never returns;
    // the address space exits
    // by doing the syscall "exit"
}

// Data structures needed for the console test.  Threads making
// I/O requests wait on a Semaphore to delay until the I/O completes.

static Console *console;
static Semaphore *readAvail;
static Semaphore *writeDone;

//----------------------------------------------------------------------
// ConsoleInterruptHandlers
//      Wake up the thread that requested the I/O.
//----------------------------------------------------------------------

static void
ReadAvailHandler(void *arg)
{
    (void)arg;
    readAvail->V();
}
static void
WriteDoneHandler(void *arg)
{
    (void)arg;
    writeDone->V();
}

//----------------------------------------------------------------------
// ConsoleTest
//      Test the console by echoing characters typed at the input onto
//      the output.  Stop when the user types a 'q'.
//----------------------------------------------------------------------

void ConsoleTest(const char *in, const char *out)
{
    // NOTE: ch en int pour pouvoir comparer à EOF correctement
    int ch;

    readAvail = new Semaphore("read avail", 0);
    writeDone = new Semaphore("write done", 0);
    console = new Console(in, out, ReadAvailHandler, WriteDoneHandler, NULL);

    for (;;)
    {
        readAvail->P();
        ch = console->RX();

#ifdef CHANGED
        if (ch == EOF)
        {
            fprintf(stderr, "EOF detected in ConsoleTest!\n");
            break;
        }
#endif

#ifdef CHANGED
        if (ch == 'q')
        {
            printf("Au revoir\n");
            break;
        }
#endif

#ifdef CHANGED
        if (ch == '\n')
        {
            // cas pour le enter pour eviter de le mettre dans <>
            console->TX(ch);

            writeDone->P();
        }
        else
        {
            // pour tout les cas except EOF et q <>
            console->TX('<');
            writeDone->P();
            console->TX(ch);
            writeDone->P();
            console->TX('>');
            writeDone->P();
        }

#else
        console->TX(ch);  
        writeDone->P();
#endif
    }

    delete console;
    delete readAvail;
    delete writeDone;
}

#ifdef CHANGED
void ConsoleDriverTest(const char *in, const char *out)
{
    char ch;
    ConsoleDriver *test_consoledriver = new ConsoleDriver(in, out);
    while ((ch = test_consoledriver->GetChar()) != EOF)
    {
        test_consoledriver->PutChar('<');
        test_consoledriver->PutChar(ch);
        test_consoledriver->PutChar('>');
    }
    fprintf(stderr, "EOF detected in ConsoleDriver!\n");
    delete test_consoledriver;
}
#endif
