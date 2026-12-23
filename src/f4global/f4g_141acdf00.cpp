#include "BSSpinLock.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSSafeSleep {
  unsigned uiCounter;

public:
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

class BSSoundMessage;
enum PROCESS_AUDIO_MESSAGE_RESULT { RecycleMessage, KeepMessage, StopProcessing };
class SoundMessageList {
public:
  BSSoundMessage *pHead, *pTail;
  SoundMessageList() : pHead(0), pTail(0) {}
  ~SoundMessageList();
  bool IsEmpty() const;
  BSSoundMessage *RemoveHead();
  void SwapContents(SoundMessageList &);
};
class SoundMessageStack {
public:
  void Push(BSSoundMessage *&);
  BSSoundMessage *Pop();
};
class BSGameSound {
public:
  char playbackState[0xa4];
  float fCurrentVolume;
  void SetVolume(float);
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;

protected:
  void ProcessMessages();
  PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage *);
  void FreeMessage(BSSoundMessage *);
};
// The drained local list still has a cleanup call at scope exit.
extern void FUN_141aee560(SoundMessageList *);
inline SoundMessageList::~SoundMessageList() { FUN_141aee560(this); }
extern SoundMessageList DAT_145b0d238;
extern BSSpinLock DAT_145b0d300;
enum MEM_CONTEXT { MC_AUDIO = 47 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
extern unsigned DAT_145b0d490;
extern uint64_t DAT_145b0d488;

struct SoundNode {
  BSGameSound *entries[6];
  SoundNode *children[7];
  unsigned count;
};
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
struct SoundSet : BSTObjectArenaScrapAlloc {
  unsigned size, capacity;
  SoundNode *root;
  void *arena;
};
struct FadeTable;
struct UpdateFade {
  BSAudioManager *manager;
  uint64_t *elapsed;
};
struct UpdateCategory {
  uint64_t *elapsed;
  BSAudioManager *manager;
  SoundSet *sounds;
};
struct RefreshSoundVolume {};
struct RefreshEach {
  const RefreshSoundVolume *functor;
};
extern FadeTable DAT_143841ac8, DAT_143841af8, DAT_143841b28;
// Each fade table receives a callback with references to its update state.
extern void FUN_141ad67d0(FadeTable *, const UpdateFade &);
// The arena initializes its heap before the root allocation.
extern void FUN_141b13830(BSTObjectArenaScrapAllocBase *);
extern void FUN_141ad69a0(FadeTable *, const UpdateCategory &);
extern void FUN_141ad6410(FadeTable *, const UpdateCategory &);
// The child visitor returns one to continue.
extern int FUN_141ad8920(const SoundNode *, const RefreshEach &);
// Both traversal exits destroy the same set.
extern void FUN_141add8c0(SoundSet *);

class AutoMemContext {
public:
  MEM_CONTEXT iOldMemContext;
  AutoMemContext(MEM_CONTEXT memContext, bool overridable = true, const char *apFile = 0,
                 int aiLine = 0) {
    Enter(memContext, overridable, apFile, aiLine);
  }
  void Enter(MEM_CONTEXT memContext, bool, const char *, int) {
    iOldMemContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = memContext;
  }
  ~AutoMemContext() { Leave(); }
  void Leave() { DAT_146a8c9c0 = iOldMemContext; }
};
// src: PC_PDB_2019 0x141acdf00
void BSAudioManager::ProcessMessages() {
  AutoMemContext context(MC_AUDIO);
  bool stop = false;
  BSSoundMessage *pmsg = 0;
  SoundMessageList *messages = pMessages[iMessageProcessingListIndex];
  if (DAT_145b0d238.pHead || DAT_145b0d238.pTail) {
    SoundMessageList localDeferredMessages;
    DAT_145b0d238.SwapContents(localDeferredMessages);
    while (localDeferredMessages.pHead || localDeferredMessages.pTail) {
      pmsg = localDeferredMessages.RemoveHead();
      if (ProcessMessage(pmsg) == RecycleMessage)
        pGarbageMessages->Push(pmsg);
    }
  }
  if (messages) {
    while (!messages->IsEmpty() && !stop) {
      pmsg = messages->RemoveHead();
      PROCESS_AUDIO_MESSAGE_RESULT result = ProcessMessage(pmsg);
      stop = result == StopProcessing;
      if (result == RecycleMessage)
        pGarbageMessages->Push(pmsg);
    }
    if (!stop) {
      unsigned thread = GetCurrentThreadId();
      if (DAT_145b0d300.owningThread == thread) {
        _InterlockedIncrement((long *)&DAT_145b0d300.lockCount);
      } else {
        BSSafeSleep waiter;
        while (_InterlockedCompareExchange((long *)&DAT_145b0d300.lockCount, 1, 0)) {
          waiter.Sleep();
        }
        DAT_145b0d300.owningThread = thread;
        _mm_mfence();
      }
      iMessageListIndex = (iMessageListIndex - 1) & 1;
      iMessageProcessingListIndex = (iMessageListIndex - 1) & 1;
      DAT_145b0d300.Unlock();
      while ((pmsg = pGarbageMessages->Pop()) != 0)
        FreeMessage(pmsg);
    }
  }
  if (!(DAT_145b0d490 & 1)) {
    DAT_145b0d490 |= 1;
    DAT_145b0d488 = GetTickCount64();
  }
  uint64_t now = GetTickCount64();
  uint64_t uideltaMS = now - DAT_145b0d488;
  DAT_145b0d488 = now;
  UpdateFade fade = {this, &uideltaMS};
  FUN_141ad67d0(&DAT_143841ac8, fade);
  SoundSet soundsToTouch;
  FUN_141b13830(&soundsToTouch);
  soundsToTouch.size = 0;
  soundsToTouch.capacity = 6;
  soundsToTouch.root = 0;
  soundsToTouch.arena = 0;
  SoundNode *node = static_cast<SoundNode *>(soundsToTouch.Allocate(128));
  node->count = 0;
  node->children[0] = 0;
  soundsToTouch.root = node;
  UpdateCategory category = {&uideltaMS, this, &soundsToTouch};
  FUN_141ad69a0(&DAT_143841af8, category);
  UpdateCategory sound = {&uideltaMS, this, &soundsToTouch};
  FUN_141ad6410(&DAT_143841b28, sound);
  const RefreshSoundVolume refresh = {};
  RefreshEach visitor = {&refresh};
  node = soundsToTouch.root;
  if (node && node->count) {
    unsigned remaining = node->count;
    BSGameSound **entry = node->entries;
    SoundNode **child = node->children;
    do {
      if (*child && FUN_141ad8920(*child, visitor) != 1)
        goto finishedRefresh; // A stopped visitor skips the last child but still releases the tree.
      (*entry)->SetVolume((*entry)->fCurrentVolume);
      ++entry;
      ++child;
    } while (--remaining);
    if (*child)
      FUN_141ad8920(*child, visitor);
  }
finishedRefresh:
  FUN_141add8c0(&soundsToTouch);
}
