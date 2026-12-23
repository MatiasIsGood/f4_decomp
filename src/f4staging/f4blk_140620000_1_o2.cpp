// src/f4staging/f4blk_140620000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140621210
namespace f4m_140621210 {
class MemoryManager;
extern void FUN_141b10830(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* self) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    static void operator delete(void* p) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), p, false);
    }
};


struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key K;
    typedef typename Traits::Value V;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    unsigned int traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    static unsigned int Hash(const K& key) {
        unsigned int hash;
        FUN_141b10830(hash, (unsigned __int64)key, 0);
        return hash;
    }
    template <class Previous> bool SetAt(Entry* apTable, unsigned int auiHashValue, const K& aKey, const V& aValue, Previous& arPreviousValueHandler) throw();
    __forceinline bool find(const K& key, Entry*& found) const {
        unsigned int hash = Hash(key);
        found = 0;
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found != 0;
    }
    __forceinline bool GetAt(const K& key, V& value) const {
        Entry* entry;
        bool found = find(key, entry);
        if (found)
            value = entry->value;
        return found;
    }
    __forceinline bool RemoveAt(const K& key) {
        unsigned int hash = Hash(key);
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry->next) {
                Entry* prev = 0;
                do {
                    if (entry->key == key) {
                        Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++freeCount;
                        return true;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
        return false;
    }
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    void Rehash() throw();

public:
    __forceinline void SetAt(typename Traits::Key key, typename Traits::Value value) {

        unsigned int hash = Kernel::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(this->entries, hash, key, value, previous))
            Rehash();
    }
};

class TESTopicInfo;
typedef BSTArray<unsigned int, BSTArrayHeapAllocator> InfoIDArray;
typedef BSTScatterTableEntry<const TESTopicInfo*, InfoIDArray*, BSTScatterTableDefaultKVStorage> InfoSaidEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<const TESTopicInfo*, InfoIDArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>, BSTScatterTableHeapAllocator<InfoSaidEntry>, 8> > InfoSaidMap;

extern BSReadWriteLock DAT_1459db510;
extern InfoSaidMap DAT_143717a70;

class TESTopicInfo {
public:
    void* vtable;
    char formBase[8];
    unsigned int formFlags;
    unsigned int formID;
    char topicData[0x44 - 0x18];
    struct {
        unsigned short flags, timeUntilReset;
    } m_Data;

    unsigned int GetFormID() const { return formID; }
    bool IsGroup() const { return (formFlags >> 6) & 1; }
    bool CanRepeatChildren() const { return ((~(m_Data.flags >> 11)) & 1) != 0; }
    void ClearChildInfoSaidData();
};

// src: PC_PDB_2019 0x140621210
void TESTopicInfo::ClearChildInfoSaidData() {
    if (IsGroup()) {
        BSAutoWriteLock lock(&DAT_1459db510);
        InfoIDArray* parray;
        if (DAT_143717a70.GetAt(this, parray)) {
            DAT_143717a70.RemoveAt(this);
            delete parray;
        }
    }
}
}   // namespace f4m_140621210

// @f4 0x1406213c0
namespace f4m_1406213c0 {
struct Cls_1406213c0 {
    void* vtable;
    uint8_t unk08[0x3C];
    uint16_t flags44;
};

extern "C" void FUN_1406213c0(Cls_1406213c0* self, bool enable)
{
    void** vt = *reinterpret_cast<void***>(self);
    if (enable) {
        reinterpret_cast<void(__fastcall*)(Cls_1406213c0*, uint32_t)>(vt[0x68 / 8])(self, 0x40000000U);
        self->flags44 |= 0x4000U;
    } else {
        reinterpret_cast<void(__fastcall*)(Cls_1406213c0*, uint32_t)>(vt[0x70 / 8])(self, 0x40000000U);
        self->flags44 &= 0xBFFFU;
    }
}
}   // namespace f4m_1406213c0

// @f4 0x140621400
namespace f4m_140621400 {
struct BSReadWriteLock;
extern BSReadWriteLock DAT_1459db510;
void FUN_141b10930(BSReadWriteLock* lock);
void FUN_141b10bf0(BSReadWriteLock* lock);
void FUN_141b10830(uint32_t& crc, const void* key, uint32_t seed);

struct MapEntry {
    const void* key;
    void* value;
    MapEntry* next;
};

extern uint32_t DAT_143717bc4;
extern MapEntry* DAT_143717bd0;
extern MapEntry* DAT_143717be0;
// Lookup result: the matching entry, or null.
struct MapIterator {
    MapEntry* entry;
    MapIterator(MapEntry* e) : entry(e) {}
};
inline MapIterator FindEntry(const void* key)
{
    uint32_t hash;
    FUN_141b10830(hash, key, 0);
    MapEntry* found = 0;
    if (DAT_143717be0) {
        MapEntry* e = &DAT_143717be0[hash & (DAT_143717bc4 - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != DAT_143717bd0);
        }
    }
    return MapIterator(found);
}
// Returns the value mapped to key in the global lock-guarded map, or null.
void* FUN_140621400(const void* key)
{
    const void* lookup = key;
    FUN_141b10930(&DAT_1459db510);
    void* result = 0;
    MapIterator it = FindEntry(lookup);
    if (it.entry)
        result = it.entry->value;
    FUN_141b10bf0(&DAT_1459db510);
    return result;
}
}   // namespace f4m_140621400

// @f4 0x1406214a0
namespace f4m_1406214a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class TESTopicInfo;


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
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, TESTopicInfo*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TESTopicInfo*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717bc0;        // TESTopicInfo -> parent info group

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetParentInfoGroup(TESTopicInfo* apGroup);
};

// src: PC_PDB_2019 0x1406214a0
void TESTopicInfo::SetParentInfoGroup(TESTopicInfo* apGroup)
{
    DAT_1459db510.LockForWrite();
    if (apGroup)
        DAT_143717bc0.SetAt(this, apGroup);
    else
        DAT_143717bc0.Remove(this);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_1406214a0

// @f4 0x140621620
namespace f4m_140621620 {
class BSFixedString
{
public:
    void FUN_141b41ca0();
    void FUN_141b41e60();
    BSFixedString& FUN_141b41ed0(const BSFixedString& rhs);
    unsigned int FUN_141b42170() const;
    const char* FUN_141b41fe0() const;
    const char* data;
};

class BSReadWriteLock
{
public:
    void FUN_141b10930();
    void FUN_141b10bf0();
    volatile unsigned int uiWriterThread;
    volatile long iLock;
};

void FUN_141b10830(unsigned int& crc, unsigned __int64 key, unsigned int seed);

class TESTopicInfo;

struct OverrideEntry
{
    const TESTopicInfo* key;
    BSFixedString value;
    OverrideEntry* next;
};

extern BSReadWriteLock DAT_1459db510;
extern unsigned int DAT_143717bf4;
extern OverrideEntry* DAT_143717c00;
extern OverrideEntry* DAT_143717c10;

__forceinline OverrideEntry* FindEntry(const TESTopicInfo* const& key)
{
    unsigned int crc;
    FUN_141b10830(crc, (unsigned __int64)key, 0);
    OverrideEntry* pResult = 0;
    if (DAT_143717c10)
    {
        OverrideEntry* e = &DAT_143717c10[crc & (DAT_143717bf4 - 1)];
        if (e && e->next != pResult)
        {
            do
            {
                if (e->key == key)
                {
                    pResult = e;
                    break;
                }
                e = e->next;
            } while (e && e != DAT_143717c00);
        }
    }
    return pResult;
}

__forceinline bool GetAt(const TESTopicInfo* const& key, BSFixedString& value)
{
    OverrideEntry* pEntry = FindEntry(key);
    bool bResult = pEntry != 0;
    if (bResult)
        value.FUN_141b41ed0(pEntry->value);
    return bResult;
}

class TESTopicInfo
{
public:
    const char* GetOverrideFilename() const;
    unsigned char pad[0x50];
};

// src: PC_PDB_2019 0x140621620
const char* TESTopicInfo::GetOverrideFilename() const
{
    DAT_1459db510.FUN_141b10930();
    const char* filename = 0;
    BSFixedString str;
    str.FUN_141b41ca0();
    if (GetAt(this, str))
    {
        if (str.FUN_141b42170())
            filename = str.FUN_141b41fe0();
    }
    str.FUN_141b41e60();
    DAT_1459db510.FUN_141b10bf0();
    return filename;
}
}   // namespace f4m_140621620

// @f4 0x140621710
namespace f4m_140621710 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_143717bf0[];
extern unsigned char DAT_1459db510[];
extern void* DAT_143717c10;
void* FUN_140624960(void*, void*, int, void*, void*);
unsigned char FUN_140626960(void*, void*, int, void*, void*, void*);
void* FUN_14062cc20(void*);
void* FUN_141b10830(void*, void*, int);
void* FUN_141b109b0(void*, void*);
void FUN_141b10c00(void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e60(void*);

void FUN_140621710(void* apThis, Object* apFilename)
{
    FUN_141b109b0(DAT_1459db510, apFilename);
    {
        unsigned char tmp[16];
        void* tmp2;
        int tmp3;
        char tmp4;
        if (apFilename != 0 && apFilename->m0 != 0)
        {
            tmp2 = apThis;
            void* result2 = FUN_141b41d40(tmp, apFilename);
            FUN_141b10830(&tmp3, apThis, 0);
            int value4 = tmp3;
            unsigned char result4 = FUN_140626960(DAT_143717bf0, DAT_143717c10, tmp3, &tmp2, result2, &tmp4);
            if (result4 == 0)
            {
                unsigned char result6;
                do
                {
                    FUN_14062cc20(DAT_143717bf0);
                    result6 = FUN_140626960(DAT_143717bf0, DAT_143717c10, value4, &tmp2, result2, &tmp4);
                } while (result6 == 0);
            }
            FUN_141b41e60(tmp);
        }
        else
        {
            tmp2 = apThis;
            FUN_141b10830(&tmp3, apThis, 0);
            FUN_140624960(DAT_143717bf0, DAT_143717c10, tmp3, &tmp2, &tmp4);
        }
    }
    FUN_141b10c00(DAT_1459db510);
}
}   // namespace f4m_140621710

// @f4 0x1406218e0
namespace f4m_1406218e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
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
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717c20;        // TESTopicInfo -> forced alias

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetForcedAlias(uint32_t auiAliasID);
};

// src: PC_PDB_2019 0x1406218e0
void TESTopicInfo::SetForcedAlias(uint32_t auiAliasID)
{
    DAT_1459db510.LockForWrite();
    if (auiAliasID == (uint32_t)-1)
        DAT_143717c20.Remove(this);
    else
        DAT_143717c20.SetAt(this, auiAliasID);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_1406218e0

// @f4 0x140621b00
namespace f4m_140621b00 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_DIFFICULTY
{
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
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_DIFFICULTY, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_DIFFICULTY,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717c50;        // TESTopicInfo -> challenge level

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel);
};

// src: PC_PDB_2019 0x140621b00
void TESTopicInfo::SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel)
{
    DAT_1459db510.LockForWrite();
    if (aueLevel == 0)
        DAT_143717c50.Remove(this);
    else
        DAT_143717c50.SetAt(this, aueLevel);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140621b00

// @f4 0x140621c80
namespace f4m_140621c80 {
// Returns the current state value.  src: reasoned name
extern "C" int FUN_140621a60(void);

// Reports whether the state value is in the small range.
// src: reasoned name
bool FUN_140621c80()
{
    int result = FUN_140621a60();
    bool flag = false;
    switch (result)
    {
    case 5:
    case 6:
    case 7:
        flag = true;
        break;
    }
    return flag;
}
}   // namespace f4m_140621c80

// @f4 0x140621d50
namespace f4m_140621d50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_DIFFICULTY
{
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_SUCCESS
{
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
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717b90;        // TESTopicInfo -> speech challenge success level

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddRepeatableSpeechChallengeTopicInfo(const TESTopicInfo* apInfo);
};

extern PlayerCharacter* DAT_145aa4388;  // the player

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel);
    CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const;
};

// src: PC_PDB_2019 0x140621d50
void TESTopicInfo::SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel)
{
    DAT_1459db510.LockForWrite();
    if (aueLevel == -1) {
        DAT_143717b90.Remove(this);
    } else {
        switch (GetChallengeLevel()) {
        case 5:
        case 6:
        case 7:
            DAT_145aa4388->AddRepeatableSpeechChallengeTopicInfo(this);
            break;
        }
        DAT_143717b90.SetAt(this, aueLevel);
    }
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140621d50

// @f4 0x140621ff0
namespace f4m_140621ff0 {
// Globals used by TESTopicInfo::SetPrompt. // src: PDB 1.10.155
extern "C" unsigned char DAT_143717aa0[];
extern "C" unsigned __int64 DAT_143717ac0;
extern "C" unsigned char DAT_1459db510[];

// BSReadWriteLock::LockForWrite / UnlockWrite.
void __fastcall FUN_141b109b0(void* lock);
void __fastcall FUN_141b10c00(void* lock);

// BGSLocalizedString construction and fixed-string destruction.
struct BGSLocalizedString
{
    const void* StringData;
};
BGSLocalizedString* __fastcall FUN_1401b2d50(BGSLocalizedString* dst, const char* src);
void __fastcall FUN_141b427e0(const void* str);

// BSCRC32::GenerateCRC writes the CRC of the key into the first argument.
void __fastcall FUN_141b10830(unsigned int* crc, unsigned __int64 key, unsigned int seed);

// Scatter-table operations on the all-prompts map.
struct NoOpPreviousValueFunctor
{
};
struct AlwaysMatchFunctor
{
};
char __fastcall FUN_1406267f0(void* base, void* table, unsigned int crc,
                              const void** key, const BGSLocalizedString* value,
                              NoOpPreviousValueFunctor* previous);
void __fastcall FUN_14062cb10(void* base);
void __fastcall FUN_140624860(void* base, void* table, unsigned int crc,
                              const void** key, AlwaysMatchFunctor* match);

// TESTopicInfo::SetPrompt // src: PDB 1.10.155
void __fastcall FUN_140621ff0(void* thisPtr, const char* apPrompt)
{
    FUN_141b109b0(DAT_1459db510);

    if (apPrompt != nullptr && *apPrompt != 0)
    {
        BGSLocalizedString value;
        const void* key = thisPtr;
        BGSLocalizedString* storedValue = FUN_1401b2d50(&value, apPrompt);
        unsigned int crc;
        FUN_141b10830(&crc, (unsigned __int64)thisPtr, 0);
        unsigned int hashedCrc = crc;

        NoOpPreviousValueFunctor previous;
        while (!FUN_1406267f0(DAT_143717aa0, (void*)DAT_143717ac0, hashedCrc,
                              &key, storedValue, &previous))
        {
            FUN_14062cb10(DAT_143717aa0);
        }

        FUN_141b427e0(&value.StringData);
    }
    else
    {
        const void* key = thisPtr;
        unsigned int crc;
        FUN_141b10830(&crc, (unsigned __int64)thisPtr, 0);

        AlwaysMatchFunctor match;
        FUN_140624860(DAT_143717aa0, (void*)DAT_143717ac0, crc, &key, &match);
    }

    FUN_141b10c00(DAT_1459db510);
}
}   // namespace f4m_140621ff0
