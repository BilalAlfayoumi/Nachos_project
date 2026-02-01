#include "syscall.h"

int main()
{
    int x;
    
    PutString("Test simple: ");
    GetInt(&x);
    PutString("Lu: ");
    PutInt(x);
    PutChar('\n');
    
    Halt();
}