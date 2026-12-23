// src/f4staging/f4blk_140f00000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include "Actor.h"
#include "AIProcess.h"

// @f4 0x140f06020
namespace f4m_140f06020 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        FUN_1400244d0(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct PendingQueue {
    void FUN_140f15210(void** item, bool clear);
};

struct QueueOwner {
    void FUN_140f06020();

    uint8_t unk00[0x1c8];
    BSSpinLock lock;
    PendingQueue queue;
};

// Clears the pending queue under the lock.
void QueueOwner::FUN_140f06020() {
    LockGuard guard(&lock);
    void* item;
    queue.FUN_140f15210(&item, true);
}
}   // namespace f4m_140f06020

// @f4 0x140f06120
namespace f4m_140f06120 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: reasoned name (the actors near the player, kept in two buffers: the front one is read while the other is
// rebuilt)
namespace ActorRelativeToPlayer
{
    // src: PC_PDB_2019 0x140f12080
    void Add(Actor* apActor);
}

extern "C" uint32_t DAT_145ac8e80;      // index of the front buffer of the actors near the player
extern "C" uint32_t DAT_145ac8e88[2];   // number of actors in each buffer

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void RebuildActorsCloseToPlayer();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f06120
// Fills the back buffer of the actors near the player from the high process actors, then makes it the front one.
void ProcessLists::RebuildActorsCloseToPlayer()
{
    // Empty the back buffer.
    DAT_145ac8e88[1 - DAT_145ac8e80] = 0;

    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle and add it, even when it no longer exists.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and gives other registers their roles.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        ActorRelativeToPlayer::Add(spactor);
    }

    // Swap the buffers.
    _InterlockedExchange((long*)&DAT_145ac8e80, 1 - DAT_145ac8e80);
}
}   // namespace f4m_140f06120

// @f4 0x140f06330
namespace f4m_140f06330 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
    bool IsDead(bool abNotEssential) {
        typedef bool (*IsDeadFn)(Actor*, bool);
        return (*reinterpret_cast<IsDeadFn**>(this))[192](this, abNotEssential);
    }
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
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
                  NiPointer<T> &out) {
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
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> RefManager;

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return Iterator(first);
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void FUN_140f1b910(void* self, void* apDeallocateFn, void* apArg);

static inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

typedef BSSimpleList<ActorHandle> ActorList;

struct ActorListNode : ActorList {
    ActorListNode(ActorHandle item) { m_item = item; m_pkNext = 0; }
};

class ProcessLists {
    char processState[0x40];
    BSTArray<ActorHandle> HighActorHandleArray;
    char otherProcessLists[0x128];
    ActorList AliveActorList;
public:
    void CalculateAliveActorList();
};

// src: PC_PDB_2019 0x140f06330
void ProcessLists::CalculateAliveActorList() {
    while (AliveActorList.m_pkNext) {
        ActorList* next = AliveActorList.m_pkNext->m_pkNext;
        AliveActorList.m_pkNext->m_pkNext = 0;
        ActorList* node = AliveActorList.m_pkNext;
        if (node) {
            FUN_140f1b910(node, 0, 0);
            GetMemoryManager()->Deallocate(node, false);
        }
        AliveActorList.m_pkNext = next;
    }
    AliveActorList.m_item.value = 0;
    for (ActorHandle hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        RefManager::GetSmartPointer(hactor, spactor);
        Actor* actor = spactor.ptr;
        if (actor && !actor->IsDead(false) && hactor.value) {
            ActorHandle item = hactor;
            if (AliveActorList.m_item.value) {
                ActorList* node = new (GetMemoryManager()->Allocate(sizeof(ActorList), 0, false))
                    ActorListNode(AliveActorList.m_item);
                node->m_pkNext = AliveActorList.m_pkNext;
                AliveActorList.m_pkNext = node;
            }
            AliveActorList.m_item = item;
        }
    }
}
}   // namespace f4m_140f06330

// @f4 0x140f067b0
namespace f4m_140f067b0 {
class HandleManager;
class TESObjectCELL;
class BGSLocation;
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e39f20
    void SendRandomDialogue(Actor* apActor);
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* apMemory, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    // src: reasoned name (the heap, set up on first use)
    static MemoryManager& GetHeap();
};

extern "C" char DAT_1438cc980[];            // cbuffer: the storage of the heap
extern "C" unsigned int DAT_1438cce00;      // uiinitFence: 2 once the heap is set up

inline MemoryManager& MemoryManager::GetHeap()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

typedef BSSimpleList<BSPointerHandle<Actor> > ActorHandleList;

// src: PC_PDB_2019 0x140f1b910 (BSSimpleList<BSPointerHandle<Actor> >::RemoveAll)
void FUN_140f1b910(ActorHandleList* apList, void (*apFunc)(ActorHandleList*, void*), void* apData);

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class Crime;
class MuzzleFlash;
class BSTempEffect;

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void PopRandomDialogueActorList();

    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // 58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // 70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // 88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // a0
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];                  // c0
    BSTArray<BSTempEffect*> GlobalTempEffectA;                      // f8  NiPointer<BSTempEffect> elements
    BSSpinLock GlobalEffectsLock;                                   // 110
    BSTArray<BSTempEffect*> MagicEffectA;                           // 118
    BSSpinLock MagicEffectsLock;                                    // 130
    BSTArray<BSTempEffect*> InterfaceEffectA;                       // 138
    BSSpinLock InterfaceEffectsLock;                                // 150
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;            // 158
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;  // 168
    ActorHandleList AliveActorList;                                 // 180
    ActorHandleList IdleChatterActorList;                           // 190
    ActorHandleList RandomDialogueActorList;                        // 1a0
};

// src: PC_PDB_2019 0x140f067b0
// Lets the actor at the head of the random dialogue list speak and takes it off the list.
void ProcessLists::PopRandomDialogueActorList()
{
    // Q14: the list is reached through a local pointer; naming the member directly in each statement makes the
    // compiler recompute its address and gives 266 bytes instead of 235.
    ActorHandleList* pList = &RandomDialogueActorList;
    if (pList->m_pkNext || pList->m_item.m_handle.m_handle)
    {
        // Look the actor up and let it say its random dialogue when it has a process.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer reloads the pointer from the stack and gives other registers their roles.
        BSScopedHandleRef<Actor> spmember(LookupActorByHandle(pList->m_item));
        if (spmember && spmember->pCurrentProcess)
            spmember->pCurrentProcess->SendRandomDialogue(spmember);

        // Remove the head: the second node moves into the head and is freed.
        ActorHandleList* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            FUN_140f1b910(pNext, 0, 0);
            MemoryManager::GetHeap().Deallocate(pNext, false);
        }
        else
        {
            pList->m_item.m_handle.m_handle = 0;
        }
    }
}
}   // namespace f4m_140f067b0

// @f4 0x140f069f0
namespace f4m_140f069f0 {
class Actor;
class TESObjectREFR;
class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    uint32_t iBits;
};

template <class T>
class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}

    NiPointer<T> get() const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// GetSmartPointer only reads the handle and writes the smart pointer it is given.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arSmartPointer);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arSmartPointer);
};

// Resolves the handle into a smart pointer (null when the handle is stale).
template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;        // 08
    uint32_t uiFormFlags;      // 10
    uint32_t uiFormID;         // 14
    uint16_t usInGameFlags;    // 18
    uint8_t ucFormType;        // 1A
    uint8_t pad1B[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class AIProcess
{
public:
    void ClearObjectFromAcquireList(uint32_t auiFormID);
    void RemoveHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;  // 300
};

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;   // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayAllocatorFunctor
{
    const void* const* vtable;
    BSScrapArrayAllocator* pAllocator;
};

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}

    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        return iterator(!this->size ? 0 : static_cast<T*>(this->data));
    }
    iterator end()
    {
        return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    uint32_t Add(const T& aItem)
    {
        ScrapArrayAllocatorFunctor kFunctor;
        kFunctor.vtable = DAT_142c49db8;
        kFunctor.pAllocator = this;
        const uint32_t uiIndex = this->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->capacity, sizeof(T));
        kFunctor.vtable = DAT_142c496c8;
        if (uiIndex != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
        return uiIndex;
    }
};

typedef BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> ActorHandleArray;

class ProcessLists
{
public:
    void GetActorTargetinganObject(uint32_t aId, TESObjectREFR* apTarget, BSScrapArray<BSPointerHandle<Actor> >& arOutArray);

    char pad00[0xA0];
    ActorHandleArray* allProcesses[4];  // A0
};

// src: PC_PDB_2019 0x140f069f0
void ProcessLists::GetActorTargetinganObject(uint32_t aId, TESObjectREFR* apTarget, BSScrapArray<BSPointerHandle<Actor> >& arOutArray)
{
    TESObjectREFR* pTarget = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(aId));
    for (ActorHandleArray* pList : allProcesses) {
        if (pList) {
            for (BSPointerHandle<Actor> hactor : *pList) {
                NiPointer<Actor> spactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
                if (spactor) {
                    AIProcess* pProcess = spactor->pCurrentProcess;
                    if (pProcess) {
                        pProcess->ClearObjectFromAcquireList(aId);
                        if (pTarget) {
                            pProcess->RemoveHeadTrackTarget(spactor, pTarget);
                        }
                    }
                    NiPointer<TESObjectREFR> sptarget = spactor->GetCurrentTarget().get();
                    if (sptarget) {
                        if (sptarget->uiFormID == aId && apTarget != spactor) {
                            arOutArray.Add(hactor);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140f069f0

// @f4 0x140f06c10
namespace f4m_140f06c10 {

// src: PC_PDB_2019 0x140f06c10 (function name, parameters and the locals hactor and spactor; ProcessLists::AllProcessArrays at 0xa0)
// src: PDB 1.10.155 (PTYPE; TESPackage's type byte at 0x24)

enum PTYPE
{
};

// src: PDB 1.10.155 (TESPackage: TESForm then the package data, whose type byte sits at 0x24)
class TESPackage : public TESForm
{
public:
    unsigned int iPackFlags;   // 20
    char cPackType;            // 24
};

class HandleManager;

// src: PDB 1.10.155 (class template, member, the constructor, the destructor and the conversions)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters, both overloads)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);   // Q14: noalias
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);   // Q14: noalias
};

// the process's package target handle, returned through the caller's slot (an AIProcess member, unnamed in the map)
extern "C" __declspec(noalias) const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* FUN_140e2a230(
    AIProcess* apProcess, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* ahOut);   // Q14: noalias

// src: PDB 1.10.155 (ProcessLists: AllProcessArrays at 0xa0; the size, 0x218)
class ProcessLists
{
public:
    bool IsActorTargetingREFinPackage(const TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh);

    uint8_t unknown000[0xa0];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* AllProcessArrays[4];   // a0
    uint8_t unknown0c0[0x158];
};

typedef BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ActorHandleArray;

// src: reasoned (array iterator lifetime).
class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

class ActorHandleIterator : public BSTArrayIteratorBase
{
public:
    ActorHandleIterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* value) : current(value) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator*() const { return *current; }
    ActorHandleIterator& operator++() { ++current; return *this; }
    bool operator!=(const ActorHandleIterator& other) const { return current != other.current; }

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* current;
};

// BSTArray begin and end, inline in the game: a null pointer for an empty array
__forceinline ActorHandleIterator QBegin(ActorHandleArray& arArray)
{
    return ActorHandleIterator(!arArray.size ? 0 : static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(arArray.data));
}

__forceinline ActorHandleIterator QEnd(ActorHandleArray& arArray)
{
    return ActorHandleIterator(!arArray.size ? 0 : static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(arArray.data) + arArray.size);
}

// Actor::GetCurrentPackage (the kit's Actor has data members only)
extern "C" __declspec(noalias) TESPackage* FUN_140da8e60(const Actor* apActor);   // Q14: noalias

// the actor flag at bit 30 of the actor's flags (0x2d0)
static inline bool QActorFlag30(const Actor* apActor)
{
    return (*reinterpret_cast<const unsigned int*>(apActor->m_uFlags) >> 30) & 1;
}

static inline NiPointer<TESObjectREFR> QPackageTargetRef(AIProcess* apProcess)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhTarget = *FUN_140e2a230(apProcess, &hTarget);
    NiPointer<TESObjectREFR> spTarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rhTarget, spTarget);
    return spTarget;
}

bool ProcessLists::IsActorTargetingREFinPackage(const TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh)
{
    bool bResult = false;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor;
    hactor.iBits = 0;
    for (BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* pArray : AllProcessArrays)
    {
        if (pArray)
        {
            ActorHandleIterator pIter = QBegin(*pArray);
            const ActorHandleIterator pEnd = QEnd(*pArray);
            for (; pIter != pEnd; ++pIter)
            {
                {
                    NiPointer<Actor> spactor;
                    hactor = *pIter;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
                    if (!spactor)
                        continue;
                    TESPackage* pPackage = FUN_140da8e60(spactor);
                    bResult = pPackage && (QActorFlag30(spactor) || apType != 0x15) &&
                              QPackageTargetRef(spactor->pCurrentProcess) == apActor && pPackage->cPackType == apType;
                    if (bResult)
                        break;
                }
            }
        }
        if (bOnlyHigh)
            break;
    }
    return bResult;
}
}   // namespace f4m_140f06c10

// @f4 0x140f06e10
namespace f4m_140f06e10 {
class Actor;
class AIProcess;
class ActorPackage;
class CombatController;
class ExtraDataList;
class PackageLocation;
class PackageTarget;
class TESPackage;
class TESObjectREFR;
class HandleManager;

inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
extern ObjectRefHandle DAT_1438cce04;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class T>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
    }
};

// src: PC_PDB_2019 (BSTArray iterators)
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    T* pCurrent;
    explicit BSTArrayIterator(T* p) : pCurrent(p) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin()
    {
        return Iterator(!size ? 0 : static_cast<T*>(data));
    }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class TESPackage;

class ExtraDataList {
public:
    TESPackage* GetPackageExtra() const;
    void SetPackageExtra(TESPackage* apPack, int aiIndex, ObjectRefHandle ahRef, bool abcomplete, bool abactivated, bool abDoneOnce);
};

class AIProcess {
public:
    void ClearRunOncePackage(Actor& arActor);
    void ClearCurrentPackage(Actor& arActor);
    bool CheckforNewPackage(Actor* apActor, bool abFlag);

    char data00[0x20];
    TESPackage* pCurrentPackage;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:

    char data30[0x100 - 0x30];
    ExtraDataList* pExtraList;
    char data108[0x300 - 0x108];
    AIProcess* pCurrentProcess;
};

extern TESPackage* FUN_140e2a710(AIProcess* self);
extern int FUN_140db8920(const Actor* self);

struct GlobalFlags {
    char data00[0x360];
    uint32_t uiFlags;
};
extern GlobalFlags* DAT_145a73360;

class ProcessLists {
public:
    void NullOutActorsPackage(TESPackage* apPackage);

    char data00[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f06e10
void ProcessLists::NullOutActorsPackage(TESPackage* apPackage)
{
    for (BSTArray<ActorHandle>* pArray : AllProcessArrays) {
        if (pArray) {
            for (ActorHandle hactor : *pArray) {
                NiPointer<Actor> spactor;
                ActorManager::GetSmartPointer(hactor, spactor);
                if (spactor && !IsBitSet(spactor->iFormFlags, 21)) {
                    AIProcess* pProcess = spactor->pCurrentProcess;
                    if (pProcess) {
                        TESPackage* pRunning = FUN_140e2a710(pProcess);
                        TESPackage* pCurrent = pProcess->pCurrentPackage;
                        if (pRunning != pCurrent) {
                            int iLevel = FUN_140db8920(spactor);
                            if ((iLevel == 0 || iLevel == 1) && pRunning == apPackage)
                                pProcess->ClearRunOncePackage(*spactor);
                        }
                        if (pCurrent == apPackage) {
                            pProcess->ClearCurrentPackage(*spactor);
                            if (!IsBitSet(DAT_145a73360->uiFlags, 1))
                                pProcess->CheckforNewPackage(spactor, true);
                        }
                    }
                    if (spactor->pExtraList->GetPackageExtra() == apPackage)
                        spactor->pExtraList->SetPackageExtra(0, 0, DAT_1438cce04, false, false, false);
                }
            }
        }
    }
}
}   // namespace f4m_140f06e10
