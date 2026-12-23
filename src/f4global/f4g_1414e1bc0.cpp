#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hknpSurfaceVelocity;

class hknpMaterial
{
public:
    enum TriggerType
    {
        TRIGGER_TYPE_NONE = 0,
        TRIGGER_TYPE_ENTER = 1,
        TRIGGER_TYPE_LEAVE = 2,
    };

    enum CombinePolicy
    {
        COMBINE_POLICY_AVERAGE = 0,
        COMBINE_POLICY_MIN = 1,
        COMBINE_POLICY_MAX = 2,
    };

    enum MassChangerCategory
    {
        MASS_CHANGER_IGNORE = 0,
        MASS_CHANGER_INCREASE = 1,
        MASS_CHANGER_DECREASE = 2,
    };

    hkStringPtr m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    hkEnum<TriggerType, unsigned char> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;
    hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkEnum<MassChangerCategory, unsigned char> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    unsigned __int64 m_userData;
    hkBool m_isShared;
};

// src: PC_PDB_2019 0x1414e1bc0
template void hkArrayBase<hknpMaterial>::copy(hknpMaterial* dst, const hknpMaterial* src, int n);
