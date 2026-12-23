// src/f4staging/f4blk_141000000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1410050f0
namespace f4m_1410050f0 {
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

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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

// @f4-second-body 0x1410063d0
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

class CombatCoverEdge {
public:
    unsigned int GetID() const { return uiID; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    unsigned int uiID;
    uint64_t unk50;
};

class CombatCoverEdgeSegment;
class CombatCoverLocation;
class CombatCoverSearch;

class CombatCoverReservation {
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    CombatCoverLocation* ReserveCover(const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, float afCoverOffset);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class CombatCoverMap {
public:
    CombatCoverLocation* ReserveCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, float afCoverOffset);

    uint64_t unk00;
    BSTHashMap<unsigned int, CombatCoverReservation*, BSTDefaultScatterTable> CoverMap;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410050f0
CombatCoverLocation* CombatCoverMap::ReserveCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, float afCoverOffset)
{
    BSAutoWriteLock lock(Lock);

    CombatCoverReservation* preservation;
    if (!CoverMap.GetAt(arCoverEdge.GetID(), preservation)) {
        preservation = new CombatCoverReservation(arCoverEdge);
        CoverMap.SetAt(arCoverEdge.GetID(), preservation);
    }
    return preservation->ReserveCover(arCoverEdgeSegment, apCoverSearch, afCoverOffset);
}
}   // namespace f4m_1410050f0

// @f4 0x1410052a0
namespace f4m_1410052a0 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Buffer>
class BSTSingletonSDM
{
public:
    bool bUnknown00;   // meaning unknown (the real base takes one byte here)
};

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    // GetAt, GetAtImpl, RemoveAt and RemoveImpl follow the symbol map; their bodies and parameters are reasoned.
    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class CombatObject : public NiRefObject
{
};

// Layout unknown beyond its 24-byte size.
struct BSNavmeshEdgeHandle
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];  // the edge's two end points
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];

    unsigned int QCoverKey() const { return uiCoverKey; }   // accessor name is a guess (Q prefix as in CombatCoverLocation::QCoverType)
};

class CombatCoverLocation : public CombatObject
{
public:
    CombatCoverEdge CoverEdge;
};

extern char DAT_1438cc980[];          // the memory manager's static buffer
extern unsigned int DAT_1438cce00;    // the memory manager's init state

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitState);
};

// BSTArrayBase and BSTArrayHeapAllocator destructors (not declared in BSTArray.h yet).
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class CombatCoverSegment;

class CombatCoverReservation
{
public:
    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    bool UnreserveCover(CombatCoverLocation* apCoverLocation);

    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;
};

class CombatCoverMap : public BSTSingletonSDM<CombatCoverMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    void UnreserveCover(CombatCoverLocation* apCoverLocation);

    BSTHashMap<unsigned int, CombatCoverReservation*, BSTDefaultScatterTable> CoverMap;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410052a0
void CombatCoverMap::UnreserveCover(CombatCoverLocation* apCoverLocation)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(Lock);
    CombatCoverReservation* pReservation;
    if (CoverMap.GetAtImpl(apCoverLocation->CoverEdge.QCoverKey(), pReservation)
        && pReservation->UnreserveCover(apCoverLocation))
    {
        delete pReservation;
        CoverMap.RemoveImpl(apCoverLocation->CoverEdge.QCoverKey());
    }
}
}   // namespace f4m_1410052a0

// @f4 0x141005410
namespace f4m_141005410 {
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

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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

// @f4-second-body 0x1410063d0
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

class CombatCoverEdge {
public:
    unsigned int GetID() const { return uiID; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    unsigned int uiID;
    uint64_t unk50;
};

class CombatCoverLocation {
public:
    const CombatCoverEdge& GetCoverEdge() const { return CoverEdge; }

    uint64_t unk00;
    uint64_t unk08;
    CombatCoverEdge CoverEdge;
};

class CombatCoverReservation {
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool ReserveCover(CombatCoverLocation* apCoverLocation);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class CombatCoverMap {
public:
    bool ReserveCover(CombatCoverLocation* apCoverLocation);

    uint64_t unk00;
    BSTHashMap<unsigned int, CombatCoverReservation*, BSTDefaultScatterTable> CoverMap;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141005410
bool CombatCoverMap::ReserveCover(CombatCoverLocation* apCoverLocation)
{
    BSAutoWriteLock lock(Lock);

    CombatCoverReservation* preservation;
    if (!CoverMap.GetAt(apCoverLocation->GetCoverEdge().GetID(), preservation)) {
        preservation = new CombatCoverReservation(apCoverLocation->GetCoverEdge());
        CoverMap.SetAt(apCoverLocation->GetCoverEdge().GetID(), preservation);
    }
    return preservation->ReserveCover(apCoverLocation);
}
}   // namespace f4m_141005410

// @f4 0x1410055a0
namespace f4m_1410055a0 {
namespace BSCRC32 {
    void GenerateCRC(uint32_t& aruiCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class CombatCoverLocation;
class CombatCoverSegment;

class CombatCoverReservation {
public:
    void FindUnreservedSegment(float afOffset, CombatCoverSegment& arSegment) const;
};

class CombatCoverSegment {
public:
    CombatCoverSegment(float afStart = 0.0f, float afEnd = 0.0f)
        : pCoverLocation(0), fStart(afStart), fEnd(afEnd) {}

    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};

class CombatCoverEdge {
public:
    uint64_t hEdge0;
    uint64_t hEdge1;
    uint64_t hEdge2;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndexArray[2];
};

template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* pNext;
    };

    const Entry* GetEntryAt(const Entry* apEntries, uint32_t auiIndex) const {
        return apEntries ? &apEntries[auiIndex] : 0;
    }

    const Entry* GetAt(const Entry* apEntries, uint32_t auiHash, Key aKey) const {
        const Entry* pFound = 0;
        if (apEntries) {
            const Entry* pEntry = GetEntryAt(apEntries, auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext != 0) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(Key aKey, Value& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const Entry* pSentinel;
    uint64_t unk20;
    const Entry* pEntries;
};

class CombatCoverMap {
public:
    void FindUnreservedSegment(CombatCoverEdge const& arCoverEdge, float afOffset, CombatCoverSegment& arSegment) const;

    uint64_t unk00;
    BSTHashMap<uint32_t, CombatCoverReservation*> CoverMap;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410055a0
void CombatCoverMap::FindUnreservedSegment(CombatCoverEdge const& arCoverEdge, float afOffset, CombatCoverSegment& arSegment) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);
    arSegment = CombatCoverSegment(0.0f, arCoverEdge.fLength);
    CombatCoverReservation* pReservation = 0;
    if (CoverMap.GetAt(arCoverEdge.uiCoverKey, pReservation)) {
        pReservation->FindUnreservedSegment(afOffset, arSegment);
    }
}
}   // namespace f4m_1410055a0
