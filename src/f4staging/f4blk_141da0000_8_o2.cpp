// src/f4staging/f4blk_141da0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x141da8010
namespace f4m_141da8010 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141da8010(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141da8010

// @f4 0x141da8150
namespace f4m_141da8150 {
// src: PC_PDB_2019 0x141da8150
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >

extern "C" {
    void FUN_141daa3d0(const void* a, const void* b);
    void FUN_141da8620(const void* table, const void* shim);
}

struct HkRefObj {
    void* vptr;
    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = (long)m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0)
                ((void (**)(const HkRefObj*))vptr)[3](this);
        }
    }
};

struct HkRefPtr {
    HkRefObj* ptr;
    __forceinline HkRefPtr& operator=(HkRefObj* p)
    {
        if (ptr) ptr->removeReference();
        ptr = p;
        return *this;
    }
};

struct Entry {
    HkRefPtr key;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    unsigned char pad1[0x10];
    Entry* entries;
};

struct SetBase {
    unsigned char base[8];
    Table table;
};

struct CopyValues {
    SetBase* dst;
};

struct Shim {
    const CopyValues* inner;
};

// src: PC_PDB_2019 0x141da8150
void CopyTo(const SetBase* this_, SetBase& rhs)
{
    if (this_ == &rhs)
        return;

    Entry* e = rhs.table.entries;
    unsigned int z = 0;
    if (e != (Entry*)z)
    {
        unsigned int count = rhs.table.count;
        if (count != 0)
        {
            do
            {
                --count;
                if (e->next != (Entry*)z)
                {
                    FUN_141daa3d0(&e->key, &e->key);
                    e->next = (Entry*)z;
                    e->key = (HkRefObj*)z;
                }
                e = e + 1;
            } while (count != 0);
        }
    }
    else
    {
        rhs.table.count = z;
    }

    unsigned int n = rhs.table.count;
    rhs.table.field8 = n;
    rhs.table.fieldC = n;
    CopyValues cv = { &rhs };
    Shim shim = { &cv };
    FUN_141da8620((const char*)this_ + 8, &shim);
}
}   // namespace f4m_141da8150

// @f4 0x141da8230
namespace f4m_141da8230 {
class hclClothData : public hkReferencedObject {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    const T* begin() const
    {
        return empty() ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return empty() ? 0 : static_cast<const T*>(data) + size;
    }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(data)[index];
    }

    bool SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::SetAllocSize(functor, capacity, newCapacity, sizeof(T));
    }

    bool SetSize(uint32_t newSize);
    uint32_t Add(const T& item);

    // src: PC_PDB_2019 0x141da8230
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const;
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, A>& arDestArray) const
{
    bool result = false;
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (const T& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.SetSize(size);
        result = true;
    } else if (arDestArray.capacity >= size || arDestArray.SetAllocSize(size)) {
        uint32_t index = 0;
        const uint32_t destSize = arDestArray.size;
        for (const T& item : *this) {
            if (index < destSize) {
                arDestArray[index++] = item;
            } else {
                arDestArray.Add(item);
            }
        }
        result = true;
    }
    return result;
}

template bool BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::CopyTo<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>(
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_141da8230

// @f4 0x141da8450
namespace f4m_141da8450 {
void FUN_141da8620(void* self, void** value);

void FUN_141da8450(void* self, void* value)
{
    void* saved = value;
    FUN_141da8620((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141da8450

// @f4 0x141da8470
namespace f4m_141da8470 {
struct Item;
struct Context;

uint32_t FUN_141da7c30(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_141da8470(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_141da7c30(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_141da8470

// @f4 0x141da84e0
namespace f4m_141da84e0 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int FUN_141da87e0(void* object, void** value);
int FUN_141da7b10(void* value, void* object);

void FUN_141da84e0(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (FUN_141da87e0(*slot, &value) != 1) {
                        return;
                    }
                }
                if (FUN_141da7b10(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                FUN_141da87e0(*slot, &value);
            }
        }
    }
}
}   // namespace f4m_141da84e0

// @f4 0x141da8570
namespace f4m_141da8570 {
extern "C" uint32_t FUN_141da7d80(void* visitor, uint64_t key);

struct _141da8570_Entry {
    uint64_t key;
    _141da8570_Entry* next;
};

struct _141da8570_Iter {
    _141da8570_Entry* cur;
    _141da8570_Entry* end;

    _141da8570_Iter(_141da8570_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141da8570_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _141da8570_Entry* entries;

    _141da8570_Iter Begin() const {
        return _141da8570_Iter(entries, cap);
    }

    _141da8570_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _141da8570_TraverseEntries(_141da8570_Table* table, void* visitor) {
    _141da8570_Iter it = table->Begin();
    _141da8570_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_141da7d80(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141da8570

// @f4 0x141da8620
namespace f4m_141da8620 {
extern "C" {
    void FUN_141b10830(void* outHash, uint64_t key, int seed);
    bool FUN_141da8970(void* tbl, void* entries, uint32_t hash, const uint64_t* keyPtr, const uint64_t* valPtr, void* outCreated);
    void FUN_141daa4b0(void* tbl);
}

struct Entry_141da8620 {
    uint64_t key;
    Entry_141da8620* next;
};

struct Table_141da8620 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141da8620* entries;

    void InsertOrGrow(const uint64_t& k) {
        uint32_t h;
        bool created;
        FUN_141b10830(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_141da8970(this, entries, hh, &k, &k, &created)) {
            do {
                FUN_141daa4b0(this);
            } while (!FUN_141da8970(this, entries, hh, &k, &k, &created));
        }
    }
};

struct Outer_141da8620 {
    uint64_t pad0;
    Table_141da8620 tbl;
};

struct Mid_141da8620 {
    Outer_141da8620* outer;
};

struct DstWrap_141da8620 {
    Mid_141da8620* inner;
};

struct SrcTable_141da8620 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141da8620* entries;
    void CopyTo(DstWrap_141da8620* dst);
};

// Copies all occupied 16-byte set entries into the destination wrapper scatter table.
// src: PC_PDB_2019 0x141da8620
void SrcTable_141da8620::CopyTo(DstWrap_141da8620* dst) {
    Entry_141da8620* cur = NULL;
    Entry_141da8620* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_141da8620* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->outer->tbl.InsertOrGrow(cur->key);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_141da8620

// @f4 0x141da8740
namespace f4m_141da8740 {
extern "C" uint32_t FUN_141da7d80(void* visitor, uint64_t key);

struct _141da8740_Entry {
    uint64_t key;
    _141da8740_Entry* next;
};

struct _141da8740_Iter {
    _141da8740_Entry* cur;
    _141da8740_Entry* end;

    _141da8740_Iter(_141da8740_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141da8740_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141da8740_Entry* entries;

    _141da8740_Iter Begin() const {
        return _141da8740_Iter(entries, cap);
    }

    _141da8740_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _141da8740_TraverseEntries(_141da8740_Table* table, void** visitorPtr) {
    _141da8740_Iter it = table->Begin();
    _141da8740_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_141da7d80(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141da8740

// @f4 0x141da87e0
namespace f4m_141da87e0 {
int FUN_141da7b10(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int FUN_141da87e0(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = FUN_141da87e0(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = FUN_141da7b10(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = FUN_141da87e0(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_141da87e0

// @f4 0x141da8870
namespace f4m_141da8870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct HkObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkObj* o = (HkObj*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

void FUN_141da8870(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, pTable);
                    (&pTable->m8)[0] = zero;
                    void* value = pTable->m0;
                    if (value != nullptr)
                    {
                        HkRemoveReference(value);
                    }
                    pTable->m0 = zero;
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980[0], &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980[0], block, 0);
            (&apArg1->m4)[0] = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace f4m_141da8870

// @f4 0x141da8970
namespace f4m_141da8970 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (hkaSkeleton: a reference-counted Havok object)
class hkaSkeleton : public hkReferencedObject
{
};

struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// src: PC_PDB_2019 (BSTSetKeyValuePolicy: a set's entry holds the key only, 16 bytes: key, next)
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.val()), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        // a set keeps the key it already holds
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTSetKeyValuePolicy> >, 8>
    SkeletonSetTraits_t;
typedef BSTScatterTableKernel<SkeletonSetTraits_t> SkeletonSetKernel_t;

// src: PC_PDB_2019 0x141da8970
template bool SkeletonSetKernel_t::SetAt<SkeletonSetKernel_t::NoOpPreviousValueFunctor>(
    SkeletonSetKernel_t::Entry* apTable, unsigned int auiHashValue, const SkeletonSetKernel_t::Key& aKey, const SkeletonSetKernel_t::Value& aValue,
    SkeletonSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_141da8970

// @f4 0x141da8b00
namespace f4m_141da8b00 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141daa4b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141da8970(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141da8b00(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141da8970(table, table->entries, keyHash, key, value, extra)) {
        FUN_141daa4b0(table);
    }
}
}   // namespace f4m_141da8b00

// @f4 0x141da8b90
namespace f4m_141da8b90 {
// Copies one member object.  src: traced callee
extern "C" void* FUN_1414b0180(void* destination, const void* source);

// The flag word of a reference-counted object: low 16 bits are the count, high
// 16 bits are flags.  src: reasoned name
union RefWord {
    volatile long m_iWord;           // +0x08
    struct {
        unsigned short m_uCount;     // +0x08
        unsigned short m_uFlags;     // +0x0a
    };
};

// A reference-counted object referenced by one element.  src: reasoned name
struct RefObject {
    uint8_t m_pad00[0x08];
    RefWord m_uRefWord;  // +0x08
};

// One 0x18-byte element of the destination array.  src: reasoned name
struct Element {
    uint8_t m_member00[0x08];  // +0x00
    uint8_t m_member08[0x08];  // +0x08
    RefObject* m_pField10;     // +0x10
};

// Atomically increments the low 16 bits of the word, preserving the high 16.
// src: reasoned name
static void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do {
        old = *word;
        next = (old & ~0xFFFF) | ((old + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// src: reasoned name — fills count elements with copies of one element.
void FUN_141da8b90(Element* destination, int32_t count, const Element* source)
{
    int64_t remaining = count;
    if (count <= 0)
        return;

    do {
        if (destination != NULL) {
            FUN_1414b0180(destination->m_member00, source->m_member00);
            FUN_1414b0180(destination->m_member08, source->m_member08);

            RefObject* object = source->m_pField10;
            if (object != NULL && object->m_uRefWord.m_uFlags != 0)
                IncrementRef(&object->m_uRefWord.m_iWord);

            destination->m_pField10 = source->m_pField10;
        }

        destination = (Element*)((char*)destination + 0x18);
    } while (--remaining != 0);
}
}   // namespace f4m_141da8b90

// @f4 0x141da8c30
namespace f4m_141da8c30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141da8c30: construct the array allocator and base, then return it.
void* FUN_141da8c30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da8c30

// @f4 0x141da8c50
namespace f4m_141da8c50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141da8c50: construct the array allocator and base, then return it.
void* FUN_141da8c50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da8c50
