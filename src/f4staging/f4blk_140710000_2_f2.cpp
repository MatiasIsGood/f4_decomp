// src/f4staging/f4blk_140710000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1407124b0
namespace f4m_1407124b0 {
// <lambda_36a9ba64d93d9b07b73d77ce660cc4c0>::operator()  // src: PC_PDB_2019 0x1407124b0
// Aim-target predicate of BGSProcedureUseWeapon::ProcessHigh.

struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;     // 0x00
    NiPoint3A Location;  // 0x10
};

class TESObjectREFR;
struct AIProcess;
struct BGSProcedureUseWeaponExecState;

// A reference held by a smart pointer handle (NiPointer<TESObjectREFR>).  // src: PDB 1.10.155
struct NiPointer
{
    TESObjectREFR* pPtr;
};

typedef bool (*IsDeadFn)(TESObjectREFR* pRefr, bool bCheckKillFlag);
typedef float (*GetAngleZFn)(TESObjectREFR* pRefr);

struct TESObjectREFRVtable
{
    void* pEntries[192];       // 0x0000
    IsDeadFn IsDead;           // 0x0600
    void* pEntries2[6];        // 0x0608
    GetAngleZFn GetAngleZ;     // 0x0638
};

class TESForm
{
public:
    TESObjectREFRVtable* vtable;        // 0x000
    void* pSourceFiles;                 // 0x008
    unsigned int iFormFlags;            // 0x010
    unsigned int iFormID;               // 0x014
    unsigned short sInGameFormFlags;    // 0x018
    unsigned char cFormType;            // 0x01A
};

class TESObjectREFR : public TESForm
{
public:
    unsigned char pad_020[0xA0];        // 0x020
    OBJ_REFR data;                      // 0x0C0
};

struct BGSProcedureUseWeaponExecState
{
    unsigned char pad_000[0x3C];
    unsigned int eUseWeaponStatus;      // 0x3C
};

// Captures of the predicate.  // src: PDB 1.10.155
struct AimTargetFilter
{
    TESObjectREFR* ractor;                              // 0x00
    NiPointer* spattackTarget;                          // 0x08
    float* fdistSquaredToTarget;                        // 0x10
    float* fhalfCircleRadiusSq;                         // 0x18
    bool* breadyToFire;                                 // 0x20
    BGSProcedureUseWeaponExecState* rexecState;         // 0x28
    AIProcess** pproc;                                  // 0x30

    unsigned int operator()(TESObjectREFR* arRef);
};

extern const float DAT_142c49dd8;   // PI
extern const float DAT_142c49ddc;   // -PI
extern float DAT_14371b9a8;         // degrees of the aim tolerance
extern float DAT_143742110;         // TWOPI
extern float DAT_143742114;         // DEG_TO_RAD
extern float DAT_145a05a54;         // DEG_90

float FUN_141b8f780(const NiPoint3* pVector);   // NiPoint3::GetZAngleFromVector
void FUN_140e453e0(AIProcess* pProcess, TESObjectREFR* pActor, TESObjectREFR* pTarget);  // AIProcess::SetProcedureHeadTrackTarget

unsigned int AimTargetFilter::operator()(TESObjectREFR* arRef)
{
    unsigned int result = 1;
    TESObjectREFR* pTarget = arRef->cFormType == 0x41 ? arRef : nullptr;  // kFormType_ACHR

    if (pTarget != nullptr
        && pTarget != this->ractor
        && pTarget != this->spattackTarget->pPtr
        && ((unsigned char)((unsigned int)pTarget->iFormFlags >> 0xb) & 1) == 0
        && !pTarget->vtable->IsDead(pTarget, false))
    {
        NiPoint3 toDetectedActor = pTarget->data.Location;
        toDetectedActor.x -= this->ractor->data.Location.x;
        toDetectedActor.y -= this->ractor->data.Location.y;
        toDetectedActor.z -= this->ractor->data.Location.z;

        float distanceSq = toDetectedActor.x * toDetectedActor.x
                         + toDetectedActor.y * toDetectedActor.y
                         + toDetectedActor.z * toDetectedActor.z;

        if (distanceSq < *this->fdistSquaredToTarget
            && (toDetectedActor.x != 0.0f || toDetectedActor.y != 0.0f))
        {
            float zAngleToTarget = FUN_141b8f780(&toDetectedActor);
            float angleDelta = zAngleToTarget - this->ractor->vtable->GetAngleZ(this->ractor);

            if (angleDelta != 0.0f)
            {
                if (angleDelta < 0.0f)
                {
                    if (angleDelta > DAT_142c49ddc)
                        angleDelta = -angleDelta;
                    else
                        angleDelta += DAT_143742110;
                }
                else if (angleDelta > DAT_142c49dd8)
                {
                    angleDelta = DAT_143742110 - angleDelta;
                }
            }

            float absAngleDelta = angleDelta < 0.0f ? -angleDelta : angleDelta;
            if (absAngleDelta < DAT_143742114 * DAT_14371b9a8
                || (absAngleDelta < DAT_145a05a54 && distanceSq < *this->fhalfCircleRadiusSq))
            {
                *this->breadyToFire = false;
                this->rexecState->eUseWeaponStatus = 7;
                FUN_140e453e0(*this->pproc, this->ractor, pTarget);
                result = 0;
            }
        }
    }

    return result;
}
}   // namespace f4m_1407124b0
