// src/f4staging/f4blk_140f60000_0_f2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x140f60810
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f60810 {
#define BSTARRAY_SPECIAL_MEMBERS
extern float DAT_142c4b1f4;
extern char DAT_142c496c8[], DAT_142c4a948[];

extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class AITimeStamp {
public:
    AITimeStamp &operator=(const AITimeStamp &rhs) { fTimeStamp = rhs.fTimeStamp; return *this; }
    float fTimeStamp;
    bool operator<(AITimeStamp rhs) const { return fTimeStamp < rhs.fTimeStamp; }
};
class AIProcess {
public:
    void SetShouldCalculateLight() throw();
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    unsigned char actorState[0x2d0];
    AIProcess *pCurrentProcess;
};
template<class T> class NiPointer {
public:
    void Set(T *p) {
        if (m_pObject != p) {
            T *old = m_pObject;
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T *p) : m_pObject(p) { if (p) p->IncRefCount(); m_pObject = p; }
    NiPointer(const NiPointer &rhs) throw() : m_pObject(rhs.m_pObject) {
        if (rhs.m_pObject) rhs.m_pObject->IncRefCount();
        m_pObject = rhs.m_pObject;
    }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;


class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.m_pObject->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.m_pObject != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;


class ActorKnowledge : public NiRefObject {
public:
    ActorHandle hOwner, hTarget;
    int eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    class DetectionState *spDetectionState;
    struct : BSTArrayHeapAllocator, BSTArrayBase {} ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
};
class DetectionQueueHeap : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct AllocatorFunctor { const void *vtable; BSTArrayHeapAllocator *allocator; };
    unsigned AppendSlot(AllocatorFunctor &allocator) throw() {
        unsigned allocSize = capacity;
        allocator.vtable = DAT_142c4a948; allocator.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator), allocSize, sizeof(NiPointer<ActorKnowledge>));
        allocator.vtable = DAT_142c496c8;
        return index;
    }
};
extern unsigned FUN_140f61960(DetectionQueueHeap *, unsigned) throw();
extern unsigned FUN_140f61820(DetectionQueueHeap *, unsigned) throw();
class DetectionManager {
    DetectionQueueHeap DetectionQueue;
    BSSpinLock DetectionQueueLock;
protected:
    void QueueDetectionRequest(ActorKnowledge *, AITimeStamp) throw();
};

// src: PC_PDB_2019 0x140f60810
void DetectionManager::QueueDetectionRequest(ActorKnowledge *apActorKnowledge, AITimeStamp afTimeStamp) throw()
{
    MemoryContext context(0x70);
    BSAutoLock<BSSpinLock> lock(DetectionQueueLock);
    if (DAT_142c4b1f4 == apActorKnowledge->fDetectionQueuedTimeStamp.fTimeStamp) {
        apActorKnowledge->fDetectionQueuedTimeStamp = afTimeStamp;
        {
            NiPointer<ActorKnowledge> knowledge(apActorKnowledge);
            DetectionQueueHeap::AllocatorFunctor allocator;
            unsigned index = DetectionQueue.AppendSlot(allocator);
            if (index != ~0u) {
                new (static_cast<NiPointer<ActorKnowledge> *>(DetectionQueue.data) + index) NiPointer<ActorKnowledge>(knowledge);
                FUN_140f61960(&DetectionQueue, index);
            }
        }
        const ActorHandle handle = apActorKnowledge->hTarget;
        NiPointer<Actor> spTarget;
        ActorManager::GetSmartPointer(handle, spTarget);
        if (spTarget.m_pObject && spTarget.m_pObject->pCurrentProcess)
            spTarget.m_pObject->pCurrentProcess->SetShouldCalculateLight();
    } else if (afTimeStamp < apActorKnowledge->fDetectionQueuedTimeStamp) {
        apActorKnowledge->fDetectionQueuedTimeStamp = afTimeStamp;
        NiPointer<ActorKnowledge> knowledge(apActorKnowledge);
        unsigned index = ~0u;
        for (unsigned i = 0; i < DetectionQueue.size && index == ~0u; ++i)
            if (static_cast<NiPointer<ActorKnowledge> *>(DetectionQueue.data)[i].m_pObject == knowledge.m_pObject)
                index = i;
        if (index < DetectionQueue.size && FUN_140f61960(&DetectionQueue, index) == index)
            FUN_140f61820(&DetectionQueue, index);
    }
}
}   // namespace f4m_140f60810
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
