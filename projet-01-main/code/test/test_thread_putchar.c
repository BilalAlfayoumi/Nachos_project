#include "syscall.h"

void thread_putchar(void* arg) {
    char c = (char)(int)arg;
    int i;  // ← DÉCLARATION AVANT la boucle
    
    for (i = 0; i < 5; i++) {
        PutChar(c);
    }
    
    ThreadExit();
}

int main() {
    
    ThreadCreate(thread_putchar, (void*)'A');
    ThreadCreate(thread_putchar, (void*)'B'); 
    ThreadCreate(thread_putchar, (void*)'C');
    
    ThreadExit();
    return 0;
}