// src/f4staging/f4blk_142840000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x142849070
namespace f4m_142849070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428457b0(void*, int);

void* FUN_142849070(void* apArg1, int apArg2)
{
    FUN_1428457b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142849070

// @f4 0x1428490d0
namespace f4m_1428490d0 {
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(m_pEntry[0], _mm_load_ps(other.m_pEntry[0]));
        _mm_store_ps(m_pEntry[1], _mm_load_ps(other.m_pEntry[1]));
        _mm_store_ps(m_pEntry[2], _mm_load_ps(other.m_pEntry[2]));
    }
};

class __declspec(align(16)) NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    NiTransform(const NiTransform& other)
        : m_Rotate(other.m_Rotate), m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
    NiBound(const NiBound& other)
        : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) { m_iRadiusAsInt = other.m_iRadiusAsInt; }
};

class BSPackedCombinedGeomDataExtra {
public:
    struct __declspec(align(16)) GeomData {
        NiTransform Transform;
        NiBound BoundingObject;
        float LookupScale;
        GeomData(const GeomData& other)
            : Transform(other.Transform), BoundingObject(other.BoundingObject), LookupScale(other.LookupScale) {}
    };
};

class BSTAlignedHeapArrayAllocatorBase {
public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template<unsigned int Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        Allocator* allocator;
        AllocatorFunctor(Allocator* value) : allocator(value) {}
        bool Allocate(unsigned int, unsigned int);
        bool Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
        void Deallocate();
    };
};

template<unsigned int Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    unsigned int Add(const T& aValue);
};

extern const void* const DAT_142c6b140;
unsigned int FUN_141b10d80(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, unsigned int count, unsigned int elemSize);

// src: PC_PDB_2019 0x1428490d0
template<>
unsigned int BSTArray<BSPackedCombinedGeomDataExtra::GeomData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(const BSPackedCombinedGeomDataExtra::GeomData& aValue)
{
    unsigned int uiCapacity = iAllocSize;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(static_cast<BSTAlignedHeapArrayAllocator<16>::Allocator*>(this));
    unsigned int index = AddUninitialized(functor, uiCapacity, sizeof(BSPackedCombinedGeomDataExtra::GeomData));
    if (index != (unsigned int)-1) {
        new (static_cast<BSPackedCombinedGeomDataExtra::GeomData*>(pBuffer) + index) BSPackedCombinedGeomDataExtra::GeomData(aValue);
    }
    return index;
}
}   // namespace f4m_1428490d0

// @f4 0x142849180
namespace f4m_142849180 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_142849180();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_142849180()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace f4m_142849180

// @f4 0x1428491c0
namespace f4m_1428491c0 {
extern void* DAT_142c6b140;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_1428491c0 {
    void* vftable;
    void* allocator;
};

struct Elem_1428491c0 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint32_t m_o8;
    uint32_t m_oc;
};

struct Array_1428491c0 {
    Elem_1428491c0* m_o0;
    uint32_t m_o8;
    uint32_t m_pad;
    uint8_t m_o10;
};

uint32_t FUN_1428491c0(Array_1428491c0* pThis, Elem_1428491c0* pVal) {
    Functor_1428491c0 functor;
    functor.vftable = &DAT_142c6b140;
    functor.allocator = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o10, &functor, pThis->m_o8, 16);
    if (idx != 0xFFFFFFFF) {
        Elem_1428491c0* pElem = pThis->m_o0 + idx;
        if (pElem) {
            pElem->m_o0 = pVal->m_o0;
            pElem->m_o4 = pVal->m_o4;
            pElem->m_o8 = pVal->m_o8;
            pElem->m_oc = pVal->m_oc;
            pElem->m_oc = pVal->m_oc;
        }
    }
    return idx;
}
}   // namespace f4m_1428491c0

// @f4 0x142849250
namespace f4m_142849250 {
class BSScrapArrayAllocator
{
public:
    void* heap;         // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

bool FUN_141b10f40(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t AddN(const T& aValue, uint32_t aiHowMany);
};

// src: PC_PDB_2019 0x142849250
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::AddN(const T& aValue, uint32_t aiHowMany)
{
    uint32_t index = size;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    if (!FUN_141b10f40(this, functor, this->capacity, index + aiHowMany, 1))
        return 0xffffffff;
    T* item = (T*)this->data + size;
    for (uint32_t i = 0; i < aiHowMany; ++i, ++item)
    {
        if (item)
            *item = aValue;
    }
    size += aiHowMany;
    return index;
}

template uint32_t BSTArray<bool, BSScrapArrayAllocator>::AddN(const bool&, uint32_t);
}   // namespace f4m_142849250

// @f4 0x142849300
namespace f4m_142849300 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize60(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
}
}   // namespace f4m_142849300

// @f4 0x142849340
namespace f4m_142849340 {
struct BSPackedCombinedGeomDataExtra_ShapeData;  // BSPackedCombinedGeomDataExtra::ShapeData

// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>
struct BSPackedCombinedGeomDataExtra_ShapeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPackedCombinedGeomDataExtra_ShapeDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSPackedCombinedGeomDataExtra::ShapeData) */);
}
}   // namespace f4m_142849340

// @f4 0x142849380
namespace f4m_142849380 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_142849380

// @f4 0x1428493c0
namespace f4m_1428493c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1428493c0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1428493c0

// @f4 0x142849410
namespace f4m_142849410 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142849410(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142849410

// @f4 0x142849460
namespace f4m_142849460 {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_142849460(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_142849460(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_142849460

// @f4 0x142849550
namespace f4m_142849550 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_142849550(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_142849550

// @f4 0x1428496a0
namespace f4m_1428496a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1428496a0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1428496a0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1428496a0

// @f4 0x142849700
namespace f4m_142849700 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_142849700(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_142849700

// @f4 0x1428497a0
namespace f4m_1428497a0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_1428497a0(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_1428497a0

// @f4 0x142849800
namespace f4m_142849800 {
// BSTScatterTableEntry<BSGraphics::TriShape*, uint>: one slot of the hash table.
struct BSGraphics_TriShapeUintEntry {
    void* key;
    uint32_t value;
    BSGraphics_TriShapeUintEntry* next;
};

// BSTScatterTableKernel for keys BSGraphics::TriShape* and values uint: the counts of a hash table.
struct BSGraphics_TriShapeUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSGraphics_TriShapeUintEntry* GetNewEntry(BSGraphics_TriShapeUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSGraphics_TriShapeUintEntry* BSGraphics_TriShapeUintEntryKernel::GetNewEntry(BSGraphics_TriShapeUintEntry* entries)
{
    BSGraphics_TriShapeUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142849800

// @f4 0x1428498a0
namespace f4m_1428498a0 {
class NiRTTI;
class BSPackedCombinedSharedGeomDataExtra;
extern const NiRTTI DAT_146723188;

// src: RTTI identifies the receiver of FUN_1428498a0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedSharedGeomDataExtra_GetRTTI(const BSPackedCombinedSharedGeomDataExtra*)
{
    return &DAT_146723188;
}
}   // namespace f4m_1428498a0

// @f4 0x1428498b0
namespace f4m_1428498b0 {
struct BSStaticTriShapeDB_CpuBuffer; // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSTScatterTableDefaultHashPolicy // empty policy type
{
	unsigned int Hash(BSStaticTriShapeDB_CpuBuffer* const* aKey) const;
};

unsigned int __fastcall FUN_141b10830(unsigned int* crcOut, unsigned __int64 data, unsigned int flag); // BSCRC32::GenerateCRC

unsigned int BSTScatterTableDefaultHashPolicy::Hash(BSStaticTriShapeDB_CpuBuffer* const* aKey) const
{
	unsigned int aiCRC;
	FUN_141b10830(&aiCRC, (unsigned __int64)*aKey, 0);
	return aiCRC;
}
}   // namespace f4m_1428498b0

// @f4 0x1428498d0
namespace f4m_1428498d0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1428498d0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1428498d0

// @f4 0x142849970
namespace f4m_142849970 {
extern const void* const DAT_142c6b140[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c6b140, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x60);
}
}   // namespace f4m_142849970

// @f4 0x142849a10
namespace f4m_142849a10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_142849e10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142849a10(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_142849e10(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142849a10

// @f4 0x142849b20
namespace f4m_142849b20 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_142849f60(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142849b20(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_142849f60(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142849b20

// @f4 0x142849c40
namespace f4m_142849c40 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void FUN_142849c40(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_142849c40

// @f4 0x142849d30
namespace f4m_142849d30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142849d30(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142849d30(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_142849d30

// @f4 0x142849d70
namespace f4m_142849d70 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6b140[];

uint64_t FUN_142849d70(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6b140);
    const uint64_t callResult1 = FUN_141b10f40((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value1, static_cast<uint32_t>(arg2), 16);
    return callResult1;
}
}   // namespace f4m_142849d70

// @f4 0x142849db0
namespace f4m_142849db0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_142849db0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142849db0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 1);
}
}   // namespace f4m_142849db0

// @f4 0x142849e10
namespace f4m_142849e10 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1428497a0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_142849e10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1428497a0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142849e10

// @f4 0x142849f60
namespace f4m_142849f60 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_142849800(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_142849f60(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_142849800(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142849f60
