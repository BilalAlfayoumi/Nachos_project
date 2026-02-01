#include "syscall.h"
main()
{
    int i;
    // Créer une douzaine de processus
    for (i = 0; i < 12; i++) {
        ForkExec("../test/putchar");
    }
    while(1) {
        Yield();  // Libérer le CPU pour laisser les processus enfants s'exécuter
    }
}