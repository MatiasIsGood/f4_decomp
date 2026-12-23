// src/f4staging/f4blk_141ef0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eff770
namespace f4m_141eff770 {
class hkcdPlanarEntityDebugger;

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<hkUint32, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    int getNumPlanes() const { return m_planes.getSize(); }

    hkUint8 m_unk10[0x10];
    hkArray<hkUint64> m_planes;
};

class hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
public:
    struct PolygonIdDiscriminant;

    hkArray<hkUint32> m_storage;
};

typedef hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

class hkcdPlanarGeometry : public hkReferencedObject
{
public:
    hkUint8 m_unk10[0x10];
    hkcdPlanarGeometryPolygonCollection* m_polys;
};

class hkcdVertexGeometry : public hkReferencedObject
{
public:
    struct VPolygonCollectionBase
    {
        struct VPolygonIdDiscriminant;
    };
    typedef hkHandle<hkUint32, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;

    static hkcdVertexGeometry* __cdecl createFromPlanarGeometry(const hkcdPlanarGeometry* geom,
                                                                const hkArray<PolygonId>& polygonIds);
    void getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut);
};

class hkcdPlanarSolid : public hkReferencedObject
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int initialCapacity,
                    hkcdPlanarEntityDebugger* debugger);
    void buildConvex(const PlaneId* __restrict planeIds, int numPlanes);

    hkUint8 m_unk10[0x20];
};

class hkcdPlanarGeometrySimplifier
{
public:
    static void __cdecl buildSimplifyingSolidForPolygonGroup(hkcdPlanarGeometry* geom,
        const hkcdVertexGeometry* vertexGeom, const hkArray<hkcdVertexGeometry::VPolygonId>& polygonIds,
        hkcdPlanarSolid* solid);
};

namespace hkcdOperandImpl
{
    void buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn, const hkArray<PolygonId>& boundaryPolyIds,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, void* cells,
        hkArray<hkRefPtr<hkcdPlanarSolid> >& BSPsOut);
}

// src: PC_PDB_2019 0x141eff770
void hkcdOperandImpl::buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn,
    const hkArray<PolygonId>& boundaryPolyIds, const hkcdPlanarGeometryPlanesCollection* planesCollection,
    void*, hkArray<hkRefPtr<hkcdPlanarSolid> >& BSPsOut)
{
    const int numPlaneIds = planesCollection->getNumPlanes() * 2;

    hkArray<hkArray<PolygonId> > planeIdToPolyIds;
    planeIdToPolyIds.setSize(numPlaneIds);

    for (int i = boundaryPolyIds.getSize() - 1; i >= 0; i--)
    {
        const hkUint32* polygon = &geomIn->m_polys->m_storage[boundaryPolyIds[i].value()];
        const PlaneId planeId(polygon[3] & 0x1FFFFFFF);
        const hkUint32 unflipped = planeId.value() & ~0x10000000;
        const int index = unflipped * 2 + (planeId.value() != unflipped ? 1 : 0);
        planeIdToPolyIds[index].pushBack(boundaryPolyIds[i]);
    }

    BSPsOut.setSize(numPlaneIds);

    for (int i = 0; i < numPlaneIds; i++)
    {
        hkArray<PolygonId>& polyIds = planeIdToPolyIds[i];
        if (polyIds.getSize())
        {
            BSPsOut[i].setAndDontIncrementRefCount(new hkcdPlanarSolid(planesCollection, 0, 0));

            if (polyIds.getSize() > 1)
            {
                hkcdVertexGeometry* vertexGeom =
                    hkcdVertexGeometry::createFromPlanarGeometry(geomIn, polyIds);
                hkArray<hkcdVertexGeometry::VPolygonId> vRepPolyIds;
                vertexGeom->getAllPolygonIds(vRepPolyIds);
                hkcdPlanarGeometrySimplifier::buildSimplifyingSolidForPolygonGroup(geomIn, vertexGeom,
                    vRepPolyIds, BSPsOut[i].val());
                vertexGeom->removeReference();
            }
            else
            {
                hkArray<PlaneId> edgePlaneIds; // Q14: declared before polyIds[0]/m_polys reads to match load order
                const PolygonId polyId = polyIds[0];
                const hkcdPlanarGeometryPolygonCollection* polys = geomIn->m_polys;
                const hkUint32* polygon = &polys->m_storage[polyId.value()];

                int numEdges = 0;
                for (const hkUint32* word = &polys->m_storage[polyId.value() + 3]; !(*word & 0x20000000); word += 2)
                {
                    numEdges += 2;
                }
                numEdges >>= 1;

                edgePlaneIds.setSize(numEdges);
                for (int e = 0; e < numEdges; e++)
                {
                    edgePlaneIds[e] = PlaneId(polygon[4 + 2 * e] & 0x1FFFFFFF);
                }
                BSPsOut[i].val()->buildConvex(edgePlaneIds.begin(), edgePlaneIds.getSize());
            }
        }
    }
}
}   // namespace f4m_141eff770
