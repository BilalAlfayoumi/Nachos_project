#include "syscall.h"

void stack_user(void* arg) {
    int id = (int)arg;
    volatile int i;

    PutInt(id);

    for (i = 0; i < 3; i++) {
        PutChar('a' + id - 1);  
        PutChar(' ');
    }
    
    PutString("\nThread ");
    PutInt(id);
    PutString(" finished\n");
    
    ThreadExit();
}

int main() {
    int i;


    ThreadCreate(stack_user, (void*)1);
    ThreadCreate(stack_user, (void*)2);
    ThreadCreate(stack_user, (void*)3);
    ThreadCreate(stack_user, (void*)4);

    PutString("Main: all threads created\n");

    /* Attendre un peu */
    for (i = 0; i < 100000; i++);
    
    PutString("Main done\n");
    ThreadExit();
    return 0;
}