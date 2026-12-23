// src/f4staging/f4blk_141340000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "Setting.h"
#include <string.h>

// @f4 0x141340230
namespace f4m_141340230 {
extern char DAT_143810690[];

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x141340c20
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};
}

class GameVM {
public:
    uint8_t unk00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

extern GameVM* DAT_1458d3308;

namespace GameScript {
namespace Internal {
class LatentPathingCallback {
public:
    LatentPathingCallback() : uiStackID(0) { spVM = DAT_1458d3308->spVM; }

    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
}

class PathingCallbackMgr {
public:
    bool LoadGame(const BSStorage& akStorage);

    void* unk00;
    uint32_t unk08;
    BSSpinLock kLatentCallsLock;
    uint32_t unk14;
    BSTHashMap<unsigned int, Internal::LatentPathingCallback, BSTDefaultScatterTable> LatentCalls;
};

// src: PC_PDB_2019 0x141340230
bool PathingCallbackMgr::LoadGame(const BSStorage& akStorage)
{
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    unsigned int uiCount = 0;
    bool bResult = ReadValue(akStorage, uiCount);
    unsigned int uiid = 0;
    for (unsigned int i = 0; i < uiCount && bResult; ++i) {
        bResult = ReadValue(akStorage, uiid);
        if (bResult) {
            Internal::LatentPathingCallback kcallback;
            bResult = ReadValue(akStorage, kcallback.uiStackID);
            if (bResult)
                LatentCalls.SetAt(uiid, kcallback);
        }
    }
    return bResult;
}
}
}   // namespace f4m_141340230

// @f4 0x141340430
namespace f4m_141340430 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    inline ~TLSAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

struct IRefObj {
    virtual void v0(int);
    volatile long refCount;
};

struct Entry {
    uint64_t m_00;
    uint64_t m_08;
    IRefObj* m_10;
    uint64_t m_18;
};

extern "C" {
    void __fastcall FUN_141341a00(Entry* e, uint64_t* p);
}

struct PathingCallbackMgr_141340430 {
    uint8_t unk0[0xc];
    BSSpinLock m_0c;
    uint8_t unk1[0x10];
    uint32_t m_24;
    uint32_t m_28;
    uint32_t m_2c;
    uint8_t unk2[0x10];
    Entry* m_40;

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x141340430
void PathingCallbackMgr_141340430::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> guard(m_0c);
    Entry* e = m_40;
    if (e) {
        uint32_t n = m_24;
        while (n != 0) {
            --n;
            if (e->m_18) {
                FUN_141341a00(e, &e->m_08);
                IRefObj* r = e->m_10;
                e->m_18 = 0;
                if (r && _InterlockedDecrement(&r->refCount) == 0) {
                    r->v0(1);
                }
            }
            ++e;
        }
    } else {
        m_24 = 0;
    }
    m_28 = m_24;
    m_2c = m_24;
}
}   // namespace f4m_141340430

// @f4 0x141340540
namespace f4m_141340540 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (pObject != arRHS.pObject) {
            T* pNew = arRHS.pObject;
            T* pOld = pObject;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pObject = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace BSScript
{
    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        RawType GetRawType() const;

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        explicit Variable(const TypeInfo& arType) : kType(arType) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        void SetBool(bool abValue)
        {
            if (kType.GetRawType() == TypeInfo::kBool)
                kValue.i = abValue ? 1 : 0;
        }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

namespace GameScript
{
    namespace Internal
    {
        // A latent script call that waits for a path to finish. Field names are guesses.
        class LatentPathingCallback
        {
        public:
            uint32_t uiStackID;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };
    }
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(const value_type&) { return true; }
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    template <class Predicate>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey,
                             Predicate& arFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    bool RemoveAtImpl(const key_type& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        typename kernel_type::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(pTable, uiHash, arKey, kFunctor);
    }

    typename Traits::allocator_type kAllocator;
    entry_type* pTable;
};

class BSTDefaultScatterTable;

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table>, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const Key& arKey, Value& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool RemoveAt(const Key& arKey) { return this->RemoveAtImpl(arKey); }
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

enum BSEventNotifyControl
{
    BSEVENT_CONTINUE,
    BSEVENT_STOP
};

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct BSPathEvent
{
    unsigned int iEventId;
    bool bResult;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

namespace GameScript
{
    class PathingCallbackMgr : public BSTSingletonSDM<PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>,
                               public BSTEventSink<BSPathEvent>
    {
    private:
        virtual BSEventNotifyControl ProcessEvent(const BSPathEvent& arEvent, BSTEventSource<BSPathEvent>*);

        BSSpinLock kLatentCallsLock;
        BSTHashMap<unsigned int, Internal::LatentPathingCallback, BSTDefaultScatterTable> LatentCalls;
    };

    // src: PC_PDB_2019 0x141340540
    BSEventNotifyControl PathingCallbackMgr::ProcessEvent(const BSPathEvent& arEvent, BSTEventSource<BSPathEvent>*)
    {
        BSAutoLock<BSSpinLock> lock(kLatentCallsLock);
        Internal::LatentPathingCallback callback;
        if (LatentCalls.GetAt(arEvent.iEventId, callback)) {
            bool bResult = arEvent.bResult;
            if (callback.spVM) {
                const BSScript::TypeInfo kBoolType(BSScript::TypeInfo::kBool);
                BSScript::Variable kResult(kBoolType);
                kResult.SetBool(bResult);
                callback.spVM->ReturnFromLatent(callback.uiStackID, kResult);
            }
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
            LatentCalls.RemoveAt(arEvent.iEventId);
        }
        return BSEVENT_CONTINUE;
    }
}
}   // namespace f4m_141340540

// @f4 0x141340740
namespace f4m_141340740 {
struct RefObj_141340740 {
    virtual ~RefObj_141340740();
    volatile long refCount;
};

struct SmartPtr_141340740 {
    RefObj_141340740* ptr;
    __forceinline ~SmartPtr_141340740() {
        RefObj_141340740* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct CallbackVal_141340740 {
    uint64_t unk00;
    SmartPtr_141340740 ptr;
};

struct ScatterEntry_141340740 {
    uint32_t key;
    CallbackVal_141340740 value;
    ScatterEntry_141340740* next;
    __forceinline ~ScatterEntry_141340740() { next = 0; }
};

struct AlwaysMatch_141340740 {};

struct ScatterTable_141340740 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141340740* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_141340740* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_141340740* pred);
};

// src: PC_PDB_2019 0x141340740
bool ScatterTable_141340740::ConditionalRemoveAt(ScatterEntry_141340740* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_141340740* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141340740* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141340740* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_141340740* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_141340740();
                    } else {
                        cur->~ScatterEntry_141340740();
                        memcpy_s(cur, sizeof(ScatterEntry_141340740), next, sizeof(ScatterEntry_141340740));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141340740
