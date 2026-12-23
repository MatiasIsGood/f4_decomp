// src/f4staging/f4blk_140f00000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140f04b50
namespace f4m_140f04b50 {
extern const float DAT_142c4b1f0;
extern const float DAT_142c5fed0;
extern unsigned __int64 DAT_1458d0ac0;
extern float DAT_145ac8e94;
extern float DAT_145ac8e98;
extern unsigned char DAT_145ac8e9c;
extern bool DAT_145ac8e9d;
extern __int64 DAT_145ac92f0;
extern __int64 DAT_145ac92f8;

extern "C" {
bool FUN_140023870(const void* handle, void* out);
float FUN_140d1dc90(unsigned __int64 calendar);
void FUN_140d73d30(void* actor);
int FUN_140d73dd0(void* actor);
void FUN_140d7a6c0(void* actor, float delta);
bool FUN_140e2a540(void* process);
void FUN_140f097d0(void* self, void* actor);
__int64 FUN_141b158f0();
}

struct Actor;

// NiPointer<Actor> holds a single strong reference.  // src: PDB 1.10.155
struct NiPointerActor {
    Actor* m_pObject;
};

// BSHandleRefObject: the vtable pointer at +0 and the intrusive refcount at +8.  // src: PDB 1.10.155
struct BSHandleRefObject {
    virtual void niRefObjectDtor();
    virtual void deleteThis();
    volatile long m_uiRefCount;  // manipulated atomically  // src: PDB 1.10.155
};

// AIProcess fields touched by this function.  // src: PDB 1.10.155
struct AIProcess {
    char pad0[0x48];
    float fHourLastProcessed;
};

// Actor fields touched by this function.  // src: PDB 1.10.155
struct Actor {
    char pad0[0x10];
    unsigned int iFormFlags;
    char pad1[0xc];
    BSHandleRefObject handleRefObject;
    char pad2[0x134 - 0x30];
    unsigned int actorStateFlags;
    char pad3[0x2d0 - 0x138];
    unsigned int flags;
    char pad4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
};

struct ActorHandle {
    unsigned int handle;
};

// BSPointerHandle<Actor> array.  // src: PDB 1.10.155
struct ActorHandleArray {
    ActorHandle* pBuffer;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

// ProcessLists fields touched by this function.  // src: PDB 1.10.155
struct ProcessLists {
    char pad0[0x88];
    ActorHandleArray MiddleLowActorHandleArray;
    char pad1[0x210 - 0xa0];
    unsigned int iCurrentMiddleLowActor;

    void UpdateMiddleLowList(bool abCheckTime);  // src: PC_PDB_2019 0x140f04b50
};

void ProcessLists::UpdateMiddleLowList(bool abCheckTime)  // src: PC_PDB_2019 0x140f04b50
{
    unsigned int iSize = MiddleLowActorHandleArray.size;
    NiPointerActor spactor;
    spactor.m_pObject = nullptr;

    if (iCurrentMiddleLowActor >= iSize || DAT_145ac8e9c)
        iCurrentMiddleLowActor = 0;

    unsigned int v5 = 0;
    if (iSize != 0) {
        Actor* m_pObject;
        do {
            FUN_140023870(&MiddleLowActorHandleArray.pBuffer[iCurrentMiddleLowActor], &spactor);
            m_pObject = spactor.m_pObject;
            if (m_pObject != nullptr) {
                unsigned int Flags = m_pObject->flags;
                if (((unsigned char)(Flags >> 9) & 1) == 0) {
                    unsigned int iFormFlags = m_pObject->iFormFlags;
                    if (((unsigned char)(iFormFlags >> 21) & 1) == 0 && ((unsigned char)(Flags >> 1) & 1) != 0 && m_pObject->pCurrentProcess != nullptr) {
                        if (((unsigned char)(iFormFlags >> 11) & 1) != 0 || ((unsigned char)(iFormFlags >> 5) & 1) != 0 || FUN_140d73dd0(m_pObject) != 2) {
                            m_pObject->actorStateFlags |= 0x400;
                            FUN_140f097d0(this, m_pObject);
                        } else {
                            float fHourLastProcessed = m_pObject->pCurrentProcess->fHourLastProcessed;
                            if (fHourLastProcessed == -1.0f) {
                                FUN_140d73d30(m_pObject);
                            } else {
                                float delta = DAT_145ac8e98;
                                if ((DAT_145ac8e98 != 0.0f
                                     || DAT_145ac8e94 - fHourLastProcessed >= 0.15f / FUN_140d1dc90(DAT_1458d0ac0)
                                     || fHourLastProcessed > DAT_145ac8e94)
                                    && FUN_140e2a540(m_pObject->pCurrentProcess)) {
                                    FUN_140d7a6c0(m_pObject, delta);
                                }
                            }
                        }
                    }
                }
            }

            ++iCurrentMiddleLowActor;
            if (iCurrentMiddleLowActor >= MiddleLowActorHandleArray.size)
                iCurrentMiddleLowActor = 0;

            bool timedOut;
            if (abCheckTime) {
                timedOut = FUN_141b158f0() - DAT_145ac92f0 > DAT_145ac92f8;
                DAT_145ac8e9d = timedOut;
            } else {
                timedOut = DAT_145ac8e9d;
            }
            if (timedOut)
                break;
            ++v5;
        } while (v5 < MiddleLowActorHandleArray.size);

        if (m_pObject != nullptr) {
            BSHandleRefObject* ref = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->deleteThis();
        }
    }
}
}   // namespace f4m_140f04b50

// @f4 0x140f04dc0
namespace f4m_140f04dc0 {
class Actor;
struct AIProcess;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class Actor : public TESObjectREFR {
public:
  char referenceData[0x134 - 0x30];
  unsigned changeFlags;
  char pad2[0x2d0 - 0x138];
  unsigned stateFlags;
  char stateData[0x300 - 0x2d4];
  AIProcess *process;
  static bool flagged(unsigned value, unsigned bit) {
    return ((value >> bit) & 1) != 0;
  }
};

struct AIProcess {
  char pad[0x48];
  float fLastUpdate;
};

struct Calendar;
struct ProcessLists;
extern int FUN_140d73dd0(Actor const *self) throw();
extern float FUN_140d1dc90(Calendar const *self) throw();
extern bool FUN_140e2a540(AIProcess const *self) throw();
extern void FUN_140d7a6c0(Actor *self, float afDelta) throw();
extern void FUN_140f097d0(ProcessLists *self, Actor *apActor) throw();
extern __int64 FUN_141b158f0() throw();

extern void FUN_140d73d30(Actor *) throw();
extern bool DAT_145ac8e9c, DAT_145ac8e9d;
extern float DAT_145ac8e98, DAT_145ac8e94;
extern __int64 DAT_145ac92f0, DAT_145ac92f8;
extern Calendar *DAT_1458d0ac0;

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct ProcessLists {
  char earlierLists[0x70];
  HandleArray MiddleHighActorHandleArray;
  char processingState[0x20c - 0x88];
  unsigned iCurrentMiddleHighActor;
  void UpdateMiddleHighList(bool abCheckTime);
};

// src: PC_PDB_2019 0x140f04dc0
void ProcessLists::UpdateMiddleHighList(bool abCheckTime) {
  typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
  NiPointer<Actor> spactor;
  if (iCurrentMiddleHighActor >= MiddleHighActorHandleArray.size ||
      DAT_145ac8e9c)
    iCurrentMiddleHighActor = 0;
  for (unsigned i = 0; i < MiddleHighActorHandleArray.size; ++i) {
    if (abCheckTime)
      DAT_145ac8e9d = FUN_141b158f0() - DAT_145ac92f0 > DAT_145ac92f8;
    if (DAT_145ac8e9d)
      break;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        static_cast<const ActorHandle *>(
            MiddleHighActorHandleArray.data)[iCurrentMiddleHighActor],
        spactor);
    Actor *actor = spactor.ptr;
    if (actor && !Actor::flagged(actor->stateFlags, 9) &&
        !Actor::flagged(actor->iFormFlags, 21) &&
        Actor::flagged(actor->stateFlags, 1) && actor->process) {
      if (!Actor::flagged(actor->iFormFlags, 11) &&
          !Actor::flagged(actor->iFormFlags, 5) && FUN_140d73dd0(actor) == 1) {
        float last = actor->process->fLastUpdate;
        if (last == -1.0f)
          FUN_140d73d30(actor);
        else {
          float delta = DAT_145ac8e98;
          if ((delta != 0.0f ||
               DAT_145ac8e94 - last >= 0.05f / FUN_140d1dc90(DAT_1458d0ac0) ||
               last > DAT_145ac8e94) &&
              FUN_140e2a540(actor->process))
            FUN_140d7a6c0(actor, delta);
        }
      } else {
        actor->changeFlags |= 0x400;
        FUN_140f097d0(this, actor);
      }
    }
    ++iCurrentMiddleHighActor;
    if (iCurrentMiddleHighActor >= MiddleHighActorHandleArray.size)
      iCurrentMiddleHighActor = 0;
  }
}
}   // namespace f4m_140f04dc0
