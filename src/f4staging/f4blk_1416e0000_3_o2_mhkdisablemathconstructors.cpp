// src/f4staging/f4blk_1416e0000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416e3160
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416e3160 {
// the unit was built with HK_DISABLE_MATH_CONSTRUCTORS (the shared prelude's documented switch)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (function name, parameter name, the local hit; class, member and virtual names and layouts of the
// stand-in types below); hknp is not in the Havok 2014.1.0 SDK we hold; the vector and transform code is the SDK's
// (the shared prelude)

// src: PDB 1.10.155 (members m_position, m_normal); the fraction, body infos, query type and hit result are copied only
struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    unsigned char unknown020[0x40];
};

// src: PDB 1.10.155 (class, base, members, virtual slots 2 to 6)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace
{
    // src: PDB 1.10.155 (class, base, members, the overrides of slots 2 to 6)
    class hknpScaledConvexShapeScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        virtual void reset();
        virtual void addHit(const hknpCollisionResult& flippedHit);
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult* getHits() const;

        hkVector4f m_translation;
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;
    };
}

// a hit against the unscaled child shape, taken back into the scaled shape's space (position scaled, offset and
// transformed; normal scaled by the inverse scale, rotated and normalized) and passed to the child collector, whose
// early-out threshold this collector then takes over
void hknpScaledConvexShapeScaleAndTransformCollector::addHit(const hknpCollisionResult& flippedHit)
{
    hknpCollisionResult hit = flippedHit;

    hit.m_position.mul(m_scale);
    hit.m_position.add(m_translation);
    hit.m_position._setTransformedPos(*m_transform, hit.m_position);

    hit.m_normal.mul(m_invScale);
    hit.m_normal._setRotatedDir(m_transform->getRotation(), hit.m_normal);
    hit.m_normal.normalize<3, HK_ACC_MID, HK_SQRT_IGNORE>();

    m_childCollector->addHit(hit);
    m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace f4m_1416e3160
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
