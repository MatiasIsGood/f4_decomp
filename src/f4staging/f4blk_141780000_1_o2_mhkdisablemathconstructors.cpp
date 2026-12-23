// src/f4staging/f4blk_141780000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x141781860
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141781860 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct MotionData_141781860
{
    hkVector4f m_pad00;
    hkVector4f m_pad10;
    hkVector4f m_pad20;
    hkVector4f m_pad30;
    hkVector4f m_linearVelocity;
};

struct ShapeData_141781860
{
    int32_t m_pad00;
    int32_t m_pad04;
    int32_t m_pad08;
    int32_t m_pad0c;
    int32_t m_pad10;
    float m_convexRadius;
};

struct CdBody_141781860
{
    void* m_pad00;
    void* m_pad08;
    MotionData_141781860* m_motion;
    void* m_pad18;
    void* m_pad20;
    void* m_pad28;
    ShapeData_141781860* m_shape;
};

struct Manifold_141781860
{
    int32_t m_numPoints;
    float m_minDistance;
    int32_t m_pad08;
    int32_t m_pad0c;
    hkVector4f m_normal;
    hkVector4f m_triangleNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
    hkVector4f m_pad80;
    int32_t m_pad90;
    int32_t m_weldingFlag;
    int32_t m_pad98;
    int32_t m_pad9c;
    hkVector4f m_padA0;
    hkVector4f m_padB0;
    hkVector4f m_padC0;
    hkVector4f m_padD0;
    hkVector4f m_padE0;
    hkVector4f m_padF0;
};

extern const hkSimdFloat32 DAT_143828610;
extern const hkSimdFloat32 DAT_143828570;
extern const hkSimdFloat32 DAT_143828660;

namespace {

// src: PC_PDB_2019 0x141781860
void _triNormalWeld(
    void* tl,
    CdBody_141781860* cdBodyA,
    CdBody_141781860* cdBodyB,
    Manifold_141781860* __restrict manifolds,
    int numManifolds,
    float accuracy,
    float deltaTime)
{
    (void)tl;
    (void)accuracy;
    (void)deltaTime;

    hkVector4f relVel;
    relVel.setSub(cdBodyA->m_motion->m_linearVelocity, cdBodyB->m_motion->m_linearVelocity);

    for (int i = 0; i < numManifolds; ++i)
    {
        Manifold_141781860& m = manifolds[i];
        if (m.m_weldingFlag != 0)
        {
            hkVector4f normal = m.m_normal;
            hkSimdFloat32 cosThresh = hkSimdFloat32::fromFloat(0.99f);
            if (m.m_normal.dot<3>(m.m_triangleNormal).isLess(cosThresh))
            {
                if (normal.dot<3>(relVel).isLess(-DAT_143828610))
                {
                    hkVector4f triNormal = m.m_triangleNormal;
                    hkSimdFloat32 dotTriVel = triNormal.dot<3>(relVel);
                    hkSimdFloat32 velLenSq = relVel.lengthSquared<3>();
                    if ((dotTriVel * dotTriVel).isLessEqual(velLenSq * DAT_143828570))
                    {
                        hkSimdFloat32 radius = hkSimdFloat32::fromFloat(cdBodyA->m_shape->m_convexRadius);
                        hkSimdFloat32 dotTN = triNormal.dot<3>(normal);
                        hkSimdFloat32 negDotTN = -dotTN;

                        hkVector4f ortho;
                        ortho.setAddMul(normal, triNormal, negDotTN);

                        dotTN.setAbs(dotTN);

                        hkVector4f minDist;
                        minDist.setAll(DAT_143828660);

                        int numPoints = m.m_numPoints;
                        hkVector4f* pos = m.m_positions;
                        for (int j = 0; j < numPoints; j += 4)
                        {
                            hkVector4f d;
                            d.load<4>(&m.m_distances[j]);
                            d.setAdd(d, radius);
                            pos[0].setAddMul(pos[0], ortho, d.getComponent<0>());
                            pos[1].setAddMul(pos[1], ortho, d.getComponent<1>());
                            pos[2].setAddMul(pos[2], ortho, d.getComponent<2>());
                            pos[3].setAddMul(pos[3], ortho, d.getComponent<3>());
                            d.m_quad = _mm_sub_ps(_mm_mul_ps(d.m_quad, dotTN.m_real), radius.m_real);
                            minDist.setMin(minDist, d);
                            _mm_store_ps(&m.m_distances[j], d.m_quad);
                        }

                        minDist.horizontalMin<4>().store<1>(&m.m_minDistance);
                        m.m_normal = triNormal;
                    }
                }
            }
        }
    }
}

} // namespace
}   // namespace f4m_141781860
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141781ab0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141781ab0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

struct hknpBody;
struct hknpBodyQuality {
    enum FlagsEnum { ENABLE_MOTION_WELDING = 0x100 };
};
struct hknpMotion;
class hknpMaterial;
struct hknpShape {
    char m_referenceAndFlags[20];
    float m_convexRadius;
};
struct hknpTriangleShape;
struct hknpCdBodyBase {
    const hknpBody *m_body;
    const hknpBodyQuality *m_quality;
    const hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const hknpMaterial *m_material;
    unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {
    const hknpShape *m_leafShape;
};
class hknpSimulationThreadContext {
  public:
    char m_threadState[560];
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[256];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    hknpShapeCollector(hknpTriangleShape *prototype) : m_numShapeTags(0) { m_triangleShapePrototype = prototype; }
};
namespace hkcdGsk {
struct Cache {
    unsigned char m_vertexIds[4], m_dimAb;
    int getDimB() const { return m_dimAb & 3; }
    const unsigned char *idsB() const { return m_vertexIds + (m_dimAb >> 6); }
};
}
struct hknpManifoldCollisionCache {
    unsigned m_bodies[2];
    unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
    unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
    hkcdGsk::Cache m_gskCache;
};
struct hkcdManifold4 {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};
struct hknpManifold : hkcdManifold4 {
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
class hkcdVertex : public hkVector4f {};
namespace hknpWeldingUtil {
struct ManifoldData {
    hkVector4f m_triangleNormal, m_normal, m_gskPosition;
    float m_distance;
    unsigned char m_dimB;
    hkBool m_isTriangleOrQuad;
    hknpManifold *m_manifold;
    unsigned short m_weldedBy;
};
}
extern const float DAT_142c54428;
class hkcdWeldingUtil {
  public:
    struct MotionWeldConfig {
        hkTransformf m_transformA;
        const hkcdVertex *m_verticesA;
        int m_numVerticesA;
        const void *m_shapeA;
        hkVector4f m_velocityDirection, m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity, m_maxAllowedTotalCastDistance, m_gskDistance, m_extraConvexRadius,
            m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex *m_verticesB;
        int m_numVerticesB;
        const void *m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
    struct Config {
        float m_radiusA, m_tolerance;
        Config(float radius) : m_radiusA(radius), m_tolerance(DAT_142c54428) {}
    };
};
template <class T> class hkFixedArray {
  public:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *data, int size) : m_data(data), m_size(size) {}
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(T *storage, int size) : hkFixedArray<T>(storage, size) {}
};
extern const unsigned char DAT_142dc5aa8[2][4][4], DAT_142dc5aa0[2][4];
extern hkResult FUN_141780bc0(const hknpSolverInfo *__restrict solverInfo, const hknpCdBody &cdBodyA,
                              const hknpCdBodyBase &cdBodyB, const hkSimdFloat32 &accuracy,
                              hkLocalBuffer<hkcdVertex> *vertexBufferA,
                              hkcdWeldingUtil::MotionWeldConfig &configOut);
extern void FUN_141900c50(hknpManifold *manifolds, hknpWeldingUtil::ManifoldData *extraDatas,
                          int manifoldStriding, int numManifolds, const hknpCdBody &cdBodyA,
                          const hknpCdBodyBase &cdBodyB, hknpShapeCollector *leafShapeCollector,
                          const hkcdWeldingUtil::Config &config, hkcdWeldingUtil::MotionWeldConfig *motionConfig);

struct hknpWeldingModifier {
    struct WeldingInfo {
        hkFlags<hknpBodyQuality::FlagsEnum, unsigned> m_qualityFlags;
    };
};
namespace {
// src: PC_PDB_2019 0x141781ab0
void _neighborWeld(const hknpSimulationThreadContext &tl, const hknpSolverInfo *solverInfo,
                   const hknpWeldingModifier::WeldingInfo &wInfo, const hknpCdBody &cdBodyA,
                   const hknpCdBodyBase &cdBodyB, hknpManifold *manifolds, int numManifolds,
                   const hkSimdFloat32 &accuracy) {
    // The fresh stack allocation cannot overlap the input manifolds or their caches.
    hknpWeldingUtil::ManifoldData *__restrict extraDatas = hkAllocateStack<hknpWeldingUtil::ManifoldData>(128);
    hknpShapeCollector leafShapeCollector(tl.m_triangleShapePrototypes[0]);
    const hknpManifold *manifoldIt = manifolds;
    hknpWeldingUtil::ManifoldData *dataIt = extraDatas;
    hkLong remaining = numManifolds;
    if (remaining > 0) {
        const hkSimdFloat32 scale = accuracy * hkSimdFloat32::getConstant<HK_QUADREAL_INV_7>();
        const hkSimdFloat32 threshold =
            hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        do {
            const hknpManifold &manifold = *manifoldIt;
            hknpWeldingUtil::ManifoldData &data = *dataIt;
            const hkVector4f contactNormal = manifold.m_normal;
            const hknpManifoldCollisionCache &cache = *manifold.m_collisionCache;
            const int vertices = manifold.m_numVerticesOfQuad;
            const hkVector4f position = manifold.m_gskPosition;
            data.m_normal = contactNormal;
            const int dimB = cache.m_gskCache.getDimB();
            data.m_dimB = dimB;
            data.m_gskPosition = position;
            if (!vertices) {
                data.m_triangleNormal.setZero();
                data.m_isTriangleOrQuad = 0;
            } else {
                data.m_triangleNormal = manifold.m_weldNormal;
                const int edgeFlags = cache.m_scratch;
                data.m_isTriangleOrQuad = 1;
                if (edgeFlags && dimB < 3) {
                    const int quad = vertices == 4;
                    if (dimB == 2) {
                        const unsigned char *ids = cache.m_gskCache.idsB();
                        if (edgeFlags & DAT_142dc5aa8[quad][ids[0]][ids[1]])
                            data.m_normal = data.m_triangleNormal;
                    } else {
                        const int id = cache.m_gskCache.idsB()[0];
                        if (edgeFlags & DAT_142dc5aa0[quad][id])
                            data.m_normal = data.m_triangleNormal;
                    }
                }
            }
            hkSimdFloat32 alignment = data.m_normal.dot<3>(data.m_triangleNormal);
            if (alignment.isGreater(threshold)) {
                data.m_dimB = 3;
                data.m_normal = data.m_triangleNormal;
            } else if (data.m_dimB == 3 && alignment.isLess(zero)) {
                data.m_dimB = 0;
            }
            (position.getComponent<3>() - alignment * scale).store<1>(&data.m_distance);
            ++dataIt;
            ++manifoldIt;
        } while (--remaining);
    }
    // Keep the allocation and its size independent of the descriptor passed to motion setup.
    hkcdVertex *verticesA = hkAllocateStack<hkcdVertex>(256);
    hkLocalBuffer<hkcdVertex> vertexBufferA(verticesA, 256);
    hkcdWeldingUtil::MotionWeldConfig motionWeldConfig;
    unsigned useMotionWelding = wInfo.m_qualityFlags.get(hknpBodyQuality::ENABLE_MOTION_WELDING);
    if (useMotionWelding) {
        hkResult result = FUN_141780bc0(solverInfo, cdBodyA, cdBodyB, accuracy, &vertexBufferA, motionWeldConfig);
        if (result == HK_FAILURE)
            useMotionWelding = 0;
    }
    hkcdWeldingUtil::Config config(cdBodyA.m_leafShape->m_convexRadius);
    accuracy.store<1>(&config.m_tolerance);
    FUN_141900c50(manifolds, extraDatas, sizeof(hknpManifold), numManifolds, cdBodyA, cdBodyB,
                  &leafShapeCollector, config, useMotionWelding ? &motionWeldConfig : 0);
    hkDeallocateStack(verticesA, 256);
    hkDeallocateStack(extraDatas, 128);
}
} // namespace
}   // namespace f4m_141781ab0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
