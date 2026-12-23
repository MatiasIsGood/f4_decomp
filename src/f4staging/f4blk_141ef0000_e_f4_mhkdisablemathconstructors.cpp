// src/f4staging/f4blk_141ef0000_e_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141efe840
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141efe840 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
template<class T0, class T1, class T2> class hkcdConvexCellsTree;
class hkCriticalSection;
struct hkcdBspBooleanImpl;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarCsgOperand;
namespace hkcdPlanarGeometryPrimitives {
    template<class Coll> class CollectionManager;
}
class hkcdPlanarEntity;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryBooleanUtil;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
namespace hkcdPlanarGeometryPrimitives {
    struct Plane;
}
namespace hkcdPlanarGeometryPrimitives {
    struct PlaneIdDiscriminant;
}
class hkcdPlanarSolid;
// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:18  (size 0x1)
class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation { OP_UNION = 0, OP_INTERSECTION = 1, OP_DIFFERENCE = 2 };   // 2014 SDK hkcdPlanarGeometryBooleanUtil.h:33-38
    struct BooleanState;
    // Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:42  (size 0x1)
    struct BooleanState
    {
    };
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:45  (size 0x18)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};
// Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:21  (size 0x30)
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    enum NodeTypes { NODE_TYPE_INTERNAL = 0x0, NODE_TYPE_IN = 0x1, NODE_TYPE_OUT = 0x2, NODE_TYPE_UNKNOWN = 0x3, NODE_TYPE_INVALID = 0x4, NODE_TYPE_FREE = 0xF };
    // 2014 SDK hkcdPlanarSolid.h Node (7 x 4 bytes)
    struct Node
    {
        __forceinline Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}
        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;
        unsigned int m_data;
        unsigned int m_typeAndFlags;
        __forceinline void setChildId(int childIdx, NodeId childNodeId) { (&m_left)[childIdx] = childNodeId; }
    };
    struct NodeStorage;
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:33  (size 0x28)
    struct NodeStorage : public hkReferencedObject
    {
        hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator> m_storage;   // 0x10
        hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_firstFreeNodeId;   // 0x20
        __forceinline const Node& getNode(NodeId nodeId) const { return m_storage[nodeId.value()]; }
        __forceinline Node& accessNode(NodeId nodeId) { return m_storage[nodeId.value()]; }
        __forceinline NodeId allocate()
        {
            if (m_firstFreeNodeId.isValid())
            {
                const NodeId ret = m_firstFreeNodeId;
                m_firstFreeNodeId = getNode(m_firstFreeNodeId).m_nextFreeNodeId;
                accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
                return ret;
            }
            else
            {
                m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
                return NodeId(m_storage.getSize() - 1);
            }
        }
    };
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:32  (size 0x1)
    struct NodeIdDiscriminant
    {
    };
    __forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }
    __forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }
    __forceinline const NodeId getRootNodeId() const { return m_rootNodeId; }
    __forceinline bool isValid() const { return m_rootNodeId.isValid(); }
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    int computeMaxDepth() const;
    int computeNumNodesWithLabel(unsigned int label) const;
    int computeNumLeafNodes() const;
    __forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes; }
    hkcdPlanarSolid(const hkcdPlanarSolid& other);   // src: Havok 2014.1.0 hkcdPlanarSolid.h (copy constructor)
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes = false);   // src: Havok 2014.1.0 hkcdPlanarSolid.h:232
    __forceinline NodeTypes getNodeLabel(NodeId nodeId) const { const Node& node = getNode(nodeId); return (NodeTypes)node.m_typeAndFlags; }
    __forceinline NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
    {
        const NodeId nodeId = m_nodes->allocate();
        Node& node = accessNode(nodeId);
        node.m_planeId = splitPlaneId;
        node.m_left = leftChild;
        node.m_right = rightChild;
        node.m_typeAndFlags = NODE_TYPE_INTERNAL;
        node.m_data = 0;
        return nodeId;
    }
    unsigned int collapseUnknownLabels();
    unsigned int collapseIdenticalLabels();
    void optimizeStorage();
    __forceinline const NodeStorage* getNodes() const { return m_nodes; }
    hkRefPtr<hkcdPlanarSolid::NodeStorage> m_nodes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPlanesCollection const > m_planes;   // 0x20
    hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_rootNodeId;   // 0x28
};
// Havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h:17  (size 0x40)
class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource;
    // Havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h:32  (size 0x18)
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 0x0
        int m_materialOffset;   // 0x8
        int m_numMaterialIds;   // 0xc
        unsigned int m_flipPolygons;   // 0x10
    };
    hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 0x10
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;   // 0x18
    hkRefPtr<hkcdPlanarSolid> m_solid;   // 0x20
    hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator> m_geomSources;   // 0x28
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;   // 0x38
    __forceinline hkcdPlanarSolid* accessSolid() { return m_solid; }
    __forceinline const hkcdPlanarGeometry* getGeometry() const { return m_geometry; }
    __forceinline const hkcdConvexCellsTree3D* getRegions() const { return m_regions; }
    __forceinline const hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>& getGeometrySources() const { return m_geomSources; }
    void setGeometry(hkcdPlanarGeometry* geom);
    void setSolid(hkcdPlanarSolid* solid);
    __forceinline const hkcdPlanarSolid* getSolid() const { return m_solid; }
    void simplifyFromBoundaries();
    void setRegions(hkcdConvexCellsTree3D* regions);
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    hkcdPlanarCsgOperand();
    const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const;
    __forceinline hkcdPlanarGeometryPlanesCollection* accessPlanesCollection() { const hkcdPlanarGeometryPlanesCollection* planesCol = getPlanesCollection(); return const_cast<hkcdPlanarGeometryPlanesCollection*>(planesCol); }
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection* newPlanes, const int* __restrict planeRemapTable);
    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool withConnectivity = false, bool rebuildIfConnectivityDoesntMatch = true);
    void copyData(const hkcdPlanarCsgOperand& operandSrc, bool copySolid, bool copyRegions, bool copyGeometry = false, bool copySources = false);
    void copyData(const hkcdPlanarCsgOperand& operandSrc, hkcdPlanarGeometryPlanesCollection* dstPlaneCollection, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection>* polysCollManager, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection>* cellsCollManager, bool copyRegions = true, bool copyGeometry = false, bool copySources = false);
    __forceinline hkcdConvexCellsTree3D* accessRegions() { return m_regions; }
};
namespace hkcdPlanarGeometryPrimitives {
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h:19  (size 0xd90)
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;   // 0x20
        unsigned int m_secondaryBitmaps[26];   // 0x24
        unsigned int m_freeBlocks[26][32];   // 0x8c
        // 2014 SDK hkcdPlanarGeometryPrimitivesCollection.h/.inl (flags, Block, getNextAllocatedAddress, computePayloadSize, blockFree)
        enum { END_PAYLOAD_BIT = 29, END_BLOCK_BIT = 30, FREE_BLOCK_BIT = 31, END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT, END_BLOCK_FLAG = 1 << END_BLOCK_BIT, FREE_BLOCK_FLAG = 1u << FREE_BLOCK_BIT, INVALID_BLOCK_ADDR = 0, MIN_BLOCK_SIZE = 4, BLOCK_FLAGS_MASK = 0xE0000000, PAYLOAD_MASK = 0x1FFFFFFF };
        struct Block
        {
            __forceinline int isFree() const { return (m_prevBlockAddr & FREE_BLOCK_FLAG); }
            __forceinline int isAllocated() const { return !isFree(); }
            __forceinline unsigned int getSize() const { return m_size; }
            unsigned int m_prevBlockAddr;
            unsigned int m_nextBlockAddr;
            unsigned int m_size;
        };
        __forceinline const Block* getFreeBlock(unsigned int polyId) const { return reinterpret_cast<const Block*>(&m_storage[polyId]); }
        __forceinline unsigned int getNextAllocatedAddress(unsigned int blockAddr) const
        {
            const unsigned int maxAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
            do
            {
                const Block* block = getFreeBlock(blockAddr);
                if (block->isAllocated())
                {
                    while (!(m_storage[blockAddr++] & END_BLOCK_FLAG)) {}
                }
                else
                {
                    const unsigned int blockSize = block->getSize();
                    blockAddr += blockSize;
                }
            } while ((blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree());
            return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
        }
        __forceinline unsigned int computePayloadSize(unsigned int blockAddr) const
        {
            unsigned int nextBlockAddr = blockAddr;
            while (!(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG)) {}
            return nextBlockAddr - blockAddr;
        }
        void blockFree(unsigned int blockAddr, unsigned int payloadLen);
        void copy(const Collection<28>& other);   // src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h (copy)
        void clear();   // src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h:105
        __forceinline Collection() {}
        __forceinline void blockFree(unsigned int blockAddr) { blockFree(blockAddr, computePayloadSize(blockAddr)); }
    };
}
// Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:18  (size 0xd90)
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    hkcdConvexCellsCollection() { clear(); }   // src: Havok 2014.1.0 hkcdConvexCellsCollection.h:103-106
    struct Cell;
    struct CellIdDiscriminant;
    // Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:56  (size 0x8)
    enum Labels { CELL_UNKNOWN = 0, CELL_EMPTY = 1, CELL_SOLID = 2 };
    enum { CELL_EMPTY_BIT = 0, CELL_SOLID_BIT = 1, CELL_LEAF_BIT = 2, CELL_VISITED_BIT = 3, CELL_EMPTY_MASK = (1 << CELL_EMPTY_BIT), CELL_SOLID_MASK = (1 << CELL_SOLID_BIT), CELL_LEAF_MASK = (1 << CELL_LEAF_BIT), CELL_VISITED_MASK = (1 << CELL_VISITED_BIT) };
    struct Cell
    {
        __forceinline int isSolid() const { return (m_flags & CELL_SOLID_MASK); }
        __forceinline void setEmpty() { m_flags &= ~CELL_SOLID_MASK; m_flags |= CELL_EMPTY_MASK; }
        __forceinline void setSolid() { m_flags &= ~CELL_EMPTY_MASK; m_flags |= CELL_SOLID_MASK; }
        __forceinline int isVisited() const { return (m_flags & CELL_VISITED_MASK); }
        __forceinline void setVisited(bool visited) { if (visited) m_flags = m_flags | CELL_VISITED_MASK; else m_flags = m_flags & (~CELL_VISITED_MASK); }
        __forceinline void setLeaf(bool leaf) { if (leaf) m_flags = m_flags | CELL_LEAF_MASK; else m_flags = m_flags & (~CELL_LEAF_MASK); }
        __forceinline void setUserData(unsigned int data) { m_userData = (m_userData & (~PAYLOAD_MASK)) | (data & PAYLOAD_MASK); }
        __forceinline void setLabel(Labels l) { if (l == CELL_SOLID) { setSolid(); } else { setEmpty(); } }
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;   // 0x4
    };
    struct CellIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    __forceinline Cell& accessCell(CellId cellId) { return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]); }
    __forceinline CellId getFirstCellId() const { return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
    __forceinline CellId getNextCellId(CellId cellId) const { return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
    __forceinline void freeCell(CellId cellId) { blockFree(cellId.value()); }
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
    __forceinline hkcdConvexCellsCollection* accessCells() { return m_cells; }
    __forceinline const hkcdConvexCellsCollection* getCells() const { return m_cells; }
    __forceinline const hkcdPlanarGeometry* getGeometry() const { return m_mesh; }
    __forceinline hkcdPlanarGeometry* accessGeometry() { return m_mesh; }
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:17  (size 0xd90)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    hkcdPlanarGeometryPolygonCollection();   // src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h:82
    struct Polygon;
    struct PolygonIdDiscriminant;
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:25  (size 0x1)
    struct PolygonIdDiscriminant
    {
    };
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:33  (size 0x10)
    struct Polygon
    {
        unsigned int m_materialId;   // 0x0
        unsigned int m_posCellId;   // 0x4
        unsigned int m_negCellId;   // 0x8
        unsigned int m_supportId;   // 0xc
    };
};
// Havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h:18  (size 0x30)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h:33  (size 0x20)
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d,hkContainerHeapAllocator>
    {
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, hkcdPlanarGeometryPolygonCollection* polys, hkcdPlanarEntityDebugger* debugger);
    void copyVerticesCacheFrom(const hkcdPlanarGeometry& other);   // src: Havok 2014.1.0 hkcdPlanarGeometry.h:150
    __forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const { return *m_polys; }   // src: Havok 2014.1.0 hkcdPlanarGeometry.inl:43
    void recomputeVerticesCache(int numVertices);
    hkcdPlanarGeometryPredicates::Orientation classify(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polygonId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> planeId) const;
    void split(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polygonId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> h, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& insidePolyId, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& outsidePolyId);
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h:17  (size 0x48)
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    typedef hkcdConvexCellsCollection::Cell Cell;
    typedef hkcdConvexCellsCollection::CellId CellId;
    __forceinline Cell& accessCell(CellId cellId) { return m_cells->accessCell(cellId); }
    void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    hkcdConvexCellsTree3D(const hkcdConvexCellsTree3D& other);
    hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, bool buildCellConnectivity);
    hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, const hkcdConvexCellsTree3D& other);   // src: Havok 2014.1.0 hkcdConvexCellsTree3D.h:46
    void buildFromSolid(hkcdPlanarSolid* solid);
    void relabelCellsFromSolid(const hkcdPlanarSolid* solid);
    void splitCell(hkcdPlanarSolid* solid, CellId cellId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut);
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];   // 0x28
    bool m_buildCellConnectivity;   // 0x40
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:22  (size 0x10)
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdPlanarGeometry> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h:17  (size 0x30)
class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>
{
public:
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> CellId;
    hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_supportPlaneId;   // 0x28
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    // 2014 SDK hkcdConvexCellsTree2D.inl:12-45
    __forceinline void splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut)
    {
        const hkcdPlanarGeometryPredicates::Orientation orientation = m_cells->classify(cellId, splitPlaneId);
        switch (orientation)
        {
        case hkcdPlanarGeometryPredicates::BEHIND:
            {
                insideCellIdOut = cellId;
                outsideCellIdOut = CellId::invalid();
            }
            break;
        case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
            {
                insideCellIdOut = CellId::invalid();
                outsideCellIdOut = cellId;
            }
            break;
        case hkcdPlanarGeometryPredicates::ON_PLANE:
            {
                insideCellIdOut = CellId::invalid();
                outsideCellIdOut = CellId::invalid();
            }
            break;
        default:
            {
                m_cells->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
            }
            break;
        }
    }
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h:21  (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
    __forceinline int getNumPlanes() const { return m_planes.getSize(); }
    static hkcdPlanarGeometryPlanesCollection* createMergedCollection(const hkcdPlanarGeometryPlanesCollection* planesColA, const hkcdPlanarGeometryPlanesCollection* planesColB, hkArray<int,hkContainerHeapAllocator>* planesRemapTableOut);
};




// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:31  (size 0x30)

// src: Havok 2014.1.0 Common/Base/Thread/CriticalSection/hkCriticalSection.h + Win32/hkWin32CriticalSection.inl (enter/leave); CRITICAL_SECTION as in the Windows SDK (WinNT.h, x64)
typedef struct _RTL_CRITICAL_SECTION_DEBUG* PRTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION
{
    PRTL_CRITICAL_SECTION_DEBUG DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION, *LPCRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
class hkCriticalSection
{
public:
    void enter();
    void leave();
    CRITICAL_SECTION m_section;
};
inline void hkCriticalSection::enter()
{
    EnterCriticalSection(&m_section );
}
inline void hkCriticalSection::leave()
{
    LeaveCriticalSection(&m_section );
}

// src: Havok 2014.1.0 Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollectionManager.h/.inl
namespace hkcdPlanarGeometryPrimitives
{
    template <class Coll>
    class CollectionManager : public hkReferencedObject
    {
        public:
            void getUnusedCollection(hkRefPtr<Coll>& collection);
        public:
            int m_maxSize;                                  // 0x10
            int m_lastReturnedCollectionId;                 // 0x14
            hkArray< hkRefPtr<Coll> > m_collectionsArray;   // 0x18
            hkCriticalSection m_criticalSection;            // 0x28
    };
}

template <class Coll>
void hkcdPlanarGeometryPrimitives::CollectionManager<Coll>::getUnusedCollection(hkRefPtr<Coll>& collection)
{
	m_criticalSection.enter();

	// Loop until we find a free collection
	if ( m_lastReturnedCollectionId >= 0 )
	{
		int nbSearches			= 0;
		const int nbColls		= m_collectionsArray.getSize();
		while ( m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1 && nbSearches < nbColls )
		{
			nbSearches++;
			m_lastReturnedCollectionId++;
			if ( m_lastReturnedCollectionId >= nbColls - 1 )
			{
				m_lastReturnedCollectionId = 0;
			}
		}
	}

	if ( m_lastReturnedCollectionId < 0 || m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1 )
	{
		// No more free collection, allocate a new one
		if ( m_collectionsArray.getSize() > m_maxSize )
		{
			// Maximum size reached (HK_WARN_ONCE is empty in release)
			collection.setAndDontIncrementRefCount(new Coll());
			m_criticalSection.leave();
			return;
		}	

		m_collectionsArray.expandOne();
		m_lastReturnedCollectionId = m_collectionsArray.getSize() - 1;
		m_collectionsArray[m_lastReturnedCollectionId].setAndDontIncrementRefCount(new Coll());
	}

	collection = m_collectionsArray[m_lastReturnedCollectionId];
	m_criticalSection.leave();
	collection->clear();
}

// src: Havok 2014.1.0 hkMonitorStream / hkTimerEntry layout; the timer record below is the game's inlined
// HK_TIMER_BEGIN/HK_TIMER_END expansion (label store, __rdtsc tick store, cursor advance).
struct hkTimerEntry { const char* m_label; unsigned int m_ticks; };
struct hkMonitorStreamHolder { unsigned __int64 m_start; hkTimerEntry* m_cursor; unsigned __int64 m_pad; hkTimerEntry* m_end; };
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}
// src: Havok 2014.1.0 hkcdPlanarCsgOperand.inl (setGeometry / setSolid / setRegions bodies, assertions compiled out)
__forceinline void hkcdPlanarCsgOperand::setGeometry(hkcdPlanarGeometry* geom)
{
    m_geometry = geom;
}
__forceinline void hkcdPlanarCsgOperand::setSolid(hkcdPlanarSolid* solid)
{
    m_solid = solid;
}
__forceinline void hkcdPlanarCsgOperand::setRegions(hkcdConvexCellsTree3D* regions)
{
    m_regions = regions;
}

// src: Havok 2013.2 hkcdPlanarCsgOperand.cpp:681 copyData (collection-manager overload, body);
// the game's build is the later form with the copySources argument, the copyVerticesCacheFrom
// calls and the geometry-source fixup loop, read from the listing at 0x141efe840.
// src: Havok 2014.1.0 hkcdPlanarCsgOperand.h:111 (signature with copySources)
void hkcdPlanarCsgOperand::copyData(const hkcdPlanarCsgOperand& operandSrc, hkcdPlanarGeometryPlanesCollection* dstPlaneCollection, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection>* polysCollManager, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection>* cellsCollManager, bool copyRegions, bool copyGeometry, bool copySources)
{
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), "TtCopy operand");

    hkRefPtr<hkcdPlanarGeometryPolygonCollection> polysColl;
    hkRefPtr<hkcdConvexCellsCollection> cellsColl;

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), "TtCopy solid");
    if ( operandSrc.getSolid() )
    {
        hkcdPlanarSolid* solid = new hkcdPlanarSolid(*operandSrc.getSolid());
        solid->setPlanesCollection(dstPlaneCollection, 0);
        setSolid(solid);
        solid->removeReference();
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), DAT_142c630d0);

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), "TtCopy regions");
    if ( copyRegions && operandSrc.getRegions() )
    {
        polysCollManager->getUnusedCollection(polysColl);
        polysColl->copy(operandSrc.getRegions()->getGeometry()->getPolygons());
        hkcdPlanarGeometry* cellsGeom = new hkcdPlanarGeometry(dstPlaneCollection, polysColl, 0);
        cellsGeom->copyVerticesCacheFrom(*operandSrc.getRegions()->getGeometry());
        cellsCollManager->getUnusedCollection(cellsColl);
        cellsColl->copy(*operandSrc.getRegions()->getCells());
        hkcdConvexCellsTree3D* regions = new hkcdConvexCellsTree3D(cellsColl, cellsGeom, *operandSrc.getRegions());
        cellsGeom->removeReference();
        setRegions(regions);
        regions->removeReference();
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), DAT_142c630d0);

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), "TtCopy planar geom");
    if ( copyGeometry && operandSrc.getGeometry() )
    {
        polysCollManager->getUnusedCollection(polysColl);
        polysColl->copy(operandSrc.getGeometry()->getPolygons());
        hkcdPlanarGeometry* geom = new hkcdPlanarGeometry(dstPlaneCollection, polysColl, 0);
        geom->copyVerticesCacheFrom(*operandSrc.getGeometry());
        setGeometry(geom);
        geom->removeReference();
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), DAT_142c630d0);

    if ( copySources )
    {
        m_geomSources.append(operandSrc.getGeometrySources());
        if ( copyGeometry && operandSrc.getGeometry() )
        {
            const int numGeomSources = m_geomSources.getSize();
            for (int i = 0; i < numGeomSources; i++)
            {
                if ( m_geomSources[i].m_geometry.val() == operandSrc.getGeometry() )
                {
                    m_geomSources[i].m_geometry = m_geometry;
                }
            }
        }
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(DAT_145b02f18), DAT_142c630d0);
}
}   // namespace f4m_141efe840
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
