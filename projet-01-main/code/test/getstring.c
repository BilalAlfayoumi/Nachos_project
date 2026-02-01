// test/getstringtest.c
#include "syscall.h"

int main()
{
    char nom[30];
    
    PutString("Entrez votre nom: ");
    GetString(nom, 30);
    PutString("Bonjour ");
    PutString(nom);
    
    Halt();
}