// src/f4staging/f4blk_1407b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1407b5020
namespace f4m_1407b5020 {
// FUN_1407b5020: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1407b5020 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1407b5020 {
    void FUN_1407b5020();

    uint64_t       table[0x800];  // 0
    Bucket_1407b5020 buckets[4];    // 4000
};

void Object_1407b5020::FUN_1407b5020()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1407b5020

// @f4 0x1407b5060
namespace f4m_1407b5060 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_1407b5060(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1407b5060

// @f4 0x1407b5120
namespace f4m_1407b5120 {
// FUN_1407b5120: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1407b5120(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1407b5120(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1407b5120

// @f4 0x1407b5390
namespace f4m_1407b5390 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_1407b5390(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1407b5390

// @f4 0x1407b5410
namespace f4m_1407b5410 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407b5410(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407b5410

// @f4 0x1407b5450
namespace f4m_1407b5450 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407b5450(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407b5450

// @f4 0x1407b54e0
namespace f4m_1407b54e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class BGSDistantTreeBlock {
public:
    struct TreeType {
        unsigned char treeData[32];
        NiRefObject* resource;

        ~TreeType() {
            NiRefObject* object = resource;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis();
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1407b54e0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_1407b54e0

// @f4 0x1407b5540
namespace f4m_1407b5540 {
void FUN_1407b62a0(void *adjusted, void *value, bool flag);

void FUN_1407b5540(void *object, void *value) {
  FUN_1407b62a0(static_cast<char *>(object) + 0x100, value, true);
}
}   // namespace f4m_1407b5540

// @f4 0x1407b5550
namespace f4m_1407b5550 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1407b7780(void*);

void FUN_1407b5550(Object* apArg1)
{
    FUN_1407b7780(&apArg1->m200);
}
}   // namespace f4m_1407b5550

// @f4 0x1407b5660
namespace f4m_1407b5660 {
extern "C" void FUN_1407b2310(void* arg1, void* arg2);

extern "C" void FUN_1407b5660(void* self)
{
    void* ptr = self;
    FUN_1407b2310((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace f4m_1407b5660

// @f4 0x1407b5680
namespace f4m_1407b5680 {
extern "C" void FUN_1407b2310(void* target, void** pptr);

struct _1407b5680_Inner {
    uint8_t arr[0x22600];
    uint64_t target;
};

struct _1407b5680_Obj {
    uint8_t pad00[0x100];
    _1407b5680_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407b5680(_1407b5680_Obj* self, bool all) {
    if (all) {
        _1407b5680_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            FUN_1407b2310(&p->target, &ptr);
        }
    } else {
        _1407b5680_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_1407b2310(&p->target, &ptr);
    }
}
}   // namespace f4m_1407b5680

// @f4 0x1407b5700
namespace f4m_1407b5700 {
void FUN_1407b2310(void* arg, void* local);

void FUN_1407b5700(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    FUN_1407b2310(p, &local);
}
}   // namespace f4m_1407b5700

// @f4 0x1407b5750
namespace f4m_1407b5750 {
// One 0x18-byte entry of the table's bucket chains.  src: reasoned name
struct HashEntry {
    uint32_t key;       // 0x00
    uint32_t pad;       // 0x04
    uint64_t value;     // 0x08
    HashEntry* next;    // 0x10
};

// The table the lookup walks.  src: reasoned name
struct HashTable {
    uint32_t unknown00;   // 0x00
    uint32_t bucketCount; // 0x04
    uint64_t unknown08;   // 0x08
    HashEntry* chainEnd;  // 0x10
};

// Finds the entry with the key inside the bucket the hash selects.  src: reasoned name
HashEntry* HashTable_Find(HashTable* table, HashEntry* data, uint32_t hash, const uint32_t* lookupKey)
{
    HashEntry* result = 0;
    if (data != 0) {
        HashEntry* entry = &data[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t key = *lookupKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_1407b5750

// @f4 0x1407b57b0
namespace f4m_1407b57b0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_1407b57b0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_1407b57b0

// @f4 0x1407b5840
namespace f4m_1407b5840 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1407b17c0(char* table, void* key, void (*callback)());
extern void FUN_1407b6010();
extern void* FUN_1407b4640(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1407b1b50(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1407b5840(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1407b17c0(&owner->table, key, FUN_1407b6010);
    } else {
        entry = FUN_1407b4640(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1407b1b50(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407b5840

// @f4 0x1407b5910
namespace f4m_1407b5910 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407b5910(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407b5910

// @f4 0x1407b5970
namespace f4m_1407b5970 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407b5970(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407b5970

// @f4 0x1407b5a80
namespace f4m_1407b5a80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a1cc18;
extern SingletonSource DAT_145a1cc20;
Singleton* FUN_1407b31a0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407b5a80()
{
    if (!DAT_145a1cc18)
        DAT_145a1cc18 = FUN_1407b31a0(&DAT_145a1cc20);
}
}   // namespace f4m_1407b5a80

// @f4 0x1407b5ab0
namespace f4m_1407b5ab0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a1cc18;
extern SingletonSource DAT_145a1cc20;
Singleton* FUN_1407b31a0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407b5ab0()
{
    if (!DAT_145a1cc18)
        DAT_145a1cc18 = FUN_1407b31a0(&DAT_145a1cc20);
}
}   // namespace f4m_1407b5ab0

// @f4 0x1407b5b20
namespace f4m_1407b5b20 {
class BGSDistantTreeBlock;
namespace BGSBttDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSDistantTreeBlock*,
            BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBttDB::DBTraits> >,
    1024> Traits_1407b5b20;

extern "C" const Traits_1407b5b20::StreamRequest DAT_1436d4f80;

template <>
inline Traits_1407b5b20::StreamRequestKey Traits_1407b5b20::RBTNodeAccess::GetKey(const Traits_1407b5b20::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4f80);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1407b5b20
template <>
void BSTIntrusiveRBTree<
    Traits_1407b5b20::StreamRequest,
    Traits_1407b5b20::StreamRequestKey,
    Traits_1407b5b20::RBTNodeAccess>::Insert(
    Traits_1407b5b20::StreamRequest*& arpTreeRoot,
    Traits_1407b5b20::StreamRequest* apInsertNode,
    Traits_1407b5b20::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1407b5b20::StreamRequest* pparent;
    Traits_1407b5b20::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1407b5b20::StreamRequestKey& insertKey = Traits_1407b5b20::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1407b5b20::StreamRequestKey& curKey = Traits_1407b5b20::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1407b5b20::StreamRequest* cur = apInsertNode;
        Traits_1407b5b20::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1407b5b20::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1407b5b20::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1407b5b20::StreamRequest* grandParent = Traits_1407b5b20::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1407b5b20

// @f4 0x1407b5d30
namespace f4m_1407b5d30 {
// BSResource::EntryDB<BGSBttDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBttDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBttDB_DBTraits();
};

extern BSResource_EntryDBBGSBttDB_DBTraits* g_145a1cc18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBttDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBttDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBttDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a1cc18) {
        g_145a1cc18->~BSResource_EntryDBBGSBttDB_DBTraits();
        g_145a1cc18 = nullptr;
    }
}
}   // namespace f4m_1407b5d30

// @f4 0x1407b5d60
namespace f4m_1407b5d60 {
// BSResource::EntryDB<BGSBttDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBttDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBttDB_DBTraits();
};

extern BSResource_EntryDBBGSBttDB_DBTraits* g_145a1cc18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBttDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBttDB::DBTraits>>>>
struct BSResource_EntryDBBGSBttDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBttDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a1cc18) {
        g_145a1cc18->~BSResource_EntryDBBGSBttDB_DBTraits();
        g_145a1cc18 = nullptr;
    }
}
}   // namespace f4m_1407b5d60

// @f4 0x1407b5f30
namespace f4m_1407b5f30 {
struct RingQueueCursor1407b5f30 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue1407b5f30 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor1407b5f30 readClaimed;
    RingQueueCursor1407b5f30 readCompleted;
    RingQueueCursor1407b5f30 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_1407b5f30(PointerRingQueue1407b5f30* queue)
{
    const uint32_t slotMask = PointerRingQueue1407b5f30::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_1407b5f30

// @f4 0x1407b5ff0
namespace f4m_1407b5ff0 {
// Does nothing (an empty override or callback).
void FUN_1407b5ff0()
{
}
}   // namespace f4m_1407b5ff0
