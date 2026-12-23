// src/f4staging/f4blk_141f10000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f13100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f13100 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
    hkRefPtr<hkcdPlanarEntityDebugger> uiUnknown10; // meaning unknown
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
    struct VertexStorage : public hkReferencedObject
    {
        hkArray<hkVector4d> uiUnknown10; // meaning unknown
    };

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;

public:
    void transformVerticesCache(const hkQTransform& transform, bool rotate);
};

// src: PC_PDB_2019 0x141f13100
void hkcdPlanarGeometry::transformVerticesCache(const hkQTransform& transform, bool rotate)
{
    hkRotationd r;
    r.setIdentity();
    hkVector4f scaled = transform.getTranslation();
    scaled.mul(m_planes->m_offsetAndScale.getComponent<3>());
    hkVector4d offset;
    scaled.store<4, HK_IO_BYTE_ALIGNED>(offset.getQuad().xy.m128d_f64);
    if (rotate)
    {
        hkQuaterniond q;
        hkVector4d tmp;
        transform.getRotation().getImag().store<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<hkDouble64*>(&tmp));
        tmp.store<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<hkDouble64*>(&q.m_vec));
        hkRotationd rotation;
        rotation.set(q);
        r = rotation;
    }
    hkTransformd matrix(r, offset);
    hkArray<hkVector4d>& vertices = m_vertices->uiUnknown10;
    hkVector4dUtil::transformPoints(matrix, vertices.begin(), vertices.getSize(), vertices.begin()); // Q14: preserve separate source and destination address calculations
}
}   // namespace f4m_141f13100
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
