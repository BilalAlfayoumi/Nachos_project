#include "syscall.h"

main()
{
    ForkExec("../test/userpages0");
    ForkExec("../test/userpages1");
    // Rester actif pour laisser les processus enfants s'exécuter
    while(1) {
        Yield();
    }
}

