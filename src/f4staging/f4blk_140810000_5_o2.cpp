// src/f4staging/f4blk_140810000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x140815010
namespace f4m_140815010 {
// 0x150-byte record with its id at +0x108.  src: reasoned layout
struct Record140815010 {
    uint8_t unk000[0x108];
    uint32_t id;
    uint8_t unk10C[0x44];
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block140815010 {
    Record140815010 items[32];
    Block140815010* next;
};

struct SegmentIterator140815010 {
    Record140815010* current;
    Block140815010* block;

    SegmentIterator140815010(Record140815010* position, Block140815010* owner) : current(position), block(owner) {}
    SegmentIterator140815010(const SegmentIterator140815010& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray140815010 {
    void* unk00;
    Block140815010* readBlock;
    void* unk10;
    Block140815010* lastBlock;
    void* unk20;
    Record140815010* writeCursor;
    Record140815010* readCursor;

    inline Record140815010* Normalize(Record140815010* position) const
    {
        Block140815010* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (Record140815010*)block->next;
        }
        return position;
    }

    inline SegmentIterator140815010 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140815010(Normalize(writeCursor), 0)
                                         : SegmentIterator140815010(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedRecordArray_IndexOfId_140815010(SegmentedArray140815010* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator140815010 it = array->Begin();
    Record140815010* end = array->Normalize(array->writeCursor);
    Record140815010* current = it.current;
    Block140815010* block = it.block;
    while (current != end) {
        if (current->id == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (Record140815010*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140815010

// @f4 0x1408150e0
namespace f4m_1408150e0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex_1408150e0(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1408150e0

// @f4 0x140815140
namespace f4m_140815140 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int FUN_140815140(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140815140

// @f4 0x1408151a0
namespace f4m_1408151a0 {
// addr: 0x1408151a0
// src: PC_PDB_2019 0x1408151a0
// src: reasoned layout from the arena and scatter table usage

namespace BSContainer {
enum ForEachResult_1408151a0 {
    kContinue = 0,
    kStop = 1
};
}

class BSFixedString_1408151a0 {
public:
    const char* data;
};

namespace BGSSynchronizedAnimationManager {
struct SceneEventData_1408151a0 {
    char _data[0x50];
};
}

template <class T1, class T2>
struct BSTTuple_1408151a0 {
    T1 first;
    char _pad08[8];
    T2 second;
};

struct BSTObjectArenaHeapAlignAlloc16_1408151a0 {
};

struct SceneEventFunctor_1408151a0;

template <class T, class Alloc, unsigned int N>
class BSTObjectArena_1408151a0 : public Alloc {
public:
    struct Page_1408151a0 {
        char data[0xC00];
        Page_1408151a0* next;
    };

    Page_1408151a0* pHead;        // 00
    Page_1408151a0** ppTail;      // 08
    Page_1408151a0* pCurr;        // 10
    Page_1408151a0* pAvail;       // 18
    char* pCurrAddPos;  // 20
    char* pCurrHeadPos; // 28
    unsigned int Size;  // 30
    unsigned int _pad34;

    BSContainer::ForEachResult_1408151a0 FUN_1408151a0(SceneEventFunctor_1408151a0& aFunctor) const;
};

bool FUN_140815f30(void* aTable, void* aEntry, unsigned int aHash, BSFixedString_1408151a0 const& aKey, BGSSynchronizedAnimationManager::SceneEventData_1408151a0& aValue, void* aPrev);
void FUN_14081ace0(void* aTable);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

static inline unsigned int SceneEventHash(BSFixedString_1408151a0 const& aKey)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey.data, 0);
    return hash;
}

struct BSTScatterTableDefaultKVStorage_1408151a0 {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy_1408151a0 {
};

template <class Entry>
struct BSTScatterTableHeapAllocator_1408151a0 {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry_1408151a0 {
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits_1408151a0 {
};

template <class Traits>
class BSTScatterTableKernel_1408151a0 {
public:
    char _pad00[0x20];
    BSTScatterTableEntry_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0&, BSTScatterTableDefaultKVStorage_1408151a0>* pEntries; // 20

    struct NoOpPreviousValueFunctor_1408151a0 {
    };

    template <class Prev>
    bool SetAt(BSTScatterTableEntry_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0&, BSTScatterTableDefaultKVStorage_1408151a0>* aEntry, unsigned int aHash, BSFixedString_1408151a0 const& aKey, BGSSynchronizedAnimationManager::SceneEventData_1408151a0& aValue, Prev& aPrev)
    {
        return FUN_140815f30(this, aEntry, aHash, aKey, aValue, &aPrev);
    }
};

template <class Traits>
class BSTScatterTableBase_1408151a0 : public BSTScatterTableKernel_1408151a0<Traits> {
    void Rehash()
    {
        FUN_14081ace0(this);
    }
public:
    void Insert(BSFixedString_1408151a0 const& aKey, BGSSynchronizedAnimationManager::SceneEventData_1408151a0& aValue)
    {
        unsigned int hash = SceneEventHash(aKey);
        typename BSTScatterTableKernel_1408151a0<Traits>::NoOpPreviousValueFunctor_1408151a0 noOp;
        while (!this->template SetAt<typename BSTScatterTableKernel_1408151a0<Traits>::NoOpPreviousValueFunctor_1408151a0>(this->pEntries, hash, aKey, aValue, noOp)) {
            Rehash();
        }
    }
};

typedef BSTScatterTableTraits_1408151a0<
    BSFixedString_1408151a0,
    BGSSynchronizedAnimationManager::SceneEventData_1408151a0&,
    BSTScatterTableDefaultKVStorage_1408151a0,
    BSTScatterTableDefaultHashPolicy_1408151a0<BSFixedString_1408151a0>,
    BSTScatterTableHeapAllocator_1408151a0<
        BSTScatterTableEntry_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0&, BSTScatterTableDefaultKVStorage_1408151a0>
    >,
    8
> SceneEventTraits;

typedef BSTScatterTableBase_1408151a0<SceneEventTraits> SceneEventTableBase;
typedef BSTScatterTableKernel_1408151a0<SceneEventTraits> SceneEventTableKernel;

typedef BSTObjectArena_1408151a0<
    BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>,
    BSTObjectArenaHeapAlignAlloc16_1408151a0,
    32
> SceneEventArena;

struct SceneEventFunctor_1408151a0 {
    void* pOwner;
    bool operator()(BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>& aTuple) const
    {
        ((SceneEventTableBase*)((char*)pOwner + 0x40))->Insert(aTuple.first, aTuple.second);
        return true;
    }
};

BSContainer::ForEachResult_1408151a0 SceneEventArena::FUN_1408151a0(SceneEventFunctor_1408151a0& aFunctor) const
{
    SceneEventArena::Page_1408151a0* page = pHead;
    unsigned int count = Size;
    char* pos = pCurrHeadPos;
    char* pageEnd = page->data + 0xC00;

    while (count != 0) {
        --count;
        BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>& tuple = *(BSTTuple_1408151a0<BSFixedString_1408151a0, BGSSynchronizedAnimationManager::SceneEventData_1408151a0>*)pos;
        if (!aFunctor(tuple)) {
            return (BSContainer::ForEachResult_1408151a0)0;
        }

        pos += 0x60;
        if (pos >= pageEnd) {
            page = page->next;
            if (page) {
                pos = (char*)page;
                pageEnd = page->data + 0xC00;
            }
        }
    }

    return (BSContainer::ForEachResult_1408151a0)1;
}
}   // namespace f4m_1408151a0

// @f4 0x1408152b0
namespace f4m_1408152b0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString const& src) throw();
    void* m_pData;
};

struct __declspec(align(16)) NiPoint4 {
    union {
        __m128 m_kValue;
        float m_afValues[4];
    };
};

struct __declspec(align(16)) NiTransform {
    NiPoint4 m_kRow0;
    NiPoint4 m_kRow1;
    NiPoint4 m_kRow2;
    NiPoint4 m_kRow3;

    NiTransform() throw() { m_kRow3.m_afValues[3] = 1.0f; }
    NiTransform(NiTransform const& src) throw()
    {
        _mm_store_ps(m_kRow0.m_afValues, _mm_load_ps(src.m_kRow0.m_afValues));
        _mm_store_ps(m_kRow1.m_afValues, _mm_load_ps(src.m_kRow1.m_afValues));
        _mm_store_ps(m_kRow2.m_afValues, _mm_load_ps(src.m_kRow2.m_afValues));
        m_kRow3.m_afValues[3] = 1.0f;
        _mm_store_ps(m_kRow3.m_afValues, _mm_load_ps(src.m_kRow3.m_afValues));
    }
};

class BGSSynchronizedAnimationManager {
public:
    struct __declspec(align(16)) SceneEventData {
        NiTransform m_kTransform;
        uint32_t m_uiUnk40;
        BSFixedString m_kName;
    };
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <int N>
struct BSTObjectArenaScrapAlignAlloc {
    void* m_pAlloc;
};

template <int N>
struct BSTObjectArenaHeapAlignAlloc {
    void* m_pAlloc;
};

struct CopySceneEventsFunctor;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T m_kItems[N];
        Page* m_pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

private:
    void* Reserve();

    friend struct CopySceneEventsFunctor;
};

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneEvent;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEventArena;
typedef BSTObjectArena<SceneEvent, BSTObjectArenaHeapAlignAlloc<16>, 32> SceneEventHeapArena;

struct CopySceneEventsFunctor {
    SceneEventHeapArena* m_pArena;

    BSContainer::ForEachResult operator()(SceneEvent const& item) const
    {
        SceneEvent* p = static_cast<SceneEvent*>(m_pArena->Reserve());
        if (p) {
            new (p) SceneEvent(item);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1408152b0
BSContainer::ForEachResult FUN_1408152b0(SceneEventArena const* self, CopySceneEventsFunctor const& aFunctor)
{
    SceneEventArena::Page* page = self->pHead;
    uint32_t count = self->Size;
    SceneEvent* item = reinterpret_cast<SceneEvent*>(self->pCurrHeadPos);
    SceneEvent* end = page->m_kItems + 32;

    if (!count) {
        return BSContainer::kContinue;
    }

    while (count--) {
        if (aFunctor(*item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++item;
        if (item >= end) {
            page = page->m_pNext;
            if (!page) {
                continue;
            }
            item = reinterpret_cast<SceneEvent*>(page);
            end = reinterpret_cast<SceneEvent*>(page->m_kItems + 32);
        }
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_1408152b0

// @f4 0x140815380
namespace f4m_140815380 {
void FUN_141b10740(uint32_t& auiCRC, const void* apData, uint32_t auiSize, uint32_t auiSeed);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SceneEventData {
    uint64_t unk00;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t unk4C;
    uint64_t unk50;
};

struct SceneEventEntry {
    uint64_t key;
    uint64_t pad08;
    uint64_t data[8];
    uint32_t hashOrId;
    uint32_t pad54;
    uint64_t pad58;
};

struct SceneEventFunctor {
    uint32_t*& outHashes;
    int32_t& outIndex;

    BSContainer::ForEachResult operator()(const SceneEventEntry& entry) const {
        outHashes[outIndex++] = entry.hashOrId;
        FUN_141b10740(outHashes[outIndex++], entry.data, 0x40, 0);
        return BSContainer::kContinue;
    }
};

struct SceneEventArena {
    struct Page {
        SceneEventEntry items[32];
        Page* pNext;
    };

    uint64_t allocatorBase;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult FUN_140815380(const SceneEventFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x140815380
BSContainer::ForEachResult SceneEventArena::FUN_140815380(const SceneEventFunctor& aFunctor) const {
    Page* pPage = pHead;
    const SceneEventEntry* pEntry = reinterpret_cast<const SceneEventEntry*>(pCurrHeadPos);
    const SceneEventEntry* pPageEnd = pPage->items + 32;
    uint32_t remaining = Size;

    while (remaining != 0) {
        --remaining;
        if (aFunctor(*pEntry) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
        ++pEntry;
        if (pEntry >= pPageEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pEntry = pPage->items;
                pPageEnd = pPage->items + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140815380

// @f4 0x140815450
namespace f4m_140815450 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140818090(void* visitor, void* element);

struct ContextSave_FUN_140815450
{
    explicit ContextSave_FUN_140815450(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140815450
{
    explicit LockGuard_FUN_140815450(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140815450
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140815450(Owner_FUN_140815450* owner, void** visitor)
{
    ContextSave_FUN_140815450 save(0x73);
    LockGuard_FUN_140815450 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140818090(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140815450

// @f4 0x140815570
namespace f4m_140815570 {
// FUN_140815570: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140815450, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140815570 {
public:
    virtual ~Result_140815570();

    volatile long refCount;  // 08
};

void FUN_140815450(Result_140815570* a_result, void* a_arg);

class Object_140815570 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140815570** a_result);  // 20

    void FUN_140815570(void* a_arg);
};

void Object_140815570::FUN_140815570(void* a_arg)
{
    Result_140815570* result = 0;
    if (Unk04(&result)) {
        FUN_140815450(result, a_arg);
    }
    Result_140815570* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140815570

// @f4 0x1408155c0
namespace f4m_1408155c0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1408155c0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1408155c0

// @f4 0x140815630
namespace f4m_140815630 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140815630(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140815630(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140815630

// @f4 0x1408156a0
namespace f4m_1408156a0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1408156a0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1408156a0(HashTableHeader_1408156a0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1408156a0

// @f4 0x140815710
namespace f4m_140815710 {
struct HashNode_140815710 {
    uint64_t key;
    uint64_t unk08;
    HashNode_140815710* next;
};

struct HashTable_140815710 {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    HashNode_140815710* end;
    uint64_t unk18;
    HashNode_140815710* buckets;
};

void FUN_140817bd0(void* out, uint64_t value);

bool FUN_140815710(HashTable_140815710* table, HashNode_140815710* buckets, uint32_t hash, uint64_t* key, void* out)
{
    HashNode_140815710* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & hash;
        HashNode_140815710* node = &buckets[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        FUN_140817bd0(out, found->unk08);
    return any;
}
}   // namespace f4m_140815710

// @f4 0x140815780
namespace f4m_140815780 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140815780(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140815780

// @f4 0x1408157e0
namespace f4m_1408157e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_1408157e0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1408157e0

// @f4 0x140815840
namespace f4m_140815840 {
struct KeyArrayStorage
{
    const int32_t* entries;
    uint32_t capacity;
};

struct KeyCollection
{
    const void* vtable;
    KeyArrayStorage storage;
    uint32_t count;
};

bool FUN_140815840(const KeyCollection* collection, const int32_t& key)
{
    const uint32_t count = collection->count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* entries = reinterpret_cast<const uint8_t*>(collection->storage.entries);
            if (*reinterpret_cast<const int32_t*>(entries + offset) == key)
                foundIndex = static_cast<int32_t>(index);
            ++index;
            offset += sizeof(key);
        } while (index < count);
    }

    return foundIndex != -1;
}
}   // namespace f4m_140815840

// @f4 0x1408158a0
namespace f4m_1408158a0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool FUN_1408158a0(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_1408158a0

// @f4 0x140815900
namespace f4m_140815900 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140815900(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140815900

// @f4 0x1408159c0
namespace f4m_1408159c0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1408159c0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1408159c0

// @f4 0x140815a80
namespace f4m_140815a80 {
struct FixedString
{
    const char* text;
};

struct HashEntry
{
    FixedString key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* key);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

typedef void (*EntryCleanup)(const FixedString& key, void* value);

void FUN_140815a80(HashTable* table, EntryCleanup cleanup, bool releaseStorage)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next)
            {
                cleanup(entry->key, entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        if (releaseStorage)
        {
            HashEntry* allocation = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_140815a80

// @f4 0x140815b40
namespace f4m_140815b40 {
struct HashTable_140817810;
struct BucketEntry_140815b40;
struct BucketObject_140815b40;

void FUN_140817810(HashTable_140817810*);
void FUN_140819340(BucketObject_140815b40*, uint8_t);
void FUN_141b0f2e0(void* global, void* block, int mode);
void FUN_141b0f450(void* global, void* flag);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

struct BucketTable_140815b40 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    BucketEntry_140815b40* entries;
};

struct BucketEntry_140815b40 {
    uint64_t unk00;
    BucketObject_140815b40* object;
    int64_t unk10;
};

struct BucketObject_140815b40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

int FUN_140815b40(BucketTable_140815b40* self, void* unused, bool freeAll)
{
    BucketEntry_140815b40* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                BucketObject_140815b40* object = entry->object;
                if (object != nullptr)
                {
                    FUN_140817810((HashTable_140817810*)&object->unk40);
                    FUN_140819340(object, 1);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, object, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            BucketEntry_140815b40* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140815b40

// @f4 0x140815c50
namespace f4m_140815c50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_14081a0a0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140815c50(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14081a0a0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140815c50

// @f4 0x140815dc0
namespace f4m_140815dc0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_14081a100(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140815dc0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140815dc0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_14081a100(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140815dc0

// @f4 0x140815f30
namespace f4m_140815f30 {
typedef void* PtrT_140815f30;
struct FixedStr_140815f30 { const void* pData; };
extern "C" {
void FUN_141b41d70(FixedStr_140815f30* dst, const FixedStr_140815f30* src);
void FUN_140817bd0(void* dst, const void* src);
}
struct ScatterEntry_140815f30;
struct ScatterTable_140815f30;

extern "C" {
void FUN_140819900(ScatterEntry_140815f30* dst, ScatterEntry_140815f30* next, const FixedStr_140815f30* key, const PtrT_140815f30* value);
}
extern ScatterEntry_140815f30* FUN_14081a160(ScatterTable_140815f30* table, ScatterEntry_140815f30* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140815f30 {
    FixedStr_140815f30 key;
    PtrT_140815f30 value;
    ScatterEntry_140815f30* next;

    __forceinline ScatterEntry_140815f30(ScatterEntry_140815f30* nextEntry, const FixedStr_140815f30& newKey, const PtrT_140815f30& newValue) {
        FUN_141b41d70(&key, &newKey); value = (void*)&newValue; next = nextEntry;
    }
};

struct ScatterTable_140815f30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140815f30* sentinel;

    bool SetAt(ScatterEntry_140815f30* entries, uint32_t hash, const FixedStr_140815f30* key, const PtrT_140815f30* value);
};

// src: PC_PDB_2019 0x140815f30
bool ScatterTable_140815f30::SetAt(ScatterEntry_140815f30* entries, uint32_t hash, const FixedStr_140815f30* key, const PtrT_140815f30* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140815f30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140815f30(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140815f30* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_140817bd0(cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140815f30* freeEntry = FUN_14081a160(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140815f30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140819900(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140815f30), entry, sizeof(ScatterEntry_140815f30));
                        home->next = freeEntry;
                        FUN_140819900(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140815f30
