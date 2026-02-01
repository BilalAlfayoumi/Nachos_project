#include "syscall.h"

int main()
{
    int c;
    
    while (1) {
        c = GetChar();

        PutChar(c);               
    }
    
    Halt();
}