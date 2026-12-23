// src/f4staging/f4blk_141fd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fda150
namespace f4m_141fda150 {
// void hkcdConvexCellsTree3D::markBoundaryCells(
//     hkcdPlanarGeometry const& originalGeom,
//     hkArray<PolygonId,hkContainerHeapAllocator> const& originalBoundaryPolygonIds,
//     hkcdPlanarEntityDebugger* debugger)
// src: PC_PDB_2019 0x141fda150

class hkcdPlanarEntityDebugger;

class hkcdPlanarGeometryPrimitivesCollection
{
public:
    hkReferencedObject m_base; // 0x00
};

class hkcdPlanarGeometryPlanesCollection
{
public:
    char m_reserved[0x20];
    hkArray<hkVector4d> m_planes; // 0x20
};

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitivesCollection
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        PAYLOAD_MASK     = 0x1FFFFFFF,
        BLOCK_FLAGS_MASK = 0xE0000000
    };

    // A polygon: material/surface id followed by the supporting and the
    // boundary plane ids. src: reasoned (Havok planar geometry)
    struct Polygon
    {
        hkUint32 m_materialId;  // 0x0, low 29 bits
        hkUint32 m_posCellId;   // 0x4
        hkUint32 m_negCellId;   // 0x8
        hkUint32 m_supportId;   // 0xC

        hkUint32 getMaterialId() const
        {
            return m_materialId & PAYLOAD_MASK;
        }

        void setMaterialId(hkUint32 mtlId)
        {
            m_materialId ^= (m_materialId ^ (m_materialId | mtlId)) & (hkUint32)PAYLOAD_MASK;
        }

        hkUint32 getSupportPlaneIndex() const
        {
            return m_supportId & hkcdPlanarGeometryPrimitives::INVALID_PLANE_ID;
        }

        hkcdPlanarGeometryPrimitives::PlaneId getSupportPlaneId() const
        {
            return hkcdPlanarGeometryPrimitives::PlaneId(
                (int)(m_supportId & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
        }
    };

    hkArray<int> m_storage; // 0x10

    const Polygon& getPolygon(PolygonId polyId) const
    {
        return *(const Polygon*)&m_storage[(int)polyId.value()];
    }

    Polygon& accessPolygon(PolygonId polyId)
    {
        return *(Polygon*)&m_storage[(int)polyId.value()];
    }
};

class hkcdPlanarGeometry
{
public:
    char m_entity[0x18];
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
};

class hkcdConvexCellsCollection
{
public:
    struct CellIdDiscriminant {};
};

typedef hkHandle<hkUint32, 0, hkcdConvexCellsCollection::CellIdDiscriminant> CellId;

class hkcdConvexCellsTree3D
{
public:
    enum PolygonSurfaceType
    {
        POLY_SURFACE_DIRECT   = 0x01,
        POLY_SURFACE_INDIRECT = 0x02,
        POLY_SURFACE_INVALID  = 0x04
    };

    char m_treeBase[0x20];
    hkRefPtr<hkcdPlanarGeometry> m_mesh;                        // 0x20
    hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>
        m_boundingPolys[6];                                     // 0x28
    bool m_buildCellConnectivity;                               // 0x40

    void markBoundaryCells(hkcdPlanarGeometry const& originalGeom,
                           hkArray<hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,
                                   hkContainerHeapAllocator> const& originalBoundaryPolygonIds,
                           hkcdPlanarEntityDebugger* debugger);
};

void FUN_141fd6bd0(const hkcdConvexCellsTree3D* self, hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut);
void FUN_141fd9480(hkcdConvexCellsTree3D* self, const hkArray<CellId, hkContainerHeapAllocator>& cellIdsIn,
                   hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIdsOut);
bool FUN_141f0a170(const hkcdPlanarGeometry& geomA,
                   const hkcdPlanarGeometryPolygonCollection::PolygonId& polygonIdA,
                   const hkcdPlanarGeometry& geomB,
                   const hkcdPlanarGeometryPolygonCollection::PolygonId& polygonIdB);

void hkcdConvexCellsTree3D::markBoundaryCells(
    const hkcdPlanarGeometry& originalGeom,
    const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& originalBoundaryPolygonIds,
    hkcdPlanarEntityDebugger* debugger)
{
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

    // Support plane index -> ids of the polygons lying on that plane
    hkArray<hkArray<PolygonId> > planeIdToPolyIds;

    const int numPlanes = m_mesh->m_planes->m_planes.getSize();
    planeIdToPolyIds.setSize(numPlanes);

    for (int i = originalBoundaryPolygonIds.getSize() - 1; i >= 0; --i)
    {
        const PolygonId& polygonId = originalBoundaryPolygonIds[i];
        const hkcdPlanarGeometryPolygonCollection::Polygon& polygon =
            originalGeom.m_polys->getPolygon(polygonId);
        planeIdToPolyIds[polygon.getSupportPlaneIndex()].pushBack(polygonId);
    }

    hkArray<CellId> leafIds;
    FUN_141fd6bd0(this, leafIds);

    hkArray<PolygonId> polyToCheckIds;
    FUN_141fd9480(this, leafIds, polyToCheckIds);

    for (int i = polyToCheckIds.getSize() - 1; i >= 0; --i)
    {
        const PolygonId polygonId = polyToCheckIds[i];
        if (this->m_mesh->m_polys->accessPolygon(polygonId).getMaterialId() == POLY_SURFACE_INVALID)
        {
            continue;
        }

        hkcdPlanarGeometryPolygonCollection::Polygon& polygon =
            this->m_mesh->m_polys->accessPolygon(polygonId);
        const hkcdPlanarGeometryPrimitives::PlaneId supportPlaneId = polygon.getSupportPlaneId();
        const int planeIndex = (int)(supportPlaneId.value() &
            ~(hkUint32)hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);

        hkArray<PolygonId>& polysOnPlane = planeIdToPolyIds[planeIndex];

        for (int j = polysOnPlane.getSize() - 1; j >= 0; --j)
        {
            const PolygonId candidateId = polysOnPlane[j];
            const hkcdPlanarGeometryPolygonCollection::Polygon& candidate =
                originalGeom.m_polys->getPolygon(candidateId);

            const bool samePlane = (supportPlaneId == candidate.getSupportPlaneId());

            if (samePlane)
            {
                if (polygon.getMaterialId() & POLY_SURFACE_DIRECT)
                {
                    continue;
                }
            }
            else if (polygon.getMaterialId() & POLY_SURFACE_INDIRECT)
            {
                continue;
            }

            if (FUN_141f0a170(originalGeom, candidateId, *this->m_mesh, polygonId))
            {
                polygon.setMaterialId(samePlane ? POLY_SURFACE_DIRECT : POLY_SURFACE_INDIRECT);
            }
        }
    }
}
}   // namespace f4m_141fda150
