#include "syscall.h"

int
main ()
{
    SpaceId newProc;
    char prompt[2], buffer[60];
    int i;

    prompt[0] = '$';
    prompt[1] = ' ';

    while (1)
      {
          PutString(prompt);

          GetString(buffer, 60);

          // Compter la longueur de la chaîne
          i = 0;
          while (buffer[i] != '\0' && i < 60) {
              i++;
          }

          if (i > 0)
            {
                newProc = Exec (buffer);
                if (newProc > 0) {
                    Join (newProc);
                }
            }
      }
}
