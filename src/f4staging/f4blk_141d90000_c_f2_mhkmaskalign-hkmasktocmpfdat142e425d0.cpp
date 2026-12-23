// src/f4staging/f4blk_141d90000_c_f2_mhkmaskalign-hkmasktocmpfdat142e425d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e425d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"

// @f4 0x141d9c080
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141d9c080 {
#define HK_MASKTOCMP_F DAT_142e425d0
#define HKMASKALIGN_SPECIAL_MEMBERS

extern float DAT_1438532c8;

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBSWorld;
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld *spWorldNP;
};

class hkContactPoint {
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

class bhkNPCollisionObject : public NiRefObject {
public:
    static bhkNPCollisionObject *Getbhk(const hknpBSWorld *, const hknpBodyId &);
};

class bhkCharacterController;
class bhkICharOrientationController {
public:
    struct Methods {
        void *orientation[6];
        void (*OnBump)(bhkICharOrientationController *, bhkCharacterController &,
                       const hkContactPoint &, bhkCharacterController &);
    } *methods;
};

class bhkCharacterController {
public:
    struct Methods {
        void *inherited[64];
        bhkWorld *(*GetWorldImpl)(const bhkCharacterController *);
        // The body ID call writes its result into the second argument.
        hknpBodyId *(*GetBodyId)(const bhkCharacterController *, hknpBodyId *);
    } *methods;
    char movementState[0x170 - sizeof(Methods *)];
    hkVector4f InitialVelocity, VelocityMod, Direction, RotCenter, PushDelta;
    char supportState[0x268 - 0x1c0];
    bhkICharOrientationController *pOrientationCtrl;
    char surfaceAndContext[0x300 - 0x270];
    unsigned iFlags;
    char motionSettings[0x350 - 0x304];
    unsigned iPushCount;
    char shapeSettings[0x380 - 0x354];
    int eSize;
    unsigned iPriority;
    char supportAndBump[0x3a8 - 0x388];
    bhkNPCollisionObject *spBumpedCharCollisionObject;

    void SetVelocityModifier(const NiPoint3A &arVelocity, float afTime);
    void HandleBumpedCharacter(bhkCharacterController &arCharCon, const hkContactPoint &arContact);
};

// src: PC_PDB_2019 0x141d9c080
void bhkCharacterController::HandleBumpedCharacter(bhkCharacterController &arCharCon,
                                                     const hkContactPoint &arContact) {
    if (!arCharCon.methods->GetWorldImpl(&arCharCon))
        return;

    hknpBodyId id;
    arCharCon.methods->GetBodyId(&arCharCon, &id);
    bhkNPCollisionObject *hit = bhkNPCollisionObject::Getbhk(
        arCharCon.methods->GetWorldImpl(&arCharCon)->spWorldNP, id);
    bhkNPCollisionObject *previous = spBumpedCharCollisionObject;
    if (previous != hit) {
        if (hit)
            hit->IncRefCount();
        spBumpedCharCollisionObject = hit;
        if (previous)
            previous->DecRefCount();
    }
    if (arCharCon.iPriority > iPriority || (arCharCon.iFlags & 0x4000))
        return;

    hkVector4f normal = arContact.m_separatingNormal;
    normal(2) = 0.0f;
    if (normal.lengthSquared<3>().getReal() > 0.0f)
        normal.normalize<3>();

    hkVector4f vel = InitialVelocity;
    hkVector4f otherVel = arCharCon.InitialVelocity;
    vel(2) = 0.0f;
    otherVel(2) = 0.0f;
    float speed = (vel.dot<3>(normal) - otherVel.dot<3>(normal)).getReal();
    if (eSize == 2)
        speed += -20.0f;
    if (!(speed >= 0.0f)) {
        normal.m_quad = _mm_mul_ps(normal.m_quad, _mm_set1_ps(speed * 0.25f));
        float x = normal.getComponent(0).getReal() * DAT_1438532c8;
        float y = normal.getComponent(1).getReal() * DAT_1438532c8;
        float z = normal.getComponent(2).getReal() * DAT_1438532c8;
        arCharCon.PushDelta.add(normal);
        ++arCharCon.iPushCount;
        NiPoint3A modifier;
        modifier.x = x;
        modifier.y = y;
        modifier.z = z;
        arCharCon.SetVelocityModifier(modifier, 0.01f);
        pOrientationCtrl->methods->OnBump(pOrientationCtrl, *this, arContact, arCharCon);
    }
}
}   // namespace f4m_141d9c080
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
