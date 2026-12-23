// src/f4staging/f4blk_141d90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d96060
namespace f4m_141d96060 {
class hknpBSMoveLimitModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x141d96060
int hknpBSMoveLimitModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace f4m_141d96060

// @f4 0x141d96070
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141d96070 {
#define hkSse_floatTwo DAT_142db9e90

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 4, MOVE_LIMIT = 0x08000000 };

    hkTransformf m_transform;
    hkUint32 m_flags;
};

class hknpMotion {
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

struct hknpCdBody {
    const hknpBody* m_body;
    const class hknpShape* m_shape;
    const hknpMotion* m_motion;
};

struct hknpManifold {
    unsigned char contactData[0xe0];
    hkVector4f m_inverseMassFactors[2];
};

class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hknpBSMoveLimitModifier {
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& threadContext,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& bodyA,
                                         const hknpCdBody& bodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x141d96070
void hknpBSMoveLimitModifier::manifoldProcessCallback(const hknpSimulationThreadContext&,
                                                     const hknpModifierSharedData&, const hknpCdBody& bodyA,
                                                     const hknpCdBody& bodyB, hknpManifold* __restrict manifold)
{
    const hknpBody* const body1 = bodyA.m_body;
    const bool limitedA = body1 && (body1->m_flags & hknpBody::MOVE_LIMIT);
    const hknpBody* const body2 = bodyB.m_body;
    const bool limitedB = body2 && (body2->m_flags & hknpBody::MOVE_LIMIT);
    if (limitedA == limitedB) {
        return;
    }

    const float minimumMass = 95.0f;
    const unsigned int nonDynamic = hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED;
    if (limitedA && body2 && !(body2->m_flags & nonDynamic) && bodyB.m_motion->getMass() > minimumMass) {
        manifold->m_inverseMassFactors[1].setZero();
    } else if (limitedB && body1 && !(body1->m_flags & nonDynamic) && bodyA.m_motion->getMass() > minimumMass) {
        manifold->m_inverseMassFactors[0].setZero();
    }
}
}   // namespace f4m_141d96070
#pragma pop_macro("hkSse_floatTwo")
