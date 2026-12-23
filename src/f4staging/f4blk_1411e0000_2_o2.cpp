// src/f4staging/f4blk_1411e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1411e2040
namespace f4m_1411e2040 {
// src: reasoned name for the bucket table behind HashTableOwner::table (no RTTI or string binds this address).
//
// A hash table whose bucket array holds the first node of every chain at a 0x28
// stride: the key at +0, the value at +8 and the next node pointer at +0x20.
struct HashTable {
    uint32_t field00;
    uint32_t capacity;
    uint32_t count;
    uint32_t field0C;
    void* chainEnd;
    void* field18;
    void* entries;
};

struct HashTableOwner {
    void* field00;
    HashTable table;
};

// One machine word of scratch: the hasher fills the low half with the bucket hash.
union HashWord {
    uint64_t word;
    uint32_t hash;
};

void FUN_141b10830(uint32_t& hash, uint64_t key, uint32_t seed);
bool FUN_1411dff20(HashTable* table, void* entries, uint32_t hash, uint64_t* key, uint32_t* slot);

bool FUN_1411e2040(HashTableOwner* self, uint64_t* key)
{
    HashTable* table = &self->table;
    HashWord hashWord;
    FUN_141b10830(hashWord.hash, *key, 0);
    uint32_t slot;
    return FUN_1411dff20(table, table->entries, hashWord.hash, key, &slot);
}
}   // namespace f4m_1411e2040

// @f4 0x1411e2090
namespace f4m_1411e2090 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_1411dff20(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_1411e2090(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_1411e2090(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_1411dff20(table, hash, key, removed);
}
}   // namespace f4m_1411e2090

// @f4 0x1411e20b0
namespace f4m_1411e20b0 {
struct HashMap_1411e20b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1411dff20(HashMap_1411e20b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1411e20b0(HashMap_1411e20b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1411dff20(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1411e20b0

// @f4 0x1411e2110
namespace f4m_1411e2110 {
struct PathBuffer;
struct PathingStream;
struct PathRoot;
struct PathRootRef;

struct PathRootDispatch
{
    void (*destroy)(PathRoot* root, uint32_t flags);
};

struct PathRoot
{
    const PathRootDispatch* dispatchTable;
    volatile long references;
};

struct PathRootRef
{
    PathRoot* root;

    void Attach(const PathRootRef& source)
    {
        root = source.root;
        if (root)
            _InterlockedIncrement(&root->references);
    }

    void Release()
    {
        PathRoot* value = root;
        if (value && !_InterlockedDecrement(&value->references))
            value->dispatchTable->destroy(value, 1);
    }
};

struct PathingStreamDispatch
{
    void* priorSlots[12];
    void (*writeRoot)(PathingStream* stream, PathRootRef* root);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatchTable;
    PathBuffer* buffer;
};


PathingStream* FUN_140f3fe10(PathingStream* stream, PathBuffer* buffer);
void FUN_140f3fe30(PathingStream* stream);

void FUN_1411e2110(const PathRootRef& source, PathBuffer* buffer)
{
    PathingStream stream;
    FUN_140f3fe10(&stream, buffer);
    PathRootRef root;
    root.Attach(source);
    stream.dispatchTable->writeRoot(&stream, &root);
    root.Release();
    FUN_140f3fe30(&stream);
}
}   // namespace f4m_1411e2110

// @f4 0x1411e2170
namespace f4m_1411e2170 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1411e2170(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1411e2170

// @f4 0x1411e21f0
namespace f4m_1411e21f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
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

extern HashEntry* FUN_1411e1b10(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool FUN_1411e21f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1411e1b10(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1411e21f0

// @f4 0x1411e2340
namespace f4m_1411e2340 {
struct HashMap_1411e2340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1411e0670(HashMap_1411e2340* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1411e1f30(HashMap_1411e2340* map);

void FUN_1411e2340(HashMap_1411e2340* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1411e0670(map, map->entries, keyHash, key, value, &result))
        FUN_1411e1f30(map);
}
}   // namespace f4m_1411e2340

// @f4 0x1411e2470
namespace f4m_1411e2470 {
struct Elem_1411e2470 {
    uint32_t first;
    uint32_t second;
    Elem_1411e2470() : first(0) {}
};

struct Array_1411e2470 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_1411e2470(Elem_1411e2470* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) Elem_1411e2470();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_1411e2470::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(Elem_1411e2470));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(Elem_1411e2470));
        }
        if (ok) {
            ConstructRange_1411e2470(reinterpret_cast<Elem_1411e2470*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_1411e2470(reinterpret_cast<Elem_1411e2470*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_1411e2470

// @f4 0x1411e2560
namespace f4m_1411e2560 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_1411e17c0(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSTTupleBGSWorldLocationFloatArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
        }
        if (result) {
            FUN_1411e17c0(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_1411e17c0(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411e2560

// @f4 0x1411e2640
namespace f4m_1411e2640 {
class CombatAnimatedPath;

void FUN_1411e2640(CombatAnimatedPath*)
{
}
}   // namespace f4m_1411e2640

// @f4 0x1411e2650
namespace f4m_1411e2650 {
class CombatAnimatedPath;

void FUN_1411e2650(CombatAnimatedPath*)
{
}
}   // namespace f4m_1411e2650

// @f4 0x1411e2760
namespace f4m_1411e2760 {
class CombatAnimatedPath;

bool FUN_1411e2760(const CombatAnimatedPath*)
{
    return false;
}
}   // namespace f4m_1411e2760

// @f4 0x1411e2770
namespace f4m_1411e2770 {
class CombatAnimatedPath;

void FUN_1411e2770(CombatAnimatedPath*)
{
}
}   // namespace f4m_1411e2770

// @f4 0x1411e2780
namespace f4m_1411e2780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
};


void FUN_1411e2780(Object* apArg1)
{
    apArg1->vf25();
}
}   // namespace f4m_1411e2780

// @f4 0x1411e2790
namespace f4m_1411e2790 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* FUN_1411e2790(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace f4m_1411e2790

// @f4 0x1411e27b0
namespace f4m_1411e27b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1411e27b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_1411e27b0(Source_1411e27b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1411e27b0

// @f4 0x1411e27d0
namespace f4m_1411e27d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* FUN_1411e27d0(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace f4m_1411e27d0

// @f4 0x1411e27f0
namespace f4m_1411e27f0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint32_t** FUN_1411e27f0(uint32_t** result);
};

uint32_t** Object::FUN_1411e27f0(uint32_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    *result = entries + count;
    return result;
}
}   // namespace f4m_1411e27f0

// @f4 0x1411e2820
namespace f4m_1411e2820 {
uint64_t FUN_1411e2820(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) << 5) + value2);
    return arg2;
}
}   // namespace f4m_1411e2820

// @f4 0x1411e2840
namespace f4m_1411e2840 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned int u18;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_1411e2840(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u18)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)apThis->u18 * 5) << 4) + apThis->u8;
	return apArg1;
}
}   // namespace f4m_1411e2840

// @f4 0x1411e2870
namespace f4m_1411e2870 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1411e2870(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411e2870

// @f4 0x1411e2890
namespace f4m_1411e2890 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1411e2890(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411e2890

// @f4 0x1411e28d0
namespace f4m_1411e28d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1411e28d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411e28d0

// @f4 0x1411e28e0
namespace f4m_1411e28e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1411e28e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411e28e0

// @f4 0x1411e2930
namespace f4m_1411e2930 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1411e2930 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1411e2930 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1411e2930* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1411e2930* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1411e2930(void* context, Entry1411e2930** item)
{
    EntryManager1411e2930* manager = DAT_1458cd0a0;
    Entry1411e2930* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1411e2930

// @f4 0x1411e29c0
namespace f4m_1411e29c0 {
// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

// Shape header: the type selects the pair test, the flags say how its result is read.
struct TestShape
{
    uint8_t pad00[2];
    uint8_t type;   // 0x02
    uint8_t flags;  // 0x03: bit 0 inverts the result, bit 7 disables the shape
};

typedef bool (*ShapePairTest)(TestShape* shape, TestShape* other);

// Pair tests indexed by the two shape types.
extern ShapePairTest** DAT_145a5cf50;

// Visitor that stops at the first enabled shape whose pair test with the probe gives its expected result.
struct ShapeProbeVisitor
{
    TestShape* probe;

    VisitControl FUN_1411e29c0(TestShape* shape);
};

// Tests one shape against the probe.
VisitControl ShapeProbeVisitor::FUN_1411e29c0(TestShape* shape)
{
    if (!(shape->flags & 0x80) && DAT_145a5cf50[shape->type][probe->type](shape, probe) == (bool)(shape->flags & 1))
        return kVisitStop;
    return kVisitContinue;
}
}   // namespace f4m_1411e29c0

// @f4 0x1411e2a30
namespace f4m_1411e2a30 {
struct Node_1411e2a30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411e2a30* a_node, Node_1411e2a30* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411e2a30
{
    Node_1411e2a30* node;
};

uint32_t FUN_1411e2a30(NodeRef_1411e2a30* a_this, Node_1411e2a30* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411e2a30

// @f4 0x1411e2aa0
namespace f4m_1411e2aa0 {
typedef bool (*FUN_1411e2aa0_Test)(unsigned char* item, unsigned char* other);

extern FUN_1411e2aa0_Test** DAT_145a5cf50;

int FUN_1411e2aa0(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = DAT_145a5cf50[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1411e2aa0

// @f4 0x1411e2b00
namespace f4m_1411e2b00 {
struct RefObject {
    virtual void Destroy(int) = 0;
    long refCount; // +0x8
};

static inline void Release(RefObject* p)
{
    if (p != 0)
    {
        long n = _InterlockedDecrement(&p->refCount);
        if (n == 0)
        {
            p->Destroy(1);
        }
    }
}

struct BSPathingLocation { uint8_t data[0x30]; };
struct BSPathingNode { uint8_t data[0x48]; };

struct ScrapArray {
    void* heap;
    void* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint32_t size;
};

struct HeapArray {
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
};

struct CombatRayCastPath {
    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    int eResult;
    HeapArray PathNodeArray;
};

struct BSRayCastPathRequest {
    int eType;
    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    HeapArray PathNodeArray;
};

extern "C" int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0a8[];
extern "C" unsigned char DAT_142b51850[];

extern "C" {
void FUN_1424891f0(void*, void*);
bool FUN_1424a4370();
void FUN_142488da0(void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b111f0(void*);
void FUN_1424891c0(void*);
void FUN_141b114b0(void*);
void* FUN_1424a4830(uint64_t);
int FUN_1424a4f70(void*, void*, void*, void*, void*);
void FUN_1411e93e0(void*, void*);
void FUN_1411e34f0(void*, void*);
void FUN_1424cae30(void*);
}
extern "C" int __cdecl atexit(void (__cdecl*)(void));

bool FUN_1411e2b00(CombatRayCastPath* this_, const BSPathingLocation& arStart, const BSPathingLocation& arEnd)
{
    FUN_1424891f0(&this_->StartLocation, (void*)&arStart);
    FUN_1424891f0(&this_->EndLocation, (void*)&arEnd);

    if (FUN_1424a4370())
    {
        ScrapArray nodeArray;
        nodeArray.heap = 0;
        nodeArray.data = 0;
        nodeArray.capacity = 0;
        FUN_141b10d00(&nodeArray.size);
        void* spRequest = this_->spRequest;
        if (spRequest != 0)
        {
            _InterlockedIncrement((long*)((uint8_t*)spRequest + 8));
        }
        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 |= 1;
            FUN_1424a4830((uint64_t)(uintptr_t)&DAT_1458cd0a8);
            atexit((void(__cdecl*)(void))&DAT_142b51850);
        }
        this_->eResult = FUN_1424a4f70(&DAT_1458cd0a8, &spRequest, &this_->StartLocation, &this_->EndLocation, &nodeArray);
        RefObject* oldRequest = (RefObject*)spRequest;
        if (oldRequest != 0)
        {
            if (_InterlockedDecrement(&oldRequest->refCount) == 0)
            {
                oldRequest->Destroy(1);
            }
        }
        FUN_1411e93e0(&nodeArray, &this_->PathNodeArray);
        if (nodeArray.data != 0)
        {
            uint32_t count = nodeArray.size;
            if (count != 0)
            {
                uint64_t i = count;
                uint8_t* p = (uint8_t*)nodeArray.data;
                do {
                    FUN_1424cae30(p);
                    p += 0x48;
                } while (--i != 0);
            }
            FUN_141b114b0(&nodeArray);
            nodeArray.size = 0;
        }
        FUN_141b10fc0(&nodeArray.size);
    }
    else
    {
        BSRayCastPathRequest rayCastRequest;
        rayCastRequest.spRequest = 0;
        FUN_142488da0(&rayCastRequest.StartLocation);
        FUN_142488da0(&rayCastRequest.EndLocation);
        FUN_141b10fd0(&rayCastRequest.PathNodeArray);
        FUN_141b10d00(&rayCastRequest.PathNodeArray.size);
        FUN_1424891f0(&rayCastRequest.StartLocation, (void*)&arStart);
        FUN_1424891f0(&rayCastRequest.EndLocation, (void*)&arEnd);
        void* req = this_->spRequest;
        void* old = rayCastRequest.spRequest;
        rayCastRequest.eType = 2;
        if (req != 0)
        {
            _InterlockedIncrement((long*)((uint8_t*)req + 8));
        }
        rayCastRequest.spRequest = req;
        RefObject* oldPtr = (RefObject*)old;
        if (oldPtr != 0)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
            {
                oldPtr->Destroy(1);
            }
        }
        FUN_1411e34f0(this_, &rayCastRequest);
        if (rayCastRequest.PathNodeArray.data != 0)
        {
            FUN_141b111f0(&rayCastRequest.PathNodeArray);
            rayCastRequest.PathNodeArray.size = 0;
        }
        FUN_141b10fc0(&rayCastRequest.PathNodeArray.size);
        FUN_141b11250(&rayCastRequest.PathNodeArray);
        FUN_1424891c0(&rayCastRequest.EndLocation);
        FUN_1424891c0(&rayCastRequest.StartLocation);
        RefObject* lastPtr = (RefObject*)rayCastRequest.spRequest;
        if (lastPtr != 0)
        {
            if (_InterlockedDecrement(&lastPtr->refCount) == 0)
            {
                lastPtr->Destroy(1);
            }
        }
    }

    return this_->eResult != 0;
}
}   // namespace f4m_1411e2b00

// @f4 0x1411e2d20
namespace f4m_1411e2d20 {
// src: PC_PDB_2019 0x1411e2d20
// CombatRayCastPath::BuildPath(BSPathingLocation const& arStart, BSScrapArray<BSNavmeshEdgeLocation> const& arEdgeArray)

extern "C" int atexit(void (*)());
extern "C" unsigned int DAT_1458cd0c8;
extern "C" unsigned char DAT_1458cd0a8[];
extern "C" void DAT_142b51850();

class BSPathingLocation;

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};
struct CombatPathingRequest {};
struct BSNavmeshEdgeLocation {};
struct BSPathingNode { char pad[0x48]; };
enum RAYCASTPATH_RESULT { RR_OK = 0 };

extern "C" {
    void FUN_141b10d00(BSTArrayBase*) throw();
    void FUN_141b10fc0(BSTArrayBase*) throw();
    void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
    void FUN_141b11250(BSTArrayHeapAllocator*) throw();
    void FUN_141b111f0(BSTArrayHeapAllocator*) throw();
    void FUN_141b114b0(BSTArrayHeapAllocator*) throw();
    void FUN_142488da0(BSPathingLocation*) throw();
    void FUN_1424891c0(BSPathingLocation*) throw();
    void FUN_1424891f0(BSPathingLocation*, BSPathingLocation const*) throw();
    void FUN_1424cae30(BSPathingNode*) throw();
    bool FUN_1424a4370() throw();
    void FUN_1424a4830(void*) throw();
    RAYCASTPATH_RESULT FUN_1424a4fd0(void*, void const*, void const*, BSPathingLocation const*, void*, bool) throw();
    bool FUN_1411e9230(void const*, void*) throw();
    bool FUN_1411e93e0(void const*, void*) throw();
    void FUN_1411e34f0(void*, void*) throw();
}

class BSPathingLocation {
public:
    BSPathingLocation() throw() { FUN_142488da0(this); }
    ~BSPathingLocation() throw() { FUN_1424891c0(this); }
    BSPathingLocation& operator=(BSPathingLocation const& o) throw() { FUN_1424891f0(this, &o); return *this; }
    float x, y, z;
    void const* pNavMesh;
    void const* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

static inline void releaseRef(RefCounted* rc) throw() {
    if (_InterlockedDecrement(&rc->refCount) == 0)
        ((void(*)(RefCounted*, int))rc->vtbl[0])(rc, 1);
}
template <class T>
class SmallSmartPtr {
public:
    SmallSmartPtr() throw() : ptr(0) {}
    SmallSmartPtr(SmallSmartPtr const& o) throw() : ptr(o.ptr) { if (ptr) _InterlockedIncrement(&((RefCounted*)ptr)->refCount); }
    ~SmallSmartPtr() throw() { if (ptr) releaseRef((RefCounted*)ptr); }
    SmallSmartPtr& operator=(SmallSmartPtr const& o) throw() {
        T* old = ptr;
        if (o.ptr) _InterlockedIncrement(&((RefCounted*)o.ptr)->refCount);
        ptr = o.ptr;
        if (old) releaseRef((RefCounted*)old);
        return *this;
    }
    T* ptr;
};

struct ScrapNodeArray {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t refCount;
    BSTArrayBase base;
};

struct RequestPath {
    uint32_t unk0;
    SmallSmartPtr<CombatPathingRequest> sp;
    BSPathingLocation start;
    BSPathingLocation end;
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    RequestPath() throw() : sp(), start(), end() { FUN_141b10fd0(&alloc); FUN_141b10d00(&base); }
    ~RequestPath() throw() {
        if (data()) { FUN_141b111f0(&alloc); base.size = 0; }
        FUN_141b10fc0(&base);
        FUN_141b11250(&alloc);
    }
    void* data() const { return alloc.data; }
};

class CombatRayCastPath {
public:
    bool BuildPath(BSPathingLocation const& arStart, void const* arEdgeArray);
    void BuildPath(RequestPath&);
    SmallSmartPtr<CombatPathingRequest> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    uint32_t padResult;
    BSTArrayBase PathNodeArray;
};

bool CombatRayCastPath::BuildPath(BSPathingLocation const& arStart, void const* arEdgeArray)
{
    StartLocation = arStart;
    EndLocation.uiFlags |= 2;
    if (FUN_1424a4370())
    {
        ScrapNodeArray nodeArray;
        nodeArray.scrapHeap = 0;
        nodeArray.data = 0;
        nodeArray.capacity = 0;
        FUN_141b10d00(&nodeArray.base);
        {
            SmallSmartPtr<CombatPathingRequest> rayCastRequest(spRequest);
            if (!(DAT_1458cd0c8 & 1))
            {
                DAT_1458cd0c8 |= 1;
                FUN_1424a4830(&DAT_1458cd0a8);
                atexit(&DAT_142b51850);
            }
            eResult = FUN_1424a4fd0(&DAT_1458cd0a8, &rayCastRequest, arEdgeArray, &StartLocation, &nodeArray, true);
        }
        FUN_1411e93e0(&nodeArray, &PathNodeArray);
        if (nodeArray.data)
        {
            if (nodeArray.base.size)
            {
                size_t n = nodeArray.base.size;
                BSPathingNode* node = (BSPathingNode*)nodeArray.data;
                do { FUN_1424cae30(node); node = (BSPathingNode*)((char*)node + 0x48); } while (--n);
            }
            FUN_141b114b0((BSTArrayHeapAllocator*)&nodeArray);
            nodeArray.base.size = 0;
        }
        FUN_141b10fc0(&nodeArray.base);
    }
    else
    {
        RequestPath request;
        request.end = arStart;
        {
            CombatPathingRequest* pOld = request.sp.ptr;
            CombatPathingRequest* pNew = spRequest.ptr;
            request.unk0 = 0;
            if (pNew) _InterlockedIncrement(&((RefCounted*)pNew)->refCount);
            request.sp.ptr = pNew;
            if (pOld) releaseRef((RefCounted*)pOld);
        }
        FUN_1411e9230(arEdgeArray, &request.alloc);
        FUN_1411e34f0(this, &request);
    }
    return eResult != 0;
}
}   // namespace f4m_1411e2d20
