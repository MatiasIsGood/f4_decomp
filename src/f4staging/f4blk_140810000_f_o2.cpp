// src/f4staging/f4blk_140810000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>

// @f4 0x14081f000
namespace f4m_14081f000 {
extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local allocation tag

extern "C" void FUN_1400244d0(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" char FUN_141626a80(void* graph, const void* name, const void* value); // BShkbAnimationGraph::SetVariableImpl  // src: PDB 1.10.155

struct NiQuaternion {
    float x, y, z, w;
};

struct SetGraphVariableFunctor {       // src: PDB 1.10.155
    BSFixedString VariableName;        // 0x00
    NiQuaternion Variable;             // 0x08
    bool bSuccessful;                  // 0x18
};

struct GraphArray {
    uint32_t flags;                    // 0x00
    uint32_t pad;                      // 0x04
    union {
        void** pExternal;              // 0x08
        void* internal[1];             // 0x08
    } buffer;
    uint32_t size;                     // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
};

// Saves the thread-local allocation tag on entry.
struct TagGuard {
    int saved;
    TagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion> >  // src: PDB 1.10.155
void FUN_14081f000(BSAnimationGraphManager* self, SetGraphVariableFunctor* functor)
{
    TagGuard guard;
    LockHolder holder(self);
    FUN_1400244d0(holder.lock, nullptr);

    for (unsigned int i = 0; i < self->spGraphA.size; ++i)
    {
        void** buffer = &self->spGraphA.buffer.internal[0];
        if (!(self->spGraphA.flags & 0x80000000u))
            buffer = self->spGraphA.buffer.pExternal;

        void* graph = buffer[i];
        if (graph != nullptr)
        {
            functor->bSuccessful = FUN_141626a80(graph, &functor->VariableName, &functor->Variable) || functor->bSuccessful;
        }
    }

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
            DAT_146a8c9c0 = guard.saved;
            return;
        }
        _InterlockedDecrement((long*)&holder.lock->lockCount);
    }

    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_14081f000

// @f4 0x14081f110
namespace f4m_14081f110 {
extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local allocation tag

extern "C" void FUN_1400244d0(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock
extern "C" char FUN_141626a00(void* graph, const void* name, bool value); // BShkbAnimationGraph::SetVariableImpl

namespace AnimationSystemUtils {

template <class T>
struct SetGraphVariableFunctor {       // src: PDB 1.10.155
    BSFixedString VariableName;        // 0x00
    T Variable;                        // 0x08
    bool bSuccessful;                  // 0x09
};

}

struct GraphArray {
    uint32_t flags;                    // 0x00
    uint32_t pad;                      // 0x04
    union {
        void** pExternal;              // 0x08
        void* internal[1];             // 0x08
    } buffer;
    uint32_t size;                     // 0x10
};

// Saves the thread-local allocation tag on entry.
struct TagGuard {
    int saved;
    TagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSSpinLock* p) : lock(p) {}
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8

    // BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<bool> >  // src: PC_PDB_2019 0x14081f110
    template <class T>
    void ForEachAnimationGraph(AnimationSystemUtils::SetGraphVariableFunctor<T>& arFunctor)
    {
        TagGuard guard;
        LockHolder holder(&slUpdateLock);
        FUN_1400244d0(holder.lock, nullptr);

        for (unsigned int i = 0; i < spGraphA.size; ++i)
        {
            void** buffer = &spGraphA.buffer.internal[0];
            if (!(spGraphA.flags & 0x80000000u))
                buffer = spGraphA.buffer.pExternal;

            void* graph = buffer[i];
            if (graph != nullptr)
            {
                arFunctor.bSuccessful = FUN_141626a00(graph, &arFunctor.VariableName, arFunctor.Variable) || arFunctor.bSuccessful;
            }
        }

        if (holder.lock != nullptr)
        {
            long lockCount = (long)holder.lock->lockCount;
            long last = lockCount - 1;
            if (last == 0)
            {
                holder.lock->owningThread = (unsigned)last;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
                DAT_146a8c9c0 = guard.saved;
                return;
            }
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }

        DAT_146a8c9c0 = guard.saved;
    }
};

template void BSAnimationGraphManager::ForEachAnimationGraph<bool>(AnimationSystemUtils::SetGraphVariableFunctor<bool>& arFunctor);
}   // namespace f4m_14081f110

// @f4 0x14081f220
namespace f4m_14081f220 {
// src: PC_PDB_2019 0x14081f220
// BSAnimationGraphManager::ForEachAnimationGraph<ResetVariableFunctor> (Shared/Animation/IAnimationGraphManagerHolder.cpp):
// under the update lock and the animation memory context, re-initialises the variables of every behaviour graph and
// records whether all of them succeeded.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BShkbAnimationGraph;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slot 8 re-initialises a graph's variables)
class IAnimationGraphManagerHolder
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const;
};

// src: PC_PDB_2019 (ResetVariableFunctor)
struct ResetVariableFunctor
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph)
    {
        bSuccessful = rHolder.InitializeAnimationGraphVariables(arspGraph) && bSuccessful;
        return BSContainer::kContinue;
    }

    const IAnimationGraphManagerHolder& rHolder;   // 00
    bool bSuccessful;                              // 08

private:
    ResetVariableFunctor& operator=(const ResetVariableFunctor&);
};

// src: PC_PDB_2019 (BSAnimationGraphManager)
class BSAnimationGraphManager
{
public:
    // ForEachAnimationGraph<ResetVariableFunctor>
    void FUN_14081f220(ResetVariableFunctor& arFunctor) throw();

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BSTSmartPointer<BShkbAnimationGraph>* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

void BSAnimationGraphManager::FUN_14081f220(ResetVariableFunctor& arFunctor) throw()
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphSize && result == BSContainer::kContinue; ++i)
    {
        BSTSmartPointer<BShkbAnimationGraph>* graphs = (spGraphCapacity & 0x80000000)
            ? reinterpret_cast<BSTSmartPointer<BShkbAnimationGraph>*>(&spGraphData) : spGraphData;
        result = arFunctor(graphs[i]);
    }
}
}   // namespace f4m_14081f220

// @f4 0x14081f320
namespace f4m_14081f320 {
extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local allocation tag

extern "C" void FUN_1400244d0(BSSpinLock* lock, const void* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

class BShkbAnimationGraph;
class BSFixedString;
class NiAVObject;
struct BSAnimationGraphManager;
class BSAnimationGraphChannel;
template <class T> class BSTSmartPointer;
template <class T> class BSScrapArray;

// The animation-graph half of TESObjectREFR; slot 0x11 reads a graph variable as bool.  src: CommonLibF4 (TESObjectREFRs.h)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();                                                                       // 00
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& a_eventName);                                       // 01
    virtual void EventSuccessfullyProcessed();                                                                     // 02
    virtual void ModifyInitialAnimationStateImpl(const bool a_bModify);                                            // 03
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const;     // 04
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);     // 05
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& a_nodesToAnimate) const;                    // 06
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph>& a_animGraph);                       // 07
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph) const;  // 08
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph);                      // 09
    virtual void DoFailedToLoadGraph() const;                                                                      // 0A
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& a_channels);      // 0B
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);        // 0C
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager>& a_newAnimGraphMgr,
        const BSTSmartPointer<BSAnimationGraphManager>& a_oldAnimGraphMgr);                                        // 0D
    virtual bool ShouldUpdateAnimation();                                                                          // 0E
    virtual unsigned int GetGraphVariableCacheSize() const;                                                        // 0F
    virtual bool GetGraphVariableImpl(unsigned int a_graphVarID, bool& a_out) const;                               // 11
    virtual bool GetGraphVariableImpl(unsigned int a_graphVarID, float& a_out) const;                              // 10
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;  // 0x00
};

// The graphs of one manager, as a small array with one inline slot.  src: PDB 1.10.155
struct SpGraphArray
{
    uint32_t flags;                                                  // 0x00
    uint32_t pad;                                                    // 0x04
    union {
        void** pExternal;             // 0x08
        void* internal[1];            // 0x08
    } buffer;
    uint32_t size;                                                   // 0x10
    uint32_t pad2;                                                   // 0x14
};

struct BSAnimationGraphManager        // src: PDB 1.10.155
{
    uint8_t pad0[0x40];
    SpGraphArray spGraphA;           // 0x40
    uint8_t pad1[0x70];              // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;         // 0xc8
};

// ForEachAnimationGraph's functor: captures the holder whose graphs are re-initialized.  src: PC_PDB_2019
struct SetAndReinitializeGraphManagerFunctor
{
    IAnimationGraphManagerHolder* holder;  // 0x00
};

// Saves the thread-local allocation tag on entry.
struct TagGuard
{
    int saved;
    TagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

void FUN_14081f320(BSAnimationGraphManager* self, const SetAndReinitializeGraphManagerFunctor* arFunctorC)
{
    TagGuard guard;
    LockHolder holder(self);
    FUN_1400244d0(holder.lock, nullptr);

    for (unsigned int i = 0; i < self->spGraphA.size; ++i)
    {
        BSTSmartPointer<BShkbAnimationGraph>* graphs =
            (BSTSmartPointer<BShkbAnimationGraph>*)self->spGraphA.buffer.internal;
        if (!(self->spGraphA.flags & 0x80000000u))
            graphs = (BSTSmartPointer<BShkbAnimationGraph>*)self->spGraphA.buffer.pExternal;

        IAnimationGraphManagerHolder* graphHolder = arFunctorC->holder;
        graphHolder->InitializeAnimationGraphVariables(graphs[i]);
        graphHolder->SetupAnimEventSinks(graphs[i]);
    }

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
            DAT_146a8c9c0 = guard.saved;
            return;
        }
        _InterlockedDecrement((long*)&holder.lock->lockCount);
    }

    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_14081f320

// @f4 0x14081f440
namespace f4m_14081f440 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void FUN_14081fc90(void* object, VisitArgs* args);

class Getter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual bool Get(NiRefObject** out);
};

bool FUN_14081f440(Getter* self, void* target, void* data)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs args = { target, data, false };
        FUN_14081fc90(object, &args);
        result = args.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace f4m_14081f440

// @f4 0x14081f4c0
namespace f4m_14081f4c0 {
// Forward declarations
struct BSFixedString;

struct IAnimationGraphManagerHolder
{
    void* _vftable;
};

struct BSAnimationGraphManager
{
    void* _vftable;
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    BSAnimationGraphManager* pPtr;
};

struct GetGraphVariableFunctor_float
{
    const BSFixedString* rVariableName;
    float* rVariable;
    char bSuccessful;
};

// VisitActiveGraph<GetGraphVariableFunctor<float>> // src: PDB 1.10.155
void FUN_14081fd60(BSAnimationGraphManager* pManager, GetGraphVariableFunctor_float* pFunctor);

// IAnimationGraphManagerHolder::GetGraphVariableHelper<float> // src: PDB 1.10.155
char __fastcall FUN_14081f4c0(
    IAnimationGraphManagerHolder* thisPtr,
    const BSFixedString* arVariable,
    float* arOut)
{
    void** vftable = (void**)thisPtr->_vftable;
    char bSuccessful = 0;
    BSTSmartPointerIntrusiveRefCount spmanager;
    spmanager.pPtr = nullptr;

    if (((char(*)(IAnimationGraphManagerHolder*, BSTSmartPointerIntrusiveRefCount*))vftable[0x20 / 8])(thisPtr, &spmanager))
    {
        GetGraphVariableFunctor_float getVariableFunctor;
        getVariableFunctor.rVariableName = arVariable;
        getVariableFunctor.rVariable = arOut;
        getVariableFunctor.bSuccessful = 0;
        FUN_14081fd60(spmanager.pPtr, &getVariableFunctor);
        bSuccessful = getVariableFunctor.bSuccessful;
    }

    BSAnimationGraphManager* pPtr = spmanager.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        void** pVtbl = (void**)pPtr->_vftable;
        ((void(*)(BSAnimationGraphManager*, int))pVtbl[0])(pPtr, 1);
    }

    return bSuccessful;
}
}   // namespace f4m_14081f4c0

// @f4 0x14081f540
namespace f4m_14081f540 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void FUN_14081fe30(void* object, VisitArgs* args);

class Getter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual bool Get(NiRefObject** out);
};

bool FUN_14081f540(Getter* self, void* target, void* data)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs args = { target, data, false };
        FUN_14081fe30(object, &args);
        result = args.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace f4m_14081f540

// @f4 0x14081f5c0
namespace f4m_14081f5c0 {
// src: reasoned name from the shape (a reference-counted engine object whose release is
// inlined; slot 0 of its vtable frees the object when the count reaches zero).

class NiRefObject
{
public:
    virtual void Delete(int flags); // 0x00

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            Delete(1);
    }

private:
    long m_uiRefCount; // 0x08
};

struct VisitArgs
{
    void* target;  // 0x00
    void* data;    // 0x08
    bool result;   // 0x10
};

void FUN_14081ff00(void* object, VisitArgs* args);

class Getter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual bool Get(NiRefObject** out);
};

bool FUN_14081f5c0(Getter* self, void* target, void* data)
{
    bool result = false;
    NiRefObject* object = 0;
    if (self->Get(&object))
    {
        VisitArgs args = { target, data, false };
        FUN_14081ff00(object, &args);
        result = args.result;
    }
    if (object)
        object->DecRefCount();
    return result;
}
}   // namespace f4m_14081f5c0

// @f4 0x14081f720
namespace f4m_14081f720 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_140006a20(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_14081f720(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_14081f720

// @f4 0x14081f840
namespace f4m_14081f840 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void FUN_1400041b0(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_14081f840(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400041b0(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_14081f840

// @f4 0x14081f940
namespace f4m_14081f940 {
struct DataStore
{
    virtual ~DataStore();
    long references;
};

struct StoreHandle
{
    DataStore* store;

    StoreHandle() : store(0) {}

    void Release()
    {
        DataStore* object = store;
        if (object && _InterlockedDecrement(&object->references) == 0)
        {
            delete object;
        }
    }
};

struct NameLookup
{
    const void* name;
    uint32_t key;
    bool found;
};

void FUN_141b41d70(const void** name, const char* text);
void FUN_141b41e60(const void** name);
void FUN_14081ece0(DataStore* store, NameLookup* lookup);

struct StoreProvider
{
    virtual ~StoreProvider();
    virtual void Read();
    virtual void Write();
    virtual void Flush();
    virtual bool GetStore(StoreHandle& handle);

    bool FUN_14081f940(const char* name, const uint32_t& key);
};

bool StoreProvider::FUN_14081f940(const char* name, const uint32_t& key)
{
    bool found = false;
    StoreHandle handle;
    if (GetStore(handle))
    {
        NameLookup lookup;
        FUN_141b41d70(&lookup.name, name);
        lookup.key = key;
        lookup.found = true;
        FUN_14081ece0(handle.store, &lookup);
        found = lookup.found;
        FUN_141b41e60(&lookup.name);
    }
    handle.Release();
    return found;
}
}   // namespace f4m_14081f940

// @f4 0x14081fc90
namespace f4m_14081fc90 {
struct SceneObject;
struct ObjectQuery;

struct QueryState
{
    ObjectQuery* query;
    void* arguments;
    bool found;
};

struct QueryLock
{
    uint32_t owner;
    volatile long depth;
};

struct ObjectArray
{
    uint32_t capacity;
    union
    {
        SceneObject** heap;
        SceneObject* local[1];
    } storage;
    uint32_t size;

    SceneObject* Get(uint32_t index) const
    {
        if (index >= size)
            return 0;
        SceneObject* const* entries = capacity & 0x80000000 ? storage.local : storage.heap;
        return entries[index];
    }
};

struct Scene
{
    uint8_t sceneHeader[0x40];
    ObjectArray objects;
    uint8_t sceneState[0x70];
    QueryLock lock;
    uint64_t queryGeneration;
    uint32_t currentIndex;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400244d0(QueryLock* lock, uint32_t spinCount);
bool FUN_141626b10(SceneObject* object, ObjectQuery* query, void* arguments);

struct AllocationScope
{
    int32_t previous;

    void Enter(int32_t next)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct QueryLockScope
{
    QueryLock* lock;

    void Enter(QueryLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
                _InterlockedDecrement(&lock->depth);
        }
    }
};

void FUN_14081fc90(Scene* scene, QueryState* state)
{
    AllocationScope allocation;
    allocation.Enter(0x73);
    QueryLockScope scope;
    scope.Enter(&scene->lock);
    SceneObject* object = scene->objects.Get(scene->currentIndex);
    if (object)
        state->found = FUN_141626b10(object, state->query, state->arguments);
    scope.Leave();
    allocation.Leave();
}
}   // namespace f4m_14081fc90
