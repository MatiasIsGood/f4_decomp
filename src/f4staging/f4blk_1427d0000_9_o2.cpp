// src/f4staging/f4blk_1427d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427d9030
namespace f4m_1427d9030 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1427d9030(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427d9030

// @f4 0x1427d9080
namespace f4m_1427d9080 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGeometryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d9080

// @f4 0x1427d90b0
namespace f4m_1427d90b0 {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSShaderTextureSetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d90b0

// @f4 0x1427d90e0
namespace f4m_1427d90e0 {
struct RefBase_1427d90e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1427d90e0 {
    RefBase_1427d90e0* obj;
};
struct Elem16_1427d90e0 {
    RefBase_1427d90e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1427d90e0 {
    Elem8_1427d90e0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1427d90e0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1427d90e0::FUN_1427d90e0(bool freeMem) {
    Elem8_1427d90e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d90e0

// @f4 0x1427d91b0
namespace f4m_1427d91b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1427d91b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427d91b0

// @f4 0x1427d91f0
namespace f4m_1427d91f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1427d91f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427d91f0

// @f4 0x1427d9260
namespace f4m_1427d9260 {
// Does nothing (an empty override or callback).
void FUN_1427d9260()
{
}
}   // namespace f4m_1427d9260

// @f4 0x1427d9270
namespace f4m_1427d9270 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1427d9270(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1427d9270

// @f4 0x1427d92e0
namespace f4m_1427d92e0 {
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

    TableEntry* FUN_1427d92e0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1427d92e0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1427d92e0

// @f4 0x1427d9340
namespace f4m_1427d9340 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1427d9340
{
    uint64_t key;
    uint64_t value;
    HashEntry_1427d9340* next;
};

struct HashMap_1427d9340
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1427d9340* sentinel;
    uint64_t unk18;
    HashEntry_1427d9340* entries;
};

bool FUN_1427d9340(HashMap_1427d9340* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1427d9340* found = nullptr;
    if (map->entries) {
        HashEntry_1427d9340* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1427d9340

// @f4 0x1427d93e0
namespace f4m_1427d93e0 {
// BSTScatterTableEntry<unsigned___int64, BSTArray<BSGeometry*,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry {
    uint64_t key;
    void* value;
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTArray<BSGeometry*,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* GetNewEntry(UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntryKernel::GetNewEntry(UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entries)
{
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_1427d93e0

// @f4 0x1427d94c0
namespace f4m_1427d94c0 {
// Does nothing (an empty override or callback).
void FUN_1427d94c0()
{
}
}   // namespace f4m_1427d94c0

// @f4 0x1427d94d0
namespace f4m_1427d94d0 {
// Does nothing (an empty override or callback).
void FUN_1427d94d0()
{
}
}   // namespace f4m_1427d94d0

// @f4 0x1427d94e0
namespace f4m_1427d94e0 {
// Returns the pointer it is given (identity).
void* FUN_1427d94e0(void* object)
{
    return object;
}
}   // namespace f4m_1427d94e0

// @f4 0x1427d94f0
namespace f4m_1427d94f0 {
void* FUN_1427d94f0(void* self) {
    return self;
}
}   // namespace f4m_1427d94f0

// @f4 0x1427d9500
namespace f4m_1427d9500 {
void* FUN_1427d9500(void* self) {
    return self;
}
}   // namespace f4m_1427d9500

// @f4 0x1427d9510
namespace f4m_1427d9510 {
void* FUN_1427d9510(void* self) {
    return self;
}
}   // namespace f4m_1427d9510

// @f4 0x1427d9520
namespace f4m_1427d9520 {
extern char DAT_1438c51fc;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427d9520() const;
};

const void* BGSProcedureRangeExecState::FUN_1427d9520() const
{
    return &DAT_1438c51fc;
}
}   // namespace f4m_1427d9520

// @f4 0x1427d9530
namespace f4m_1427d9530 {
extern char DAT_1438c51f8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427d9530() const;
};

const void* BGSProcedureRangeExecState::FUN_1427d9530() const
{
    return &DAT_1438c51f8;
}
}   // namespace f4m_1427d9530

// @f4 0x1427d9540
namespace f4m_1427d9540 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427d9540(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9540

// @f4 0x1427d9550
namespace f4m_1427d9550 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427d9550(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9550

// @f4 0x1427d9560
namespace f4m_1427d9560 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427d9560(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9560

// @f4 0x1427d9570
namespace f4m_1427d9570 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427d9570(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9570

// @f4 0x1427d9580
namespace f4m_1427d9580 {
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
void FUN_1427d96f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1427d9580(ScatterTable* table)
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
			FUN_1427d96f0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1427d9580

// @f4 0x1427d96f0
namespace f4m_1427d96f0 {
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

extern ScatterEntry* FUN_1427d93e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1427d96f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1427d93e0(table, entries);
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
}   // namespace f4m_1427d96f0

// @f4 0x1427d9840
namespace f4m_1427d9840 {
struct HashMap_1427d9840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427d7aa0(HashMap_1427d9840* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427d9580(HashMap_1427d9840* map);

void FUN_1427d9840(HashMap_1427d9840* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427d7aa0(map, map->entries, keyHash, key, value, &result))
        FUN_1427d9580(map);
}
}   // namespace f4m_1427d9840

// @f4 0x1427d98d0
namespace f4m_1427d98d0 {
uint64_t FUN_1427bc3e0(uint64_t, uint32_t, bool);

uint64_t FUN_1427d98d0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = arg2;
    const uint64_t callResult1 = FUN_1427bc3e0(arg1, 0x3e, arg2 == 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0x7fffffff;
    return callResult1;
}
}   // namespace f4m_1427d98d0

// @f4 0x1427d9950
namespace f4m_1427d9950 {
extern "C" void* DAT_143086cb0;
extern "C" void* DAT_143086cc0;
void* FUN_141b3d6c0(uint64_t size);
void FUN_14284c680(void* self);
void FUN_14048e8b0(void* self);
void FUN_1427d9ab0(void* self);

template <typename T>
struct NiRect {
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;

    NiRect()
        : m_left(0)
        , m_right(0)
        , m_top(0)
        , m_bottom(0)
    {
    }
};

struct NiTArray {
    void* vftable;
    void* m_pBase;
    uint32_t m_usMaxSize;
    uint32_t m_usGrowBy;

    NiTArray()
    {
        vftable = &DAT_143086cb0;
        m_usMaxSize = 0xe8;
        m_usGrowBy = 0x10000;
        m_pBase = FUN_141b3d6c0(0x740);
    }
};

struct NiTPrimitiveArray : NiTArray {
    NiTPrimitiveArray()
    {
        vftable = &DAT_143086cc0;
    }
};

template <typename T>
struct NiPointer {
    T* m_pObject;

    NiPointer()
        : m_pObject(0)
    {
    }
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;

    NiColorA()
        : r(0.0f)
        , g(0.0f)
        , b(0.0f)
        , a(0.0f)
    {
    }
};

struct ImageSpaceData {
    uint8_t data[0xb0];

    ImageSpaceData()
    {
        FUN_14284c680(this);
    }
};

struct ImageSpaceLUTData {
    uint8_t data[0x70];

    ImageSpaceLUTData()
    {
        FUN_14048e8b0(this);
    }
};

class ImageSpaceManager {
public:
    NiRect<int32_t> ScissorRect;
    NiTPrimitiveArray pEffectList;
    NiPointer<void> spScreenTriShape;
    NiPointer<void> spScreenTriShapeColors;
    NiPointer<void> spDynamicScreenTriShape;
    NiPointer<void> spPartialScreenTriShape;
    bool bEnablePartialRender;
    int32_t iMainTarget;
    NiColorA kRefractionTint;
    const void* pBaseData;
    const void* pOverRideBaseData;
    const void* pUnderwaterBaseData;
    void* pConsoleBaseData;
    ImageSpaceData kCurrentEOFData;
    ImageSpaceLUTData LUTData;
    ImageSpaceLUTData* pOverrideLUTData;
    float MotionBlurIntensity;
    float MotionBlurMaxBlur;
    uint32_t ForceNoBokehDepthOfField;
    bool bIsReady;
    bool bSaveTarget;
    bool UseBokehDepthOfField;

    ImageSpaceManager();
};

ImageSpaceManager::ImageSpaceManager()
    : ScissorRect()
    , pEffectList()
    , spScreenTriShape()
    , spScreenTriShapeColors()
    , spDynamicScreenTriShape()
    , spPartialScreenTriShape()
    , bEnablePartialRender(false)
    , kRefractionTint()
    , pOverRideBaseData(0)
    , pUnderwaterBaseData(0)
    , pConsoleBaseData(0)
    , kCurrentEOFData()
    , LUTData()
    , pOverrideLUTData(0)
    , ForceNoBokehDepthOfField(0)
    , bIsReady(false)
    , bSaveTarget(false)
    , UseBokehDepthOfField(false)
{
    FUN_1427d9ab0(this);
}
}   // namespace f4m_1427d9950

// @f4 0x1427d9a10
namespace f4m_1427d9a10 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

void NiFree(void* memory) throw();

class NiRefObject_1427d9a10
{
public:
    virtual ~NiRefObject_1427d9a10() throw() {}
    virtual void DeleteThis() throw() {}
    volatile long refCount;   // 0x08
};

template <class T>
class NiPointer_1427d9a10
{
public:
    ~NiPointer_1427d9a10() throw()
    {
        T* p = pointer;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    T* pointer;
};

class ImageSpaceEffect;

template <class T> class NiTMallocInterface {
public:
    static void Destroy(T* values) throw() { NiFree(values); }
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray() throw() { Allocator::Destroy(data); }
    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

class Member_FUN_14048eb00
{
public:
    ~Member_FUN_14048eb00() throw();
    char pad[8];
};

struct ImageSpaceEffectOwner_1427d9a10;
void FUN_1427d9c70(ImageSpaceEffectOwner_1427d9a10* owner) throw();

struct ImageSpaceEffectOwner_1427d9a10
{
    ~ImageSpaceEffectOwner_1427d9a10() throw();
    

    char pad00[0x10];
    NiTArray<ImageSpaceEffect*, NiTMallocInterface<ImageSpaceEffect*> > effects;  // 0x10
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr28;    // 0x28
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr30;    // 0x30
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr38;    // 0x38
    NiPointer_1427d9a10<NiRefObject_1427d9a10> ptr40;    // 0x40
    char pad48[0x130 - 0x48];
    Member_FUN_14048eb00 tail;                           // 0x130
};

ImageSpaceEffectOwner_1427d9a10::~ImageSpaceEffectOwner_1427d9a10() throw()
{
    FUN_1427d9c70(this);
}
}   // namespace f4m_1427d9a10

// @f4 0x1427d9c70
namespace f4m_1427d9c70 {
extern "C" void FUN_1427e1280(void* self);
extern "C" void FUN_1427e1360(void* self);
extern "C" void FUN_14282c2f0(void* self);
extern "C" void FUN_1428d65d0();
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_146733340;

struct Cls_1427d9c70 {
    uint8_t unk00[0x78];
    void* unk78;
    uint8_t unk80[0x134];
    uint8_t unk1b4;
};

extern "C" void FUN_1427d9c70(Cls_1427d9c70* self)
{
    if (self->unk1b4 == 0) {
        return;
    }
    FUN_1427e1280(self);
    FUN_1427e1360(self);
    FUN_14282c2f0(&DAT_146733340);
    FUN_1428d65d0();
    self->unk1b4 = 0;
    void* ptr = self->unk78;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1427d9c70

// @f4 0x1427d9cf0
namespace f4m_1427d9cf0 {
struct SlotTable
{
    uint8_t unknown000[0x18];
    void** slots;
    uint8_t unknown020[2];
    uint16_t usedCount;
    uint16_t occupied;
};

void FUN_1427d9cf0(SlotTable* table, uint32_t index, void* value)
{
    if (index >= table->usedCount)
    {
        table->usedCount = (uint16_t)(index + 1);
        if (value)
            ++table->occupied;
    }
    else
    {
        if (value)
        {
            if (table->slots[index] == NULL)
                ++table->occupied;
        }
        else
        {
            if (table->slots[index] != NULL)
                table->occupied = (uint16_t)(table->occupied + 0xFFFF);
        }
    }
    table->slots[index] = value;
}
}   // namespace f4m_1427d9cf0

// @f4 0x1427d9d60
namespace f4m_1427d9d60 {
class FUN_1427d9d60_Item
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual bool Check(); // 0x40
};

// Reasoned: the check of item i (array at 0x18), false for an empty slot.
struct FUN_1427d9d60_List
{
    bool FUN_1427d9d60(uint32_t index);

    uint8_t               unk00[0x18];
    FUN_1427d9d60_Item** items; // 0x18
};

bool FUN_1427d9d60_List::FUN_1427d9d60(uint32_t index)
{
    if (FUN_1427d9d60_Item* item = items[index])
        return item->Check();
    return false;
}
}   // namespace f4m_1427d9d60

// @f4 0x1427d9d80
namespace f4m_1427d9d80 {
struct FUN_1427d9d80_Object;

struct FUN_1427d9d80_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void (*unk18)(FUN_1427d9d80_Object* self, FUN_1427d9d80_Object* obj, uint32_t flags);
};

struct FUN_1427d9d80_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FUN_1427d9d80_Object** unk18;
};

extern "C" void FUN_1427d9d80(FUN_1427d9d80_Object* self)
{
    for (int64_t offset = 0; offset < 0x240; offset += 8) {
        FUN_1427d9d80_Object* obj = *reinterpret_cast<FUN_1427d9d80_Object**>(
            reinterpret_cast<uint8_t*>(self->unk18) + offset);
        if (obj != nullptr) {
            FUN_1427d9d80_VTable* vtable = *reinterpret_cast<FUN_1427d9d80_VTable**>(obj);
            vtable->unk18(obj, self, 0);
        }
    }
}
}   // namespace f4m_1427d9d80

// @f4 0x1427d9dd0
namespace f4m_1427d9dd0 {
class PrimaryPart {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void Reset(bool keep);

    uint8_t unk08[0x110];
};

class ResetInterface {
public:
    virtual void v00();
};

class Resettable : public PrimaryPart, public ResetInterface {
};

struct ResetContainer {
    uint8_t unk00[0x78];
    ResetInterface* second;
    uint64_t unk80;
    ResetInterface* first;
    uint8_t unk90[0x1b0];
    ResetInterface* items[0xa0];
};

struct ResetOwner {
    void FUN_1427d9dd0();

    uint8_t unk00[0x18];
    ResetContainer* container;
};

// Resets every element, then the two fixed ones.
void ResetOwner::FUN_1427d9dd0() {
    for (uint32_t i = 0; i < 0xa0; ++i) {
        ResetInterface* item = container->items[i];
        if (item) {
            static_cast<Resettable*>(item)->Reset(false);
        }
    }
    static_cast<Resettable*>(container->first)->Reset(false);
    static_cast<Resettable*>(container->second)->Reset(false);
}
}   // namespace f4m_1427d9dd0
