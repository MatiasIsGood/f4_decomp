// src/f4staging/f4blk_141170000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1411710e0
namespace f4m_1411710e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e6330(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e6330(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyReturnToCombatArea {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>* FUN_1411710e0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1411710e0

// @f4 0x141171810
namespace f4m_141171810 {
struct Flags_141171810 {
    int64_t val;
};

struct RefObj_141171810 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_141171810 {
    RefObj_141171810* ptr;
    SmartPtr_141171810() : ptr(0) {}
    ~SmartPtr_141171810() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_141171810 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_141171810 {
    RefObj2_141171810* ptr;
    SmartPtr2_141171810(const SmartPtr2_141171810& o) {
        RefObj2_141171810* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_141171810() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_141171810 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_141171810() : f0(0x10000), f4(0) {}
};

struct SearchStd_141171810 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_141171810 flags;
    SearchStd_141171810() : u00(0), u08(0), flags() {}
    SearchStd_141171810(const SearchStd_141171810& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_141171810 {
};

struct GoalBase_141171810 {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase_141171810(const GoalBase_141171810& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct Goal_141171810 : GoalBase_141171810 {
    float f18, f1c, f20;
    SmartPtr2_141171810 sp28;
    float f30, f34, f38;
    Goal_141171810(const Goal_141171810& o) : GoalBase_141171810(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28), f30(o.f30), f34(o.f34), f38(o.f38) {}
};
struct Req_141171810 {
    SmartPtr_141171810 sp;
    Goal_141171810 goal;
    SearchStd_141171810 search;
    Req_141171810(const Goal_141171810& g, const SearchStd_141171810& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_1411713b0(void* actor, const Req_141171810& req, const void* dest, Flags_141171810 flags);
// src: PC_PDB_2019 0x141171810
void* FUN_141171810(void* actor, const Goal_141171810& goal, const SearchStd_141171810& search, const void* dest, Flags_141171810 flags) {
    Req_141171810 req(goal, search);
    return FUN_1411713b0(actor, req, dest, flags);
}
}   // namespace f4m_141171810

// @f4 0x141171fb0
namespace f4m_141171fb0 {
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

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
// Q14: the handle is taken by reference to a copy the caller makes; taken by value, the save buffer is read
// ahead of the handle.
inline NiPointer<Actor> LookupActorByHandleRef(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    // src: PC_PDB_2019 0x140e8f180
    void SaveGame(BGSSaveGameBuffer* apBuffer) const;

    float fTime;                // 00
};

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 00, value 04, link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,Storage,HashPolicy,Allocator,8>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

// src: PC_PDB_2019 (<lambda_22b4460330db9b0fa76196f0e02b73c8>, a lambda of Game/AI/Combat/CombatBehaviorMisc.cpp)
// src: reasoned name (the closure type: it saves each unreachable target as the form ID of the actor behind its
// handle, then its time stamp, into the save buffer it captured by reference)
struct lambda_22b4460330db9b0fa76196f0e02b73c8
{
    BGSSaveFormBuffer*& rpBuffer;

    template <class Entry>
    void operator()(const Entry& arEntry) const
    {
        // Q14: the time stamp is bound to a reference before the actor is saved; naming arEntry.value at the call
        // leaves one saved register out and the frame shrinks.
        const AITimeStamp& rStamp = arEntry.value;
        // Save the target as the form ID of the actor its handle refers to; the holder drops the reference again.
        // Q14: the holder lives in a block of its own so the reference is dropped before the time stamp is saved;
        // without the block the time stamp is saved first.
        {
            BSPointerHandle<Actor> hTarget = arEntry.key;
            // Q14: the save buffer is read into a local after the handle copy; read at the call it is loaded
            // after the lookup, read before the handle copy it is loaded ahead of it.
            BGSSaveFormBuffer* pBuffer = rpBuffer;
            // Q14: the looked-up pointer is copied into a second holder that owns the release.
            BSScopedHandleRef<Actor> spref(LookupActorByHandleRef(hTarget));
            pBuffer->SaveFormID(spref, 0);
        }
        // Then save the time stamp the target was found unreachable at.
        rStamp.SaveGame(rpBuffer);
    }
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSTScatterTableEntry<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage> TargetEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<ActorHandle>, BSTScatterTableHeapAllocator<TargetEntry>, 8> > TargetTable;

// src: PC_PDB_2019 0x141171fb0
// Calls the functor for every used slot of the table.
template <>
template <>
void TargetTable::ForEachImpl<lambda_22b4460330db9b0fa76196f0e02b73c8>(
    const lambda_22b4460330db9b0fa76196f0e02b73c8& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}
}   // namespace f4m_141171fb0
