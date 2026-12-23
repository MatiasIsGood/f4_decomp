// src/f4staging/f4blk_142900000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <math.h>

// @f4 0x14290c450
namespace f4m_14290c450 {
inline const int &smaller(const int &a, const int &b) { return a <= b ? a : b; }
struct QueryPoint {
  float x, y, z;
  bool operator==(const QueryPoint &rhs) const {
    return x == rhs.x && y == rhs.y && z == rhs.z;
  }
};
struct QueryCell {
  int tile, cell;
  QueryCell() : tile(-1), cell(-1) {}
  bool valid() const { return tile != -1 && cell != -1; }
};
struct ObjectList {
  int *items;
  int capacity, size;
};
struct QuerySegment {
  QueryPoint start, end;
  int result;
  ObjectList *objects;
  char intersectionData[24];
};
struct WorldBounds {
  char bounds[64];
  int objectCount;
};
struct SceneIndex {
  WorldBounds *bounds;
};
struct QueryHeap {
  void FUN_1429036e0(void *);
};
struct QueryContext {
  SceneIndex *scene;
  QueryHeap heap;
  void *FUN_142903470(size_t bytes, bool clear);
  QueryCell FUN_142903990(const QueryPoint &);
  void FUN_142903ac0(const QueryPoint *, QueryCell *, int);
};
struct SegmentQuery {
  QueryContext *context;
  char traversalState[0x1030];
  unsigned *visited;
  bool FUN_14290a390(const QueryPoint &, const QueryPoint &, const QueryCell &,
                     QueryCell &, ObjectList *);
  void FUN_14290c450(QuerySegment *, int);
};
void SegmentQuery::FUN_14290c450(QuerySegment *segments, int count) {
  if (!count)
    return;
  bool sharedOrigin = true;
  for (int i = 1; i < count; ++i) {
    if (!(segments[i].start == segments[0].start)) {
      sharedOrigin = false;
      break;
    }
  }
  ObjectList *previous = 0;
  enum { capacity = 32 };
  QueryPoint *starts = static_cast<QueryPoint *>(
      context->FUN_142903470(capacity * sizeof(QueryPoint), false));
  QueryPoint *ends = static_cast<QueryPoint *>(
      context->FUN_142903470(capacity * sizeof(QueryPoint), false));
  QueryCell *startCells = static_cast<QueryCell *>(
      context->FUN_142903470(capacity * sizeof(QueryCell), false));
  QueryCell *endCells = static_cast<QueryCell *>(
      context->FUN_142903470(capacity * sizeof(QueryCell), false));
  QueryCell common;
  if (sharedOrigin)
    common = context->FUN_142903990(segments->start);
  do {
    int batch = smaller(count, int(capacity));
    for (int i = 0; i < batch; ++i) {
      starts[i] = segments[i].start;
      ends[i] = segments[i].end;
      startCells[i] = common;
      endCells[i] = QueryCell();
    }
    if (!sharedOrigin)
      context->FUN_142903ac0(starts, startCells, batch);
    for (int i = 0; i < batch; ++i) {
      QuerySegment &segment = segments[i];
      if (startCells[i].valid()) {
        ObjectList *list = segment.objects;
        if (segment.objects && segment.objects != previous) {
          context->heap.FUN_1429036e0(visited);
          list->size = 0;
          visited = static_cast<unsigned *>(context->FUN_142903470(
              ((context->scene->bounds->objectCount + 31) >> 5) *
                  sizeof(unsigned),
              true));
          previous = segment.objects;
        }
        segment.result =
            FUN_14290a390(starts[i], ends[i], startCells[i], endCells[i], list)
                ? 1
                : 0;
      } else
        segment.result = 2;
    }
    count -= batch;
    segments += batch;
  } while (count);
  context->heap.FUN_1429036e0(visited);
  context->heap.FUN_1429036e0(endCells);
  context->heap.FUN_1429036e0(startCells);
  context->heap.FUN_1429036e0(ends);
  context->heap.FUN_1429036e0(starts);
  visited = 0;
}
}   // namespace f4m_14290c450

// @f4 0x14290c820
namespace f4m_14290c820 {
// src: PDB 1.10.155; Umbra 3 PathDistanceFinder::execute over mapped tome clusters and portals.

namespace Umbra
{

class StackAlloc
{
private:
    StackAlloc* m_parent;
    uint8_t*    m_start;
    uint8_t*    m_end;
    uint8_t*    m_cur;
    size_t      m_min;
};

class TagManager
{
public:
    inline TagManager(uint32_t head) : m_head(head), m_val(head) {}
    inline uint32_t get() { return m_val++; }
    inline void release(uint32_t tag) { m_val = tag; }

private:
    uint32_t m_head;
    uint32_t m_val;
};

class Tag
{
public:
    inline Tag() : m_mgr(0), m_value(0xFFFFFFFFu) {}
    inline ~Tag() { if (m_mgr) m_mgr->release(m_value); }

private:
    TagManager* m_mgr;
    uint32_t    m_value;
};

class DataPtr
{
public:
    inline DataPtr() : m_offset(0) {}
    inline DataPtr(uint32_t ofs) : m_offset(ofs) {}
    inline bool operator!() const { return m_offset == 0; }
    inline uint32_t getOffset() const { return m_offset; }
    inline void* getAddr(void* base) const { return !m_offset ? 0 : (uint8_t*)base + m_offset; }
    inline const void* getAddr(const void* base) const { return !m_offset ? 0 : (const uint8_t*)base + m_offset; }
    inline const void* getAddrNoCheck(const void* base) const { return (const uint8_t*)base + m_offset; }

private:
    uint32_t m_offset;
};

class DataArray
{
public:
    inline DataArray() : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    inline DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    inline bool operator!() const { return !m_ofs; }
    inline int getCount() const { return m_count; }

    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

class Vector3
{
public:
    enum Empty { NO_INIT };
    inline explicit Vector3(Empty) {}
    inline Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    inline Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    inline Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    inline float length() const { return sqrtf(x * x + y * y + z * z); }

    float x;
    float y;
    float z;
};

inline Vector3 operator-(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

class Portal
{
public:
    inline Portal() : link(0), idx_z(0), xmn_xmx(0), ymn_ymx(0) {}
    inline bool isOutside() const { return ((link >> 28) & 0x1u) ? true : false; }
    inline bool isUser() const { return ((link >> 27) & 0x1u) ? true : false; }
    inline int getTargetTileIdx() const { return (int)(link & 0x3FFFFFFu); }
    inline int getTargetCluster() const { return getTargetTileIdx(); }
    inline int getTargetIndex() const { return (int)(idx_z >> 16); }

    uint32_t link;
    uint32_t idx_z;
    uint32_t xmn_xmx;
    uint32_t ymn_ymx;
};

struct PackedAABB
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

class ClusterNode
{
public:
    inline int getPortalIndex() const { return (int)portalIdx; }
    inline int getPortalCount() const { return (int)portalCount; }

private:
    uint32_t   portalIdx;
    uint32_t   portalCount;
    PackedAABB bounds;
};

class ExtClusterNode
{
public:
    inline ExtClusterNode() : portalIdx(0), portalCount(0) {}
    inline int getPortalIndex() const { return (int)portalIdx; }
    inline int getPortalCount() const { return (int)portalCount; }

private:
    uint32_t portalIdx;
    uint32_t portalCount;
};

} // namespace Umbra

class Block1428a4310
{
public:
    uint32_t GetEnd() const;
    Umbra::Vector3 FUN_14290dc50(const Umbra::Portal& portal) const;

    inline const void* getBase() const { return this; }
    inline int getNumClusters() const { return m_numClusters; }
    inline int getNumClusterPortals() const { return (int)GetEnd(); }
    inline Umbra::DataArray getClusterNodes() const
    {
        return Umbra::DataArray(getBase(), m_clusters, (int)sizeof(Umbra::ClusterNode), getNumClusters());
    }
    inline Umbra::DataArray getClusterPortals() const
    {
        return Umbra::DataArray(getBase(), m_clusterPortals, (int)sizeof(Umbra::Portal), getNumClusterPortals());
    }

private:
    uint64_t       unknown00;
    uint64_t       unknown08;
    uint32_t       unknown10;
    float          boundsMin[3];
    float          boundsMax[3];
    uint32_t       unknown2c;
    uint64_t       unknown30;
    uint64_t       unknown38;
    uint64_t       unknown40;
    uint64_t       unknown48;
    uint64_t       unknown50;
    uint64_t       unknown58;
    uint64_t       unknown60;
    uint64_t       unknown68;
    uint32_t       gateCentreOfs;
    uint32_t       unknown74;
    uint32_t       unknown78;
    int            m_numClusters;
    Umbra::DataPtr m_clusters;
    Umbra::DataPtr m_clusterPortals;
    uint64_t       unknown88;
    uint64_t       unknown90;
    uint64_t       unknown98;
    uint64_t       unknowna0;
    uint64_t       unknowna8;
    int            totalPortalsIndex;
    int            numTotalPortals;
    uint32_t       totalPortalsOfs;
};

uint32_t Block1428a4310::GetEnd() const
{
    if (numTotalPortals)
        return ((const uint32_t*)((const char*)this + totalPortalsOfs))[totalPortalsIndex];
    const Umbra::ClusterNode* arr = (const Umbra::ClusterNode*)m_clusters.getAddrNoCheck(this);
    Umbra::ClusterNode last = arr[m_numClusters - 1];
    return (uint32_t)(last.getPortalIndex() + last.getPortalCount());
}

Umbra::Vector3 Block1428a4310::FUN_14290dc50(const Umbra::Portal& portal) const
{
    if (portal.isUser())
        return ((const Umbra::Vector3*)((const char*)this + gateCentreOfs))[portal.ymn_ymx >> 12];
    const float scale = 1.0f / 65535.0f;
    float lo[3] = { 0.0f, 0.0f, 0.0f };
    float hi[3] = { 0.0f, 0.0f, 0.0f };
    int axis = (int)((portal.link >> 29) & 6u) >> 1;
    float d = (float)(portal.idx_z & 0xffffu) * scale;
    lo[axis] = hi[axis] = (1.0f - d) * boundsMin[axis] + d * boundsMax[axis];
    int a1 = (axis + 1) % 3;
    float u0 = (float)(portal.xmn_xmx >> 16) * scale;
    float u1 = (float)(portal.xmn_xmx & 0xffffu) * scale;
    hi[a1] = (1.0f - u0) * boundsMin[a1] + u0 * boundsMax[a1];
    lo[a1] = (1.0f - u1) * boundsMin[a1] + u1 * boundsMax[a1];
    int a2 = (axis + 2) % 3;
    float v0 = (float)(portal.ymn_ymx >> 16) * scale;
    float v1 = (float)(portal.ymn_ymx & 0xffffu) * scale;
    hi[a2] = (1.0f - v0) * boundsMin[a2] + v0 * boundsMax[a2];
    lo[a2] = (1.0f - v1) * boundsMin[a2] + v1 * boundsMax[a2];
    return Umbra::Vector3((lo[0] + hi[0]) * 0.5f, (lo[1] + hi[1]) * 0.5f, (lo[2] + hi[2]) * 0.5f);
}

namespace Umbra
{

class ArrayMapper
{
public:
    inline void setArray(const void* addr, size_t elemSize, int count)
    {
        (void)elemSize;
        m_count = count;
        m_mem = (uint8_t*)addr;
    }
    inline void setArray(const DataArray& arr)
    {
        setArray(arr.m_ofs.getAddr(arr.m_base), (size_t)arr.m_elemSize, arr.m_count);
    }
    template <class T>
    inline void get(T& elem, int idx)
    {
        elem = *((const T*)(m_mem + (size_t)idx * m_elemSize));
    }
    inline int getCount() const { return m_count; }

private:
    ArrayMapper(const ArrayMapper&);
    ArrayMapper& operator=(const ArrayMapper&);

    StackAlloc* m_stack;
    uint8_t*    m_mem;
    uintptr_t   m_remote;
    Tag         m_tag;
    int         m_elemSize;
    int         m_elemsPerSlice;
    int         m_curSlice;
    int         m_count;
};

class TomeContext
{
public:
    inline bool hasExtClusters() const { return !!m_extClusters; }
    inline DataArray getExtClusters(const void* base, int num) const
    {
        return DataArray(base, m_extClusters, (int)sizeof(ExtClusterNode), num);
    }
    inline DataArray getExtPortals(const void* base) const
    {
        return DataArray(base, m_extPortals, (int)sizeof(Portal), -1);
    }

private:
    const void* m_tome;
    DataPtr     m_objGlobalIdx;
    DataPtr     m_tileGlobalIdx;
    DataPtr     m_gateGlobalIdx;
    DataPtr     m_extClusters;
    DataPtr     m_extPortals;
    int         m_unknown1c;
};

class MappedTome
{
public:
    inline int getIndex() const { return m_idx; }
    inline const TomeContext* getContext() const { return m_ctx; }
    inline const Block1428a4310* getTome() const { return m_tome; }
    inline const void* getBase() const { return m_base; }

    inline int mapLocalCluster(int localIdx) const
    {
        if (m_ctx && localIdx != -1)
            localIdx += m_clusterStart;
        return localIdx;
    }
    inline int mapLocalClusterPortal(int localIdx) const
    {
        if (m_ctx)
            localIdx += m_clusterPortalStart;
        return localIdx;
    }
    inline int mapGlobalClusterPortal(int globalIdx) const
    {
        return m_ctx ? globalIdx - m_clusterPortalStart : globalIdx;
    }
    inline DataArray getExtClusterNodes() const;
    inline DataArray getExtPortals() const;

    int                  m_idx;
    const TomeContext*   m_ctx;
    const Block1428a4310* m_tome;
    const void*          m_base;
    int                  m_clusterStart;
    int                  m_clusterPortalStart;
    int                  m_numClusterPortals;
};

inline DataArray MappedTome::getExtClusterNodes() const
{
    if (!m_ctx || !m_ctx->hasExtClusters())
        return DataArray();
    return m_ctx->getExtClusters(getBase(), m_tome->getNumClusters());
}

inline DataArray MappedTome::getExtPortals() const
{
    if (!m_ctx)
        return DataArray();
    DataArray arr = m_ctx->getExtPortals(getBase());
    arr.m_count = m_numClusterPortals - m_tome->getNumClusterPortals();
    return arr;
}

class QueryState
{
public:
    inline const float* getGateCosts() const { return m_gateCosts; }
    inline bool isGateCostAdditive() const { return m_gateCostAdd; }
    inline const MappedTome& getDefaultTome() const { return m_mappedTome; }
    int findTomeByClusterPortal(int globalClusterPortal);
    void mapTome(MappedTome& mapped, int tomeIdx);

private:
    const void*     m_tome;
    const void*     m_collection;
    ArrayMapper*    m_tiles;
    const uint32_t* m_portalStates;
    const float*    m_gateCosts;
    bool            m_gateCostAdd;
    ArrayMapper*    m_tilePaths;
    int             m_bitsPerTilePath;
    void*           m_debug;
    StackAlloc      m_queryStack;
    StackAlloc      m_workStack;
    StackAlloc*     m_curStack;
    TagManager      m_tags;
    int             m_spuUsage;
    MappedTome      m_mappedTome;
};

class QueryContext
{
public:
    bool isGateOpen(const Portal& portal);
    float getGateCost(const Portal& portal);
    inline QueryState* getState() const { return m_state; }
    inline const MappedTome& getDefaultTome() const { return m_state->getDefaultTome(); }
    inline void setError(uint32_t err) { m_error = err; }

private:
    QueryState* m_state;
    StackAlloc  m_stack;
    uint32_t    m_numMappedTiles;
    uint32_t    m_error;
    uint32_t    m_debugFlags;
    Tag         m_tagHead;
    TagManager  m_tags;
    uint32_t    m_fpState;
    void*       m_tileCache;
    int*        m_intStats;
};

template <class NODE>
class ConnectTraversal;

template <class K, class V, int SIZE>
class StaticHeap
{
public:
    inline int getSize() const { return m_used; }

private:
    template <class NODE> friend class ConnectTraversal;

    int m_used;
    K   m_keys[SIZE];
    V   m_values[SIZE];
};

struct ClusterPathNode
{
    int   index;
    float modifier;

    inline ClusterPathNode() : index(-1), modifier(0.0f) {}
    inline ClusterPathNode(int idx, float mod) : index(idx), modifier(mod) {}
    inline int getIndex() const { return index; }
};

static const int UMBRA_OPENSET_LIMIT = 2000;

inline bool testBit(const uint32_t* vector, const int idx)
{
    return (vector[idx >> 5] & (1u << (idx & 31))) != 0;
}

inline void setBit(uint32_t* vector, const int idx)
{
    vector[idx >> 5] |= (1u << (idx & 31));
}

inline bool testAndSetBit(uint32_t* vector, const int idx)
{
    uint32_t& word = vector[idx >> 5];
    uint32_t mask = 1u << (idx & 31);
    uint32_t old = word;
    word = old | mask;
    return (mask & old) != 0;
}

template <class NODE>
class ConnectTraversal
{
public:
    inline int getSize() const { return m_openSet.getSize(); }
    inline bool isEmpty() const { return m_openSet.getSize() == 0; }
    inline bool isNodeClosed(NODE n) const { return testBit(m_closed, n.getIndex()); }
    bool FUN_14290fc00(NODE n, float dist);
    NODE removeFirst(float& distance);

private:
    StackAlloc*                                  m_stack;
    uint32_t*                                    m_open;
    uint32_t*                                    m_closed;
    int                                          m_numNodes;
    StaticHeap<float, NODE, UMBRA_OPENSET_LIMIT> m_openSet;
};

template <class NODE>
NODE ConnectTraversal<NODE>::removeFirst(float& distance)
{
    NODE res = m_openSet.m_values[0];
    distance = m_openSet.m_keys[0];
    int n = --m_openSet.m_used;
    if (n > 0)
    {
        float lastKey = m_openSet.m_keys[n];
        NODE lastVal = m_openSet.m_values[n];
        int i = 0;
        while (true)
        {
            int left = i * 2 + 1;
            if (left >= n)
                break;
            int right = left + 1;
            int smallest = (right < n && m_openSet.m_keys[right] < m_openSet.m_keys[left]) ? right : left;
            if (lastKey <= m_openSet.m_keys[smallest])
                break;
            m_openSet.m_keys[i] = m_openSet.m_keys[smallest];
            m_openSet.m_values[i] = m_openSet.m_values[smallest];
            i = smallest;
        }
        m_openSet.m_keys[i] = lastKey;
        m_openSet.m_values[i] = lastVal;
    }
    setBit(m_closed, res.getIndex());
    return res;
}

template <class T>
class UserList
{
public:
    inline bool pushBack(const T& value)
    {
        bool ok = m_count < m_capacity;
        if (ok)
            m_data[m_count] = value;
        ++m_count;
        return ok;
    }

    T*  m_data;
    int m_capacity;
    int m_count;
};

inline bool addGateCost(QueryContext* q, const Portal& portal, float& dist, float& modifier)
{
    if (!portal.isUser())
        return true;

    const float* gateCosts = q->getState()->getGateCosts();
    if (!gateCosts)
        return true;

    float gateCost = q->getGateCost(portal);
    if (!q->getState()->isGateCostAdditive())
    {
        if (gateCost < 1.0f)
        {
            q->setError(3);
            return false;
        }
        modifier *= gateCost;
        dist *= gateCost;
    }
    else
    {
        if (gateCost < 0.0f)
        {
            q->setError(3);
            return false;
        }
        dist += gateCost;
    }

    return true;
}

inline bool isLinkActive(QueryContext* q, const Portal& link)
{
    if (link.isOutside())
        return false;

    if (link.isUser())
        return q->isGateOpen(link);

    return true;
}

class PathDistanceFinder
{
public:
    void execute(UserList<int>* clusterList, UserList<float>* distanceList, UserList<float>* scaleList, UserList<int>* portalList);

private:
    ArrayMapper                       m_clusters;
    ArrayMapper                       m_extClusters;
    ArrayMapper                       m_clusterPortals;
    ArrayMapper                       m_extClusterPortals;
    QueryContext*                     m_query;
    ConnectTraversal<ClusterPathNode> m_traverse;
    int                               m_startCluster;
    Vector3                           m_startPos;
    int                               m_startNodeIdx;
    float                             m_maxDistance;
    uint32_t*                         m_visited;
    bool                              m_startFromPortal;
};

void PathDistanceFinder::execute(UserList<int>* clusterList, UserList<float>* distanceList, UserList<float>* scaleList, UserList<int>* portalList)
{
    if (m_startCluster == -1)
    {
        m_query->setError(5);
        return;
    }

    m_traverse.FUN_14290fc00(ClusterPathNode(m_startNodeIdx, 1.0f), 0.0f);
    MappedTome mappedTome = m_query->getDefaultTome();

    while (!m_traverse.isEmpty())
    {
        float accumulatedDist;
        ClusterPathNode n = m_traverse.removeFirst(accumulatedDist);

        Vector3 source;
        int currentCluster;
        int parentPortal;

        if (n.index == m_startNodeIdx)
        {
            source = m_startPos;
            currentCluster = m_startCluster;
            parentPortal = -1;
        }
        else
        {
            int tomeIdx = m_query->getState()->findTomeByClusterPortal(n.index);
            int oldIdx = mappedTome.getIndex();
            if (tomeIdx != mappedTome.getIndex())
            {
                m_query->getState()->mapTome(mappedTome, tomeIdx);
                m_clusterPortals.setArray(mappedTome.getTome()->getClusterPortals());
                m_extClusterPortals.setArray(mappedTome.getExtPortals());
            }

            int localIdx = mappedTome.mapGlobalClusterPortal(n.index);
            bool isExternal = localIdx >= mappedTome.getTome()->getNumClusterPortals();
            Portal currentPortal;
            if (isExternal)
                m_extClusterPortals.get(currentPortal, localIdx - mappedTome.getTome()->getNumClusterPortals());
            else
                m_clusterPortals.get(currentPortal, localIdx);

            tomeIdx = isExternal ? currentPortal.getTargetIndex() : mappedTome.getIndex();
            currentCluster = currentPortal.getTargetCluster();

            if (tomeIdx != mappedTome.getIndex())
            {
                m_query->getState()->mapTome(mappedTome, tomeIdx);
                m_clusterPortals.setArray(mappedTome.getTome()->getClusterPortals());
                m_extClusterPortals.setArray(mappedTome.getExtPortals());
            }

            if (mappedTome.getIndex() != oldIdx)
            {
                m_clusters.setArray(mappedTome.getTome()->getClusterNodes());
                m_extClusters.setArray(mappedTome.getExtClusterNodes());
            }

            source = mappedTome.getTome()->FUN_14290dc50(currentPortal);
            parentPortal = n.index;
        }

        ClusterNode clusterNode;
        ExtClusterNode extClusterNode;
        m_clusters.get(clusterNode, currentCluster);
        if (m_extClusters.getCount())
            m_extClusters.get(extClusterNode, currentCluster);

        int globalCluster = mappedTome.mapLocalCluster(currentCluster);
        if (clusterList)
        {
            if (!testAndSetBit(m_visited, globalCluster))
            {
                if (!clusterList->pushBack(globalCluster))
                {
                    m_query->setError(2);
                    return;
                }
                if (distanceList && !distanceList->pushBack(accumulatedDist))
                {
                    m_query->setError(2);
                    return;
                }
                if (scaleList && !scaleList->pushBack(n.modifier))
                {
                    m_query->setError(2);
                    return;
                }
                if (portalList && !portalList->pushBack(parentPortal))
                {
                    m_query->setError(2);
                    return;
                }
            }
        }

        for (int i = 0; i < clusterNode.getPortalCount() + extClusterNode.getPortalCount(); i++)
        {
            Portal targetPortal;
            ClusterPathNode target;
            if (i >= clusterNode.getPortalCount())
            {
                int idx = i - clusterNode.getPortalCount() + extClusterNode.getPortalIndex();
                m_extClusterPortals.get(targetPortal, idx);
                target.index = mappedTome.mapLocalClusterPortal(mappedTome.getTome()->getNumClusterPortals() + idx);
            }
            else
            {
                int idx = i + clusterNode.getPortalIndex();
                m_clusterPortals.get(targetPortal, idx);
                target.index = mappedTome.mapLocalClusterPortal(idx);
            }
            target.modifier = n.modifier;

            if (m_traverse.isNodeClosed(target))
                continue;

            if (!isLinkActive(m_query, targetPortal))
                continue;

            Vector3 center = mappedTome.getTome()->FUN_14290dc50(targetPortal);
            if (n.index == m_startNodeIdx && m_startFromPortal)
                source = center;

            float dist = accumulatedDist + n.modifier * (center - source).length();
            if (!addGateCost(m_query, targetPortal, dist, target.modifier))
                return;

            if (dist > m_maxDistance)
                continue;

            m_traverse.FUN_14290fc00(target, dist);
            if (m_traverse.getSize() >= UMBRA_OPENSET_LIMIT)
            {
                m_query->setError(2);
                return;
            }
        }
    }
}

} // namespace Umbra
}   // namespace f4m_14290c820
