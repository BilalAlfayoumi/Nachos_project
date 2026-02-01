#ifdef CHANGED
#include "copyright.h"
#include "system.h"
#include "consoledriver.h"
#include "synch.h"
static Semaphore *readAvail;
static Semaphore *writeDone;
static void ReadAvailHandler(void *arg) { (void) arg; readAvail->V(); }
static void WriteDoneHandler(void *arg) { (void) arg; writeDone->V(); }


ConsoleDriver::ConsoleDriver(const char *in, const char *out)
{
readAvail = new Semaphore("read avail", 0);
writeDone = new Semaphore("write done", 0);
console   = new Console (in, out, ReadAvailHandler, WriteDoneHandler, NULL);
consoleSem = new Semaphore("console sem", 1); 
consoleOwner = NULL;
}

ConsoleDriver::~ConsoleDriver()
{
delete console;
delete writeDone;
delete readAvail;
}

void ConsoleDriver::PutChar(int ch)
{
    AcquireConsole();
    PutCharUnlocked(ch);
    ReleaseConsole();
}

int ConsoleDriver::GetChar()
{
    AcquireConsole();
    readAvail->P();
    int c = console->RX();
    ReleaseConsole();

    if (c == EOF) return -1; 
    return c;
}

void ConsoleDriver::PutString(const char *s)
{
    if (s == NULL) {
        return;
    }
    AcquireConsole();
    for (const char *p = s; *p != '\0'; ++p) {
        PutCharUnlocked((unsigned char)*p);
    }
    ReleaseConsole();
}

void ConsoleDriver::GetString(char *s, int n)
{
    if(n <= 0) return;
    
    int i = 0;
    int c;
    
    while (i < n - 1) {
        c = GetChar();
        
        if (c == EOF) break;
        
        s[i++] = (char)c; 
        
        if (c == '\n') break;  // On inclut le \n
    }
    
    s[i] = '\0'; 
}

void ConsoleDriver::ReleaseForThread(Thread *thread)
{
    if (thread == NULL) {
        return;
    }
    IntStatus oldLevel = interrupt->SetLevel(IntOff);
    if (consoleOwner == thread) {
        consoleOwner = NULL;
        consoleSem->V();
    }
    (void)interrupt->SetLevel(oldLevel);
}

void ConsoleDriver::AcquireConsole()
{
    consoleSem->P();
    consoleOwner = currentThread;
}

void ConsoleDriver::ReleaseConsole()
{
    consoleOwner = NULL;
    consoleSem->V();
}

void ConsoleDriver::PutCharUnlocked(int ch)
{
    console->TX(ch);
    writeDone->P();
}



#endif // CHANGED
