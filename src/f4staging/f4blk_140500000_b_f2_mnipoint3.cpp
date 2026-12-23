// src/f4staging/f4blk_140500000_b_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include <math.h>

// @f4 0x14050b6b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14050b6b0 {
#define NIPOINT3_SPECIAL_MEMBERS

extern unsigned DAT_1467347b4;                              // _tls_index
extern "C" __declspec(thread) unsigned char DAT_146a8d539;  // per-thread physics world lock state

extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_142c4b190;   // 1e-06f, the unitize tolerance
extern const float DAT_145c08da0;   // NiPoint3::ZERO.x
extern const float DAT_145c08da4;   // NiPoint3::ZERO.y
extern const float DAT_145c08da8;   // NiPoint3::ZERO.z

class hknpBSWorld;
class NiAVObject;

// The physics world a cell keeps for its collision.  src: PDB 1.10.155
struct bhkWorld
{
    unsigned char pad00[0x60];
    hknpBSWorld* pWorldNP;   // 0x60
};

extern "C" bhkWorld* FUN_1403b49a0(TESObjectCELL* apCell);   // TESObjectCELL::GetbhkWorld
extern "C" void FUN_141d6d890(hknpBSWorld* apWorld);         // hknpBSWorld::markForWrite
extern "C" void FUN_141d6d8b0(hknpBSWorld* apWorld);         // hknpBSWorld::unmarkForWrite
extern "C" void FUN_141d6d8f0(hknpBSWorld* apWorld);         // hknpBSWorld::unmarkForRead

extern "C" bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int* auiOffset, void* apRefObject, void* apContainer, void* apScript,
                              void* apScriptLocals, float* afImpulseMag, float* afx, float* afy, float* afz);

// The lock the impulse holds on the physics world while it is being pushed.  src: PDB 1.10.155
class hknpBSWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    hknpBSWorldLock(hknpBSWorld* apWorld, LockType aeType) : m_pWorld(apWorld), m_eType(aeType)
    {
        if (DAT_146a8d539 == 0)
        {
            if (m_pWorld != nullptr)
            {
                if (m_eType == kRead)
                    FUN_141d6d8f0(m_pWorld);
                else
                    FUN_141d6d890(m_pWorld);
            }
        }
        else
        {
            m_pWorld = nullptr;
            m_eType = kNone;
        }
    }

    void UnlockRead() { FUN_141d6d8f0(m_pWorld); }
    void UnlockWrite() { FUN_141d6d8b0(m_pWorld); }
    void Unlock()
    {
        if (m_eType == kRead) UnlockRead(); else UnlockWrite();
    }
    ~hknpBSWorldLock()
    {
        if (m_pWorld != nullptr)
        {
            if (m_eType == kRead)
                FUN_141d6d8f0(m_pWorld);
            else
                FUN_141d6d8b0(m_pWorld);
        }
    }

    hknpBSWorld* m_pWorld;   // 0x00
    LockType m_eType;        // 0x08
};

// What the traversal applies to every collision object of the reference.
struct ApplyImpulseVisitor
{
    ApplyImpulseVisitor(float afX, float afY, float afZ, float afMagnitude, hknpBSWorld* apWorld)
        : m_kDirection(afX, afY, afZ), m_fMagnitude(afMagnitude), m_pWorld(apWorld) {}

    NiPoint3 m_kDirection;   // 0x00
    float m_fMagnitude;      // 0x0c
    hknpBSWorld* m_pWorld;   // 0x10
};

extern "C" void FUN_140514fe0(NiAVObject* apObject, const ApplyImpulseVisitor& arVisitor);

typedef NiAVObject* (__fastcall* Get3DFn)(void* pObject);

class Script
{
public:
    static bool ApplyHavokImpulse(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Pushes the collision of the reference along the direction the parameters give.
// src: PC_PDB_2019 0x14050b6b0
bool Script::ApplyHavokImpulse(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fimpulseMag = 0.0f;
    float fx = 0.0f;
    float fy = 0.0f;
    float fz = 0.0f;

    if (FUN_1404e37d0(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                      apScriptLocals, &fimpulseMag, &fx, &fy, &fz))
    {
        NiAVObject* pObject3D = ((Get3DFn)(*(void***)apRefObject)[0x460 / 8])(apRefObject);
        if (pObject3D != nullptr && (fx != DAT_145c08da0 || fy != DAT_145c08da4 || fz != DAT_145c08da8))
        {
        NiPoint3 kDirection(fx, fy, fz);
        float fLength = sqrtf(kDirection.x * kDirection.x + kDirection.y * kDirection.y + kDirection.z * kDirection.z);
        if (fLength > DAT_142c4b190)
        {
            float fRecip = DAT_142c48d60 / fLength;
            kDirection.x *= fRecip;
            kDirection.y *= fRecip;
            kDirection.z *= fRecip;
        }
        else
        {
            kDirection.x = 0.0f;
            kDirection.y = 0.0f;
            kDirection.z = 0.0f;
        }

        TESObjectCELL* pParentCell = apRefObject->pParentCell;
        hknpBSWorld* pWorldNP = pParentCell != nullptr ? FUN_1403b49a0(pParentCell)->pWorldNP : nullptr;
        hknpBSWorld* pLockWorld = pWorldNP;
        hknpBSWorldLock::LockType eType = hknpBSWorldLock::kWrite;
        if (DAT_146a8d539 == 0)
        {
            if (pLockWorld != nullptr)
                FUN_141d6d890(pLockWorld);
        }
        else
        {
            pLockWorld = nullptr;
            eType = hknpBSWorldLock::kNone;
        }
        FUN_140514fe0(pObject3D, ApplyImpulseVisitor(kDirection.x, kDirection.y, kDirection.z, fimpulseMag, pWorldNP));
        if (pLockWorld != nullptr)
        {
            if (eType == hknpBSWorldLock::kRead)
            {
                FUN_141d6d8f0(pLockWorld);
                return true;
            }
            FUN_141d6d8b0(pLockWorld);
            return true;
        }
        return true;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050b6b0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
