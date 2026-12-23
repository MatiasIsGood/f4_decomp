// src/f4staging/f4blk_141910000_0_o2_mhkdisablemathconstructors-hkmasktocmpfdat142dd4ce0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dd4ce0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141910ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141910ba0 {
// src: PC_PDB_2019 0x141910ba0

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define HK_MASKTOCMP_F DAT_142dd4ce0

class hkRefCountedProperties;
class hknpMaterial;
struct hknpManifoldCollisionCache;

// src: PC_PDB_2019 (havok/source/physics/physics/collide/dispatch/hknpcollisiondispatchtype.h:15)
struct hknpCollisionDispatchType
{
    enum Enum {};
};

// src: PC_PDB_2019 (havok/source/physics/physics/collide/shape/hknpshape.h:45, size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    hkFlags<hknpShape::FlagsEnum, unsigned short> m_flags;          // 0x10
    unsigned char m_numShapeKeyBits;                                 // 0x12
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType; // 0x13
    float m_convexRadius;                                            // 0x14
    unsigned __int64 m_userData;                                     // 0x18
    hkRefCountedProperties* m_properties;                            // 0x20
    unsigned char pad_0028[0x8];
};

// src: PC_PDB_2019 (havok/source/geometry/internal/types/hkcdmanifold4.h:19, size 0x80)
struct hkcdManifold4
{
    int m_numPoints;        // 0x0
    float m_minimumDistance; // 0x4
    hkVector4f m_normal;    // 0x10
    hkVector4f m_weldNormal; // 0x20
    float m_distances[4];   // 0x30
    hkVector4f m_positions[4]; // 0x40
};

// src: PC_PDB_2019 (havok/source/physics/physics/collide/narrowphase/hknpmanifold.h:17)
struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};
};

// src: PC_PDB_2019 (havok/source/physics/physics/collide/narrowphase/hknpmanifold.h:39, size 0x100)
template<int V0> struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;                                           // 0x80
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType; // 0x90
    unsigned char m_useIncreasedIterations;                             // 0x91
    unsigned char m_isNewSurface;                                       // 0x92
    unsigned char m_isNewManifold;                                      // 0x93
    int m_numVerticesOfQuad;                                            // 0x94
    const hknpMaterial* m_materialB;                                    // 0x98
    unsigned int m_shapeKeyA;                                           // 0xa0
    unsigned int m_shapeKeyB;                                           // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;                       // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;           // 0xb0
    hkVector4f m_comAOffset;                                            // 0xc0
    hkVector4f m_comBOffset;                                            // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;                              // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;                              // 0xf0
};

// src: PC_PDB_2019 (havok/source/physics/physics/collide/narrowphase/hknpmanifold.h:124, size 0x100)
struct hknpManifold : public hknpPaddedManifold<0>
{
};

// src: PC_PDB_2019 (hknpfullmanifoldutil.h:27, hknpfullmanifoldutil.inl:545-630, size 0x450)
struct hknpManifoldUtilVertices
{
    inline void getVertexWs(int index, hkVector4f& vertexOut) const
    {
        hkSimdFloat32 u; u.load<1>(&m_verticesABB_u[index]);
        hkSimdFloat32 v; v.load<1>(&m_verticesABB_v[index]);
        vertexOut.setAddMul(m_pos0Ws, m_uAxisWs, u);
        vertexOut.addMul(m_vAxisWs, v);
    }

    hkVector4f m_normalWs;                       // 0x0
    hkVector4f m_uAxisWs;                        // 0x10
    hkVector4f m_vAxisWs;                        // 0x20
    hkVector4f m_pos0Ws;                         // 0x30
    hkSimdFloat32 m_minDistance;                 // 0x40
    hkVector4f m_distancesB[5];                  // 0x50
    hkVector4fComparison m_isValid[12];          // 0xa0
    __declspec(align(16)) float m_distancesABB[48]; // 0x160
    hk4xVector2f m_verticesB[5];                 // 0x220
    __declspec(align(16)) float m_verticesABB_u[48]; // 0x2c0
    __declspec(align(16)) float m_verticesABB_v[48]; // 0x380
    int m_debugNumContactPoints;                 // 0x440
};

// src: PC_PDB_2019 0x141910ba0 (hknpcollision2dfastprocessutil.inl:231)
void hknpCollision2DFastProcessUtil_store4PointsAndDistances(
    const hknpManifoldUtilVertices& manifoldVerticesInMemory,
    const hknpShape& shapeA,
    const hknpShape& shapeB,
    const unsigned char* newBestQuad,
    const hkTransformf& transform,
    const hkVector4f& normalInA,
    const hkVector4f& normalInWs,
    bool gskProcessed,
    hknpManifold* __restrict manifoldOut)
{
    hkVector4f p0; manifoldVerticesInMemory.getVertexWs(newBestQuad[0], p0);
    hkVector4f p1; manifoldVerticesInMemory.getVertexWs(newBestQuad[1], p1);
    hkVector4f p2; manifoldVerticesInMemory.getVertexWs(newBestQuad[2], p2);
    hkVector4f p3; manifoldVerticesInMemory.getVertexWs(newBestQuad[3], p3);

    manifoldOut->m_positions[0] = p0;
    manifoldOut->m_positions[1] = p1;
    manifoldOut->m_positions[2] = p2;
    manifoldOut->m_positions[3] = p3;

    hkSimdFloat32 radiusA; radiusA.load<1>(&shapeA.m_convexRadius);
    hkSimdFloat32 radiusB; radiusB.load<1>(&shapeB.m_convexRadius);
    radiusB = radiusB + radiusA;

    hkSimdFloat32 d3; d3.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[3]]);
    hkSimdFloat32 d2; d2.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[2]]);
    hkSimdFloat32 d1; d1.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[1]]);
    hkSimdFloat32 d0; d0.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[0]]);
    hkVector4f distances2; distances2.set(d0, d1, d2, d3);

    if (!gskProcessed)
    {
        int mdistance = distances2.getIndexOfMinComponent<4>();
        distances2.setSub(distances2, radiusB);
        hkSimdFloat32 minD = distances2.getComponent(mdistance);
        manifoldOut->m_gskPosition.setXYZ_W(manifoldOut->m_positions[mdistance], minD);
        minD.store<1>(&manifoldOut->m_minimumDistance);
    }
    else
    {
        distances2.setSub(distances2, radiusB);
        distances2.horizontalMin<4>().store<1>(&manifoldOut->m_minimumDistance);
    }

    manifoldOut->m_normal = normalInWs;
    distances2.store<4>(manifoldOut->m_distances);
}
}   // namespace f4m_141910ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
