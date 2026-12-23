// src/f4staging/f4blk_1428b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428b3250
namespace f4m_1428b3250 {
namespace Umbra
{
class Vector3;
class QueryState
{
 public:
    const void* m_tome;
    unsigned char m_pad8[0xb0];
    const void* m_collection;
    unsigned char m_padc0[0x10];
    int m_clusterOffset;
};

class QueryContext
{
 public:
    QueryContext(QueryState* state, unsigned int flags)
    {
        FUN_142902930(state, flags);
    }

    ~QueryContext()
    {
        FUN_142902c00();
    }

    void FUN_142902930(QueryState* state, unsigned int flags);
    void FUN_142902c00();
    int FUN_142903a50(const Vector3& point);

    QueryState* getState() const
    {
        return m_state;
    }

    int getError() const
    {
        return m_error;
    }

 private:
    QueryState* m_state;
    unsigned char m_pad8[0x2c];
    int m_error;
    unsigned char m_pad38[0x38];
};

class Query
{
 public:
    enum ErrorCode
    {
        ERROR_OK = 0,
        ERROR_GENERIC_ERROR = 1,
        ERROR_OUT_OF_MEMORY = 2,
        ERROR_INVALID_INPUT = 3,
        ERROR_SLOTDATA_UNAVAILABLE = 4,
        ERROR_OUTSIDE_SCENE = 5,
        ERROR_NO_TOME = 6
    };
};

class QueryExt
{
 public:
    Query::ErrorCode queryClusterForPoint(const Vector3& point, int& cluster);

 private:
    unsigned char m_mem[0x19000];
};

// src: PDB 1.10.155 0x1428b3250 (Umbra::QueryExt::queryClusterForPoint)
Query::ErrorCode QueryExt::queryClusterForPoint(const Vector3& point, int& cluster)
{
    QueryState* state = !this ? 0 : (QueryState*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    QueryContext context(state, 0);
    if (!context.getState()->m_tome)
        return Query::ERROR_NO_TOME;
    int c = context.FUN_142903a50(point);
    cluster = c;
    cluster = (context.getState()->m_collection && c != -1) ? c + context.getState()->m_clusterOffset : c;
    c = cluster;
    Query::ErrorCode error = (Query::ErrorCode)context.getError();
    if (error == Query::ERROR_OK && c == -1)
        return Query::ERROR_OUTSIDE_SCENE;
    return error;
}
}
}   // namespace f4m_1428b3250

// @f4 0x1428b3300
namespace f4m_1428b3300 {
class Object_14290bb30 {
public:
    ~Object_14290bb30();
};

namespace Umbra {

class Query {
public:
    enum ErrorCode {
        ERROR_OK = 0,
        ERROR_OUT_OF_MEMORY = 2,
        ERROR_OUTSIDE_SCENE = 5,
        ERROR_NO_TOME = 6
    };
};

class Vector3 {
public:
    float x, y, z;
};

class MappedTome {
public:
    MappedTome() : index(-1), mapping(0), tome(0), root(0) {}

    int index;
    const void* mapping;
    const void* tome;
    const void* root;
    int clusterStart;
    int portalStart;
    int portalCount;
};

struct QueryState {
    const void* tome;
    int FUN_1429042f0(int cluster);
    void mapTome(MappedTome& mapped, int index);
};

class StackAlloc {
public:
    void* allocate(size_t size, const char* description);
    void deallocate(void* ptr);

    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

struct QueryContext {
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();
    int FUN_142903a50(const Vector3& point);

    QueryState* state;
    StackAlloc stack;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    void* tagManager;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

class IndexList;
class FloatList;

template <class T>
struct List {
    T* data;
    int capacity;
    int size;
};

template <class Impl>
Impl* alignedPointer(void* storage) {
    const uintptr_t address = reinterpret_cast<uintptr_t>(storage);
    return reinterpret_cast<Impl*>((address + 7) & ~uintptr_t(7));
}

template <class Impl, class User>
Impl* getImplementation(User* storage) {
    if (!storage)
        return 0;
    return alignedPointer<Impl>(storage);
}

struct QueryStatePtr {
    QueryState* p;
    operator QueryState*() const { return p; }
};
inline QueryStatePtr getQueryStateBox(void* storage) {
    QueryStatePtr r;
    if (!storage) r.p = 0; else r.p = alignedPointer<QueryState>(storage);
    return r;
}

class QueryStorage {
public:
    ~QueryStorage();
};

class DepthFirstRegionFinder : public QueryStorage {
public:
    DepthFirstRegionFinder(QueryContext* context, unsigned int flags);
    void FUN_14290bde0(List<int>* output, int tome, int cluster, const Vector3& point,
                       float distance, float* confidence);
    static const size_t StorageSize = 80192;
};

class PathDistanceFinder_FUN_14290b740 : public Object_14290bb30 {
public:
    PathDistanceFinder_FUN_14290b740(QueryContext* context, int cluster, const Vector3& point,
                                    float distance, bool useCosts);
    void FUN_14290c820(List<int>* output, List<float>* distances, List<float>* modifiers, List<int>* portals);
    static const size_t StorageSize = 24304;
};

typedef PathDistanceFinder_FUN_14290b740 PathDistanceFinder;

// Q14: The option mask, cluster index and distance limit use distinct value types.
struct RegionFlags {
    unsigned int bits;
};

struct ClusterIndex {
    int index;
};

struct DistanceLimit {
    float radius;
};

class QueryExt : public Query {
public:
    enum Flags { PATH_DISTANCE = 1, USE_COSTS = 2 };
    ErrorCode queryConnectedRegion(RegionFlags flags, IndexList& output, ClusterIndex startCluster,
                                   const Vector3& point, DistanceLimit distance, float* confidence,
                                   FloatList* distances, FloatList* modifiers, IndexList* portals);
};

// src: reasoned from the region finder and the cluster query
Query::ErrorCode QueryExt::queryConnectedRegion(RegionFlags flags, IndexList& output, ClusterIndex startCluster,
                                                const Vector3& point, DistanceLimit distance, float* confidence,
                                                FloatList* distances, FloatList* modifiers, IndexList* portals)
{
    QueryContext context(getQueryStateBox(this), flags.bits);
    if (!context.state->tome)
        return ERROR_NO_TOME;

    List<int>* clusters = getImplementation<List<int>>(&output);
    List<float>* pathDistances = getImplementation<List<float>>(distances);
    List<float>* pathModifiers = getImplementation<List<float>>(modifiers);
    List<int>* entryPortals = getImplementation<List<int>>(portals);

    // Q14: The point search and the tome mapping share this assignment.
    int localCluster;
    if (startCluster.index == -1) {
        localCluster = context.FUN_142903a50(point);
    } else {
        MappedTome mapped;
        context.state->mapTome(mapped, context.state->FUN_1429042f0(startCluster.index));
        localCluster = mapped.mapping ? startCluster.index - mapped.clusterStart : startCluster.index;
    }
    startCluster.index = localCluster;
    if (startCluster.index == -1)
        return ERROR_OUTSIDE_SCENE;

    clusters->size = 0;
    if ((flags.bits & PATH_DISTANCE) && distance.radius >= 0.0f) {
        PathDistanceFinder* finder = new (context.stack.allocate(PathDistanceFinder::StorageSize, 0))
            PathDistanceFinder(&context, startCluster.index, point, distance.radius, (flags.bits & USE_COSTS) != 0);
        if (!finder)
            return ERROR_OUT_OF_MEMORY;
        if (context.error == ERROR_OK)
            finder->FUN_14290c820(clusters, pathDistances, pathModifiers, entryPortals);
        finder->~PathDistanceFinder();
        context.stack.deallocate(finder);
    } else {
        DepthFirstRegionFinder* finder = new (context.stack.allocate(DepthFirstRegionFinder::StorageSize, 0))
            DepthFirstRegionFinder(&context, flags.bits);
        if (!finder)
            return ERROR_OUT_OF_MEMORY;
        if (context.error == ERROR_OK)
            finder->FUN_14290bde0(clusters, 0, startCluster.index, point, distance.radius, confidence);
        finder->~DepthFirstRegionFinder();
        context.stack.deallocate(finder);
    }

    if (clusters->size > clusters->capacity)
        return ERROR_OUT_OF_MEMORY;
    return context.error;
}

}
}   // namespace f4m_1428b3300
