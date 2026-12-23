// src/f4staging/f4blk_141160000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14116e350
namespace f4m_14116e350 {
// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int aData, unsigned int auiSeed);
}

// The bits of a handle.  src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A typed handle.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// An actor.  src: PC_PDB_2019 (Actor)
class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// The current AI time (AITimer::fTimer).
extern float DAT_145ac7a08;

// A point of AI time.  src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(DAT_145ac7a08) {}

    float fTimeStamp;
};

struct NoOpPreviousValueFunctor {
};

struct Unknown14116e350Entry;
class Unknown14116e350Table;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash of the
// BSTHashMap<BSPointerHandle<Actor>, AITimeStamp> table.  src: f4decomp_symbols.json 0x1411725c0, 0x141181e00
bool FUN_1411725c0(Unknown14116e350Table* table, Unknown14116e350Entry* apTable, unsigned int auiHashValue,
                   const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void FUN_141181e00(Unknown14116e350Table* table);

// A BSTDefaultScatterTable<BSPointerHandle<Actor>, AITimeStamp>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown14116e350Table {
public:
    void Insert(const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey.iBits, 0);
        unsigned int hash = crc;
        while (!FUN_1411725c0(this, pTable, hash, aKey, aValue, handler)) {
            FUN_141181e00(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown14116e350Entry* pTable;
};

// A BSTHashMap<BSPointerHandle<Actor>, AITimeStamp>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown14116e350Map {
    void SetAt(const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue)
    {
        NoOpPreviousValueFunctor handler;
        table.Insert(aKey, aValue, handler);
    }

    uint64_t traits;
    Unknown14116e350Table table;
};

class CombatPath;
class CombatAreaChangedEvent;

// Sent when a combat group finds a target it cannot reach.  src: PC_PDB_2019 (CombatUnreachableTargetAddedEvent)
class CombatUnreachableTargetAddedEvent {
public:
    Actor* pAttacker;
    Actor* pUnreachableTarget;
};

// The empty bases of a combat behavior.  src: PC_PDB_2019 (CombatBehaviorAction, CombatBehaviorEventSink)
class CombatBehaviorAction {
};

template <class T, class Event>
class CombatBehaviorEventSink {
};

// Holds a reference to a combat path.  src: PC_PDB_2019 NiPointer<CombatPath>
class Unknown14116e350PathPtr {
public:
    CombatPath* m_pObject;
};

// A timer of AI time.  src: PC_PDB_2019 (AITimer)
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// Waits while the combat target cannot be reached.  src: PC_PDB_2019 (CombatBehaviorCheckUnreachableTarget)
class CombatBehaviorCheckUnreachableTarget
    : public CombatBehaviorAction,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatUnreachableTargetAddedEvent>,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatAreaChangedEvent> {
public:
    void ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent);

    Unknown14116e350Map UnreachableTargetMap;
    Unknown14116e350PathPtr spPath;
    AITimer WaitTimer;
    BSPointerHandle<Actor> hCurrentTarget;
};

// Remembers when the target was found unreachable.  src: PC_PDB_2019 0x14116e350
void CombatBehaviorCheckUnreachableTarget::ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent)
{
    UnreachableTargetMap.SetAt(arEvent.pUnreachableTarget->GetActorHandle(), AITimeStamp());
}
}   // namespace f4m_14116e350

// @f4 0x14116e4e0
namespace f4m_14116e4e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }

    Handle m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);

    // src: symbol map (body reconstructed from its out-of-line copy)
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle)
    {
        uint32_t uiformID = 0;
        const bool bresult = LoadFormID(uiformID);
        T* pform = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
        arHandle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(pform);
        return bresult;
    }
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;           // 00
};

// src: PC_PDB_2019
class AITimer
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (NiRefObject part of CombatObject; vtable slots from the code)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();      // slot 1

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatPath : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static T* Load(LoadBuffer* apLoadGameBuffer);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* m_pObject;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* next;     // 08
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey.m_handle.m_handle, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ActorHandle, AITimeStamp,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    UnreachableTargetTraits;

// src: PC_PDB_2019 (BSTHashMap<ActorHandle, AITimeStamp, BSTDefaultScatterTable>)
struct UnreachableTargetHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<UnreachableTargetTraits> m_table;   // 08
};

// src: PC_PDB_2019
class CombatBehaviorAction
{
public:
    void* pad00;
};

// src: PC_PDB_2019
class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    UnreachableTargetHashMap UnreachableTargetMap;  // 08
    NiPointer<CombatPath> spPath;                   // 38
    AITimer WaitTimer;                              // 40
    ActorHandle hCurrentTarget;                     // 48
};

// src: PC_PDB_2019 0x14116e4e0
void CombatBehaviorCheckUnreachableTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        AITimeStamp fupdateTimeStamp;
        ActorHandle htarget;
        apLoadGameBuffer->LoadFormID(htarget);
        fupdateTimeStamp.LoadGame(apLoadGameBuffer);
        UnreachableTargetMap.m_table.SetAt(htarget, fupdateTimeStamp);
    }
    WaitTimer.LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectSaved::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
}
}   // namespace f4m_14116e4e0

// @f4 0x14116e6a0
namespace f4m_14116e6a0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14116e6a0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14116e6a0

// @f4 0x14116e6c0
namespace f4m_14116e6c0 {
struct FUN_14116e6c0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: a counted pointer; the copy constructor.
struct FUN_14116e6c0_Ptr
{
    FUN_14116e6c0_Ptr* FUN_14116e6c0(const FUN_14116e6c0_Ptr& other);
    FUN_14116e6c0_Object* object;
};

FUN_14116e6c0_Ptr* FUN_14116e6c0_Ptr::FUN_14116e6c0(const FUN_14116e6c0_Ptr& other)
{
    object = other.object;
    FUN_14116e6c0_Object* p = other.object;
    if (p)
        _InterlockedIncrement(&p->refCount);
    object = p;
    return this;
}
}   // namespace f4m_14116e6c0

// @f4 0x14116e6e0
namespace f4m_14116e6e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_14116e6e0(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116e6e0

// @f4 0x14116e700
namespace f4m_14116e700 {
struct Target_14116e700
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void Call(); // slot 7
};

struct Object_14116e700
{
    void FUN_14116e700();

    Target_14116e700* target; // 0x00
};

// Forwards to the target.
void Object_14116e700::FUN_14116e700()
{
    target->Call();
}
}   // namespace f4m_14116e700

// @f4 0x14116e710
namespace f4m_14116e710 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* DAT_146a8c8f0;

void FUN_1410c7fd0(CombatContext* context, bool flag);
void FUN_1410c7be0(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner14116e710 {
    CombatTask* task;

    void FUN_14116e710();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner14116e710::FUN_14116e710()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = DAT_146a8c8f0;
        FUN_1410c7fd0(context, true);
        FUN_1410c7be0(context);
    } else if (!task->IsRunning()) {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_14116e710

// @f4 0x14116e7a0
namespace f4m_14116e7a0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_14116e7a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
}
}   // namespace f4m_14116e7a0

// @f4 0x14116e7c0
namespace f4m_14116e7c0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* FUN_14108b190(void* source);

void FUN_14116e7c0(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = FUN_14108b190(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_14116e7c0

// @f4 0x14116eaf0
namespace f4m_14116eaf0 {
// A reference-counted object: refcount at 0x08, deletion through the second
// virtual slot.  src: reasoned name
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;  // 0x08
};

// An owning pointer to a reference-counted object.  src: reasoned name
class RefPointer
{
public:
    ~RefPointer() throw()
    {
        RefCounted* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lRefCount = _InterlockedDecrement((long*)&pObject->m_uiRefCount);
            if (lRefCount == 0)
                pObject->DeleteThis();
        }
    }

    RefCounted* m_pObject;
};

// Two owning pointers, destroyed last-first.  src: reasoned name
struct RefPair
{
    ~RefPair() throw();

    RefPointer m_kFirst;   // 0x00
    RefPointer m_kSecond;  // 0x08
};

RefPair::~RefPair() throw()
{
}
}   // namespace f4m_14116eaf0

// @f4 0x14116ef40
namespace f4m_14116ef40 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14116ef40 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t DAT_146a8c8f0;
void FUN_1410c7be0(uint8_t*);
void FUN_1410c7fd0(uint8_t*, bool);

struct Vol14116ef40_14_uint32_t
{
    uint8_t pad0[0x14];
    uint32_t volatile f;
};

void FUN_14116ef40(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x28))(*(uint64_t*)(self));
    t0 = *(uint64_t*)(self);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x14) == 6)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x28) != 5)) {
            *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x2c) = (uint8_t)0x0;
        }
        t1 = DAT_146a8c8f0;
        FUN_1410c7fd0((uint8_t*)t1, true);
        FUN_1410c7be0((uint8_t*)t1);
        return;
    } else {
        if (((((Vol14116ef40_14_uint32_t*)((uint8_t*)(uint8_t*)t0))->f - 1) > 3)) {
            FUN_1410c7be0((uint8_t*)DAT_146a8c8f0);
            return;
        } else {
            return;
        }
    }
}
}   // namespace f4m_14116ef40

// @f4 0x14116efe0
namespace f4m_14116efe0 {
extern "C" void FUN_14108bbf0(void* self, void* value);

extern "C" void FUN_14116efe0(void* self, void* out)
{
    void* first = *reinterpret_cast<void**>(self);
    FUN_14108bbf0(out, first);
    void* second = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    FUN_14108bbf0(out, second);
}
}   // namespace f4m_14116efe0
