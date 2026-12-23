// src/f4staging/f4blk_140050000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x14005b030
namespace f4m_14005b030 {
struct NiAVObject : public NiRefObject
{
};

template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
};

struct BSFlattenedBoneRef
{
    NiPointer<NiAVObject> spBone;
    int iIndex;

    BSFlattenedBoneRef() : iIndex(-1) {}
};

struct TESObjectREFR_VTable
{
    void* slots[0x460 / 8];
    NiAVObject* (__fastcall* Get3D)(const TESObjectREFR*);
};

struct bhkNPCollisionObject;
struct hknpBSWorld;

struct InitActionI
{
    virtual ~InitActionI();
    void* upNext;
};

namespace BGSMotorAction
{
    enum Errors
    {
        ERR_OK = 0,
        ERR_NO_3D = 1,
        ERR_BAD_TARGET = 2,
        ERR_NO_WORLD = 3,
        ERR_ALREADY_ADDED = 4,
        ERR_NOT_FOUND = 5
    };

    struct Action : public hkReferencedObject
    {
    };

    struct FanMotor : public InitActionI
    {
        mutable hkRefPtr<Action> spAction;
        BSFixedString Target;
        hkVector4f VelForce;
        bool bOn;

        Errors FUN_14005b030(TESObjectREFR& arReference) const;
    };
}

extern "C" bool FUN_141ba1420(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&) throw();
bhkNPCollisionObject* FUN_141d7f370(NiAVObject*);
hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject*);
bool FUN_14005ab50(BGSMotorAction::Action*, hknpBSWorld*);

BGSMotorAction::Errors BGSMotorAction::FanMotor::FUN_14005b030(TESObjectREFR& arReference) const
{
    Errors result = ERR_NOT_FOUND;
    if (spAction)
    {
        result = ERR_NO_3D;
        NiAVObject* p3D = (*(TESObjectREFR_VTable**)&arReference)->Get3D(&arReference);
        if (p3D)
        {
            BSFlattenedBoneRef refData;
            if (FUN_141ba1420(p3D, Target, refData))
            {
                if (refData.spBone.m_pObject)
                {
                    bhkNPCollisionObject* pCol = FUN_141d7f370(refData.spBone.m_pObject);
                    if (pCol)
                    {
                        hknpBSWorld* pWorld = FUN_141d7f880(pCol);
                        if (pWorld)
                        {
                            FUN_14005ab50(spAction, pWorld);
                            result = ERR_OK;
                        }
                        else
                        {
                            result = ERR_NO_WORLD;
                        }
                    }
                }
            }
        }

        spAction = 0;
    }

    return result;
}
}   // namespace f4m_14005b030
