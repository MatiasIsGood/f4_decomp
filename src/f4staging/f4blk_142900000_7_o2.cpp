// src/f4staging/f4blk_142900000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x142907020
namespace f4m_142907020 {
struct Entry
{
    uint64_t field0;
    uint32_t field8;
    volatile uint32_t offset;
};

struct IndexedTable
{
    uint64_t field0;
    Entry* entries;
    uint64_t field10;
    uint8_t* volatile data;
};

struct Flags
{
    uint32_t value;
    uint16_t field4;
    uint16_t field6;
};

struct DataTable
{
    uint64_t field0;
    uint8_t* values;
    uint64_t field10;
    int32_t field18;
    int32_t field1c;
    int32_t field20;
    int32_t field24;
    int32_t stride;
};

unsigned char FUN_142904c60(void*, void*, void*);

bool FUN_142907020(void* a, IndexedTable* b, uint32_t* c, Flags* d, bool e, DataTable* f, const uint32_t* g, bool h)
{
    uint32_t flags = d->value;
    uint32_t index = flags & 0x3ffffff;

    if (!e)
    {
        Entry* entry = b->entries;
        if (entry != 0)
        {
            uint8_t* base = b->data;
            uint32_t offset = entry->offset;
            int64_t signedIndex = (int32_t)index;
            base += offset;
            index = *(uint32_t*)(base + signedIndex * 4);
        }
    }

    if ((((uint8_t)(flags >> 27) & 1)) != 0)
    {
        if (FUN_142904c60(a, b, d) == 0)
            return false;
    }

    *c = index;
    uint32_t second = d->field6;
    c[1] = second;
    int64_t scaled = (int64_t)f->stride * (int64_t)(int32_t)index;
    int32_t total = *(int32_t*)(f->values + scaled) + (int32_t)second;
    c[2] = (uint32_t)total;

    if (h)
    {
        int64_t wordIndex = (int64_t)total >> 5;
        uint32_t bitIndex = (uint32_t)total & 0x1f;
        uint32_t word = g[wordIndex];
        return (word & (1u << bitIndex)) == 0;
    }

    return true;
}
}   // namespace f4m_142907020

// @f4 0x142907110
#pragma push_macro("UMBRA_ALIGNED")
#pragma push_macro("UMBRA_ASSERT")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma push_macro("UMBRA_BITVECTOR_DWORDS")
#pragma push_macro("UMBRA_BITVECTOR_SIZE")
#pragma push_macro("UMBRA_COMPUTATION_STRING_LENGTH")
#pragma push_macro("UMBRA_FORCE_INLINE")
#pragma push_macro("UMBRA_INLINE")
#pragma push_macro("UMBRA_MAX_USER_CLIP_PLANES")
#pragma push_macro("UMBRA_PORTAL_RASTER_SIZE")
#pragma push_macro("UMBRA_PORTAL_REFERENCE_RASTER_SIZE")
namespace f4m_142907110 {
namespace Umbra
{

typedef uint8_t   UINT8;
typedef uint16_t  UINT16;
typedef uint32_t  UINT32;
typedef int32_t   INT32;
typedef uintptr_t UINTPTR;

#define UMBRA_FORCE_INLINE __forceinline
#define UMBRA_INLINE __inline
#define UMBRA_ASSERT(x) ((void)0)
#define UMBRA_ALIGNED(X) __declspec(align(X))
#define UMBRA_ATTRIBUTE_ALIGNED16(T) UMBRA_ALIGNED(16) T

#define UMBRA_BITVECTOR_DWORDS(N) (((N) + 31) >> 5)
#define UMBRA_BITVECTOR_SIZE(N) (UMBRA_BITVECTOR_DWORDS(N) * sizeof(UINT32))

#define UMBRA_PORTAL_RASTER_SIZE 64
#define UMBRA_PORTAL_REFERENCE_RASTER_SIZE 64
#define UMBRA_MAX_USER_CLIP_PLANES 16
#define UMBRA_COMPUTATION_STRING_LENGTH 128

template <class T> static inline const T& min2(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> static inline const T& max2(const T& a, const T& b) { return a >= b ? a : b; }

typedef __m128  SIMDRegister;
typedef __m128i SIMDRegister32;

class Vector3
{
public:
    enum Empty { NO_INIT };
    float x, y, z;

    UMBRA_FORCE_INLINE explicit Vector3(Empty) {}
    UMBRA_FORCE_INLINE Vector3(void) : x(0.0f), y(0.0f), z(0.0f) {}
    UMBRA_FORCE_INLINE Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    UMBRA_FORCE_INLINE Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    UMBRA_FORCE_INLINE const float& operator[](int i) const { return (&x)[i]; }
    UMBRA_FORCE_INLINE float& operator[](int i) { return (&x)[i]; }
};

UMBRA_FORCE_INLINE Vector3 operator+(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

UMBRA_FORCE_INLINE Vector3 operator-(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

UMBRA_FORCE_INLINE Vector3 operator*(const Vector3& v, const float s)
{
    return Vector3(v.x * s, v.y * s, v.z * s);
}

UMBRA_FORCE_INLINE Vector3 operator*(const float s, const Vector3& v)
{
    return Vector3(v.x * s, v.y * s, v.z * s);
}

UMBRA_FORCE_INLINE float dot(const Vector3& v1, const Vector3& v2)
{
    return (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);
}

class Vector4
{
public:
    float x, y, z, w;

    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE explicit Vector4(Empty) {}
    UMBRA_FORCE_INLINE Vector4(void) : x(0), y(0), z(0), w(0) {}
    UMBRA_FORCE_INLINE Vector4(float cx, float cy, float cz, float cw) : x(cx), y(cy), z(cz), w(cw) {}
    UMBRA_FORCE_INLINE Vector4(const Vector3& s, float cw) : x(s.x), y(s.y), z(s.z), w(cw) {}
    UMBRA_FORCE_INLINE Vector4(const Vector4& s) : x(s.x), y(s.y), z(s.z), w(s.w) {}
    UMBRA_FORCE_INLINE Vector4& set(float cx, float cy, float cz, float cw)
    {
        x = cx, y = cy, z = cz, w = cw;
        return *this;
    }
};

class Vector4i
{
public:
    int32_t i, j, k, l;
    UMBRA_FORCE_INLINE Vector4i(void) : i(0), j(0), k(0), l(0) {}
};

class Matrix4x4
{
private:
    float m[4][4];
public:
    UMBRA_FORCE_INLINE Vector4 transform(const Vector4& s) const
    {
        return Vector4(
            s.x * m[0][0] + s.y * m[0][1] + s.z * m[0][2] + s.w * m[0][3],
            s.x * m[1][0] + s.y * m[1][1] + s.z * m[1][2] + s.w * m[1][3],
            s.x * m[2][0] + s.y * m[2][1] + s.z * m[2][2] + s.w * m[2][3],
            s.x * m[3][0] + s.y * m[3][1] + s.z * m[3][2] + s.w * m[3][3]);
    }
};

class DataPtr
{
public:
    DataPtr(void) : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!(void) const { return m_offset == 0; }
    const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray
{
public:
    DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}

    bool operator!(void) const { return !m_ofs; }

    template <class T>
    void getElem(T& elem, int idx) const
    {
        const void* addr = m_ofs.getAddrNoCheck(m_base);
        elem = *((const T*)addr + idx);
    }

    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

struct SerializedTreeData
{
    UINT32  m_nodeCount_mapWidth;
    DataPtr m_treeData;
    DataPtr m_map;
    UINT32  m_numSplitValues;
    DataPtr m_splitValues;
};

class Query
{
public:
    enum ErrorCode
    {
        ERROR_OK                    = 0,
        ERROR_OUTSIDE_SCENE         = 2,
        ERROR_INVALID_ARGUMENT      = 3,
        ERROR_UNSUPPORTED_OPERATION = 7
    };

    enum DebugFlags
    {
        DEBUGFLAG_VISIBILITY_LINES  = (1 << 6)
    };

    enum SpuUsage
    {
        SPU_USAGE_NONE = 0
    };
};

class Cell
{
public:
    bool valid(void) const { return (slotIdx != -1) && (index != -1); }
    int slotIdx;
    int index;
};

class ImpTile
{
public:
    DataArray getCellNodes(void) const;
    float getPortalExpand(void) const;
};

class MappedTile
{
public:
    MappedTile(void) : m_tile(0), m_extTile(0) {}
    const ImpTile* getTile(void) const { return m_tile; }
private:
    void* m_mappedTome[5];
    const ImpTile* m_tile;
    const void* m_extTile;
    int m_localSlot;
};

class ImpTome
{
public:
    void* getBase(void) const { return (void*)this; }
    DataArray getCellStarts(void) const { return DataArray(getBase(), m_cellStarts, sizeof(int), m_numTiles + 1); }
    int getCellStart(int slot) const { int i; getCellStarts().getElem(i, slot); return i; }
    int getNumCells(void) const
    {
        if (!getCellStarts())
            return 0;
        int i;
        getCellStarts().getElem(i, m_numTiles);
        return i;
    }

private:
    UINT32              m_versionMagic;
    UINT32              m_crc32;
    UINT32              m_size;
    float               m_lodBaseDistance;
    UINT32              m_flags;

    Vector3             m_treeMin;
    Vector3             m_treeMax;
    SerializedTreeData  m_tileTree;

    int                 m_numObjects;
    DataPtr             m_objBounds;
    DataPtr             m_objDistances;
    DataPtr             m_userIDStarts;
    DataPtr             m_userIDs;

    UINT32              m_listWidths;
    DataPtr             m_objectLists;
    int                 m_objectListSize;
    DataPtr             m_clusterLists;
    int                 m_clusterListSize;

    int                 m_numGates;
    DataPtr             m_gateIndexMap;
    DataPtr             m_gateVertices;
    int                 m_numGateVertices;
    DataPtr             m_gateIndices;

    int                 m_numClusters;
    DataPtr             m_clusters;
    DataPtr             m_clusterPortals;
    DataPtr             m_cellStarts;

    int                 m_numLeafTiles;
    int                 m_numTiles;
    int                 m_bitsPerSlotPath;
    DataPtr             m_slotPaths;
    DataPtr             m_tileLodLevels;
    DataPtr             m_tiles;
    DataPtr             m_tileMatchingData;
    DataPtr             m_matchingTrees;
    int                 m_numMatchingTrees;

    int                 m_numTomes;
    DataPtr             m_tomeClusterStarts;
    DataPtr             m_tomeClusterPortalStarts;

    char                m_computationString[UMBRA_COMPUTATION_STRING_LENGTH];

    DataPtr             m_objectDepthmaps;
    DataPtr             m_depthmapFaces;
    DataPtr             m_depthmapPalettes;
    int                 m_numFaces;

    int                 m_pad[1];
};

class DebugRenderer;
class ImpTomeCollection;
class ArrayMapper
{
public:
    void* m_opaque[8];
};

class StackAlloc
{
private:
    StackAlloc* m_parent;
    UINT8*      m_start;
    UINT8*      m_end;
    UINT8*      m_cur;
    size_t      m_min;
};

class TagManager
{
private:
    UINT32 m_head;
    UINT32 m_val;
};

class Tag
{
private:
    TagManager* m_mgr;
    UINT32      m_value;
};

class TomeContext;

class MappedTome
{
private:
    int                m_idx;
    const TomeContext* m_ctx;
    const ImpTome*     m_tome;
    const void*        m_base;
    int                m_clusterStart;
    int                m_clusterPortalStart;
    int                m_numClusterPortals;
};

class QueryState
{
public:
    const ImpTome* getRootTome(void) const { return m_tome; }
    DebugRenderer* getDebugRenderer(void) const { return m_debug; }

private:
    const ImpTome*           m_tome;
    const ImpTomeCollection* m_collection;
    ArrayMapper*             m_tiles;
    const UINT32*            m_portalStates;
    const float*             m_gateCosts;
    bool                     m_gateCostAdd;
    ArrayMapper*             m_tilePaths;
    int                      m_bitsPerTilePath;
    DebugRenderer*           m_debug;
    StackAlloc               m_queryStack;
    StackAlloc               m_workStack;
    StackAlloc*              m_curStack;
    TagManager               m_tags;
    Query::SpuUsage          m_spuUsage;
    MappedTome               m_mappedTome;
};

class QueryContext
{
public:
    Cell findCell(const Vector3& coord);
    void mapTile(MappedTile& accessor, int idx);
    void unmapTile(MappedTile& accessor);
    void clearDepth(void* buf);
    bool debugEnabled(UINT32 flag) const { return m_state->getDebugRenderer() && (m_debugFlags & flag); }
    const ImpTome* getTome(void) const { return m_state->getRootTome(); }
    void FUN_142903100(const Vector3& start, const Vector3& end, const Vector4& color);

private:
    struct TileCache;

    QueryState* m_state;
    StackAlloc  m_stack;
    UINT32      m_numMappedTiles;
    UINT32      m_error;
    UINT32      m_debugFlags;
    Tag         m_tagHead;
    TagManager  m_tags;
    UINT32      m_fpState;
    TileCache*  m_tileCache;
    int*        m_intStats;
};

enum
{
    NumFrustumPlanes   = 6,
    MaxTotalClipPlanes = NumFrustumPlanes + UMBRA_MAX_USER_CLIP_PLANES
};

class UMBRA_ATTRIBUTE_ALIGNED16(Transformer)
{
public:
    const Matrix4x4& getWorldToClip(void) const { return m_worldToClip; }
    bool             isOrtho(void) const { return m_isOrtho; }

private:
    Matrix4x4    UMBRA_ATTRIBUTE_ALIGNED16(m_worldToClip);
    Matrix4x4    UMBRA_ATTRIBUTE_ALIGNED16(m_worldToClipTranspose);
    Vector4      m_frustumPlanes[MaxTotalClipPlanes];
    SIMDRegister m_clipPlanesSIMD[MaxTotalClipPlanes];
    SIMDRegister m_clipPlaneClass[MaxTotalClipPlanes];
    Vector3      m_cameraPos;
    INT32        m_planeCount;
    UINT32       m_depthRange;
    bool         m_flipPortalWinding;
    SIMDRegister m_predictionSIMD;
    bool         m_hasPrediction;
    int          m_planeIndices[MaxTotalClipPlanes];
    SIMDRegister m_frustumBoundsMinSIMD;
    SIMDRegister m_frustumBoundsMaxSIMD;
    SIMDRegister m_zeroPlane;
    bool         m_hasFarPlane;
    bool         m_isOrtho;
    Vector4i     UMBRA_ATTRIBUTE_ALIGNED16(m_scissor);
    int          m_threadId;
    int          m_numThreads;
    int          m_xSplits;
};

class UMBRA_ATTRIBUTE_ALIGNED16(ImpOcclusionBuffer)
{
public:
    enum
    {
        BlockSizeLog2     = 2,
        BlockSize         = (1 << BlockSizeLog2),
        PixelsPerBlock    = (BlockSize * BlockSize),
        BlockBufferStride = (UMBRA_PORTAL_RASTER_SIZE / BlockSize) * (BlockSize * BlockSize)
    };

    static UMBRA_FORCE_INLINE float getMaxDepth()
    {
        return 1.f;
    }

    UMBRA_INLINE void writeDepth(float depth, int x, int y)
    {
        int ofs = getPixelOffset(x, y);
        reinterpret_cast<float*>(m_depthBuffer)[ofs] = depth;
    }

    static UMBRA_INLINE int getPixelOffset(int x, int y)
    {
        int ofs = (y >> BlockSizeLog2) * BlockBufferStride + (x >> BlockSizeLog2) * PixelsPerBlock;
        ofs += (y & 3) * BlockSize + (x & 3);
        return ofs;
    }

private:
    Transformer m_transformer;
    void*       m_depthBuffer;
    bool        m_isValid;
};

template <typename ELEM>
class UserList
{
private:
    ELEM* m_buf;
    int   m_capacity;
    int   m_size;
};

class VisibilityResult
{
public:
    QueryContext*       m_ctx;
    UserList<int>*      m_objects;
    UserList<int>*      m_clusters;
    UINT32*             m_processedObjectVector;
    UINT32*             m_visibleObjectVector;
    UINT32*             m_clusterVector;
    ImpOcclusionBuffer* m_occlusionBuffer;
    const void*         m_inputDepthBuffer;
    UserList<float>     m_objectDistances;
    UserList<float>     m_objectContributions;

private:
    UINTPTR             m_remoteOcclusionBuffer;
};

struct PortalNode
{
    PortalNode(int slot, int local, int global) : slot(slot), local(local), global(global) {}
    PortalNode(void) : slot(-1) {}

    int slot;
    int local;
    int global;
};

class PortalRayTracer
{
public:
    Query::ErrorCode execute(VisibilityResult& result);

private:
    enum
    {
        PRT_STACK_SIZE = 256
    };

    struct StackItem
    {
        float      t;
        PortalNode node;
    };

    Query::ErrorCode FUN_142907ea0(PortalNode& start);
    void             initTraverse(const PortalNode& start);
    void             FUN_142908ca0(void);

    QueryContext*     m_query;
    Vector3           m_start;
    Transformer*      m_transformer;
    Matrix4x4         m_clipToWorld;
    UINT32*           m_visitedCells;
    VisibilityResult* m_result;
    Vector3           m_scaleVector0;
    Vector3           m_scaleVector1;
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(start4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(dir4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(oneDivDir4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(oneDivDotDirDir4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(scaleVector);
    Vector3           dir;
    Vector3           oneDivDir;
    float             oneDivDotDirDir;
    float             maxT;
    float             m_farClipZ;
    float             m_portalExpand;
    SIMDRegister      m_distanceScaleSqr;
    float             m_minContribution;
    StackItem         m_stack[PRT_STACK_SIZE];
    int               m_stackSize;
    ArrayMapper       m_objBounds;
    ArrayMapper       m_objDist;
};

inline Query::ErrorCode PortalRayTracer::FUN_142907ea0(PortalNode& startNode)
{
    Cell startCell = m_query->findCell(m_start);
    if (!startCell.valid())
        return Query::ERROR_OUTSIDE_SCENE;

    MappedTile mappedTile;
    m_query->mapTile(mappedTile, startCell.slotIdx);
    const ImpTile* tile = mappedTile.getTile();
    if (!tile->getCellNodes())
    {
        m_query->unmapTile(mappedTile);
        return Query::ERROR_INVALID_ARGUMENT;
    }

    m_portalExpand = tile->getPortalExpand();
    startNode.slot = startCell.slotIdx;
    startNode.local = startCell.index;
    startNode.global = startCell.index + m_query->getTome()->getCellStart(startNode.slot);
    m_query->unmapTile(mappedTile);

    if (m_result->m_occlusionBuffer)
        m_query->clearDepth(m_result->m_occlusionBuffer);

    return Query::ERROR_OK;
}

inline void PortalRayTracer::initTraverse(const PortalNode& start)
{
    m_stackSize = 1;
    m_stack[0].node = start;
    m_stack[0].t = 0.f;
    memset(m_visitedCells, 0, UMBRA_BITVECTOR_SIZE(m_query->getTome()->getNumCells()));
}

// src: reasoned from Umbra::PortalRayTracer layout and neighbor symbols
Query::ErrorCode PortalRayTracer::execute(VisibilityResult& result)
{
    if (m_transformer->isOrtho())
        return Query::ERROR_UNSUPPORTED_OPERATION;

    m_result = &result;
    PortalNode start;

    Query::ErrorCode err = FUN_142907ea0(start);
    if (err == Query::ERROR_OK)
    {
        for (int y = 0; y < UMBRA_PORTAL_REFERENCE_RASTER_SIZE; y++)
        for (int x = 0; x < UMBRA_PORTAL_REFERENCE_RASTER_SIZE; x++)
        {
            Vector4 pf((x + 0.5f) / UMBRA_PORTAL_REFERENCE_RASTER_SIZE * 2.f - 1.f,
                       (y + 0.5f) / UMBRA_PORTAL_REFERENCE_RASTER_SIZE * 2.f - 1.f,
                       m_farClipZ,
                       1.f);

            Vector4 pf2 = m_clipToWorld.transform(pf);
            pf2.x /= pf2.w;
            pf2.y /= pf2.w;
            pf2.z /= pf2.w;

            dir = Vector3(pf2.x, pf2.y, pf2.z) - m_start;
            oneDivDir = Vector3(1.f / dir.x, 1.f / dir.y, 1.f / dir.z);
            oneDivDotDirDir = 1.f / dot(dir, dir);
            maxT = 0.f;

            dir4.set(dir.x, dir.y, dir.z, 1.f);
            start4.set(m_start.x, m_start.y, m_start.z, 1.f);
            oneDivDir4.set(oneDivDir.x, oneDivDir.y, oneDivDir.z, 1.f);
            oneDivDotDirDir4.set(oneDivDotDirDir, oneDivDotDirDir, oneDivDotDirDir, 1.f);

            initTraverse(start);
            FUN_142908ca0();

            if (m_result->m_occlusionBuffer)
            {
                float depth;
                if (maxT >= 1.f)
                    depth = ImpOcclusionBuffer::getMaxDepth();
                else
                {
                    Vector4 v = m_transformer->getWorldToClip().transform(Vector4(m_start + maxT * dir, 1.f));
                    depth = max2(0.f, v.z / v.w);
                }
                m_result->m_occlusionBuffer->writeDepth(depth, x, y);
            }

            if (m_query->debugEnabled(Query::DEBUGFLAG_VISIBILITY_LINES))
            {
                Vector3 end = m_start + dir * maxT;
                m_query->FUN_142903100(m_start, end, Vector4(1, 1, 1, 1));
                m_query->FUN_142903100(end + m_scaleVector0 * maxT, end + m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
                m_query->FUN_142903100(end - m_scaleVector0 * maxT, end - m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
                m_query->FUN_142903100(end + m_scaleVector0 * maxT, end - m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
                m_query->FUN_142903100(end - m_scaleVector0 * maxT, end + m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
            }
        }
    }

    return err;
}

} // namespace Umbra
}   // namespace f4m_142907110
#pragma pop_macro("UMBRA_ALIGNED")
#pragma pop_macro("UMBRA_ASSERT")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma pop_macro("UMBRA_BITVECTOR_DWORDS")
#pragma pop_macro("UMBRA_BITVECTOR_SIZE")
#pragma pop_macro("UMBRA_COMPUTATION_STRING_LENGTH")
#pragma pop_macro("UMBRA_FORCE_INLINE")
#pragma pop_macro("UMBRA_INLINE")
#pragma pop_macro("UMBRA_MAX_USER_CLIP_PLANES")
#pragma pop_macro("UMBRA_PORTAL_RASTER_SIZE")
#pragma pop_macro("UMBRA_PORTAL_REFERENCE_RASTER_SIZE")

// @f4 0x142907a00
namespace f4m_142907a00 {
extern "C" __declspec(align(16)) const float DAT_1430a0900[4];

// src: PDB 1.10.155
struct UmbraVector3 { float x, y, z; };
// src: PDB 1.10.155
struct UmbraPortalBounds { __m128 plane[6]; };

// src: PDB 1.10.155  (Umbra::getBounds)
void FUN_142907a00(const UmbraVector3& from, const UmbraVector3& to, UmbraPortalBounds& bounds)
{
    __m128 v;
    v.m128_u32[3] = 0x3f800000;
    v.m128_f32[0] = from.x;
    v.m128_f32[1] = from.y;
    v.m128_f32[2] = from.z;
    __m128 start = v;

    v.m128_u32[3] = 0x3f800000;
    v.m128_f32[0] = to.x;
    v.m128_f32[1] = to.y;
    v.m128_f32[2] = to.z;
    __m128 end = v;

    __m128 delta = _mm_mul_ps(_mm_sub_ps(end, start), *(__m128*)DAT_1430a0900);

    bounds.plane[3] = _mm_shuffle_ps(delta, delta, 0);
    bounds.plane[4] = _mm_shuffle_ps(delta, delta, 0x55);
    bounds.plane[5] = _mm_shuffle_ps(delta, delta, 0xaa);
    bounds.plane[0] = _mm_shuffle_ps(start, start, 0);
    bounds.plane[1] = _mm_shuffle_ps(start, start, 0x55);
    bounds.plane[2] = _mm_shuffle_ps(start, start, 0xaa);
}
}   // namespace f4m_142907a00

// @f4 0x142907ab0
namespace f4m_142907ab0 {
struct Object;

struct Object
{
    float m0;
    float m4;
    float m8;
    float m10;
    float mc;
    float m14;
    uint8_t pad18[0x20];
    int m38;
};

struct StackObj50
{
    int m0;
    int m4;
    int m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float m10;
    float mc;
    float m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
};

void FUN_1428a55a0(void*, void*, void*, void*);

struct StackPair1_142907ab0
{
    StackObj20 tmp;
    StackObj50 tmp2;
};

void FUN_142907ab0(Object* __restrict apArg1, void* apArg2, void* apArg3, int apArg4)
{
    StackPair1_142907ab0 pair1;
    void* __restrict value = (uint8_t*)apArg1 + ((unsigned __int64)(unsigned int)apArg1->m38);
    float value2 = apArg1->m4;
    pair1.tmp.m0 = apArg1->m0;
    float value3 = apArg1->m8;
    pair1.tmp.m4 = value2;
    float value4 = apArg1->m10;
    int value5 = ((int*)value)[(__int64)apArg4 * 9];
    pair1.tmp.m18 = value5;
    pair1.tmp.m8 = value3;
    pair1.tmp.m1c = ((int*)value)[(__int64)apArg4 * 9 + 1];
    int value7 = ((unsigned int*)value)[(__int64)apArg4 * 9 + 2];
    float value6 = apArg1->mc;
    pair1.tmp.m10 = value4;
    pair1.tmp.m20 = value7;
    pair1.tmp.m14 = apArg1->m14;
    pair1.tmp.mc = value6;
    pair1.tmp.m24 = (((int*)value)[(__int64)apArg4 * 9 + 3]);
    pair1.tmp.m28 = ((int*)value)[(__int64)apArg4 * 9 + 4];
    pair1.tmp.m2c = ((int*)value)[(__int64)apArg4 * 9 + 5];
    pair1.tmp2.m0 = ((int*)value)[(__int64)apArg4 * 9 + 6];
    pair1.tmp2.m4 = ((int*)value)[(__int64)apArg4 * 9 + 7];
    pair1.tmp2.m8 = ((int*)value)[(__int64)apArg4 * 9 + 8];
    FUN_1428a55a0(&pair1.tmp2, &pair1.tmp, apArg2, apArg3);
}
}   // namespace f4m_142907ab0

// @f4 0x142907e00
namespace f4m_142907e00 {
namespace Umbra
{
// Type and member names are guesses, inferred from tile mapping and the portal ranges.
struct Vector3
{
    float x, y, z;
};

struct ImpTile
{
    Vector3 boundsMin, boundsMax;
    uint32_t treeNodeInfo;
    uint32_t treeDataOffset;
    uint32_t cellMapOffset;
    uint32_t uiUnknown24; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown2C; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    uint16_t cellCount;
    uint32_t cellOffset;
    uint32_t portalOffset;
};

struct ExternalTile
{
    int tomeIndex;
    uint32_t uiUnknown04; // meaning unknown
    uint32_t cellOffset;
    uint32_t portalOffset;
};

struct MappedTile
{
    int tomeIndex;
    const void* mapping;
    const void* tome;
    const void* collection;
    uint32_t uiUnknown20; // meaning unknown
    uint32_t uiUnknown24; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    const ImpTile* tile;
    const ExternalTile* external;
};

struct PortalRange
{
    uint32_t first, count;
};

struct DataArray
{
    const void* base;
    uint32_t offset, elementSize, count;

    DataArray(const void* base, uint32_t offset, uint32_t elementSize, uint32_t count)
        : base(base), offset(offset), elementSize(elementSize), count(count) {}
};

struct PortalIterator
{
    uint64_t uiUnknown00; // meaning unknown
    const char* portals;
    uint32_t count;
    DataArray external;
    bool bUnknown30; // meaning unknown
};

uint32_t FUN_142907e00(PortalIterator& it, const MappedTile& mapped,
                       const PortalRange& local, const PortalRange* outside)
{
    it.external.count = 0;
    it.bUnknown30 = false;
    if (outside && mapped.external && mapped.external->cellOffset) {
        it.external = DataArray(mapped.collection, mapped.external->portalOffset + outside->first * 16,
                                16, outside->count);
    }

    const ImpTile* tile = mapped.tile;
    uint32_t offset = tile->portalOffset + local.first * 16;
    uint32_t count = local.count;
    it.portals = offset == 0 ? 0 : reinterpret_cast<const char*>(tile) + offset;
    it.count = it.portals ? count : 0;
    _mm_prefetch(it.portals, _MM_HINT_T0);
    return it.count + it.external.count;
}
}
}   // namespace f4m_142907e00
