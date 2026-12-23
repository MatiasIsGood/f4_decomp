// src/f4staging/f4blk_1416f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1416f7080
namespace f4m_1416f7080 {
extern void FUN_141b10d00(BSTArrayBase*) throw();

struct SubgraphHandle { unsigned __int64 value; };

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
public:
    BSTSmallArrayHeapAllocator() : capacityAndLocalFlag(0x80000000u) {}
};

namespace {
    struct BehaviorGraphSwapData {
        SubgraphHandle handle;
        unsigned __int64 graph;
        BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<32>> entries;
        unsigned short state;
        explicit BehaviorGraphSwapData(SubgraphHandle handle) : handle(handle), graph(0), state(0) {}
    };
}

template<> template<>
// src: PC_PDB_2019 0x1416f7080
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::ConstructItems<SubgraphHandle>(
    unsigned aiStartIndex, unsigned aiCount, SubgraphHandle aP0)
{
    BehaviorGraphSwapData* next = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BehaviorGraphSwapData(aP0);
}
}   // namespace f4m_1416f7080

// @f4 0x1416f7190
namespace f4m_1416f7190 {
struct Entry_1416f7190
{
    char data[0x48];
};

struct EntryArray_1416f7190
{
    Entry_1416f7190* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad;
    uint32_t size;              // 0x10
};

typedef bool (*Predicate_1416f7190)(Entry_1416f7190* entry, void* key);

uint32_t FUN_1416f7190(EntryArray_1416f7190* array, void* key, uint32_t start, Predicate_1416f7190 pred)
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t size = array->size;
    for (uint32_t i = start; i < size && result == 0xFFFFFFFF; ++i)
    {
        Entry_1416f7190* base = array->data;
        if (pred(&base[i], key))
            result = i;
    }
    return result;
}
}   // namespace f4m_1416f7190

// @f4 0x1416f7200
namespace f4m_1416f7200 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7200
unsigned Find_1416f7200(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find_1416f7200<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace f4m_1416f7200

// @f4 0x1416f7270
namespace f4m_1416f7270 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7270
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace f4m_1416f7270

// @f4 0x1416f7400
namespace f4m_1416f7400 {
class hkbStateMachine;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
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
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<AddToIdMapFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x1416f7400
void FUN_1416f7400(const TargetTable* apTable, const AddToIdMapFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1416f7400

// @f4 0x1416f74b0
namespace f4m_1416f74b0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_1416f9220(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1416f74b0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_1416f9220(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1416f74b0

// @f4 0x1416f75e0
namespace f4m_1416f75e0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_1416f75e0(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace f4m_1416f75e0

// @f4 0x1416f76e0
namespace f4m_1416f76e0 {
void FUN_141b10d00(void*);

void* FUN_1416f76e0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1416f76e0

// @f4 0x1416f7710
namespace f4m_1416f7710 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1416f7710: construct the array allocator and base, then return it.
void* FUN_1416f7710(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416f7710

// @f4 0x1416f7750
namespace f4m_1416f7750 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1416f7750(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416f7750

// @f4 0x1416f7790
namespace f4m_1416f7790 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1416f7790(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416f7790

// @f4 0x1416f78d0
namespace f4m_1416f78d0 {
void FUN_141b10d00(void*);

void* FUN_1416f78d0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1416f78d0

// @f4 0x1416f7910
namespace f4m_1416f7910 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void FUN_1416f8320(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* FUN_1416f7910(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_1416f8320(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_1416f7910

// @f4 0x1416f7960
namespace f4m_1416f7960 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142dc1928;   // CleanupQueue vftable
extern void* DAT_145b03598;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_1416f7a40(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_1416f7a40(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_1416f7960();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_1416f7960()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145b03598 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142dc1928;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_1416f7960

// @f4 0x1416f7a20
namespace f4m_1416f7a20 {
void FUN_1416f7a40(void* apThis);

void* FUN_1416f7a20(void* apThis)
{
	FUN_1416f7a40(apThis);
	return apThis;
}
}   // namespace f4m_1416f7a20

// @f4 0x1416f7a40
namespace f4m_1416f7a40 {
struct GlobalTransitionDataQueueItem {
    void* object;

    GlobalTransitionDataQueueItem() : object(0) {}
};

struct GlobalTransitionDataPointerQueue {
    GlobalTransitionDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    GlobalTransitionDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_1416f9e50(GlobalTransitionDataPointerQueue* queue, GlobalTransitionDataQueueItem* item);

// src: Reasoned from the GlobalTransitionDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct GlobalTransitionDataObjectQueue {
    GlobalTransitionDataQueueItem data[64];
    GlobalTransitionDataPointerQueue queued;
    GlobalTransitionDataPointerQueue free;

    GlobalTransitionDataObjectQueue();
};

GlobalTransitionDataObjectQueue::GlobalTransitionDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_1416f9e50(&free, &data[i]);
}
}   // namespace f4m_1416f7a40

// @f4 0x1416f7c50
namespace f4m_1416f7c50 {
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>
// src: PDB 1.10.155
struct GlobalTransitionDataQueue
{
    void* QueueA[128];             // 0x000
    unsigned int uiQueueStart;     // 0x400
    unsigned char pad_0x404[0x7C]; // 0x404
    unsigned int uiQueueFetched;   // 0x480
    unsigned char pad_0x484[0x7C]; // 0x484
    unsigned int uiQueueEnd;       // 0x500
    unsigned char pad_0x504[0x7C]; // 0x504
    unsigned int uiQueueAlloced;   // 0x580
};

// memset  // src: PDB 1.10.155
void FUN_142936d38(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::
// PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>  // src: PDB 1.10.155
GlobalTransitionDataQueue* FUN_1416f7c50(GlobalTransitionDataQueue* queue)
{
    FUN_142936d38((__int64)queue, 0, 0x400);
    queue->uiQueueStart = 0;
    queue->uiQueueEnd = 0;
    queue->uiQueueFetched = 0;
    queue->uiQueueAlloced = 0;
    return queue;
}
}   // namespace f4m_1416f7c50

// @f4 0x1416f7c90
namespace f4m_1416f7c90 {
extern "C" void __fastcall FUN_1416f7a40(void* self);

struct _1416f7c90_Base {
    _1416f7c90_Base() { FUN_1416f7a40(this); }
    uint8_t pad[0xe00];
};

struct _1416f7c90_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _1416f7c90_Lock() : threadId(0), lockCount(0) {}
};

struct _1416f7c90_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _1416f7c90_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _1416f7c90_Cls : public _1416f7c90_Base {
public:
    // src: reasoned name
    _1416f7c90_Cls();
private:
    _1416f7c90_Lock lock_;
    _1416f7c90_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_1416f7c90_Cls::_1416f7c90_Cls() : _1416f7c90_Base(), lock_(), sub_() {}
}   // namespace f4m_1416f7c90
