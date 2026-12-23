// src/f4staging/f4blk_142550000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x14255e040
namespace f4m_14255e040 {
class BSNavmesh;
class NiPoint3;

enum { kInvalidNavmeshIndex = 0xffff };

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* mesh, uint16_t triangleIndex) : navmesh(mesh), triangle(triangleIndex) {}

    BSNavmesh* navmesh;
    uint16_t triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() : BSFastNavmeshTriHandle(0, kInvalidNavmeshIndex), edge(-1) {}
    BSFastNavmeshEdgeHandle(BSNavmesh* mesh, uint16_t triangleIndex, int edgeIndex)
        : BSFastNavmeshTriHandle(mesh, triangleIndex), edge(edgeIndex)
    {}

    bool IsValid() const;

    int edge;
};

struct BSNavmeshTriangle {
    bool HasPortal(int edge) const { return ((edgeFlags >> edge) & 1u) != 0; }
    bool HasCover(int edge) const { return (edgeFlags & (0x10000u << edge)) > 0; }

    void SetInternalEdge(int edge, uint16_t triangle)
    {
        edgeFlags &= ~(1u << edge);
        adjacentTriangles[edge] = triangle;
    }

    void SetPortalEdge(int edge, uint16_t portal)
    {
        edgeFlags |= 1u << edge;
        adjacentTriangles[edge] = portal;
    }

    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSNavmeshTriangleArray : public BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> {};

struct BSIntrusiveRefCounted {
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
    uint16_t AddTriangle(const BSNavmeshTriangle& triangle);
    void CloneTriangleSettings(uint16_t source, uint16_t destination);
    uint16_t GetCoverIndexForEdge(uint16_t triangle, int edge) const;
    void SetPortalSwap(uint16_t sourceTriangle, int sourceEdge, uint16_t targetTriangle, int targetEdge);

    BSNavmeshTriangle& Triangle(uint16_t index) { return triangles[index]; }
    uint32_t TriangleCount() const { return triangles.size; }

private:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> vertices;
    BSNavmeshTriangleArray triangles;
};

inline bool BSFastNavmeshEdgeHandle::IsValid() const
{
    return navmesh && triangle < navmesh->TriangleCount() && static_cast<unsigned int>(edge) <= 2;
}

class BSNavmeshObstacleCutter {
    void BreakTriangleWithInteriorVert(BSNavmesh& navmesh, uint16_t triangle, uint16_t interiorVertex);
    void SetEdge(BSNavmesh& navmesh, uint16_t triangle, int edge, uint16_t adjacentTriangle);
    void AddCoverToEdge(BSNavmesh& navmesh, uint16_t triangle, int edge, uint16_t cover);
    void DisableTriangle(BSNavmesh& navmesh, uint16_t triangle);
};

// src: PC_PDB_2019 0x14255e040
void BSNavmeshObstacleCutter::BreakTriangleWithInteriorVert(BSNavmesh& navmesh, uint16_t triangle,
                                                         uint16_t interiorVertex)
{
    const uint16_t vertexA = navmesh.Triangle(triangle).vertices[0];
    const uint16_t vertexB = navmesh.Triangle(triangle).vertices[1];
    const uint16_t vertexC = navmesh.Triangle(triangle).vertices[2];

    BSFastNavmeshEdgeHandle matchingAB;
    BSFastNavmeshEdgeHandle matchingBC;
    BSFastNavmeshEdgeHandle matchingCA;
    BSNavmesh::GetMatchingEdge(BSFastNavmeshEdgeHandle(&navmesh, triangle, 0), matchingAB);
    BSNavmesh::GetMatchingEdge(BSFastNavmeshEdgeHandle(&navmesh, triangle, 1), matchingBC);
    BSNavmesh::GetMatchingEdge(BSFastNavmeshEdgeHandle(&navmesh, triangle, 2), matchingCA);

    BSNavmeshTriangle triangleAB;
    BSNavmeshTriangle triangleBC;
    BSNavmeshTriangle triangleCA;
    triangleAB.vertices[0] = vertexA;
    triangleAB.vertices[1] = vertexB;
    triangleAB.vertices[2] = interiorVertex;
    triangleBC.vertices[0] = interiorVertex;
    triangleBC.vertices[1] = vertexB;
    triangleBC.vertices[2] = vertexC;
    triangleCA.vertices[0] = vertexA;
    triangleCA.vertices[1] = interiorVertex;
    triangleCA.vertices[2] = vertexC;

    const uint16_t indexAB = navmesh.AddTriangle(triangleAB);
    const uint16_t indexBC = navmesh.AddTriangle(triangleBC);
    const uint16_t indexCA = navmesh.AddTriangle(triangleCA);
    navmesh.CloneTriangleSettings(triangle, indexAB);
    navmesh.CloneTriangleSettings(triangle, indexBC);
    navmesh.CloneTriangleSettings(triangle, indexCA);

    const BSNavmeshTriangle& original = navmesh.Triangle(triangle);
    BSNavmeshTriangle& splitAB = navmesh.Triangle(indexAB);
    BSNavmeshTriangle& splitBC = navmesh.Triangle(indexBC);
    BSNavmeshTriangle& splitCA = navmesh.Triangle(indexCA);

    splitAB.SetInternalEdge(1, indexBC);
    splitAB.SetInternalEdge(2, indexCA);
    splitBC.SetInternalEdge(0, indexAB);
    splitBC.SetInternalEdge(2, indexCA);
    splitCA.SetInternalEdge(0, indexAB);
    splitCA.SetInternalEdge(1, indexBC);

    if (!original.HasPortal(0)) {
        if (matchingAB.IsValid()) {
            splitAB.SetInternalEdge(0, matchingAB.triangle);
            SetEdge(navmesh, matchingAB.triangle, matchingAB.edge, indexAB);
        } else {
            splitAB.SetInternalEdge(0, kInvalidNavmeshIndex);
            if (original.HasCover(0)) {
                const uint16_t cover = navmesh.GetCoverIndexForEdge(triangle, 0);
                if (cover != kInvalidNavmeshIndex)
                    AddCoverToEdge(navmesh, indexAB, 0, cover);
            }
        }
    } else {
        splitAB.SetPortalEdge(0, original.adjacentTriangles[0]);
        navmesh.SetPortalSwap(triangle, 0, indexAB, 0);
    }

    if (!original.HasPortal(1)) {
        if (matchingBC.IsValid()) {
            splitBC.SetInternalEdge(1, matchingBC.triangle);
            SetEdge(navmesh, matchingBC.triangle, matchingBC.edge, indexBC);
        } else {
            splitBC.SetInternalEdge(1, kInvalidNavmeshIndex);
            if (original.HasCover(1)) {
                const uint16_t cover = navmesh.GetCoverIndexForEdge(triangle, 1);
                if (cover != kInvalidNavmeshIndex)
                    AddCoverToEdge(navmesh, indexBC, 1, cover);
            }
        }
    } else {
        splitBC.SetPortalEdge(1, original.adjacentTriangles[1]);
        navmesh.SetPortalSwap(triangle, 1, indexBC, 1);
    }

    if (!original.HasPortal(2)) {
        if (matchingCA.IsValid()) {
            splitCA.SetInternalEdge(2, matchingCA.triangle);
            SetEdge(navmesh, matchingCA.triangle, matchingCA.edge, indexCA);
        } else {
            splitCA.SetInternalEdge(2, kInvalidNavmeshIndex);
            if (original.HasCover(2)) {
                const uint16_t cover = navmesh.GetCoverIndexForEdge(triangle, 2);
                if (cover != kInvalidNavmeshIndex)
                    AddCoverToEdge(navmesh, indexCA, 2, cover);
            }
        }
    } else {
        splitCA.SetPortalEdge(2, original.adjacentTriangles[2]);
        navmesh.SetPortalSwap(triangle, 2, indexCA, 2);
    }

    DisableTriangle(navmesh, triangle);
}
}   // namespace f4m_14255e040

// @f4 0x14255e4b0
namespace f4m_14255e4b0 {
// src: PC_PDB_2019 0x14255e4b0

class BSNavmesh;
class BSNavmeshVertex;
class BSNavmeshObstacleUndoData;

class BSNavmeshTriangle
{
public:
    bool IsDisabled() const { return (flags >> 5) & 1; }
    void SetDisabled() { flags |= 0x20; }

    int unk00;          // 0x00
    int unk04;          // 0x04
    int unk08;          // 0x08
    int unk0c;          // 0x0c
    uint32_t flags;     // 0x10
    int unk14;          // 0x14
};

template <class T, class Allocator>
class BSTArray
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(allocator.data)[index];
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

class BSNavmesh
{
public:
    uint64_t refCount;      // 0x00
    void* vtable;           // 0x08
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;       // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;    // 0x28
};

class BSNavmeshObstacleUndoData
{
public:
    void* vtable;           // 0x00
    int refCount;           // 0x08
    int unk0c;              // 0x0c
    int unk10;              // 0x10
    int unk14;              // 0x14
    void* spObstacle;       // 0x18
    int vertexCount;        // 0x20
    int unk24;              // 0x24
    int triangleCount;      // 0x28
    int unk2c;              // 0x2c
    int coverEdgeCount;     // 0x30
    int unk34;              // 0x34
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;    // 0x38
};

class BSNavmeshObstacleCutter
{
public:
    void* spObstacle;                        // 0x00
    BSNavmeshObstacleUndoData* pUndoData;    // 0x08

private:
    void DisableTriangle(BSNavmesh& arNavmesh, unsigned short ausTriIndex);
};

void BSNavmeshObstacleCutter::DisableTriangle(BSNavmesh& arNavmesh, unsigned short ausTriIndex)
{
    if (arNavmesh.Triangles[ausTriIndex].IsDisabled())
        return;

    BSNavmeshTriangle& rTriangle = arNavmesh.Triangles[ausTriIndex];
    if (pUndoData && ausTriIndex < pUndoData->triangleCount)
        AppendValue(pUndoData->OverlappedTriangles, ausTriIndex);

    rTriangle.SetDisabled();
}
}   // namespace f4m_14255e4b0

// @f4 0x14255e580
namespace f4m_14255e580 {
// src: PC_PDB_2019 0x14255e580 (BSPathfinding/BSNavmeshObstacleCutter.cpp)
// BSNavmeshObstacleCutter::AddCoverToEdge: before giving an edge of an original triangle new cover, remember the
// cover index it had (first write wins) so that undoing the cut can restore it.

class BSNavmesh {
public:
    unsigned short GetCoverIndexForEdge(unsigned short aTriIndex, int aEdgeIndex) const;
    void AddCoverToEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short aCoverIndex);
};

// src: PC_PDB_2019 (BSNavmeshTriangleHandle / BSNavmeshEdgeHandle)
struct BSNavmeshTriangleHandle {
    BSNavmeshTriangleHandle(unsigned short aTriIndex) : pNavmesh(0), iTriangle(aTriIndex) {}

    BSNavmesh* pNavmesh;
    unsigned short iTriangle;
};

struct BSNavmeshEdgeHandle {
    BSNavmeshEdgeHandle(unsigned short aTriIndex, int aEdgeIndex) : Triangle(aTriIndex), iEdge(aEdgeIndex) {}

    BSNavmeshTriangleHandle Triangle;
    int iEdge;
};

// BSTHashMap<BSNavmeshEdgeHandle, unsigned short> (BSTScatterTableKernel members by address)
class BSNavmeshEdgeCoverMap {
public:
    struct Entry;
    struct NoOpPreviousValueFunctor {};

    int FUN_1425608e0(Entry* apEntries, unsigned int auiHash, const BSNavmeshEdgeHandle& arKey,
        const unsigned short& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAtIfNotPresent<NoOpPreviousValueFunctor>
    void FUN_142561b40();                                                      // Rehash

    void SetAt(unsigned short aTriIndex, int aEdgeIndex, const unsigned short& arValue)
    {
        unsigned int uiHash = aTriIndex * 4 + aEdgeIndex;
        BSNavmeshEdgeHandle key(aTriIndex, aEdgeIndex);
        NoOpPreviousValueFunctor functor;
        while (!FUN_1425608e0(pEntries, uiHash, key, arValue, functor))
            FUN_142561b40();
    }

    void SetAt(const BSNavmeshEdgeHandle& arKey, const unsigned short& arValue)
    {
        unsigned int uiHash = arKey.Triangle.iTriangle * 4 + arKey.iEdge;
        NoOpPreviousValueFunctor functor;
        while (!FUN_1425608e0(pEntries, uiHash, arKey, arValue, functor))
            FUN_142561b40();
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pSentinel;
    void* pAllocatorPad;
    Entry* pEntries;
};

struct BSNavmeshObstacleUndoData {
    char cHeader[0x28];
    int iOriginalTriangleCount;
    char cData[0xd0 - 0x2c];
    BSNavmeshEdgeCoverMap OriginalCoverMap;
};

class BSNavmeshObstacleCutter {
    void AddCoverToEdge(BSNavmesh& arNavmesh, unsigned short aTriIndex, int aEdgeIndex, unsigned short aCoverIndex);

    void* spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
};

void BSNavmeshObstacleCutter::AddCoverToEdge(BSNavmesh& arNavmesh, unsigned short aTriIndex, int aEdgeIndex, unsigned short aCoverIndex)
{
    if (aTriIndex < pUndoData->iOriginalTriangleCount)
    {
        unsigned short usCover = arNavmesh.GetCoverIndexForEdge(aTriIndex, aEdgeIndex);
        pUndoData->OriginalCoverMap.SetAt(aTriIndex, aEdgeIndex, usCover);
    }
    arNavmesh.AddCoverToEdge(aTriIndex, aEdgeIndex, aCoverIndex);
}
}   // namespace f4m_14255e580

// @f4 0x14255e680
namespace f4m_14255e680 {
class BSNavmesh;
class BSNavmeshInfo;
class BSNavmeshObstacleData;
struct BSNavmeshVertex;

// src: PDB 1.10.155 (struct BSNavmeshTriangle, size 0x18)
struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t uiData;
    uint32_t uiCoverData;

    bool HasEdgeExtraInfo(int aiEdge) const { return (uiData & (1 << aiEdge)) != 0; }
    uint16_t GetTriangle(uint32_t auiEdge) const { return Triangles[auiEdge]; }
    void SetTriangle(uint32_t auiEdge, uint16_t ausTriangle) { Triangles[auiEdge] = ausTriangle; }
    void ClearEdgeExtraInfo(int aiEdge)
    {
        uiData &= ~(1 << aiEdge);
        Triangles[aiEdge] = 0xffff;
    }
};

// src: PDB 1.10.155 (struct BSNavmeshTriHandle)
struct BSNavmeshTriHandle
{
    BSNavmeshInfo* pNavMeshInfo;
    uint16_t usTriIndex;
};

// src: PDB 1.10.155 (struct BSNavmeshEdgeHandle)
struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
    int32_t iEdgeIndex;

    BSNavmeshEdgeHandle(BSNavmeshInfo* apNavMeshInfo, uint16_t ausTriIndex, int32_t aiEdgeIndex)
    {
        pNavMeshInfo = apNavMeshInfo;
        usTriIndex = ausTriIndex;
        iEdgeIndex = aiEdgeIndex;
    }

    bool operator==(const BSNavmeshEdgeHandle& arOther) const
    {
        return pNavMeshInfo == arOther.pNavMeshInfo && usTriIndex == arOther.usTriIndex && iEdgeIndex == arOther.iEdgeIndex;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>
{
    unsigned int operator()(const BSNavmeshEdgeHandle& arKey) const
    {
        return arKey.iEdgeIndex + arKey.usTriIndex * 4;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    // Q14: SetAt is defined in the same translation unit in the game (template in BSTScatterTable), so the compiler
    // knows &edgeHandle does not escape and can load pEntries before completing the edgeHandle stores.
    template <class Functor>
    __declspec(noalias) bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    unsigned int GetHash(const key_type& arKey) const { return hash_policy()(arKey); }

    entry_type* Find(unsigned int auiHash, const key_type& arKey) const
    {
        return FindEntry(kAllocator.pEntries, auiHash, arKey);
    }

    void SetAt(unsigned int auiHash, const key_type& arKey, const mapped_type& arValue)
    {
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, auiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

    entry_type* FindEntry(entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return 0;
    }

private:
    void Rehash();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    BSNavmeshEdgeHandle,
    unsigned short,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSNavmeshEdgeHandle, unsigned short, BSTScatterTableDefaultKVStorage> >,
    8> >
    EdgeHandleTable;

// src: PDB 1.10.155 (class BSNavmeshObstacleUndoData, offsets from ctor 0x142560f10)
class BSNavmeshObstacleUndoData : public NiRefObject
{
public:
    int32_t eState;                                                    // 0x10
    BSNavmeshObstacleData* spObstacle;                                 // 0x18
    int32_t iFirstAddedVertexIndex;                                    // 0x20
    int32_t iAddedVertexCount;                                         // 0x24
    int32_t iFirstAddedTriangleIndex;                                  // 0x28
    int32_t iAddedTriangleCount;                                       // 0x2c
    int32_t iFirstAddedCoverEdgeIndex;                                 // 0x30
    int32_t iAddedCoverEdgeCount;                                      // 0x34
    BSTArray<uint16_t, BSTArrayHeapAllocator> DisabledTrianglesA;      // 0x38
    BSTArray<uint16_t, BSTArrayHeapAllocator> BoundsTrianglesA;        // 0x50
    uint64_t unk68;                                                    // 0x68: RemovedTriangleToObstacleMap
    uint64_t unk70;                                                    // 0x70
    uint64_t unk78;                                                    // 0x78
    uint64_t unk80;                                                    // 0x80
    uint64_t unk88;                                                    // 0x88
    uint64_t unk90;                                                    // 0x90
    uint64_t unk98;                                                    // 0x98: PreviousEdgeMap base
    EdgeHandleTable PreviousEdgeMap;                                   // 0xa0
};

// src: PC_PDB_2019 (class BSNavmesh)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    void DisablePortal(unsigned short ausTriIndex, int aiEdgeIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;         // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;      // 0x28
};

// src: PC_PDB_2019 (class BSNavmeshObstacleCutter)
class BSNavmeshObstacleCutter
{
private:
    void SetEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausOtherTriIndex);

    BSNavmeshObstacleData* spObstacle;                                 // 0x00
    BSNavmeshObstacleUndoData* pUndoData;                              // 0x08
    BSTArray<uint16_t, BSTArrayHeapAllocator> OverlappedTriangles;     // 0x10
};

// src: PC_PDB_2019 0x14255e680
void BSNavmeshObstacleCutter::SetEdge(BSNavmesh& arNavmesh, unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausOtherTriIndex)
{
    if (ausTriIndex != 0xffff && aiEdgeIndex >= 0 && aiEdgeIndex <= 2)
    {
        BSNavmeshTriangle& rTriangle = static_cast<BSNavmeshTriangle*>(arNavmesh.Triangles.data)[ausTriIndex];
        if (!rTriangle.HasEdgeExtraInfo(aiEdgeIndex))
        {
            if (ausTriIndex < pUndoData->iFirstAddedTriangleIndex)
            {
                BSNavmeshEdgeHandle edgeHandle(0, ausTriIndex, aiEdgeIndex);
                EdgeHandleTable& rOriginalEdges = pUndoData->PreviousEdgeMap;
                const unsigned int uiHash = rOriginalEdges.GetHash(edgeHandle);
                const bool alreadyRecorded = rOriginalEdges.Find(uiHash, edgeHandle) != 0;
                if (!alreadyRecorded)
                    rOriginalEdges.SetAt(uiHash, edgeHandle, rTriangle.GetTriangle(aiEdgeIndex));
            }
            rTriangle.ClearEdgeExtraInfo(aiEdgeIndex);
            rTriangle.SetTriangle(aiEdgeIndex, ausOtherTriIndex);
        }
        else
        {
            arNavmesh.DisablePortal(ausTriIndex, aiEdgeIndex);
        }
    }
}
}   // namespace f4m_14255e680

// @f4 0x14255e820
namespace f4m_14255e820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14255e820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A position in a triangle index array.
class Unknown14255e820Iterator {
public:
    explicit Unknown14255e820Iterator(const uint16_t* item) : item(item) {}
    const uint16_t*& Get() { return item; }
    const uint16_t& operator*() const { return *item; }
    Unknown14255e820Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14255e820Iterator& other) const { return item != other.item; }

    const uint16_t* item;
};

// A BSTArray<unsigned short> of triangle indices on the heap allocator.
class Unknown14255e820IndexArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14255e820Iterator begin() const
    {
        const uint16_t* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const uint16_t*>(data);
        }
        return Unknown14255e820Iterator(first);
    }
    Unknown14255e820Iterator end() const
    {
        const uint16_t* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint16_t*>(data) + size;
        }
        return Unknown14255e820Iterator(last);
    }

    void Add(const uint16_t& item)
    {
        Unknown14255e820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint16_t*>(data) + index) uint16_t(item);
        }
    }

    uint32_t GetItemIndex(const uint16_t& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<const uint16_t*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

// One triangle of a navmesh.  src: PC_PDB_2019 (BSNavmeshTriangle layout)
struct Unknown14255e820Triangle {
    bool IsDeleted() const { return (TriangleFlags >> 5) & 1; }

    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray<BSNavmeshTriangle> on the heap allocator.
struct Unknown14255e820TriangleArray {
    Unknown14255e820Triangle& operator[](uint32_t index) const { return static_cast<Unknown14255e820Triangle*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A navmesh, as far as this code reads it.  src: PC_PDB_2019 (BSNavmesh layout)
class Unknown14255e820Navmesh {
public:
    virtual ~Unknown14255e820Navmesh();

    uint32_t uiRefCount;
    Unknown14255e820TriangleArray Vertices;
    Unknown14255e820TriangleArray Triangles;
};

// Cuts an obstacle out of a navmesh.  src: PC_PDB_2019 (BSNavmeshObstacleCutter layout)
class Unknown14255e820Cutter {
    // Collects the live triangles next to arTrianglesA that are in neither array.
    void FUN_14255e820(Unknown14255e820Navmesh& arNavmesh, const Unknown14255e820IndexArray& arTrianglesA, Unknown14255e820IndexArray& arOutBoundingTrianglesA);

    void* spObstacle;
    void* pUndoData;
    Unknown14255e820IndexArray OverlappedTriangles;
};

// src: PC_PDB_2019 0x14255e820 (BSNavmeshObstacleCutter::EnumerateBoundingTriangles)
void Unknown14255e820Cutter::FUN_14255e820(Unknown14255e820Navmesh& arNavmesh, const Unknown14255e820IndexArray& arTrianglesA, Unknown14255e820IndexArray& arOutBoundingTrianglesA)
{
    for (auto& triangle : arTrianglesA) {
        Unknown14255e820Triangle* pTriangle = &arNavmesh.Triangles[triangle];
        if (pTriangle && !pTriangle->IsDeleted()) {
            for (uint32_t i = 0; i < 3; ++i) {
                if (!(pTriangle->TriangleFlags & (1 << i))) {
                    uint16_t neighbor = pTriangle->Triangles[i];
                    if (neighbor != 0xffff && !arNavmesh.Triangles[neighbor].IsDeleted()) {
                        if (arTrianglesA.GetItemIndex(neighbor) == (uint32_t)-1 && arOutBoundingTrianglesA.GetItemIndex(neighbor) == (uint32_t)-1) {
                            arOutBoundingTrianglesA.Add(neighbor);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14255e820
