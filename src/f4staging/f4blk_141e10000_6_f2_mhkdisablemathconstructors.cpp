// src/f4staging/f4blk_141e10000_6_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e16b70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e16b70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkContactPoint {
public:
    hkVector4f m_position, m_separatingNormal;
};
class bhkCharacterController {
public:
    struct Operations {
        void* collisionAndCharacterMethods[51];
        void (*GetPositionImpl)(const bhkCharacterController*, hkVector4f&, bool);
        void* placementMethods[5];
        void (*GetLinearVelocityImpl)(const bhkCharacterController*, hkVector4f&);
    };
    const Operations* operations;
    char collisionState[0x138];
    hkVector4f ForwardVec;
    char movementState[0x224];
    float fHeight;
    void SetRotationModifier(float afRotationMod, float afTime);
};
class bhkQuadOrientationController {
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController&, const hkContactPoint&, bhkCharacterController&);
};

// src: PC_PDB_2019 0x141e16b70
void bhkQuadOrientationController::ApplyRotationForBumpedCharacterImpl(
    bhkCharacterController& arCharCon, const hkContactPoint& arContactC, bhkCharacterController& arCharConHit) {
    hkVector4f toContact = arContactC.m_position;
    hkVector4f hkpos;
    arCharConHit.operations->GetPositionImpl(&arCharConHit, hkpos, false);
    hkVector4f curDirection;
    curDirection = arCharConHit.ForwardVec;
    toContact.sub(hkpos);
    curDirection(2) = 0.0f;
    toContact(2) = 0.0f;
    curDirection.normalize<3>();
    float projection = toContact.dot<3>(curDirection).getReal();
    curDirection.mul(hkSimdFloat32(projection));
    float rotation = projection / (arCharConHit.fHeight * 0.5f) - 0.05f;
    hkVector4f normal;
    normal = arContactC.m_separatingNormal;
    normal(2) = 0.0f;
    normal.normalize<3>();
    hkVector4f velocity;
    arCharCon.operations->GetLinearVelocityImpl(&arCharCon, velocity);
    velocity(2) = 0.0f;
    float headOnCheck = 0.0f;
    if (velocity.normalizeIfNotZero<3>())
        headOnCheck = (-velocity.dot<3>(normal)).getReal();
    rotation *= headOnCheck;
    if (rotation > 1.0f)
        rotation = 1.0f;
    else if (rotation < 0.0f)
        rotation = 0.0f;
    if (rotation > 0.0f) {
        hkVector4f cross;
        cross.setCross(toContact, curDirection);
        if (cross.getComponent<2>().getReal() > 0.0f)
            rotation *= -1.0f;
        arCharConHit.SetRotationModifier(rotation * 2.0f, 0.2f);
    }
}
}   // namespace f4m_141e16b70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
