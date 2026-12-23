// src/f4staging/f4blk_141fd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fd8e80
namespace f4m_141fd8e80 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection
{
public:
    struct Cell;
    struct CellIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, CellIdDiscriminant> CellId;
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntity();
    hkcdPlanarEntityDebugger* getDebugger() const { return m_debugger.val(); }

protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int polygonCapacity,
                       hkcdPlanarEntityDebugger* debugger);
    virtual ~hkcdPlanarGeometry();

    hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes.val(); }
    void getAllPolygonsPlanes(const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons,
                             hkArray<hkcdPlanarGeometryPrimitives::PlaneId>& planes, bool includeOppositePlanes) const;

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
    hkUlong m_polygonData;
};

class hkPseudoRandomGenerator
{
public:
    explicit hkPseudoRandomGenerator(hkUint32 seed) : m_seed(seed), m_current(seed) {}

private:
    hkUint32 m_seed;
    hkUint32 m_current;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int nodeCapacity,
                    hkcdPlanarEntityDebugger* debugger);
    virtual ~hkcdPlanarSolid();

    void buildTree(hkcdPlanarGeometry& geometry, hkPseudoRandomGenerator& random,
                   hkArray<hkcdPlanarGeometryPrimitives::PlaneId>& planes,
                   const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons,
                   bool useBoundaryPlanes, hkcdPlanarEntityDebugger* debugger);

private:
    struct NodeStorage;
    struct NodeIdDiscriminant {};
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkHandle<hkUint32, 0xffffffffU, NodeIdDiscriminant> m_rootNodeId;
};

template <typename Cell, typename CellId, typename Collection>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
protected:
    hkRefPtr<Collection> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
};

class hkcdConvexCellsTree3D
    : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId,
                                hkcdConvexCellsCollection>
{
public:
    hkcdPlanarSolid* buildSolidFromSubsetOfCells(const hkArray<hkcdConvexCellsCollection::CellId>& cellIds);
    void extractBoundaryPolygonsFromCellIds(const hkArray<hkcdConvexCellsCollection::CellId>& cellIds,
                                            hkcdPlanarGeometry& geometry,
                                            hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons);
    void getUniquePolygonIdsFromCellIds(const hkArray<hkcdConvexCellsCollection::CellId>& cellIds,
                                        hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons);

private:
    hkUint8 m_connectivityData[24];
    bool m_hasConnectivity;
};

// src: PC_PDB_2019 0x141fd8e80
hkcdPlanarSolid* hkcdConvexCellsTree3D::buildSolidFromSubsetOfCells(
    const hkArray<hkcdConvexCellsCollection::CellId>& cellIds)
{
    hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId> polygonIds;
    hkRefPtr<hkcdPlanarGeometry> geometry;
    if (m_hasConnectivity) {
        geometry.setAndDontIncrementRefCount(
            new hkcdPlanarGeometry(m_geometry->getPlanesCollection(), 0, m_geometry->getDebugger()));
        extractBoundaryPolygonsFromCellIds(cellIds, *geometry, polygonIds);
    } else {
        geometry = m_geometry;
        getUniquePolygonIdsFromCellIds(cellIds, polygonIds);
    }

    if (polygonIds.getSize() != 0) {
        hkcdPlanarSolid* solid = new hkcdPlanarSolid(geometry->getPlanesCollection(), 0, geometry->getDebugger());
        hkArray<hkcdPlanarGeometryPrimitives::PlaneId> planeIds;
        geometry->getAllPolygonsPlanes(polygonIds, planeIds, false);
        hkPseudoRandomGenerator random(13);
        solid->buildTree(*geometry, random, planeIds, polygonIds, false, 0);
        return solid;
    }
    return 0;
}
}   // namespace f4m_141fd8e80
