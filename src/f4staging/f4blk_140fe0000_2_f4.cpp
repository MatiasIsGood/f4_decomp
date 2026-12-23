// src/f4staging/f4blk_140fe0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140fe20e0
namespace f4m_140fe20e0 {
class VATS;
class BGSCameraShot;
class VATSCommand;
extern void FUN_1402bfcd0(class VATSCommand *apPtr);

class VATSCommand {
public:
  long refCount;
  int eAction;
  char actionData[0x10c];
  unsigned playbackState;
  char playbackData[8];
  unsigned char remainingActions, playbackFlags;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() { FUN_1402bfcd0(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>
    CommandPtr;
struct VATSCameraContext {
  void *pForceCameraPath, *pCameraPath, *pCameraList;
  BGSCameraShot *pCamera;
};
class VATS {
public:
  char eventSinks[0x28];
  struct {
    CommandPtr *data;
    unsigned __int64 capacity;
    unsigned size;
  } CommandsA;
  int eMode;
  VATSCameraContext &rCameraContext;
  char playbackState[0x80];
  mutable BSSpinLock kSpinLock;
  bool GetCurrentAction(CommandPtr &aspCommand) const {
    BSAutoLock<BSSpinLock> guard(kSpinLock);
    if (aspCommand.ptr) {
      VATSCommand *old = aspCommand.ptr;
      aspCommand.ptr = 0;
      FUN_1402bfcd0(old);
    }
    if (CommandsA.size) {
      VATSCommand *command = CommandsA.data[0].ptr;
      VATSCommand *old = aspCommand.ptr;
      if (command != old) {
        aspCommand.ptr = command;
        if (command)
          _InterlockedIncrement(&command->refCount);
        FUN_1402bfcd0(old);
      }
    }
    return aspCommand.ptr != 0;
  }
  void QuitVATSPlayback(bool, bool, bool);
};
class PlayerCharacter {
public:
  char actorData[0x134];
  unsigned actorState;
  bool HasState(unsigned bit) const { return ((actorState >> bit) & 1) != 0; }
};
extern PlayerCharacter *DAT_145aa4388;
class BSTimer;
extern BSTimer DAT_145b5b6c0;
extern bool FUN_140fe2290(const VATS *, void *);
extern void FUN_140fe3de0(VATS *);
extern void FUN_141b139a0(BSTimer *, float, bool);
extern void FUN_140fed470(void *, unsigned, unsigned);

// src: PC_PDB_2019 0x140fe20e0
void VATS::QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback,
                            bool abForceQuitNow) {
  bool canQuit = true;
  BSAutoLock<BSSpinLock> guard(kSpinLock);
  if (!eMode)
    canQuit = false;
  if (!abForceQuit && CommandsA.size && CommandsA.data[0].ptr->eAction == 9)
    canQuit = false;
  if (canQuit) {
    CommandPtr spcurrCommand;
    if (abFinishCommandPlayback || DAT_145aa4388->HasState(21) ||
        (FUN_140fe2290(this, &spcurrCommand) &&
         (spcurrCommand.ptr->playbackFlags & 1))) {
      CommandPtr command;
      if (GetCurrentAction(command) && command.ptr->remainingActions > 1) {
        if (abForceQuitNow)
          command.ptr->remainingActions = 0;
        command.ptr->playbackState = 0;
      }
      if (CommandsA.size > 1)
        FUN_140fed470(&CommandsA, 1, CommandsA.size - 1);
    } else {
      FUN_140fe3de0(this);
      FUN_141b139a0(&DAT_145b5b6c0, 1.0f, false);
    }
  }
}
}   // namespace f4m_140fe20e0

// @f4 0x140fe2340
namespace f4m_140fe2340 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void FUN_1402bfcd0(void* object) throw();                            // releases a reference

// Holds the spin lock for its scope.
struct BSAutoLock_140fe2340
{
    explicit BSAutoLock_140fe2340(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140fe2340() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Object_140fe2340;

void FUN_140fea490(void* table, Object_140fe2340*** out);

struct Owner_140fe2340
{
    bool FUN_140fe2340(Object_140fe2340** out);

    char pad00[0x28];
    char table[0xd0 - 0x28];        // 0x28
    BSSpinLock lock;                // 0xd0
};

bool Owner_140fe2340::FUN_140fe2340(Object_140fe2340** out)
{
    bool found;
    {
        BSAutoLock_140fe2340 guard(&lock);
        Object_140fe2340* old = *out;
        if (old)
        {
            *out = 0;
            FUN_1402bfcd0(old);
        }
        Object_140fe2340** copy = out;
        FUN_140fea490(table, &copy);
        found = *out != 0;
    }
    return found;
}
}   // namespace f4m_140fe2340
