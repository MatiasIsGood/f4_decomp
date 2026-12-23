// src/f4staging/f4blk_140f80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f8d510
namespace f4m_140f8d510 {
// src: PC_PDB_2019 0x140f8d510

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class TESObjectREFR;

// Yields for the first waits, then sleeps.
struct BSSafeSleep140f8d510 {
    BSSafeSleep140f8d510() : uiSpinCount(0) {}
    void Wait()
    {
        if (uiSpinCount < 10000) {
            ++uiSpinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    uint32_t uiSpinCount;
};

// A spin lock that is not reentrant.
class BSNonReentrantSpinLock {
public:
    void Lock()
    {
        BSSafeSleep140f8d510 kSleeper;
        if (_InterlockedCompareExchange(&lLock, 1, 0)) {
            do
                kSleeper.Wait();
            while (_InterlockedCompareExchange(&lLock, 1, 0));
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    long lLock;
};

// Holds a lock for the lifetime of the scope.
template <class T>
class BSAutoLock {
public:
    explicit BSAutoLock(T* apLock) : pLock(apLock) { pLock->Lock(); }
    ~BSAutoLock()
    {
        if (pLock)
            pLock->Unlock();
    }
    T* pLock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->iHandle = arOther.iHandle; }
    bool operator==(const BSPointerHandle& arOther) const { return this->iHandle == arOther.iHandle; }
};

class AnimationObject {
public:
    uint8_t unk00[0x1c];
    BSPointerHandle<TESObjectREFR> hUser;
};

// An array of animation objects (a BSTArray of smart pointers).
struct AnimObjectArray140f8d510 {
    AnimationObject** pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class AnimationObjects {
public:
    bool GetUsingAnimationObject(BSPointerHandle<TESObjectREFR> ahRef);

    uint8_t unk00[0x08];
    AnimObjectArray140f8d510 AnimObject;
    void* pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// True when some animation object is being used by the reference.
bool AnimationObjects::GetUsingAnimationObject(BSPointerHandle<TESObjectREFR> ahRef)
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(&ObjectALock);
    bool bFound = false;
    for (uint32_t i = 0; i < AnimObject.uiSize && !bFound; ++i) {
        AnimationObject* pObject = AnimObject.pData[i];
        if (pObject && pObject->hUser == ahRef)
            bFound = true;
    }
    return bFound;
}
}   // namespace f4m_140f8d510

// @f4 0x140f8dc70
namespace f4m_140f8dc70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long) throw();
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSFixedString {
public:
  const char *data;
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};

class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &o) { this->iBits = o.iBits; }
  bool operator==(const BSPointerHandle &o) const { return this->iBits == o.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectANIO {
public:
  char pad[0x68];
  BSFixedString AnimEvent;
};

class AnimationObject {
public:
  virtual ~AnimationObject();
  char state[16];
  volatile long references;
  RefHandle hRef;
  TESObjectANIO *pTESAnimObject;
};

struct AnimationArray : BSTArrayHeapAllocator, BSTArrayBase {
  AnimationObject *operator[](unsigned i) const { return static_cast<AnimationObject **>(data)[i]; }
};
extern void FUN_140f8f800(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();

class BSInputEnableLayer;
class MemoryManager;
extern unsigned int FUN_141b22460(BSInputEnableLayer *self) throw();
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern RefHandle DAT_145aa4390;

class AnimationObjects {
public:
  void *manager;
  AnimationArray AnimObject;
  BSInputEnableLayer *pInputEnableLayer;
  unsigned iInputLayerID;
  BSNonReentrantSpinLock ObjectALock;
  void CheckEvent(RefHandle ahRef, const BSFixedString &arTestEvent);
};

// src: PC_PDB_2019 0x140f8dc70
void AnimationObjects::CheckEvent(RefHandle ahRef, const BSFixedString &arTestEvent) {
  MemoryContext context(101);
  QueueGuard guard(ObjectALock);
  bool bRemoved = false;
  bool bAllMatch = true;
  for (unsigned i = 0; i < AnimObject.size; ++i) {
    AnimationObject *o = AnimObject[i];
    if (o && o->hRef == ahRef) {
      if (o->pTESAnimObject->AnimEvent == arTestEvent) {
        bRemoved = true;
        FUN_140f8f800(&AnimObject, i, 1);
        --i;
      } else {
        bAllMatch = false;
      }
    }
  }
  if (ahRef == DAT_145aa4390 && bRemoved && bAllMatch) {
    BSInputEnableLayer *layer = pInputEnableLayer;
    if (layer) {
      pInputEnableLayer = 0;
      if (!FUN_141b22460(layer)) {
        if (DAT_1438cce00 != 2)
          FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), layer, false);
      }
    }
    iInputLayerID = 0x7fffffff;
  }
}
}   // namespace f4m_140f8dc70
