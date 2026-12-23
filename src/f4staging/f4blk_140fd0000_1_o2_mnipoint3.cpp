// src/f4staging/f4blk_140fd0000_1_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140fd1da0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fd1da0 {
#define NIPOINT3_SPECIAL_MEMBERS

class BGSMaterialType;
class NiNode;
class bhkWorld;
class hknpShape;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
    };
}

// src: PC_PDB_2019 (CFilter: the collision filter info, 4 bytes)
class CFilter
{
public:
    unsigned int uiFilter;
};

// src: Havok SDK (hknpBodyId)
struct hknpBodyId
{
    int m_serialAndIndex;
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// src: Havok SDK (hknpBody, 0x90 bytes)
class hknpBody
{
public:
    char cData00[0x48];
    const hknpShape* m_shape;   // 0x48
    char cData50[0x90 - 0x50];
};

// src: Havok SDK (hknpWorld)
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (bhkWorld: the game's wrapper of the Havok world)
class bhkWorld
{
public:
    char cData00[0x60];
    hknpWorld* pWorld;   // 0x60
};

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aShapeKey);
}

// src: PC_PDB_2019 (BGSMaterialType)
class BGSMaterialType
{
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

// The form type of a placed actor (ACHR).  src: modding community
const unsigned char kFormTypeActor = 0x41;

// src: PC_PDB_2019 (TESObjectREFR; private copy of the fields used here)
class TESObjectREFR
{
public:
    char cData00[0x1a];
    unsigned char cFormType;        // 0x1a
    char cData1B[0xb8 - 0x1b];
    TESObjectCELL* parentCell;      // 0xb8
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& arPoint, const NiPoint3& arFrom);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* apBone);
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
public:
    BGSMaterialType* GetMaterialAtImpact(TESObjectREFR* apTargetRef, const NiPoint3& arHitLocation, CFilter aCollisionFilter,
        hknpBodyId aBodyId, unsigned int aShapeKey, NiNode* apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);

    char cDataC0[0x180 - 0xc0];
    NiPoint3 MovementDirection;     // 0x180
};

// src: PC_PDB_2019 0x140fd1da0
BGSMaterialType* Projectile::GetMaterialAtImpact(TESObjectREFR* apTargetRef, const NiPoint3& arHitLocation, CFilter aCollisionFilter,
    hknpBodyId aBodyId, unsigned int aShapeKey, NiNode* apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb)
{
    BGSMaterialType* pMaterial = 0;
    bhkWorld* pWorld = 0;
    if (apTargetRef)
    {
        Actor* pActor = apTargetRef->cFormType == kFormTypeActor ? static_cast<Actor*>(apTargetRef) : 0;
        if (pActor)
        {
            if (aeDamagedLimb == BGSBodyPartDefs::LIMB_NONE)
            {
                NiPoint3 loc(arHitLocation.x, arHitLocation.y, arHitLocation.z);
                NiNode* pBone = apClosestBone;
                if (!pBone)
                    pBone = pActor->GetClosestBone(loc, MovementDirection);
                if (pBone)
                    pMaterial = pActor->GetBloodImpactMaterial(pActor->GetDamageLocation(pBone));
            }
            else
            {
                pMaterial = pActor->GetBloodImpactMaterial(aeDamagedLimb);
            }
            if (pMaterial)
                return pMaterial;
        }
        if (apTargetRef->parentCell)
            pWorld = apTargetRef->parentCell->GetHavokWorld();
    }
    if (!pWorld && parentCell)
        pWorld = parentCell->GetHavokWorld();
    if (pWorld)
    {
        hknpWorld* pHavokWorld = pWorld->pWorld;
        if (pHavokWorld)
        {
            const hknpBody* pBody;
            {
                hknpReadLock kLock(pHavokWorld->m_threadSafetyCheck);
                pBody = &pHavokWorld->m_bodies[aBodyId.m_serialAndIndex];
            }
            return BGSMaterialType::GetMaterialFromID(bhkUtilFunctions::GetMaterialForShape(pBody->m_shape, aShapeKey));
        }
    }
    return pMaterial;
}
}   // namespace f4m_140fd1da0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
