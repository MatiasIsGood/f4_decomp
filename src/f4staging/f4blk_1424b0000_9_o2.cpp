// src/f4staging/f4blk_1424b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1424b9090
namespace f4m_1424b9090 {
struct DisabledLinkArray1424b9090;

class BSNavmesh
{
public:
    struct DisabledLink
    {
        unsigned short TriIndexA;
        unsigned short TriIndexB;
        int EdgeIndexA;
        int EdgeIndexB;
    };

    struct LinkArray
    {
        DisabledLink* data;
        unsigned int capacity;
        unsigned int pad0c;
        unsigned int size;
        unsigned int pad14;
        const DisabledLink* begin() const { return !size ? 0 : data; }
        const DisabledLink* end() const { return !size ? 0 : data + size; }
    };

protected:
    bool TryGetDisabledLinkForEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short& arOUTAdjTriIndex, int& arOUTAdjEdgeIndex) const;
public:

    char pad000[0x1c8];
    LinkArray DisabledLinksA;
};

// src: PC_PDB_2019 0x1424b9090
bool BSNavmesh::TryGetDisabledLinkForEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short& arOUTAdjTriIndex, int& arOUTAdjEdgeIndex) const
{
    bool bFound = false;
    const DisabledLink* pLink = DisabledLinksA.begin();
    const DisabledLink* const pEnd = DisabledLinksA.end();
    for (; pLink != pEnd; ++pLink)
    {
        if (pLink->TriIndexA == aTriIndex && pLink->EdgeIndexA == aEdgeIndex)
        {
            arOUTAdjTriIndex = pLink->TriIndexB;
            arOUTAdjEdgeIndex = pLink->EdgeIndexB;
            bFound = true;
        }
        else if (pLink->TriIndexB == aTriIndex && pLink->EdgeIndexB == aEdgeIndex)
        {
            arOUTAdjTriIndex = pLink->TriIndexA;
            arOUTAdjEdgeIndex = pLink->EdgeIndexA;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_1424b9090

// @f4 0x1424b9180
namespace f4m_1424b9180 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void FUN_141b0f2e0(void* manager, void* memory, bool aligned) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class PointerArray_1424b9180 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~PointerArray_1424b9180() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

int FUN_1424b9180(void* a, void* b, PointerArray_1424b9180* array)
{
    delete array;
    return 1;
}
}   // namespace f4m_1424b9180

// @f4 0x1424b9200
namespace f4m_1424b9200 {
// FUN_1424b9200: deletes a heap array (its block goes back to its allocator, then the array to the heap) and returns
// 1. The first argument is not used. The array uses include/ BSTArray.h; its base destructors (0x141b10fc0,
// 0x141b11250 in BSTArray.h's list) are called as placeholders; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int FUN_1424b9200(void* context, HeapArray* array)
{
    delete array;
    return 1;
}
}   // namespace f4m_1424b9200

// @f4 0x1424b9390
namespace f4m_1424b9390 {
void FUN_1424b7f90(void* object, void* context, bool flag);

int FUN_1424b9390(void** object, void* context)
{
    FUN_1424b7f90(*object, context, true);
    return 1;
}
}   // namespace f4m_1424b9390

// @f4 0x1424b9480
namespace f4m_1424b9480 {
extern "C" bool FUN_1424bea40(void* self, void* other);

extern "C" int FUN_1424b9480(void* self, void* other)
{
    void* rbx = other;
    void* rdi = self;
    if (FUN_1424bea40(rdi, rbx)) {
        return 1;
    }
    bool result = FUN_1424bea40(rbx, rdi);
    return result ? -1 : 0;
}
}   // namespace f4m_1424b9480

// @f4 0x1424b94f0
namespace f4m_1424b94f0 {
uint64_t FUN_14255b1a0(uint64_t, uint64_t, uint64_t, uint8_t, uint8_t);

uint32_t FUN_1424b94f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14255b1a0(value2, value1, arg2, 1, 1);
    return 1;
}
}   // namespace f4m_1424b94f0

// @f4 0x1424b9530
namespace f4m_1424b9530 {
// <lambda_aaba3fac521916d0e852aea3035b1b5c>::operator() (inserts a remapped key into a ushort->ushort hash map)
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed); }

struct ScatterEntry_1424b9530;
struct NoOpPreviousValueFunctor_1424b9530 {};

class UShortMap_1424b9530
{
public:
    // BSTScatterTableKernel<...unsigned short,unsigned short...>::SetAt<NoOpPreviousValueFunctor>
    bool FUN_1407447f0(ScatterEntry_1424b9530* apEntries, unsigned int auiHash, const unsigned short& arKey, const unsigned short& arValue, NoOpPreviousValueFunctor_1424b9530& arFunctor);
    void FUN_140747b60(); // BSTScatterTableBase<...>::Rehash
    void Insert(unsigned short arKey, const unsigned short& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        unsigned int uiHash = uiCRC;
        NoOpPreviousValueFunctor_1424b9530 kFunctor;
        while (!FUN_1407447f0(pEntries, uiHash, arKey, arValue, kFunctor))
            FUN_140747b60();
    }
    char pad00[0x20];
    ScatterEntry_1424b9530* pEntries; // +0x20
};

class Owner_1424b9530
{
public:
    char pad[0xa8];
    UShortMap_1424b9530 kMap; // +0xa8
};

struct Lambda_1424b9530
{
    int FUN_1424b9530(unsigned short ausFrom, unsigned short ausTo) const;
    Owner_1424b9530* pThis;
};

int Lambda_1424b9530::FUN_1424b9530(unsigned short ausFrom, unsigned short ausTo) const
{
    unsigned short usKey = (unsigned short)(((ausFrom & 0xFFFE) * 2) | (ausFrom & 1));
    pThis->kMap.Insert(usKey, ausTo);
    return 1;
}
}   // namespace f4m_1424b9530

// @f4 0x1424b95f0
namespace f4m_1424b95f0 {
void FUN_14255b0f0(uint64_t, uint64_t);

void FUN_1424b95f0(uint64_t argument1,int64_t *argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(uint32_t *)(argument2 + 2) != 0) {
    value2 = (uint64_t)*(uint32_t *)(argument2 + 2);
    value1 = 0;
    do {
      FUN_14255b0f0((uint64_t)(*argument2 + value1),(uint64_t)(argument1));
      value1 = value1 + 0xc;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_1424b95f0

// @f4 0x1424b9660
namespace f4m_1424b9660 {
void FUN_142510120(uint64_t, uint64_t);

void FUN_1424b9660(uint64_t argument1,int64_t *argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(uint32_t *)(argument2 + 2) != 0) {
    value2 = (uint64_t)*(uint32_t *)(argument2 + 2);
    value1 = 0;
    do {
      FUN_142510120((uint64_t)(*argument2 + value1),(uint64_t)(argument1));
      value1 = value1 + 0x10;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_1424b9660

// @f4 0x1424b96f0
namespace f4m_1424b96f0 {
extern uint8_t DAT_142c49db8;

struct ScrapAllocator_1424b96f0
{
    uint64_t unk00;                          
    BSTArrayHeapAllocator heap;              
    BSTArrayBase ids;                        
};

struct Lambda_1424b96f0
{
    uint16_t* matchValue;                    
    ScrapAllocator_1424b96f0* allocator;     
};

struct TriangleArray_1424b96f0
{
    BSTArrayHeapAllocator heap;              
    BSTArrayBase items;                      
};

struct Functor_1424b96f0
{
    const void* vtable;                        
    ScrapAllocator_1424b96f0* allocator;       

    Functor_1424b96f0(ScrapAllocator_1424b96f0* a) : vtable(&DAT_142c49db8), allocator(a) {}
};

int FUN_1424b96f0(Lambda_1424b96f0* closure, uint32_t precutId, TriangleArray_1424b96f0* tris)
{
    uint16_t* match = closure->matchValue;
    uint32_t index = 0;
    uint32_t count;
    uint32_t found = UINT32_MAX;
    uint32_t id = precutId;
    for (count = (&tris->items.size)[0]; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (static_cast<uint16_t*>(tris->heap.data)[index] == *match)
            found = index;
    }
    if (found == UINT32_MAX)
        return 1;

    if (count == 1)
    {
        ScrapAllocator_1424b96f0* allocator = closure->allocator;
        uint32_t newIndex = allocator->ids.AddUninitialized(
            (BSTArrayBase::IAllocatorFunctor&)Functor_1424b96f0(allocator),
            (&allocator->heap.capacity)[0],
            sizeof(uint32_t));
        if (newIndex == UINT32_MAX)
            return 1;
        uint32_t* slot = static_cast<uint32_t*>(allocator->heap.data) + newIndex;
        if (slot == nullptr)
            return 1;
        *slot = id;
        return 1;
    }
    else
    {
        uint32_t remaining = count - found - 1;
        uint32_t moveCount = 1 > remaining ? remaining : 1;
        tris->items.MoveItems(tris->heap.data, found, count - moveCount, moveCount, sizeof(uint16_t));
        --tris->items.size;
    }
    return 1;
}
}   // namespace f4m_1424b96f0

// @f4 0x1424b9830
namespace f4m_1424b9830 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424b9830Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray of precut ids.
class Unknown1424b9830Ids : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& id)
    {
        Unknown1424b9830Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(pBuffer) + index) uint32_t(id);
        }
    }
};

// A BSTArray of navmesh triangle indices on the heap allocator.
class Unknown1424b9830Tris : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint16_t& operator[](uint32_t index) const { return static_cast<uint16_t*>(data)[index]; }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(uint16_t));
        --size;
    }
};

// What a visit returns: whether to go on.
enum Unknown1424b9830Result {
    kUnknown1424b9830Stop = 0,
    kUnknown1424b9830Continue = 1
};

// The captures of a lambda that collects the precut ids whose triangles fall in a range.
// src: PC_PDB_2019 0x1424b9830 (a lambda in BSNavmesh.cpp)
class Unknown1424b9830 {
public:
    Unknown1424b9830Result FUN_1424b9830(uint32_t aPrecutID, Unknown1424b9830Tris* apTrisA) const;

    const uint16_t* pMinTri;
    const uint16_t* pMaxTri;
    Unknown1424b9830Ids* pIdsA;
};

// Drops each triangle in the range from the list; a precut whose last triangle is in it is collected.
Unknown1424b9830Result Unknown1424b9830::FUN_1424b9830(uint32_t aPrecutID, Unknown1424b9830Tris* apTrisA) const
{
    for (uint32_t i = 0; i < apTrisA->size; ++i) {
        uint16_t tri = (*apTrisA)[i];
        if (tri >= *pMinTri && tri <= *pMaxTri) {
            if (apTrisA->size == 1) {
                pIdsA->Add(aPrecutID);
            } else {
                apTrisA->RemoveFast(i);
                --i;
            }
        }
    }
    return kUnknown1424b9830Continue;
}
}   // namespace f4m_1424b9830

// @f4 0x1424b9a80
namespace f4m_1424b9a80 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int FUN_1424b9a80(Object* apThis, unsigned short auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned short)((unsigned short)auiArg1);
	}
	}
	return r0;
}
}   // namespace f4m_1424b9a80

// @f4 0x1424b9ae0
namespace f4m_1424b9ae0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1424b9ae0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1424b9ae0

// @f4 0x1424b9b50
namespace f4m_1424b9b50 {
struct ShortArray_FUN_1424b9b50 : BSTArrayHeapAllocator, BSTArrayBase
{
	uint32_t FUN_1424b9b50(const uint16_t* value);
};

uint32_t ShortArray_FUN_1424b9b50::FUN_1424b9b50(const uint16_t* value)
{
	uint32_t index = 0xFFFFFFFF;
	for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
	{
		if (static_cast<uint16_t*>(data)[i] == *value)
			index = i;
	}
	uint32_t result = index;
	if (index == 0xFFFFFFFF)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
		result = AddUninitialized(functor, capacity, sizeof(uint16_t));
		if (result != 0xFFFFFFFF)
		{
			uint16_t* slot = &static_cast<uint16_t*>(data)[result];
			if (slot)
				*slot = *value;
		}
	}
	return result;
}
}   // namespace f4m_1424b9b50

// @f4 0x1424b9c00
namespace f4m_1424b9c00 {
void FUN_1407460b0(void*, void*);
uint32_t FUN_1424ba430();

void FUN_1424b9c00(void* object, void* object2)
{
    if (FUN_1424ba430() == -1) {
        FUN_1407460b0(object, object2);
    }
}
}   // namespace f4m_1424b9c00

// @f4 0x1424b9c30
namespace f4m_1424b9c30 {
// The same machine code as AllocateSufficient<BGSHeadPart*,BSScrapArrayAllocator>(BSTArray<BGSHeadPart*,BSScrapArrayAllocator>&,uint) (0x140691190); the declarations below are named after that copy's types.

struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void FUN_1424b9c30(BGSHeadPartPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace f4m_1424b9c30

// @f4 0x1424b9c70
namespace f4m_1424b9c70 {
extern void FUN_1424b9cd0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1424b9c70(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1424b9cd0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x18);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1424b9c70

// @f4 0x1424b9cd0
namespace f4m_1424b9cd0 {
struct NodeBlock
{
    void* owner;
    void* firstKey;
    void* lastKey;
    NodeBlock* children[11];
    uint32_t count;
};

struct NodePool
{
    void* allocator;
    uint32_t blockCount;
    uint32_t nodeCapacity;
    uint32_t activeBlocks;
    NodeBlock* freeList;
};

struct TreeContext;
void FUN_141b138c0(NodePool* pool, NodeBlock* block);

void FUN_1424b9cd0(NodePool* pool, NodeBlock*& root, TreeContext* context, bool releaseStorage)
{
    NodeBlock* block = root;
    if (block)
    {
        uint32_t remaining = block->count;
        if (remaining)
        {
            NodeBlock** child = block->children;
            do
            {
                FUN_1424b9cd0(pool, *child, context, releaseStorage);
                ++child;
            } while (--remaining);
            FUN_1424b9cd0(pool, *child, context, releaseStorage);
        }

        if (releaseStorage)
        {
            FUN_141b138c0(pool, block);
            pool->nodeCapacity -= 10;
        }
        else
        {
            block->children[0] = pool->freeList;
            block->count = 0;
            pool->freeList = block;
        }
    }
    root = 0;
}
}   // namespace f4m_1424b9cd0

// @f4 0x1424b9dd0
namespace f4m_1424b9dd0 {
struct ScatterTableEntry1424b9dd0
{
    uint16_t key;
    ScatterTableEntry1424b9dd0* next;
};

struct ScatterTable1424b9dd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424b9dd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1424b9dd0(ScatterTable1424b9dd0* table, ScatterTableEntry1424b9dd0* entries, uint32_t hash, const uint16_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424b9dd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424b9dd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424b9dd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1424b9dd0

// @f4 0x1424b9e90
namespace f4m_1424b9e90 {
struct ScatterTableEntry1424b9e90
{
    uint16_t key;
    ScatterTableEntry1424b9e90* next;
};

struct ScatterTable1424b9e90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424b9e90* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1424b9e90(ScatterTable1424b9e90* table, ScatterTableEntry1424b9e90* entries, uint32_t hash, const uint16_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424b9e90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424b9e90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424b9e90* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1424b9e90

// @f4 0x1424b9f50
namespace f4m_1424b9f50 {
struct ScatterTableEntry1424b9f50
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1424b9f50* next;
};

struct ScatterTable1424b9f50
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424b9f50* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1424b9f50(ScatterTable1424b9f50* table, ScatterTableEntry1424b9f50* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424b9f50* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424b9f50* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424b9f50* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1424b9f50
