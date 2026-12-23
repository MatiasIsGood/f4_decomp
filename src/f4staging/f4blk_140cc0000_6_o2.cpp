// src/f4staging/f4blk_140cc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140cc6030
namespace f4m_140cc6030 {
struct HandleTable;

struct HandleEntry
{
    char pad00[0x3E];
    bool active;  // 3E
};

extern HandleTable DAT_1437895d8;

bool FUN_140cd1d70(HandleTable* table, const uint32_t& handle, HandleEntry*& entry);

struct FindOtherActiveVisitor
{
    bool* found;                 // 00
    const uint32_t* skipHandle;  // 08
    HandleEntry** entry;         // 10
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

BSContainer::ForEachResult FUN_140cc6030(FindOtherActiveVisitor* visitor, const uint32_t& handle)
{
    *visitor->found = handle != *visitor->skipHandle && FUN_140cd1d70(&DAT_1437895d8, handle, *visitor->entry) &&
                      (*visitor->entry)->active;
    return *visitor->found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140cc6030

// @f4 0x140cc63c0
namespace f4m_140cc63c0 {
uint8_t FUN_141ac81f0(char*);
void FUN_141ac88c0(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cc63c0(char* arg0, char* arg1, char* arg2)
{
    uint8_t result1 = FUN_141ac81f0((arg2 + 0x8));
    if (result1 != 0) {
        FUN_141ac88c0((arg2 + 0x8), 0);
    }
    uint8_t result4 = FUN_141ac81f0(arg2);
    if (result4 != 0) {
        FUN_141ac88c0(arg2, 0);
    }
    return 1;
}
}   // namespace f4m_140cc63c0

// @f4 0x140cc6420
namespace f4m_140cc6420 {
struct Handle_140cc6420
{
    void* object;
};

bool FUN_141ac81f0(Handle_140cc6420* handle);
void FUN_141ac88c0(Handle_140cc6420* handle, void* arg);

struct HandlePair_140cc6420
{
    Handle_140cc6420 first;
    Handle_140cc6420 second;
};

struct Owner_140cc6420
{
    int FUN_140cc6420(const HandlePair_140cc6420* source);
};

int Owner_140cc6420::FUN_140cc6420(const HandlePair_140cc6420* source)
{
    __declspec(align(16)) HandlePair_140cc6420 pair = *source;
    if (FUN_141ac81f0(&pair.second))
        FUN_141ac88c0(&pair.second, 0);
    if (FUN_141ac81f0(&pair.first))
        FUN_141ac88c0(&pair.first, 0);
    return 1;
}
}   // namespace f4m_140cc6420

// @f4 0x140cc6480
namespace f4m_140cc6480 {
extern unsigned char DAT_145a6ce70[];
void FUN_140cd4640(void*, void*, void*);

int FUN_140cc6480(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140cd4640(DAT_145a6ce70, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc6480

// @f4 0x140cc64b0
namespace f4m_140cc64b0 {
extern unsigned char DAT_145a6ce70[];
void FUN_140cd4640(void*);

int FUN_140cc64b0()
{
    FUN_140cd4640(DAT_145a6ce70);
    return 1;
}
}   // namespace f4m_140cc64b0

// @f4 0x140cc6c80
namespace f4m_140cc6c80 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_140cc6c80(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_140cc6c80

// @f4 0x140cc6ca0
namespace f4m_140cc6ca0 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t, void* memory) { return memory; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x28];
    float fMinRange;
    float fMaxRange;
    uint8_t unk30[0x0e];
    bool bDetected;
};

struct RepeaterRange {
    uint8_t unk00[0x34];
    float fMinRange;
    float fMaxRange;
    bool bDetected;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;

template <class T>
inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
template <class T>
inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {

// the repeater visitor of RadioManager (a lambda capturing by reference)
struct RepeaterVisitor {
    const TransmitterMap& rtransmitters;
    A0xa30a2e76::RepeaterRange*& prange;
    BSScrapArray<A0xa30a2e76::TransmitterData*>& rsources;

    BSContainer::ForEachResult FUN_140cc6ca0(const ObjectRefHandle& aRepeaterRef) const;
};

// src: PC_PDB_2019 0x140cc6ca0
BSContainer::ForEachResult RepeaterVisitor::FUN_140cc6ca0(const ObjectRefHandle& aRepeaterRef) const
{
    A0xa30a2e76::TransmitterData* pdata;
    if (rtransmitters.GetAt(aRepeaterRef, pdata)) {
        prange->fMinRange = !(prange->fMinRange >= pdata->fMinRange) ? prange->fMinRange : pdata->fMinRange;
        prange->fMaxRange = prange->fMaxRange > pdata->fMaxRange ? prange->fMaxRange : pdata->fMaxRange;
        prange->bDetected = prange->bDetected || pdata->bDetected;
        rsources.Add(pdata);
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc6ca0

// @f4 0x140cc6fb0
namespace f4m_140cc6fb0 {
extern unsigned char DAT_145a6d680[];
void FUN_140cd43b0(void*, void*, void*);

int FUN_140cc6fb0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140cd43b0(DAT_145a6d680, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_140cc6fb0

// @f4 0x140cc6fe0
namespace f4m_140cc6fe0 {
extern unsigned char DAT_145a6d680[];
void FUN_140cd43b0(void*);

int FUN_140cc6fe0()
{
    FUN_140cd43b0(DAT_145a6d680);
    return 1;
}
}   // namespace f4m_140cc6fe0
