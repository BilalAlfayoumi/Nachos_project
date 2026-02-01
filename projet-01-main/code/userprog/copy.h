#ifdef CHANGED

#pragma once
unsigned copyStringFromMachine(int from, char *to, unsigned size);
bool copyBufferFromMachine(int from, char *to, unsigned size);
bool copyBufferToMachine(const char *from, int to, unsigned size);
#endif
