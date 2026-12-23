// src/f4staging/f4blk_1412e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>

// @f4 0x1412eb070
namespace f4m_1412eb070 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> struct BSTSmartPointer
{
    T* pPtr;
    operator bool() const { return pPtr != 0; }
};
class TESForm;

namespace GameScript
{
    // The arguments of one magic-effect-apply registration, handed by reference to the map update.
    struct MagicEffectApplyRegistration
    {
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
        unsigned __int64& ahCasterFilter;
        const TESForm*& apEffectFilter;
        bool& abMatchFilter;
    };

    // Adds the registration to the list kept for the target (creating it when needed).
    void FUN_1412f3dd0(void* events, const unsigned __int64& ahTarget, const MagicEffectApplyRegistration& registration) throw();

    class CombatEventHandler
    {
    public:
        void RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject,
            unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter);

        char pad00[0x60];
        BSSpinLock MagicEffectApplyLock;             // 0x60
        char MagicEffectApplyEvents[0x30];           // 0x68 BSTHashMap
    };

    // src: PC_PDB_2019 0x1412eb070
    void CombatEventHandler::RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject,
        unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter)
    {
        if (apObject)
        {
            MemoryContextScope scope(0x12);
            BSAutoLock<BSSpinLock> locker(MagicEffectApplyLock);
            MagicEffectApplyRegistration registration = { apObject, ahCasterFilter, apEffectFilter, abMatchFilter };
            FUN_1412f3dd0(MagicEffectApplyEvents, ahTarget, registration);
        }
    }
}
}   // namespace f4m_1412eb070

// @f4 0x1412eb230
namespace f4m_1412eb230 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412eb230
{
    explicit ScopedMemoryContext_1412eb230(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1412eb230() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_1412eb230
{
    explicit BSAutoLock_1412eb230(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1412eb230() throw()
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


class Source_1412eb230
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* Get();              // 0x198
};

struct Table_1412eb230;
void FUN_1412fcd60(void** a, void* b, void* c, Table_1412eb230* table) throw();

class Owner_1412eb230
{
public:
    void FUN_1412eb230(void** a, void* b);

    char pad00[0x20];
    Source_1412eb230* source;       // 0x20
    char pad28[0x60 - 0x28];
    BSSpinLock lock;                // 0x60
    char table[1];                  // 0x68
};

void Owner_1412eb230::FUN_1412eb230(void** a, void* b)
{
    if (*a)
    {
        ScopedMemoryContext_1412eb230 memoryContext(0x12);
        BSAutoLock_1412eb230 guard(&lock);
        FUN_1412fcd60(a, b, source->Get(), (Table_1412eb230*)table);
    }
}
}   // namespace f4m_1412eb230

// @f4 0x1412eb630
namespace f4m_1412eb630 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw(); // lock

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// Holds a spin lock until the scope ends.
struct Locker_1412eb630
{
    Locker_1412eb630(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, NULL); }
    ~Locker_1412eb630()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class FUN_1412eb630_Data
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02();
    virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void* GetValue() throw(); // 0x30
};

class FUN_1412eb630_Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual FUN_1412eb630_Data* GetData() throw(); // 0x198
};

struct FUN_1412eb630_Target
{
    void* object;
};

void FUN_1412fced0(FUN_1412eb630_Target* target, void* value, FUN_1412eb630_Data* data, void* extra) throw();

// Reasoned: under the owner's lock and memory context 0x12, hands the source's data to the target.
struct FUN_1412eb630_Owner
{
    void FUN_1412eb630(FUN_1412eb630_Target* target);

    uint8_t               unk00[0x20];
    FUN_1412eb630_Source* source; // 0x20
    uint8_t               unk28[0x70];
    BSSpinLock            lock;   // 0x98
    uint8_t               extra[8]; // 0xa0
};

void FUN_1412eb630_Owner::FUN_1412eb630(FUN_1412eb630_Target* target)
{
    if (target->object)
    {
        MemoryContextScope context(0x12);
        Locker_1412eb630   locker(&lock);
        FUN_1412eb630_Data* data = source->GetData();
        FUN_1412fced0(target, data->GetValue(), data, extra);
    }
}
}   // namespace f4m_1412eb630

// @f4 0x1412ebea0
namespace f4m_1412ebea0 {
struct Obj_1412ebea0 {
    uint64_t unk00[5];
    BSSpinLock lock_28;
    uint64_t unk30;
    uint64_t sub_38[5];
    BSSpinLock lock_60;
    uint64_t unk68;
    uint64_t sub_70[5];
    BSSpinLock lock_98;
    uint64_t unka0;
    uint64_t sub_a8;
};

extern void FUN_1412f5340(void* sub, void** pArg);
extern void FUN_1412f6590(void* sub, void** pArg);
extern void FUN_1412f5da0(void* sub, void** pArg);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

void __fastcall FUN_1412ebea0(Obj_1412ebea0* self, void* arg) {
    {
        LockGuard guard(&self->lock_28);
        void* a = arg;
        FUN_1412f5340(self->sub_38, &a);
    }
    {
        LockGuard guard(&self->lock_60);
        void* a = arg;
        FUN_1412f6590(self->sub_70, &a);
    }
    {
        LockGuard guard(&self->lock_98);
        void* a = arg;
        FUN_1412f5da0(&self->sub_a8, &a);
    }
}
}   // namespace f4m_1412ebea0

// @f4 0x1412ebfa0
namespace f4m_1412ebfa0 {

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* ptr)
    {
        if (ptr) ptr->IncRef();
        return ptr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer, 8 bytes: the object)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther);

    operator bool() const { return pObject != 0; }

    T* pObject;
};

template <class T, template <class> class RefManager>
BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    T* pOld = pObject;
    if (pOld != arOther.pObject)
    {
        pObject = RefManager<T>::Acquire(arOther.pObject);
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage
{
};

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    void Clear();

    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

template <class Key, class Storage>
struct BSTScatterTableEntry<Key, Key, Storage>
{
    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class EntryAllocator, unsigned int BucketCount>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(const value_type&) const { return true; }
    };

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, Functor& arFunctor);
    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, Functor& arFunctor);

    static unsigned int Hash(const key_type& akKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }

    entry_type* GetNewEntry();

    unsigned int uiUnk00;      // 0x00
    unsigned int uiSize;       // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiLastFree;   // 0x0C
    entry_type* pTerminator;   // 0x10
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, Functor& arFunctor)
{
    bool bRemoved = false;
    if (apEntries)
    {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (pEntry->pNext)
        {
            entry_type* pPrev = 0;
            while (pEntry->key != akKey)
            {
                pPrev = pEntry;
                pEntry = pEntry->pNext;
                if (pEntry == pTerminator)
                    return bRemoved;
            }
            if (arFunctor(pEntry->value))
            {
                bRemoved = true;
                entry_type* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrev)
                        pPrev->pNext = pTerminator;
                    pEntry->Clear();
                }
                else
                {
                    pEntry->Clear();
                    memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                    pNext->pNext = 0;
                }
                ++uiFree;
            }
        }
    }
    return bRemoved;
}

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;

    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = akKey;
        new (&pEntry->value) value_type(akValue);
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    entry_type* pSearch = pEntry;
    do
    {
        if (pSearch->key == akKey)
        {
            pSearch->value = akValue;
            return true;
        }
        pSearch = pSearch->pNext;
    } while (pSearch != pTerminator);

    entry_type* pNew = GetNewEntry();
    if (!pNew)
        return false;

    entry_type* pHome = &apEntries[Hash(pEntry->key) & (uiSize - 1)];
    if (pHome == pEntry)
    {
        pNew->key = akKey;
        new (&pNew->value) value_type(akValue);
        pNew->pNext = pEntry->pNext;
        pEntry->pNext = pNew;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
        pHome->pNext = pNew;
        pEntry->key = akKey;
        new (&pEntry->value) value_type(akValue);
        pEntry->pNext = pTerminator;
    }
    return true;
}

// Out-of-line specializations without unique shared-map bindings.
void FUN_141303d70(void* apTable);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    ~BSTScatterTableBase();

    entry_type* FindEntry(unsigned int auiHash, const key_type& akKey) const
    {
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const key_type& akKey, value_type& arValue) const
    {
        entry_type* pFound = FindEntry(this->Hash(akKey), akKey);
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    bool Remove(const key_type& akKey)
    {
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return this->ConditionalRemoveAt(pTable, this->Hash(akKey), akKey, kMatch);
    }

    __forceinline void Insert(const key_type& akKey, const value_type& akValue)
    {
        unsigned int raw;
        BSCRC32::GenerateCRC(raw, akKey, 0);
        const unsigned int uiHash = raw;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kNoOp))
            Rehash();
    }

    void Rehash() { FUN_141303d70(this); }
    template <class Functor>
    void KillTable(Functor& arFunctor, bool abFreeMemory);

    uint64_t uiUnk18;     // 0x18
    entry_type* pTable;   // 0x20
};

// src: PC_PDB_2019 (class name: the table's policy)
struct BSTDefaultScatterTable
{
};

// The word in front of a hash map's scatter table (8 bytes)
struct BSTHashMapHead
{
    uint64_t uiUnk00;
};

// src: PC_PDB_2019 (BSTHashMap, 48 bytes: 8-byte head, then the scatter table)
template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapHead, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace BSScript
{
class Object;
class IVirtualMachine;
}

typedef BSTSmartPointer<BSScript::Object> ObjectPointer;
typedef BSTScatterTableTraits<ObjectPointer, ObjectPointer, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPointer>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPointer, ObjectPointer, BSTSetKeyValuePolicy> >, 8>
    ObjectSetTraits;

// the entry callback the object sets' tables are killed with
void FUN_1413033a0(const ObjectPointer& arKey, const ObjectPointer& arValue);

void FUN_1412f9a60(void* apTable, void (&arCallback)(const ObjectPointer&, const ObjectPointer&), bool abFreeMemory);

template <>
inline BSTScatterTableBase<ObjectSetTraits>::~BSTScatterTableBase()
{
    FUN_1412f9a60(this, FUN_1413033a0, true);
}

// src: PC_PDB_2019 (class name)
class BSTObjectSet : public BSTScatterTableBase<ObjectSetTraits>
{
};

class TESHitEvent;
class TESMagicEffectApplyEvent;
class BGSRadiationDamageEvent;

namespace GameScript
{
namespace Internal
{
class HitRegistrationList;
class MagicEffectApplyRegistrationList;

// src: PC_PDB_2019 (class name); the reference count, then the registered scripts
class RadiationDamageRegistrationList
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;   // 0x00
    uint64_t uiUnk08;          // 0x08
    BSTObjectSet ObjectsS;     // 0x10
};
}

template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& arMap);

class CombatEventHandler : public BSTEventSink<TESHitEvent>,
                           public BSTEventSink<TESMagicEffectApplyEvent>,
                           public BSTEventSink<BGSRadiationDamageEvent>,
                           public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);

    BSTSmartPointer<BSScript::IVirtualMachine> pVM;                                                               // 0x20
    BSSpinLock HitLock;                                                                                           // 0x28
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::HitRegistrationList>, BSTDefaultScatterTable> HitEvents;  // 0x30
    BSSpinLock MagicEffectApplyLock;                                                                              // 0x60
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyEvents;  // 0x68
    BSSpinLock RadiationDamageLock;                                                                               // 0x98
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadiationDamageEvents;  // 0xA0
};

// src: PC_PDB_2019 0x1412ebfa0
void CombatEventHandler::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle)
{
    {
        BSAutoLock<BSSpinLock> lock(HitLock);
        HandleChangedMap(aOldHandle, aNewHandle, HitEvents);
    }
    {
        BSAutoLock<BSSpinLock> lock(MagicEffectApplyLock);
        HandleChangedMap(aOldHandle, aNewHandle, MagicEffectApplyEvents);
    }
    {
        BSAutoLock<BSSpinLock> lock(RadiationDamageLock);
        BSTSmartPointer<Internal::RadiationDamageRegistrationList> splist;
        if (RadiationDamageEvents.GetAt(aOldHandle, splist))
        {
            RadiationDamageEvents.Remove(aOldHandle);
            if (splist)
                RadiationDamageEvents.Insert(aNewHandle, splist);
        }
    }
}
}
}   // namespace f4m_1412ebfa0
