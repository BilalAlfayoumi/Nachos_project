// test/putinttest.c
#include "syscall.h"

int main()
{
    
    PutString("Nombre positif: ");
    PutInt(42);
    PutChar('\n');
    
    PutString("Nombre negatif: ");
    PutInt(-123);
    PutChar('\n');
    
    PutString("Zero: ");
    PutInt(0);
    PutChar('\n');
    
    PutString("Grand nombre: ");
    PutInt(2147483647); 
    PutChar('\n');
    
    Halt();
}