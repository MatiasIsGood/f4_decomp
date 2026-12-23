// src/f4staging/f4blk_140d70000_7_f2_mhkmasktocmpfdat142d3f0a0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d3f0a0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSTArray.h"
extern "C" { extern __declspec(align(16)) const int DAT_142d3f0a0[16 * 4]; }

// @f4 0x140d77fd0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140d77fd0 {
#define HK_MASKTOCMP_F DAT_142d3f0a0


template <class T, class A> class BSTArray;

class BSPathingLocation {
public:
    ~BSPathingLocation();
    NiPoint3 Location;
    const class BSNavmeshInfo *pNavMesh;
    const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> *pNavMeshes;
    class BSPathingCell *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
extern void FUN_1416540e0(hkVector4f *, const hkMatrix3f &, const hkVector4f &) throw();
extern void FUN_14169a0a0(hkQuaternionf *, const hkVector4f &, float) throw();
class Actor;
class BSPathing {
public:
    bool GetNavmeshNormalForLocation(BSPathingLocation &aLocation, NiPoint3 &aRetNormal) throw();
};
class Pathing : public BSPathing {
public:
    BSPathingLocation MakePathingLocation(const Actor *apActor);
};
class bhkCharacterController {
public:
    struct VTable {
        void (*baseMethods[55])();
        void (*GetTransform)(bhkCharacterController *, hkTransformf &);
    };
    const VTable *vtable;
    char motionState[0x1e0 - sizeof(void *)];
    hkVector4f hkSupportNorm;
    char collisionState[0x300 - 0x1f0];
    unsigned iFlags;
    char movementTimers[0x314 - 0x304];
    float fCalculatePitchTimer;
    char movementState[0x334 - 0x318];
    float fPitchAngle, fRollAngle;
    void GetTransform(hkTransformf &transf) throw() { vtable->GetTransform(this, transf); }
    bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    void ApplyRotation(const hkQuaternionf &arRotZ, bool abForceWarp) throw();
};
class AIProcess {
public:
    bhkCharacterController *GetCharController();
};
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3 Angle;
    float anglePadding;
    NiPoint3 Location;
    float locationPadding;
    class TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm {
public:
    char referenceState[0xc0 - sizeof(TESForm)];
    OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - sizeof(TESObjectREFR)];
    AIProcess *currentProcess;
    void ForceUpdateCCPitchAndRollUsingNavmesh();
};
extern Pathing *DAT_1458cd038;
extern float DAT_1438532b4, DAT_1438532b8, DAT_1437925d8;
extern const hkVector4f DAT_146543e20;
inline float ClampAngle(float value, float low, float high) {
    if (value > high) value = high;
    else if (value < low) value = low;
    return value;
}

// src: PC_PDB_2019 0x140d77fd0
void Actor::ForceUpdateCCPitchAndRollUsingNavmesh() {
    if (!currentProcess) return;
    bhkCharacterController *controller = currentProcess->GetCharController();
    if (!controller || !(controller->iFlags & 0x6000000)) return;
    BSPathingLocation loc = DAT_1458cd038->MakePathingLocation(this);
    NiPoint3 navmeshNorm;
    if (DAT_1458cd038->GetNavmeshNormalForLocation(loc, navmeshNorm)) {
        hkVector4f navmeshNormHK;
        navmeshNormHK(0) = navmeshNorm.x;
        navmeshNormHK(1) = navmeshNorm.y;
        navmeshNormHK(2) = navmeshNorm.z;
        navmeshNormHK(3) = 0.0f;
        controller->hkSupportNorm = navmeshNormHK;
        controller->fCalculatePitchTimer = DAT_1438532b8;
        hkTransformf transf;
        controller->GetTransform(transf);
        float maxTilt = DAT_1437925d8 * DAT_1438532b4;
        hkVector4f rotDir;
        FUN_1416540e0(&rotDir, transf.getRotation(), navmeshNormHK);
        if (controller->HasFlag(26)) {
            float roll = -1.0f * rotDir.getComponent(0).getReal();
            float low = -maxTilt;
            if (roll > maxTilt) roll = maxTilt;
            else if (roll < low) roll = low;
            controller->fRollAngle = roll;
        }
        if (controller->HasFlag(25))
            controller->fPitchAngle = ClampAngle(rotDir.getComponent(1).getReal(), -maxTilt, maxTilt);
        hkQuaternionf hkrot;
        FUN_14169a0a0(&hkrot, DAT_146543e20, -data.Angle.z);
        bool wasSet = controller->HasFlag(17);
        controller->iFlags |= 1u << 17;
        controller->ApplyRotation(hkrot, true);
        if (!wasSet) controller->iFlags &= ~(1u << 17);
    }
}
}   // namespace f4m_140d77fd0
#pragma pop_macro("HK_MASKTOCMP_F")
