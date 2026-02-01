// exception.cc
//      Entry point into the Nachos kernel from user programs.
//      There are two kinds of things that can cause control to
//      transfer back to here from user code:
//
//      syscall -- The user code explicitly requests to call a procedure
//      in the Nachos kernel.  Right now, the only function we support is
//      "Halt".
//
//      exceptions -- The user code does something that the CPU can't handle.
//      For instance, accessing memory that doesn't exist, arithmetic errors,
//      etc.
//
//      Interrupts (which can also cause control to transfer from user
//      code into the Nachos kernel) are handled elsewhere.
//
// For now, this only handles the Halt() system call.
// Everything else core dumps.
//
// Copyright (c) 1992-1993 The Regents of the University of California.
// All rights reserved.  See copyright.h for copyright notice and limitation
// of liability and disclaimer of warranty provisions.

#include "copyright.h"
#include "system.h"
#include "syscall.h"
#ifdef CHANGED
#include "consoledriver.h"
#include "copy.h"
#include "userthread.h"
#include "usersem.h"
#include "userprocessus.h"
#ifndef ConsoleInput
#define ConsoleInput 0
#define ConsoleOutput 1
#endif
#endif
//----------------------------------------------------------------------
// UpdatePC : Increments the Program Counter register in order to resume
// the user program immediately after the "syscall" instruction.
//----------------------------------------------------------------------
static void
UpdatePC()
{
  int pc = machine->ReadRegister(PCReg);
  machine->WriteRegister(PrevPCReg, pc);
  pc = machine->ReadRegister(NextPCReg);
  machine->WriteRegister(PCReg, pc);
  pc += 4;
  machine->WriteRegister(NextPCReg, pc);
}

unsigned copyStringToMachine(const char *from, int to, unsigned size)
{
  unsigned count = 0;

  while (count < size && from[count] != '\0')
  {
    if (!machine->WriteMem(to + count, 1, from[count]))
    {
      break; // erreur d'écriture
    }
    count++;
  }

  // mettre le '\0' à la fin du string
  if (count < size)
  {
    machine->WriteMem(to + count, 1, '\0');
  }

  return count;
}

//----------------------------------------------------------------------
// ExceptionHandler
//      Entry point into the Nachos kernel.  Called when a user program
//      is executing, and either does a syscall, or generates an addressing
//      or arithmetic exception.
//
//      For system calls, the following is the calling convention:
//
//      system call code -- r2
//              arg1 -- r4
//              arg2 -- r5
//              arg3 -- r6
//              arg4 -- r7
//
//      The result of the system call, if any, must be put back into r2.
//
// And don't forget to increment the pc before returning. (Or else you'll
// loop making the same system call forever!
//
//      "which" is the kind of exception.  The list of possible exceptions
//      are in machine.h.
//----------------------------------------------------------------------

void ExceptionHandler(ExceptionType which)
{
  int type = machine->ReadRegister(2);
  int address = machine->ReadRegister(BadVAddrReg);

  switch (which)
  {
  case SyscallException:
  {
    switch (type)
    {
    case SC_Halt:
    {
      DEBUG('s', "Shutdown, initiated by user program.\n");
      interrupt->Powerdown();
      break;
    }
    case SC_Yield:
    {
      currentThread->Yield();
      break;
    }
#ifdef CHANGED
  case SC_ThreadCreate: {
      int f = machine->ReadRegister(4);
      int arg = machine->ReadRegister(5);
      int wrapper = machine->ReadRegister(6);
      int result = do_ThreadCreate(f, arg, wrapper);
      machine->WriteRegister(2, result);
    break;
}

case SC_ThreadExit: {
  do_ThreadExit();
    break;
}

    case SC_PutChar:
    {
      // récuperer le caractère depuis le registre $4
      int c = machine->ReadRegister(4);
      // appeler le driver putchar
      consoledriver->PutChar(c);

      break;
    }

    case SC_PutString:
    {
      int uaddr = machine->ReadRegister(4);
      char kbuf[MAX_STRING_SIZE];

      for (;;)
      {
        unsigned n = copyStringFromMachine(uaddr, kbuf, MAX_STRING_SIZE);
        consoledriver->PutString(kbuf);
        if (n < MAX_STRING_SIZE - 1)
          break;
        uaddr += (int)n;
      }

      break;

    }

    case SC_Exit:
    {
      do_Exit();
      break;
    }
    case SC_GetChar:
    {
      int c = consoledriver->GetChar();
      machine->WriteRegister(2, c);

      break;
    }

    case SC_GetString:
    {
      // les arguments
      int userAddr = machine->ReadRegister(4); // l'adress dans le quel copier
      int size = machine->ReadRegister(5);

      // vérifie la taille
      if (size <= 0 || size > MAX_STRING_SIZE)
      {
        machine->WriteRegister(2, 0);

        break;
      }

      // lecture dans noyau
      char kernelBuffer[MAX_STRING_SIZE];
      consoledriver->GetString(kernelBuffer, size);

      // faire une copie dans l'adresse de l'arg
      unsigned copied = copyStringToMachine(kernelBuffer, userAddr, size);
      machine->WriteRegister(2, copied); 
      break;
    }

    case SC_Write:
    {
      int userAddr = machine->ReadRegister(4);
      int size = machine->ReadRegister(5);
      int fileId = machine->ReadRegister(6);

      int written = -1;
      if (size < 0) {
        written = -1;
      } else if (size == 0) {
        written = 0;
      } else if (fileId == ConsoleOutput) {
        char *buffer = new char[size];
        if (copyBufferFromMachine(userAddr, buffer, (unsigned)size)) {
          for (int i = 0; i < size; ++i) {
            consoledriver->PutChar((unsigned char)buffer[i]);
          }
          written = size;
        } else {
          written = -1;
        }
        delete[] buffer;
      } else {
        written = -1;
      }
      machine->WriteRegister(2, written);
      break;
    }

    case SC_Read:
    {
      int userAddr = machine->ReadRegister(4);
      int size = machine->ReadRegister(5);
      int fileId = machine->ReadRegister(6);

      if (size <= 0) {
        machine->WriteRegister(2, 0);
        break;
      }

      int bytesRead = -1;
      if (fileId == ConsoleInput) {
        char *buffer = new char[size];
        bytesRead = 0;
        while (bytesRead < size) {
          int c = consoledriver->GetChar();
          if (c < 0) {
            break;
          }
          buffer[bytesRead++] = (char)c;
          if (c == '\n') {
            break;
          }
        }
        if (bytesRead > 0) {
          if (!copyBufferToMachine(buffer, userAddr, (unsigned)bytesRead)) {
            bytesRead = -1;
          }
        } else {
          bytesRead = 0;
        }
        delete[] buffer;
      }
      machine->WriteRegister(2, bytesRead);
      break;
    }

    case SC_PutInt:
    {
      int n = machine->ReadRegister(4);
      char buffer[32];
      snprintf(buffer, sizeof(buffer), "%d", n);
      consoledriver->PutString(buffer);

      break;
    }
    
    case SC_GetInt:
{
    int userAddr = machine->ReadRegister(4);  
    char buffer[32];
    consoledriver->GetString(buffer, sizeof(buffer));
    
    int value;
    int result = sscanf(buffer, "%d", &value);
    
    if (result == 1) {
        machine->WriteMem(userAddr, 4, value);  
    } else {
      // cas d'échec mettre 0 
        machine->WriteMem(userAddr, 4, 0);
    }
    UpdatePC();
    break;
}

  case SC_SemCreate:
  {
      int init = machine->ReadRegister(4);
      int id = do_SemCreate(init);
      machine->WriteRegister(2, id);
      break;
  }

  case SC_SemP:
  {
      int semId = machine->ReadRegister(4);
      int result = do_SemP(semId);
      machine->WriteRegister(2, result);
      break;
  }

  case SC_SemV:
  {
      int semId = machine->ReadRegister(4);
      int result = do_SemV(semId);
      machine->WriteRegister(2, result);
      break;
  }

  case SC_SemDestroy:
  {
      int semId = machine->ReadRegister(4);
      int result = do_SemDestroy(semId);
      machine->WriteRegister(2, result);
      break;
  }
  case SC_ForkExec:
  {
      int uaddr = machine->ReadRegister(4);
      char kbuf[MAX_STRING_SIZE];
      copyStringFromMachine(uaddr, kbuf, MAX_STRING_SIZE);
      int result = do_ForkExec(kbuf);
      machine->WriteRegister(2, result);
      break;
  }

  case SC_Exec:
  {
      int uaddr = machine->ReadRegister(4);
      char kbuf[MAX_STRING_SIZE];
      copyStringFromMachine(uaddr, kbuf, MAX_STRING_SIZE);
      int result = do_Exec(kbuf);
      machine->WriteRegister(2, result);
      break;
  }

  case SC_Join:
  {
      int pid = machine->ReadRegister(4);
      int result = do_Join(pid);
      machine->WriteRegister(2, result);
      break;
  }

#endif

  default:
  {
    ASSERT_MSG(FALSE, "Unimplemented system call %d\n", type);
  }
  }

    // Do not forget to increment the pc before returning!
    // This skips over the syscall instruction, to continue execution
    // with the rest of the program
    UpdatePC();
    break;
  }

case PageFaultException:
  if (!address)
  {
    ASSERT_MSG(FALSE, "NULL dereference at PC %x!\n", machine->registers[PCReg]);
  }
  else
  {
    // For now
    ASSERT_MSG(FALSE, "Page Fault at address %x at PC %x\n", address, machine->registers[PCReg]);
  }
  break;

case ReadOnlyException:
  // For now
  ASSERT_MSG(FALSE, "Read-Only at address %x at PC %x\n", address, machine->registers[PCReg]);
  break;

case BusErrorException:
  // For now
  ASSERT_MSG(FALSE, "Invalid physical address at address %x at PC %x\n", address, machine->registers[PCReg]);
  break;

case AddressErrorException:
  // For now
  ASSERT_MSG(FALSE, "Invalid address %x at PC %x\n", address, machine->registers[PCReg]);
  break;

case OverflowException:
  // For now
  ASSERT_MSG(FALSE, "Overflow at PC %x\n", machine->registers[PCReg]);
  break;

case IllegalInstrException:
  // For now
  ASSERT_MSG(FALSE, "Illegal instruction at PC %x\n", machine->registers[PCReg]);
  break;

default:
  ASSERT_MSG(FALSE, "Unexpected user mode exception %d %d %x at PC %x\n", which, type, address, machine->registers[PCReg]);
  break;
}
}
