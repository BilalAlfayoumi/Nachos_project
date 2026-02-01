#ifdef CHANGED
#ifndef CONSOLEDRIVER_H
#define CONSOLEDRIVER_H
#include "copyright.h"
#include "utility.h"
#include "console.h"
#include "synch.h"
class Thread;
class ConsoleDriver:dontcopythis {
public:
// initialize the hardware console device
ConsoleDriver(const char *readFile, const char *writeFile);
~ConsoleDriver(); // clean up
void PutChar(int ch); // Behaves like putchar(3S)
int GetChar(); // Behaves like getchar(3S)
void PutString(const char *s); // Behaves like fputs(3S)
void GetString(char *s, int n); // Behaves like fgets(3S)
void ReleaseForThread(Thread *thread);
private:
Console *console;
Semaphore* consoleSem;
Thread *consoleOwner;
void AcquireConsole();
void ReleaseConsole();
void PutCharUnlocked(int ch);
};
#endif // CONSOLEDRIVER_H
#endif // CHANGED
