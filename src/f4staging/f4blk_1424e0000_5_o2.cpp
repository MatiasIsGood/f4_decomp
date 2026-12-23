// src/f4staging/f4blk_1424e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1424e5010
namespace f4m_1424e5010 {
struct Array_1424e5010 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_1424e55a0(Array_1424e5010* array, uint32_t start, uint32_t count);  // destroys items

// Clears the array: destroys every item (FUN_1424e55a0), frees the block when asked and sets the size to 0.
void FUN_1424e5010(Array_1424e5010* array, bool release)
{
    if (array->data) {
        FUN_1424e55a0(array, 0, array->size);
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1424e5010

// @f4 0x1424e5050
namespace f4m_1424e5050 {
struct Array_1424e5050 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_1424e5690(Array_1424e5050* array, uint32_t start, uint32_t count);  // destroys items

// Empties the array: destroys its items (FUN_1424e5690), frees its block when asked and resets the size.
void FUN_1424e5050(Array_1424e5050* array, bool release)
{
    if (array->data) {
        FUN_1424e5690(array, 0, array->size);
        if (release) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1424e5050

// @f4 0x1424e5090
namespace f4m_1424e5090 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_1424e5090(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1424e5090

// @f4 0x1424e50c0
namespace f4m_1424e50c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424e50c0(bool enable);
};

void NiCamera::FUN_1424e50c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424e50c0

// @f4 0x1424e5100
namespace f4m_1424e5100 {
extern "C" void FUN_141b138c0(void* q, void* page);
struct RefObj_1424e5100 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
};
struct SmartPtr_1424e5100 {
    RefObj_1424e5100* ptr;
    ~SmartPtr_1424e5100() {
        RefObj_1424e5100* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->ReleaseThis(1);
    }
};
struct Page_1424e5100 { SmartPtr_1424e5100 items[32]; Page_1424e5100* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue_1424e5100 {
    uint64_t unk00; Page_1424e5100* head; Page_1424e5100** tailNext; Page_1424e5100* tail;
    Page_1424e5100* freeList; SmartPtr_1424e5100* headPtr; SmartPtr_1424e5100* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_1424e5100* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { FUN_141b138c0(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};
void ChunkQueue_1424e5100::Clear(bool freePages) {
    while (count != 0) { curItem->~SmartPtr_1424e5100(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_1424e5100* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_1424e5100

// @f4 0x1424e5260
namespace f4m_1424e5260 {
extern "C" void FUN_1424e62d0(void* self, uint8_t flag);

struct Cls_1424e5260 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

struct RefCounted_1424e5260 {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void FUN_1424e5260(Cls_1424e5260* self, uint8_t flag)
{
    RefCounted_1424e5260* p = *reinterpret_cast<RefCounted_1424e5260**>(self->unk30);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(RefCounted_1424e5260*, int)>(p->vtable[0])(p, 1);
        }
    }
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 8;
    if (self->unk30 >= limit) {
        FUN_1424e62d0(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_1424e5260

// @f4 0x1424e52c0
namespace f4m_1424e52c0 {
extern "C" void FUN_1424e5bd0(void* self, void* a);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_1424e52c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node_1424e52c0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" uint32_t FUN_1424e52c0(Cls_1424e52c0* self, uint8_t flag)
{
    Node_1424e52c0* node = static_cast<Node_1424e52c0*>(self->unk20);
    if (node != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    FUN_1424e5bd0(node, reinterpret_cast<uint8_t*>(node) + 2);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_1424e52c0*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_1424e52c0

// @f4 0x1424e5380
namespace f4m_1424e5380 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator&) throw();
extern void FUN_141b10d00(uint32_t*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        FUN_141b10fd0(*this);
        FUN_141b10d00(&size);
    }
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

struct __declspec(align(16)) NiMatrix3 { float rows[3][4]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class NavMesh;
class BSNavmeshObstacleData;
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        NiPointer<NavMesh> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};
typedef BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationArray;

template<>
// src: PC_PDB_2019 0x1424e5380
void OperationArray::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    DynamicNavmesh::OperationRecord* next = static_cast<DynamicNavmesh::OperationRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) DynamicNavmesh::OperationRecord;
}
}   // namespace f4m_1424e5380

// @f4 0x1424e5510
namespace f4m_1424e5510 {
class ReferencedObject {
public:
    virtual ~ReferencedObject() throw();
    long refCount;
};

class ReferencedNavmesh {
public:
    virtual ~ReferencedNavmesh() throw();
    unsigned char navmeshState[0x28];
    long refCount;
};

template<class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
private:
    T* ptr;
};

struct DynamicNavmesh {
    struct BuildThread {
        struct InjectedNavmeshRecord {
            unsigned char recordState[8];
            BSTSmartPointer<ReferencedObject> firstReference;
            unsigned char injectionState[8];
            BSTSmartPointer<ReferencedNavmesh> secondReference;
        };
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1424e5510
void BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    DynamicNavmesh::BuildThread::InjectedNavmeshRecord* next = static_cast<DynamicNavmesh::BuildThread::InjectedNavmeshRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InjectedNavmeshRecord();
}
}   // namespace f4m_1424e5510

// @f4 0x1424e5880
namespace f4m_1424e5880 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);

bool FUN_1424e5880(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace f4m_1424e5880

// @f4 0x1424e59d0
namespace f4m_1424e59d0 {
struct HashEntry_1424e59d0
{
    uint64_t value;     // 00
    HashEntry_1424e59d0* next;    // 08
};

struct HashTable_1424e59d0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1424e59d0* FUN_1424e59d0(HashTable_1424e59d0* table, HashEntry_1424e59d0* entries)
{
    HashEntry_1424e59d0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1424e59d0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1424e59d0

// @f4 0x1424e5a20
namespace f4m_1424e5a20 {
__int64 FUN_1424e5a20(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e5a20

// @f4 0x1424e5a30
namespace f4m_1424e5a30 {
__int64 FUN_1424e5a30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e5a30

// @f4 0x1424e5a40
namespace f4m_1424e5a40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1424e5a40(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1424e5a40

// @f4 0x1424e5a50
namespace f4m_1424e5a50 {
extern "C" uint64_t FUN_1424e5a50(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424e5a50

// @f4 0x1424e5a70
namespace f4m_1424e5a70 {
extern "C" uint64_t FUN_1424e5a70(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424e5a70

// @f4 0x1424e5a90
namespace f4m_1424e5a90 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1424e5a90(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1424e5a90

// @f4 0x1424e5aa0
namespace f4m_1424e5aa0 {
// src: modding community (BSTArray allocator functor / IAllocatorFunctor helper)
bool FUN_141b10d50(void* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: modding community (BSTArray stores its heap allocator ahead of the array base)
struct BSTArrayWithHeapAllocator : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

void FUN_1424e5aa0(BSTArrayWithHeapAllocator* array, uint32_t count) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10d50(&array->base, allocator, count, 8);
}
}   // namespace f4m_1424e5aa0

// @f4 0x1424e5b40
namespace f4m_1424e5b40 {
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecord;  // DynamicNavmesh::BuildThread::NavmeshReplacementRecord

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(DynamicNavmesh::BuildThread::NavmeshReplacementRecord) */);
}
}   // namespace f4m_1424e5b40

// @f4 0x1424e5b70
namespace f4m_1424e5b70 {
struct DynamicNavmesh_OperationRecord;  // DynamicNavmesh::OperationRecord

// BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_OperationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void DynamicNavmesh_OperationRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 192  /* sizeof(DynamicNavmesh::OperationRecord) */);
}
}   // namespace f4m_1424e5b70

// @f4 0x1424e5ba0
namespace f4m_1424e5ba0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38_1424e5ba0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}
}   // namespace f4m_1424e5ba0

// @f4 0x1424e5bd0
namespace f4m_1424e5bd0 {
// Does nothing (an empty override or callback).
void FUN_1424e5bd0()
{
}
}   // namespace f4m_1424e5bd0

// @f4 0x1424e5be0
namespace f4m_1424e5be0 {
void* FUN_1424e5be0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1424e5be0

// @f4 0x1424e5bf0
namespace f4m_1424e5bf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_1424e5bf0(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_1424e5bf0

// @f4 0x1424e5c00
namespace f4m_1424e5c00 {
struct Record_1424e5c00
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1424e5c00(const Record_1424e5c00* record)
{
    return record->unk08;
}
}   // namespace f4m_1424e5c00

// @f4 0x1424e5c10
namespace f4m_1424e5c10 {
struct Object_1424e5c10
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1424e5c10(const Object_1424e5c10* object)
{
    return object->value;
}
}   // namespace f4m_1424e5c10

// @f4 0x1424e5c20
namespace f4m_1424e5c20 {
class NiAVObject {
public:
    bool FUN_1424e5c20();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1424e5c20()
{
    return flags == 0;
}
}   // namespace f4m_1424e5c20

// @f4 0x1424e5c30
namespace f4m_1424e5c30 {
bool FUN_1424e5c30(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x2a8) == 0x3u;
}
}   // namespace f4m_1424e5c30

// @f4 0x1424e5c40
namespace f4m_1424e5c40 {
extern char DAT_1438a3fb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1424e5c40() const;
};

const void* BGSProcedureRangeExecState::FUN_1424e5c40() const
{
    return &DAT_1438a3fb0;
}
}   // namespace f4m_1424e5c40

// @f4 0x1424e5c50
namespace f4m_1424e5c50 {
class ScrapHeap;

struct ShortKeyScatterBucket1424e5c50 {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket1424e5c50* next;
};

struct ShortKeyScrapScatterTable1424e5c50 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket1424e5c50* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket1424e5c50* buckets;
};

void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, size_t alignment);
void FUN_141b14580(ScrapHeap* heap, void* storage);
void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);
void FUN_1424e63e0(ShortKeyScrapScatterTable1424e5c50* table, ShortKeyScatterBucket1424e5c50* buckets,
                   uint32_t hash, const ShortKeyScatterBucket1424e5c50* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable_1424e5c50(ShortKeyScrapScatterTable1424e5c50* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket1424e5c50* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket1424e5c50* buckets = static_cast<ShortKeyScatterBucket1424e5c50*>(
        FUN_141b13f70(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket1424e5c50), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket1424e5c50* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1424e63e0(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->heap, oldBuckets);
    }
}
}   // namespace f4m_1424e5c50

// @f4 0x1424e5d20
namespace f4m_1424e5d20 {
class MemoryManager;

struct ReferencedResourceStorag1424e5d20 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1424e3cb0(ReferencedResourceStorag1424e5d20* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1424e5d20(ReferencedResourceStorag1424e5d20* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1424e3cb0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1424e5d20

// @f4 0x1424e5d70
namespace f4m_1424e5d70 {
extern void FUN_1424e55a0(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSize30(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            FUN_1424e55a0(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    FUN_1424e55a0(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0x30);
    entries->size -= count;
}
}   // namespace f4m_1424e5d70

// @f4 0x1424e5e00
namespace f4m_1424e5e00 {
extern void FUN_1424e5690(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSizeC0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            FUN_1424e5690(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    FUN_1424e5690(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0xc0);
    entries->size -= count;
}
}   // namespace f4m_1424e5e00

// @f4 0x1424e5e90
namespace f4m_1424e5e90 {
void FUN_1424e5e90(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x38);
        base->size -= count;
    }
}
}   // namespace f4m_1424e5e90

// @f4 0x1424e5f00
namespace f4m_1424e5f00 {
struct DWordList_1424e5f00 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;                
};

void FUN_1424e5f00(DWordList_1424e5f00* list, uint32_t value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (((uint32_t*)list->allocator.data)[i] == value)
            index = i;
    }

    if (index != ~0u) {
        if (count == 1) {
            if (((uint32_t*)list->allocator.data) != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(((uint32_t*)list->allocator.data), index, index + 1,
                                 count - index - 1, sizeof(uint32_t));
            --list->base.size;
        }
    }
}
}   // namespace f4m_1424e5f00

// @f4 0x1424e5f90
namespace f4m_1424e5f90 {
extern "C" void FUN_1424e5d70(void* self, uint32_t index, uint32_t count);

struct Container_1424e5f90 {
    void* begin;
    void* end;
    uint32_t size;
};

extern "C" void** FUN_1424e5f90(Container_1424e5f90* self, void** result, void** range)
{
    intptr_t diff = reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(range))
                  - reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(self));
    int64_t quotient = diff / 48;
    uint32_t index = static_cast<uint32_t>(quotient);
    FUN_1424e5d70(self, index, 1);
    if (self->size == 0) {
        *result = nullptr;
        return result;
    }
    uint64_t offset = static_cast<uint64_t>(index) * 48;
    *result = reinterpret_cast<uint8_t*>(self->begin) + offset;
    return result;
}
}   // namespace f4m_1424e5f90
