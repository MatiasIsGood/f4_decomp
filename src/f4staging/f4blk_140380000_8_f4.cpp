// src/f4staging/f4blk_140380000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140388460
namespace f4m_140388460 {
// The destructor of ConcreteFormFactory<BGSLocation, 107>: clears the factory slot of form type 107 (0x6b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140388460 {
public:
    virtual ~FormFactoryBase_140388460() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLocation;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140388460 {
public:
    void FUN_140388460();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140388460()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSLocation, 107>::FUN_140388460();
}   // namespace f4m_140388460

// @f4 0x140388a30
namespace f4m_140388a30 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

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
        entry.first = key;
        entry.second = value;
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

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    unsigned int DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
        return count;
    }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BGSLocationRefType;

class BGSLocation {
public:
    static bool IsRefDisabled(unsigned int auiRefID);
};

class BGSListForm {
public:
    int GetItemIndex(const TESForm* apForm) const;
};

namespace BSContainer {
enum ForEachResult {
    STOP,
    CONTINUE
};
}

struct UnloadedRefData {
    unsigned int iRefID;
    unsigned int unk04;
    unsigned int unk08;
};

struct SpecialRefData {
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

struct SpecialRefMetaData {
    enum FLAG {
        FLAG_0 = 0
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    SpecialRefMetaData& operator=(const SpecialRefMetaData& other)
    {
        uiFlags = other.uiFlags;
        uiLastSeenTime = other.uiLastSeenTime;
        return *this;
    }
    bool TestFlag(FLAG aeFlag) const { return (uiFlags & (1 << aeFlag)) != 0; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetRefRespawns() const;
};

class Actor : public TESObjectREFR {
public:
    bool ShouldReset(unsigned int auiHours, bool abForce) const;
};

class TESObjectCELL {
public:
    static bool CheckShouldReset(unsigned int auiHours, unsigned int auiLastSeen, bool abForce);
};

class Calendar {
public:
    unsigned int GetHoursPassed() const;
};

extern Calendar* DAT_1458d0ac0;
TESForm* FUN_140152c90(unsigned int auiFormID);

inline Actor* ToActor(TESForm* apForm) { return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

// @f4-second-body 0x140382bb0
inline bool IsRefMetaDataDead(unsigned int auiRefID, const SpecialRefMetaData& arMetaData)
{
    bool bdead = false;
    if (arMetaData.TestFlag(SpecialRefMetaData::FLAG_0)) {
        TESForm* pform = FUN_140152c90(auiRefID);
        if (pform) {
            NiPointer<TESObjectREFR> spref(pform->IsReference() ? static_cast<TESObjectREFR*>(pform) : 0);
            if (spref && ToActor(spref.m_pObject)) {
                if (!spref->GetRefRespawns() || !ToActor(spref.m_pObject)->ShouldReset(DAT_1458d0ac0->GetHoursPassed(), false))
                    bdead = true;
            }
        } else {
            if (arMetaData.uiLastSeenTime != 0xffffffff)
                bdead = !TESObjectCELL::CheckShouldReset(DAT_1458d0ac0->GetHoursPassed(), arMetaData.uiLastSeenTime, true);
            else
                bdead = true;
        }
    }
    return bdead;
}

extern BSReadWriteLock DAT_1459d6538;
extern BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> DAT_1436e8d40;

static inline bool GetMetaData(unsigned int auiRefID, SpecialRefMetaData& aMetaData)
{
    BSAutoReadLock lock(DAT_1459d6538);
    return DAT_1436e8d40.GetAt(auiRefID, aMetaData);
}

class RefTypeFlagCheckCounter {
public:
    BSContainer::ForEachResult operator()(const SpecialRefData& aData);

    BGSLocation* pOwnerLoc;
    BGSListForm* pSearchList;
    BGSLocationRefType* pSearchType;
    SpecialRefMetaData::FLAG eSearchFlag;
    bool bSearchValue;
    bool bIgnoreDisabled;
    unsigned int uiFoundCount;
    unsigned int uiTotalCount;
};

// src: PC_PDB_2019 0x140388a30
BSContainer::ForEachResult RefTypeFlagCheckCounter::operator()(const SpecialRefData& aData)
{
    if ((pSearchList && pSearchList->GetItemIndex(reinterpret_cast<const TESForm*>(aData.pType)) >= 0) || (pSearchType && pSearchType == aData.pType)) {
        bool bmatches = false;
        bool bdisabled = false;
        if (bIgnoreDisabled)
            bdisabled = BGSLocation::IsRefDisabled(aData.RefData.iRefID);
        if (!bdisabled) {
            SpecialRefMetaData metadata;
            if (GetMetaData(aData.RefData.iRefID, metadata)) {
                bool bset = metadata.TestFlag(eSearchFlag);
                if (bset && eSearchFlag == SpecialRefMetaData::FLAG_0)
                    bset = IsRefMetaDataDead(aData.RefData.iRefID, metadata);
                bmatches = bset == bSearchValue;
            } else if (!bSearchValue)
                bmatches = true;

            ++uiTotalCount;
            if (bmatches)
                ++uiFoundCount;
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140388a30
