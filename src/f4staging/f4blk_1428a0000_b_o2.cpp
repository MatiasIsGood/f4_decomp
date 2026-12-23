// src/f4staging/f4blk_1428a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428abbb0
namespace f4m_1428abbb0 {
class Block1428a4310 {
public:
    unsigned int GetEnd() const;
};

namespace Umbra {

class IndexList;

class Query {
public:
    enum ErrorCode { ERROR_OK = 0, ERROR_OUT_OF_MEMORY = 2, ERROR_NO_TOME = 6 };
    ErrorCode queryClusterPortals(IndexList& portals, int cluster);
};

template<class Impl, class Storage>
Impl* implementation(Storage* storage)
{
    if (!storage)
        return 0;
    const uintptr_t mask = __alignof(Impl) - 1;
    return reinterpret_cast<Impl*>((reinterpret_cast<uintptr_t>(storage) + mask) & ~mask);
}

template<class T>
struct List {
    bool pushBack(T value)
    {
        bool fits = size < capacity;
        if (fits)
            data[size] = value;
        // Keep counting after the buffer fills so the caller can resize it.
        ++size;
        return fits;
    }

    T* data;
    int capacity;
    int size;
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

struct Cluster {
    int first;
    int count;
    unsigned int bounds[3];

    int getFirst() const { return first; }
    int getCount() const { return count; }
};

struct ExternalCluster {
    ExternalCluster() : first(0), count(0) {}
    int first;
    int count;

    int getFirst() const { return first; }
    int getCount() const { return count; }
};

class Portal {
public:
    bool isOutside() const { return ((link >> 28) & 1) != 0; }

    unsigned int link;
    unsigned int bounds[3];
};

class ImpTome : public Block1428a4310 {
public:
    DataArray getClusters() const
    {
        return DataArray(this, clusterOffset, sizeof(Cluster), clusterCount);
    }

    DataArray getPortals() const
    {
        return DataArray(this, portalOffset, sizeof(Portal), GetEnd());
    }

    int getClusterCount() const { return clusterCount; }

    int getPortalCount() const
    {
        const unsigned char* base = reinterpret_cast<const unsigned char*>(this);
        if (clusterStarts) {
            const int* starts = reinterpret_cast<const int*>(base + portalStarts);
            return starts[tomeCount];
        }
        const Cluster* clusters = reinterpret_cast<const Cluster*>(base + clusterOffset);
        Cluster last = clusters[clusterCount - 1];
        return last.getFirst() + last.getCount();
    }

    unsigned char pad_0000[0x7c];
    int clusterCount;
    Offset clusterOffset;
    Offset portalOffset;
    unsigned char pad_0088[0x28];
    int tomeCount;
    Offset clusterStarts;
    Offset portalStarts;
};

class ExternalTome {
public:
    unsigned char pad_0000[0x14];
    Offset clusterOffset;
    Offset portalOffset;
};

class MappedTome {
public:
    MappedTome() : index(-1), external(0), tome(0), collectionBase(0) {}

    int toLocalCluster(int cluster) const
    {
        if (external)
            cluster -= clusterStart;
        return cluster;
    }

    int toGlobalPortal(int portal) const
    {
        if (external)
            portal += portalStart;
        return portal;
    }

    DataArray getExternalClusters() const
    {
        if (getExternal() && getExternal()->clusterOffset) {
            // Q14: Read the local count and collection base before taking the offset.
            int count = tome->clusterCount;
            const void* base = collectionBase;
            return DataArray(base, external->clusterOffset, sizeof(ExternalCluster), count);
        }
        return DataArray();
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

struct ImpTomeCollection {
    unsigned char pad_0000[0x30];
    bool hasExternalData;
};

struct QueryState {
    int FUN_1429042f0(int cluster);
    void mapTome(MappedTome& mapped, int index);

    const ImpTome* root;
    const ImpTomeCollection* collection;
    unsigned char pad_0010[0xa0];
    MappedTome mapped;
};

class QueryContext {
public:
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    unsigned char pad_004c[4];
    TagManager tags;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

static_assert(sizeof(QueryContext) == 0x70, "query context size");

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

    template<class T>
    T get(int index) const
    {
        return *reinterpret_cast<const T*>(data + ptrdiff_t(index) * elementSize);
    }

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

// src: inferred from QueryState::mapTome and the per-cluster portal ranges
Query::ErrorCode Query::queryClusterPortals(IndexList& portals, int cluster)
{
    QueryContext context(implementation<QueryState>(this), 0);
    if (!context.state->root)
        return ERROR_NO_TOME;

    List<int>* output = implementation<List<int>>(&portals);
    output->size = 0;

    MappedTome mapped;
    if (context.state->collection && context.state->collection->hasExternalData) {
        auto _ha79d3a = context.state->FUN_1429042f0(cluster); context.state->mapTome(mapped, _ha79d3a);
        cluster = mapped.toLocalCluster(cluster);
    } else {
        mapped = context.state->mapped;
    }

    if (cluster >= 0 && cluster < mapped.tome->getClusterCount()) {
        ArrayMapper clusters(&context, mapped.tome->getClusters(), 512);
        ArrayMapper externalClusters(&context, mapped.getExternalClusters(), 512);
        ArrayMapper links(&context, mapped.tome->getPortals(), 512);

        Cluster local = clusters.get<Cluster>(cluster);
        for (int i = 0; i < local.getCount(); ++i) {
            int index = local.getFirst() + i;
            Portal portal = links.get<Portal>(index);
            if (!portal.isOutside())
                output->pushBack(mapped.toGlobalPortal(index));
        }

        // A collection stores links between tomes after the local portals.
        ExternalCluster external;
        if (externalClusters.count)
            external = externalClusters.get<ExternalCluster>(cluster);
        for (int i = 0; i < external.getCount(); ++i) {
            int index = mapped.tome->getPortalCount() + external.getFirst() + i;
            output->pushBack(mapped.toGlobalPortal(index));
        }
    }
    if (output->size > output->capacity)
        context.error = ERROR_OUT_OF_MEMORY;
    return context.error;
}
}
}   // namespace f4m_1428abbb0

// @f4 0x1428abff0
namespace f4m_1428abff0 {
namespace Umbra
{
class ImpOcclusionBuffer;
void FUN_1428fee30(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);
ImpOcclusionBuffer& FUN_1428a8d70(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);

class ImpOcclusionBuffer
{
public:
    void combine(const ImpOcclusionBuffer& other)
    {
        if (!other.m_valid)
            return;
        if (!m_valid)
            FUN_1428a8d70(this, other);
        else
            FUN_1428fee30(this, other);
    }

private:
    unsigned char m_data[0x598];
    bool m_valid;
};

class OcclusionBuffer
{
public:
    void combine(const OcclusionBuffer& other);

private:
    ImpOcclusionBuffer* getImp() const
    {
        return !this ? 0 : (ImpOcclusionBuffer*)(((uintptr_t)this + 15) & ~(uintptr_t)15);
    }

    unsigned char m_mem[0x5b0];
};

// src: PDB 1.10.155 0x1428abff0 (Umbra::OcclusionBuffer::combine)
void OcclusionBuffer::combine(const OcclusionBuffer& other)
{
    ImpOcclusionBuffer* imp = getImp();
    imp->combine(*other.getImp());
}
}
}   // namespace f4m_1428abff0
