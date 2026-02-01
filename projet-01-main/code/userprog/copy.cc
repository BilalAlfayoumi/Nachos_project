#ifdef CHANGED

#include "system.h"   // pour  LE ReadMem
#include "copy.h"

unsigned copyStringFromMachine(int from, char *to, unsigned size) {
    if (to == NULL || size == 0) return 0;
    unsigned i = 0;
    int tmp = 0;

    while (i < size - 1) {
        bool ok = machine->ReadMem(from + (int)i, 1, &tmp);
        if (!ok) {
            continue;
        }
        char c = (char)(tmp & 0xFF);//ON TRANSFORM L ENTIER EN CHAR 
        to[i] = c;
        if (c == '\0') {
            return i; 
        }
        ++i;
    }

    //ON FINI LE TAMPON PAR LE FIN  
    to[i] = '\0';
    return i;  // nb de CARACTER ECRIT
}

bool copyBufferFromMachine(int from, char *to, unsigned size)
{
    if (to == NULL || size == 0)
        return false;

    int tmp = 0;
    for (unsigned i = 0; i < size; ++i) {
        if (!machine->ReadMem(from + (int)i, 1, &tmp)) {
            return false;
        }
        to[i] = (char)(tmp & 0xFF);
    }
    return true;
}

bool copyBufferToMachine(const char *from, int to, unsigned size)
{
    if (from == NULL || size == 0)
        return false;

    for (unsigned i = 0; i < size; ++i) {
        if (!machine->WriteMem(to + (int)i, 1, (int)(unsigned char)from[i])) {
            return false;
        }
    }
    return true;
}



#endif
