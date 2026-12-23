// src/f4staging/f4blk_142900000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14290b440
namespace f4m_14290b440 {
struct StandInContext {
    uint8_t pad0[8];
    uint8_t allocator[0x2c];
    uint32_t status;
};

struct StandInSlot {
    int32_t key;
    int32_t value;
};

struct StandInTable {
    void* allocator;
    uint32_t* bits;
    uint32_t* bitsHalf;
    int32_t count;
    int32_t used;
    uint8_t pad[0x1f60 - 0x20];
    StandInSlot slots[2000];
};

uint32_t* FUN_1429034c0(void* allocator, size_t size, size_t align);

// src: reasoned
StandInTable* FUN_14290b440(StandInTable* self, StandInContext* ctx, int32_t count) {
    self->count = count;
    self->allocator = ctx->allocator;
    self->used = 0;
    StandInSlot* p = self->slots;
    for (int32_t i = 1999; i >= 0; i--) {
        p->key = -1;
        p->value = 0;
        p++;
    }
    int32_t words = ((count + 31) >> 5) * 2;
    uint32_t* block = FUN_1429034c0(self->allocator, (size_t)words * 4 + 0x10, 0);
    block[0] = words;
    self->bits = block + 4;
    if (self->bits == 0) {
        ctx->status = 2;
    } else {
        self->bitsHalf = self->bits + ((count + 31) >> 5);
        memset(self->bits, 0, (size_t)((self->count + 31) >> 5) * 8);
    }
    return self;
}
}   // namespace f4m_14290b440

// @f4 0x14290b5a0
namespace f4m_14290b5a0 {
// src: Shared symbol for the end of the scene data.
class Block1428a4310 {
public:
    unsigned GetEnd() const;
};

namespace Umbra {

// src: Shared StackAlloc::allocate symbol.
struct StackAlloc {
    void* allocate(size_t bytes, const char* description);

    void* buffer;
    size_t capacity;
    size_t used;
    void* overflowAllocator;
    void* overflowBlocks;
};

// src: Reasoned name for the scene block accessed by the query.
struct SceneData {
    const Block1428a4310* block;
};

// src: Reasoned name for the state that issues mapper tags.
struct TagState {
    unsigned firstTag;
    unsigned nextTag;

    unsigned acquire()
    {
        unsigned tag = nextTag;
        nextTag = tag + 1;
        return tag;
    }
};

// src: Shared QueryContext symbols and the allocator, error and tag fields.
struct QueryContext {
    enum Error {
        OutOfMemory = 2
    };

    unsigned endIndex() const
    {
        const SceneData* data = scene;
        const Block1428a4310* block = data->block;
        return block->GetEnd();
    }

    const SceneData* scene;
    StackAlloc allocator;
    unsigned queryFlags;
    Error error;
    void* queryState;
    void* mappedTile;
    void* statistics;
    TagState tags;
};

// src: Reasoned name for the mapper allocation's allocator binding.
struct MapperAllocator {
    explicit MapperAllocator(StackAlloc& stack) : allocator(&stack) {}

    StackAlloc* allocator;
};

// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(TagState* counter) : tags(counter), tag(tags->acquire()) {}
    ~MapperIndex();

    TagState* tags;
    unsigned tag;
};

// src: Shared ArrayMapper::fetch and ArrayMapper destructor symbols.
struct ArrayMapper : MapperAllocator {
    ArrayMapper(QueryContext& context, int elementSize, int capacity)
        : MapperAllocator(context.allocator), index(&context.tags)
    {
        FUN_142904c20(elementSize, capacity);
    }

    ~ArrayMapper();

    void FUN_142904c20(int elementSize, int capacity);

    void* mappedData;
    const void* sourceData;
    MapperIndex index;
    int capacity;
    int mappedIndex;
    int mappedCount;
};

// src: Reasoned name for the map initialized from the scene's end index.
struct TraversalMap_FUN_14290b440 {
    TraversalMap_FUN_14290b440(QueryContext& context, unsigned count);
    ~TraversalMap_FUN_14290b440();

    QueryContext* context;
    void* entries;
    void* allocatedEntries;
    int entryCount;
    unsigned inlineEntries[6000];
};

typedef TraversalMap_FUN_14290b440 TraversalMap;

// src: Reasoned name for the aligned header preceding the allocated indices.
struct IndexAllocation {
    int count;
    unsigned capacity;
    void* owner;
};

// src: Reasoned name for the query's mappers and traversal index storage.
class TraversalStorage {
public:
    TraversalStorage(QueryContext& context);

private:
    QueryContext* context;
    ArrayMapper records;
    ArrayMapper links;
    ArrayMapper bounds;
    ArrayMapper metadata;
    TraversalMap map;
    uint16_t* indices;
    uint16_t endIndex;
    uint16_t lastIndex;
};

TraversalStorage::TraversalStorage(QueryContext& context)
    : context(&context),
      records(context, 20, 512),
      links(context, 8, 512),
      bounds(context, 16, 512),
      metadata(context, 16, 512),
      map(context, context.endIndex() + 2)
{
    int count = map.entryCount;
    if (count < 0xffff) {
        QueryContext* query = this->context;
        if (query->error != QueryContext::OutOfMemory) {
            StackAlloc& allocator = query->allocator;
            size_t bytes = sizeof(IndexAllocation) + sizeof(uint16_t) * count;
            IndexAllocation* allocation = static_cast<IndexAllocation*>(allocator.allocate(bytes, nullptr));
            allocation->count = count;
            indices = reinterpret_cast<uint16_t*>(allocation + 1);
            if (!indices) {
                query = this->context;
            } else {
                int entryCount = map.entryCount;
                endIndex = static_cast<uint16_t>(entryCount - 1);
                lastIndex = static_cast<uint16_t>(entryCount - 2);
                return;
            }
        }
        query->error = QueryContext::OutOfMemory;
    }
}

}  // namespace Umbra
}   // namespace f4m_14290b5a0

// @f4 0x14290b740
namespace f4m_14290b740 {
class Block1428a4310 {
public:
    unsigned int GetEnd() const;
};

namespace Umbra {

class Vector3 {
public:
    float x, y, z;
};

class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class StackAlloc {
public:
    void* allocate(size_t size, const char* info);
    void deallocate(void* ptr);

    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

class TagManager {
public:
    int acquire() { return nextTag++; }

    int firstTag;
    int nextTag;
};

class ImpTome : public Block1428a4310 {
public:
    DataArray getClusters() const
    {
        return DataArray(this, clusterOffset, 20, clusterCount);
    }

    DataArray getPortals() const
    {
        return DataArray(this, portalOffset, 16, GetEnd());
    }

    int getClusterCount() const { return clusterCount; }

    unsigned char pad_0000[0x7c];
    int clusterCount;
    Offset clusterOffset;
    Offset portalOffset;
};

class ExternalTome {
public:
    unsigned char pad_0000[0x14];
    Offset clusterOffset;
    Offset portalOffset;
};

class MappedTome {
public:
    DataArray getExternalClusters() const
    {
        if (getExternal() && getExternal()->clusterOffset) {
            // Q14: Read the local count and collection base before taking the offset.
            int count = tome->clusterCount;
            const void* base = collectionBase;
            return DataArray(base, external->clusterOffset, 8, count);
        }
        return DataArray();
    }

    DataArray getExternalPortals() const
    {
        if (!external)
            return DataArray();
        DataArray array;
        array.base = collectionBase;
        array.offset = external->portalOffset;
        array.elementSize = 16;
        array.count = portalCount - tome->GetEnd();
        return array;
    }

    const ExternalTome* getExternal() const { return external; }

    int index;
    const ExternalTome* external;
    const ImpTome* tome;
    const void* collectionBase;
    int clusterStart;
    int portalStart;
    int portalCount;
};

class QueryState {
public:
    const ImpTome* root;
    unsigned char pad_0008[0xa8];
    MappedTome mapped;
};

class QueryContext {
public:
    enum ErrorCode { OUT_OF_MEMORY = 2 };

    const ImpTome* getRoot() const { return state->root; }
    QueryState* getState() const { return state; }
    StackAlloc* getAllocator() { return &allocator; }
    const MappedTome& getMappedTome() const { return state->mapped; }

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    unsigned char pad_004c[4];
    TagManager tags;
};

class MapperTag {
public:
    MapperTag(TagManager* pool) : manager(pool), tag(pool->acquire()) {}
    ~MapperTag() { if (manager) manager->nextTag = tag; }

    TagManager* manager;
    int tag;
};

class ArrayMapper;
void FUN_142904c20(ArrayMapper* mapper, size_t stride, size_t bytes);

class ArrayMapper {
public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t bytes)
        : allocator(&context->allocator), tag(&context->tags)
    {
        FUN_142904c20(this, array.elementSize, bytes);
        setData(array);
    }

    ~ArrayMapper();

    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    StackAlloc* allocator;
    const unsigned char* data;
    void* buffer;
    MapperTag tag;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

class ConnectTraversal;
ConnectTraversal* FUN_14290b440(ConnectTraversal* traversal, QueryContext& context, int nodes);

class ConnectTraversal {
public:
    ConnectTraversal(QueryContext& context, int nodes) { FUN_14290b440(this, context, nodes); }
    ~ConnectTraversal()
    {
        if (visited)
            allocator->deallocate(visited - 4);
    }

    StackAlloc* allocator;
    unsigned int* visited;
    unsigned int* closed;
    int nodeCount;
    unsigned char pad_001c[0x5dc4];
};

class PathDistanceFinder {
public:
    PathDistanceFinder(QueryContext* query, int cluster, const Vector3& position, float distance, bool useCosts);

    // The caller supplies storage for the count prefix followed by the array.
    // Q14: Test the resulting array pointer after initializing the prefix.
    template<class T>
    static T* initArray(void* block, int count)
    {
        int* header = static_cast<int*>(block);
        *header = count;
        return reinterpret_cast<T*>(header + 4);
    }

    static int words(int bits) { return (bits + 31) >> 5; }

    ArrayMapper clusters;
    ArrayMapper externalClusters;
    ArrayMapper portals;
    ArrayMapper externalPortals;
    QueryContext* context;
    ConnectTraversal traversal;
    int startCluster;
    Vector3 startPosition;
    int sourceNode;
    float maxDistance;
    unsigned int* visited;
    bool usePortalCosts;
};

static_assert(sizeof(ArrayMapper) == 0x38, "Tome array mapper size");
static_assert(sizeof(ConnectTraversal) == 0x5de0, "Portal traversal size");

// src: reasoned from QueryExt::queryConnectedRegion and its path-distance branch
PathDistanceFinder::PathDistanceFinder(QueryContext* query, int cluster,
                                       const Vector3& position, float distance, bool useCosts)
    : clusters(query, query->getMappedTome().tome->getClusters(), 512),
      externalClusters(query, query->getMappedTome().getExternalClusters(), 512),
      portals(query, query->getMappedTome().tome->getPortals(), 512),
      externalPortals(query, query->getMappedTome().getExternalPortals(), 512),
      context(query),
      traversal(*query, query->getRoot()->GetEnd() + 1),
      startCluster(cluster),
      startPosition(position),
      maxDistance(distance),
      visited(0),
      usePortalCosts(useCosts)
{
    // Propagate failure from the traversal before allocating the cluster bitset.
    if (context->error != QueryContext::OUT_OF_MEMORY) {
        sourceNode = traversal.nodeCount - 1;
        // Q14: Pass the word count separately from the allocation size.
        visited = initArray<unsigned int>(
            query->getAllocator()->allocate(
                sizeof(unsigned int) * words(context->getState()->root->getClusterCount()) + 16, 0),
            words(context->getState()->root->getClusterCount()));
        if (!visited) {
            context->error = QueryContext::OUT_OF_MEMORY;
            return;
        }
        memset(visited, 0, words(context->state->root->clusterCount) * sizeof(unsigned int));
    } else {
        context->error = QueryContext::OUT_OF_MEMORY;
    }
}

} // namespace Umbra
}   // namespace f4m_14290b740

// @f4 0x14290ba80
namespace f4m_14290ba80 {
struct Object_14290ba80 {
    void* owner;  // 00
    char* data;   // 08
};
void FUN_1429036e0(void* owner, void* block);

// Frees the data's block (16 bytes before it) through the owner, if there is data.
void FUN_14290ba80(Object_14290ba80* object)
{
    char* data = object->data;
    if (data) {
        FUN_1429036e0(object->owner, data - 0x10);
    }
}
}   // namespace f4m_14290ba80

// @f4 0x14290baa0
namespace f4m_14290baa0 {
// Does nothing (an empty override or callback).
void FUN_14290baa0()
{
}
}   // namespace f4m_14290baa0

// @f4 0x14290bab0
namespace f4m_14290bab0 {
namespace Umbra {

struct StackAlloc {
    void deallocate(void* ptr);  // src: PDB 1.10.155
};

struct ArrayMapper {
    char data[0x38];
    ~ArrayMapper();  // src: PDB 1.10.155
};

struct OwnedBuffer {
    StackAlloc* alloc;
    void* data;

    ~OwnedBuffer()
    {
        if (data)
            alloc->deallocate(static_cast<char*>(data) - 0x10);
    }
};

struct PathFinder {
    struct Context {
        char pad[8];
        StackAlloc alloc;
    }* context;                 // 0x00
    ArrayMapper map0;            // 0x08
    ArrayMapper map1;            // 0x40
    ArrayMapper map2;            // 0x78
    ArrayMapper map3;            // 0xb0
    OwnedBuffer buffer;         // 0xe8
    char pad0f8[0x5dd0];        // 0xf8
    void* remoteData;           // 0x5ec8

    ~PathFinder();              // src: PDB 1.10.155 Umbra::PathFinder::~PathFinder
};

} // namespace Umbra

Umbra::PathFinder::~PathFinder()
{
    if (remoteData)
        context->alloc.deallocate(static_cast<char*>(remoteData) - 0x10);
}
}   // namespace f4m_14290bab0

// @f4 0x14290bb30
namespace f4m_14290bb30 {
void FUN_1429036e0(void* allocator, void* ptr);
void FUN_142902bd0(void* mapper);

struct StackAlloc_14290bb30
{
    uint64_t unk00;                     
};

struct AllocWrapper_14290bb30
{
    uint64_t unk00;                     
    StackAlloc_14290bb30 allocator;     
};

struct ArrayMapper_14290bb30
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    ~ArrayMapper_14290bb30() { FUN_142902bd0(this); }
};

// One block taken from an allocator.
struct AllocatedBlock_14290bb30
{
    StackAlloc_14290bb30* allocator;
    void* ptr;

    ~AllocatedBlock_14290bb30()
    {
        if (ptr != 0)
            FUN_1429036e0(allocator, (uint8_t*)ptr - 0x10);
    }
};

struct Object_14290bb30 : ArrayMapper_14290bb30
{
    ArrayMapper_14290bb30 mapper1;
    ArrayMapper_14290bb30 mapper2;
    ArrayMapper_14290bb30 mapper3;
    AllocWrapper_14290bb30* allocWrapper;
    AllocatedBlock_14290bb30 block2;
    uint8_t unk00f8[0x5de8];
    void* ptr1;

    ~Object_14290bb30();
};


Object_14290bb30::~Object_14290bb30()
{
    if (ptr1 != 0)
        FUN_1429036e0(&allocWrapper->allocator,(uint8_t*)ptr1 - 0x10);
}
}   // namespace f4m_14290bb30

// @f4 0x14290bc10
namespace f4m_14290bc10 {
extern float DAT_142c48d60;

struct State90bc10_14290bc10
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t mode;
};

struct FlagData90bc10_14290bc10
{
    uint32_t flags;
};

float FUN_142904770();

bool FUN_14290bc10(State90bc10_14290bc10* actor, const FlagData90bc10_14290bc10* data, float* accumulator, float* multiplier)
{
    if ((uint8_t)(data->flags >> 0x1b) & 1) {
        void* root = actor->unk00;
        if (*(void**)((uint8_t*)root + 0x20) != 0) {
            float value = FUN_142904770();
            void* rootAgain = actor->unk00;
            if (*(uint8_t*)((uint8_t*)rootAgain + 0x28) == 0) {
                float one = DAT_142c48d60;
                if (one > value) {
                    actor->mode = 3;
                    return false;
                }
                *multiplier *= value;
                value *= *accumulator;
            } else {
                float zero = 0.0f;
                if (zero > value) {
                    actor->mode = 3;
                    return false;
                }
                value += *accumulator;
            }
            *accumulator = value;
        }
    }
    return true;
}
}   // namespace f4m_14290bc10

// @f4 0x14290bcd0
namespace f4m_14290bcd0 {
// FUN_14290bcd0: no name in the executable. It sits among the Umbra occlusion library's path code
// (Umbra::ImpPath::pushNode follows), and is the decrease-key step of a fixed-size binary min-heap:
// it finds the entry for a node, lowers its cost and sifts it up.

struct UmbraHeapEntry
{
	int iNode;
	int iData;
};

struct UmbraNodeHeap
{
	enum
	{
		MAX_ENTRIES = 2000,
	};

	int iCount;                               // 0000
	float afCost[MAX_ENTRIES];                // 0004
	UmbraHeapEntry aEntries[MAX_ENTRIES];     // 1F44
};

bool FUN_14290bcd0(UmbraNodeHeap* apHeap, const float& arCost, const UmbraHeapEntry& arEntry)
{
	for (int i = 0; i < apHeap->iCount; ++i)
	{
		if (apHeap->aEntries[i].iNode == arEntry.iNode)
		{
			if (arCost >= apHeap->afCost[i])
				return false;
			apHeap->afCost[i] = arCost;

			while (i > 0)
			{
				int iParent = ((i + 1) >> 1) - 1;
				if (arCost >= apHeap->afCost[iParent])
					break;
				apHeap->afCost[i] = apHeap->afCost[iParent];
				apHeap->aEntries[i] = apHeap->aEntries[iParent];
				i = iParent;
			}
			apHeap->afCost[i] = arCost;
			apHeap->aEntries[i] = arEntry;
			return true;
		}
	}
	return false;
}
}   // namespace f4m_14290bcd0

// @f4 0x14290bde0
namespace f4m_14290bde0 {
// src: PDB 1.10.155 (Umbra::DepthFirstRegionFinder::execute)

namespace Umbra
{
    class Vector3
    {
    public:
        float x;
        float y;
        float z;
    };

    class Portal
    {
    public:
        uint32_t targetCell : 26;
        uint32_t flag26 : 1;
        uint32_t gateFlag : 1;
        uint32_t disabledFlag : 1;
        uint32_t unused29 : 3;
        uint16_t unk04;
        uint16_t sourceTome;
        uint32_t unk08;
        uint32_t unk0c;

        bool isDisabled() const { return disabledFlag != 0; }
        bool isGate() const { return gateFlag != 0; }
    };

    struct DataPtr
    {
        uint32_t offset;

        DataPtr() : offset(0) {}

        DataPtr operator+(uint32_t bytes) const
        {
            DataPtr result;
            result.offset = offset + bytes;
            return result;
        }

        const void* at(const void* base) const
        {
            return (const uint8_t*)base + offset;
        }

        const void* resolve(const void* base) const
        {
            return (offset == 0) ? 0 : (const uint8_t*)base + offset;
        }
    };

    struct PortalRecord
    {
        uint32_t firstPortal;
        int32_t numPortals;
        int32_t unk08;
        int32_t unk0c;
        int32_t unk10;
    };

    struct ExternalPortalRange
    {
        uint32_t firstPortal;
        int32_t numPortals;
    };

    struct TomeGrid
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        DataPtr externalCells;
        DataPtr externalPortals;
    };

    struct TomeData
    {
        uint64_t unk00, unk08, unk10, unk18;
        uint64_t unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48, unk50, unk58;
        uint64_t unk60, unk68, unk70;
        uint32_t unk78;
        int32_t cellCount;
        DataPtr cells;
        DataPtr portals;
    };

    struct TomeArrayRef
    {
        const uint8_t* base;
        DataPtr offset;
        int32_t count;

        TomeArrayRef(const uint8_t* b, DataPtr o, int32_t c) : base(b), offset(o), count(c) {}
    };

    class MappedTome
    {
    public:
        int32_t tomeId;
        int32_t unk04;
        const TomeGrid* grid;
        const TomeData* data;
        const uint8_t* base;
        int32_t indexBase;
        int32_t unk24;
        const void* unk28;

        TomeArrayRef getCells() const
        {
            return TomeArrayRef((const uint8_t*)data, data->cells, data->cellCount);
        }

        TomeArrayRef getExternalCells() const
        {
            if (grid && grid->externalCells.offset)
                return TomeArrayRef(base, grid->externalCells, data->cellCount);
            return TomeArrayRef(0, DataPtr(), 0);
        }
    };

    struct TomeBase
    {
        uint64_t unk00, unk08, unk10, unk18;
        uint64_t unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48, unk50, unk58;
        uint64_t unk60, unk68, unk70;
        uint32_t unk78;
        int32_t totalCells;
        uint64_t unk80, unk88, unk90, unk98;
        uint64_t unka0, unka8;
        uint32_t unkb0;
        DataPtr tomeCellBases;
    };

    struct TomeField8
    {
        uint64_t unk00, unk08, unk10, unk18;
        uint64_t unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48;
        int32_t hasOffsets;
    };

    class QueryState
    {
    public:
        const TomeBase* tomeBase;
        const TomeField8* tomeField8;
        uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
        uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
        uint64_t unk90, unk98, unka0, unka8;
        MappedTome tome;

        void mapTome(MappedTome& tome, int tomeId);

        int getGlobalCellIndex(int tomeIdx, int cell) const
        {
            if (tomeField8 != 0 && tomeField8->hasOffsets != 0)
                return ((const int32_t*)tomeBase->tomeCellBases.at(tomeBase))[tomeIdx] + cell;
            return cell;
        }
    };

    class QueryContext
    {
    public:
        QueryState* queryState;
        uint64_t unk08, unk10, unk18, unk20, unk28;
        int32_t unk30;
        int32_t errorCode;
        uint8_t flags;

        bool isGateOpen(const Portal& portal);

        bool isPortalOpen(const Portal& portal)
        {
            if (portal.isDisabled())
                return false;
            if (portal.isGate())
                return isGateOpen(portal);
            return true;
        }
    };

    template <class T>
    class UserList
    {
    public:
        T* items;
        int32_t capacity;
        int32_t count;

        bool append(const T& val)
        {
            bool fits = count < capacity;
            if (fits)
                items[count] = val;
            count++;
            return fits;
        }
    };

    struct PortalStream
    {
        const uint8_t* base;
        DataPtr offset;
        int32_t stride;
        int32_t count;

        PortalStream() : base(0), offset(), stride(0), count(0) {}
        PortalStream(const uint8_t* b, DataPtr o, int32_t s, int32_t c) : base(b), offset(o), stride(s), count(c) {}

        const Portal* getPtr() const
        {
            return (const Portal*)offset.resolve(base);
        }
    };

    struct TomeCache
    {
        void* alloc;
        const uint8_t* data;
        uint64_t unk10;
        void* tracker;
        int32_t trackerId;
        int32_t unk24;
        int32_t stride;
        int32_t unk2c;
        int32_t unk30;
        int32_t count;

        void set(const TomeArrayRef& ref)
        {
            const uint8_t* ptr = (const uint8_t*)ref.offset.resolve(ref.base);
            count = ref.count;
            data = ptr;
        }
    };

    inline bool getBit(const uint32_t* bits, int32_t idx)
    {
        return (bits[idx >> 5] & (1u << (idx & 31))) != 0;
    }

    inline void setBit(uint32_t* bits, int32_t idx)
    {
        bits[idx >> 5] |= (1u << (idx & 31));
    }

    template <class T>
    inline const T& minRef(const T& a, const T& b)
    {
        return (a <= b) ? a : b;
    }

    class DepthFirstRegionFinder
    {
    public:
        bool execute(UserList<int>* userList, const uint32_t* excludedBits, int startIndex, const Vector3& position, float maxDistance, float* closestDistance);

    private:
        struct StackEntry
        {
            int32_t tomeId;
            int32_t cellIndex;
        };

        void bindTome(const MappedTome& tome)
        {
            m_cells.set(tome.getCells());
            m_externalCells.set(tome.getExternalCells());
        }

        QueryContext* m_queryContext;
        uint32_t m_flags;
        uint32_t m_pad0c;
        TomeCache m_cells;
        TomeCache m_externalCells;
        uint64_t m_unk80;
        const Portal* m_portalCursor;
        int32_t m_portalCount;
        int32_t m_pad94;
        PortalStream m_secondaryStream;
        bool m_usingSecondary;
        uint32_t m_padb4;
        StackEntry m_stack[10000];
        uint32_t* m_visitedBits;
    };
}

inline static bool FUN_14290e2a0(
    const Umbra::MappedTome* tome,
    const Umbra::Portal* portal,
    const Umbra::Vector3& position,
    float maxDistance,
    float* firstBest,
    float* secondBest)
{
    float distSq = maxDistance * maxDistance;
    const Umbra::Vector3* baseVec = (const Umbra::Vector3*)tome->data;
    if (portal->isGate())
    {
        int offset = (int)(portal->unk0c >> 12);
        int cnt = (int)(portal->unk0c & 0xfff);
        const Umbra::Vector3& c = baseVec[offset];
        float dx = c.x - position.x;
        float dy = c.y - position.y;
        float dz = c.z - position.z;
        float d = dx * dx + dy * dy + dz * dz;
        if (distSq < d)
        {
            if (secondBest)
                *secondBest = Umbra::minRef(*secondBest, sqrtf(d) - maxDistance);
            return false;
        }
        float minD = FLT_MAX;
        for (int i = 0; i < cnt - 5; ++i)
        {
            const Umbra::Vector3& v = baseVec[offset + 3 + i];
            float vx = v.x - position.x;
            float vy = v.y - position.y;
            float vz = v.z - position.z;
            float td = vx * vx + vy * vy + vz * vz;
            minD = Umbra::minRef(minD, td);
            if (!firstBest && minD <= distSq)
                break;
        }
        bool hit = (minD <= distSq);
        if (hit && firstBest)
            *firstBest = Umbra::minRef(*firstBest, maxDistance - sqrtf(minD));
        if (!hit && secondBest)
            *secondBest = Umbra::minRef(*secondBest, sqrtf(minD) - maxDistance);
        return hit;
    }
    float dx = baseVec[0].x - position.x;
    float dy = baseVec[0].y - position.y;
    float dz = baseVec[0].z - position.z;
    float d = dx * dx + dy * dy + dz * dz;
    bool hit = (d <= distSq);
    if (hit && firstBest)
        *firstBest = Umbra::minRef(*firstBest, maxDistance - sqrtf(d));
    if (!hit && secondBest)
        *secondBest = Umbra::minRef(*secondBest, sqrtf(d) - maxDistance);
    return hit;
}

namespace Umbra
{
    bool DepthFirstRegionFinder::execute(UserList<int>* userList, const uint32_t* excludedBits, int startIndex, const Vector3& position, float maxDistance, float* closestDistance)
    {
        MappedTome tome = m_queryContext->queryState->tome;
        int32_t startBit = startIndex;
        if (tome.grid != 0 && startIndex != -1)
            startBit = tome.indexBase + startIndex;

        if (excludedBits != 0 && getBit(excludedBits, startBit))
            return true;

        if (userList != 0)
        {
            if (!userList->append(startBit))
            {
                m_queryContext->errorCode = 2;
                return true;
            }
        }

        int32_t totalCells = m_queryContext->queryState->tomeBase->totalCells;
        memset(m_visitedBits, 0, ((totalCells + 31) >> 5) * sizeof(uint32_t));
        setBit(m_visitedBits, startBit);

        bindTome(tome);

        m_stack[0].cellIndex = startIndex;
        float firstBestValue = FLT_MAX;
        float secondBestValue = FLT_MAX;
        m_stack[0].tomeId = tome.tomeId;

        float* firstBest = 0;
        float* secondBest = 0;
        if (closestDistance != 0)
        {
            uint32_t mode = m_flags & 4;
            if (mode == 4)
            {
                firstBest = &firstBestValue;
            }
            else if (mode == 8)
            {
                secondBest = &secondBestValue;
            }
            else
            {
                firstBest = &firstBestValue;
                secondBest = &secondBestValue;
            }
        }

        int32_t top = 0;
        while (top >= 0)
        {
            int32_t tomeId = m_stack[top].tomeId;
            int32_t cellIndex = m_stack[top].cellIndex;
            ExternalPortalRange extRange = { 0, 0 };
            --top;

            if (tomeId != tome.tomeId)
            {
                m_queryContext->queryState->mapTome(tome, tomeId);
                bindTome(tome);
            }

            PortalRecord record = *(const PortalRecord*)(m_cells.data + (intptr_t)cellIndex * (intptr_t)m_cells.stride);
            if (m_externalCells.count != 0)
            {
                extRange = *(const ExternalPortalRange*)(m_externalCells.data + (intptr_t)cellIndex * (intptr_t)m_externalCells.stride);
            }

            if (record.numPortals + extRange.numPortals <= 0)
                continue;

            m_secondaryStream.count = 0;
            m_usingSecondary = false;
            if (tome.grid != 0 && tome.grid->externalCells.offset != 0)
            {
                m_secondaryStream = PortalStream(tome.base, tome.grid->externalPortals + (extRange.firstPortal << 4), 0x10, extRange.numPortals);
            }

            DataPtr portalPtr = tome.data->portals + (record.firstPortal << 4);
            const Portal* cursor = (const Portal*)portalPtr.resolve(tome.data);
            m_portalCursor = cursor;
            m_portalCount = (cursor != 0) ? record.numPortals : 0;
            _mm_prefetch((const char*)cursor, _MM_HINT_T0);

            while (m_portalCount + m_secondaryStream.count != 0)
            {
                if (m_portalCount == 0)
                {
                    m_usingSecondary = true;
                    const Portal* secCursor = m_secondaryStream.getPtr();
                    m_portalCount = 0;
                    m_portalCount = (secCursor != 0) ? m_secondaryStream.count : 0;
                    m_portalCursor = secCursor;
                    _mm_prefetch((const char*)secCursor, _MM_HINT_T0);
                    m_secondaryStream = PortalStream();
                }

                const Portal* portal = m_portalCursor;
                m_portalCount--;
                m_portalCursor = portal + 1;
                _mm_prefetch((const char*)m_portalCursor, _MM_HINT_T0);

                if (!m_queryContext->isPortalOpen(*portal))
                    continue;

                int32_t source = m_usingSecondary ? portal->sourceTome : tome.tomeId;
                int32_t targetCell = portal->targetCell;
                int32_t neighbour = m_queryContext->queryState->getGlobalCellIndex(source, targetCell);

                if (getBit(m_visitedBits, neighbour))
                    continue;

                if (!(maxDistance <= 0.0f) && !FUN_14290e2a0(&tome, portal, position, maxDistance, firstBest, secondBest))
                    continue;

                if (excludedBits != 0 && getBit(excludedBits, neighbour))
                    return true;

                if (userList != 0)
                {
                    if (!userList->append(neighbour))
                    {
                        m_queryContext->errorCode = 2;
                        return true;
                    }
                }

                if (top >= 0x7ff)
                {
                    m_queryContext->errorCode = 2;
                    return true;
                }

                setBit(m_visitedBits, neighbour);
                ++top;
                m_stack[top].cellIndex = targetCell;
                m_stack[top].tomeId = source;
            }
        }

        if (closestDistance != 0)
        {
            *closestDistance = FLT_MAX;
            if (firstBest != 0)
                *closestDistance = minRef(*closestDistance, *firstBest);
            if (secondBest != 0)
                *closestDistance = minRef(*closestDistance, *secondBest);
        }

        return false;
    }
}
}   // namespace f4m_14290bde0
