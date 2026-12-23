// src/f4staging/f4blk_140ff0000_1_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "Actor.h"
#include <stdlib.h>
#include <float.h>

// @f4 0x140ff1a00
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140ff1a00 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string handle; private copy because the shared header has no members yet)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;   // 0x00
};

// The shader data's empty path: a function static built on first use
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0x00
};

class NiObjectNET : public NiRefObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

class NiPoint2
{
public:
    float x;   // 0x00
    float y;   // 0x04
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern const NiPoint2 DAT_145c08fd8;   // NiPoint2::ZERO

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;   // the invalid actor handle

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Q14: declared noalias, standing in for the link-time knowledge that the handle manager keeps no pointer to the smart pointer
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// A combat actor: the controller's cached pointer, or its handle when nothing is cached
struct CombatActorReference
{
    CombatActorReference() : pActor(0) { hActor.iBits = 0; }
    CombatActorReference(const CombatActorReference& arOther) : pActor(arOther.pActor), hActor(arOther.hActor) {}
    CombatActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;        // 0x00
    ActorHandle hActor;   // 0x08
};

// The actor a combat actor reference resolves to, held while in use
class CombatActorPointer : public NiPointer<Actor>
{
public:
    CombatActorPointer(CombatActorReference akReference)
    {
        if (akReference.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(akReference.hActor, *this);
            pActor = m_pObject;
        }
        else
            pActor = akReference.pActor;
    }
    operator Actor*() const { return pActor; }

    Actor* pActor;   // 0x08
};

// src: PC_PDB_2019 (CombatController: the attacker's handle at 0x68 and its cached pointer at 0x178)
class CombatController
{
public:
    CombatActorReference GetAttacker() const { return CombatActorReference(spCachedAttacker.m_pObject, hAttacker); }

    void* pUnk00;   // 0x00
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    void* pUnk18;   // 0x18
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    ActorHandle hAttacker;   // 0x68
    ActorHandle hTarget;     // 0x6c
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    void* pUnkd0;   // 0xd0
    void* pUnkd8;   // 0xd8
    void* pUnke0;   // 0xe0
    void* pUnke8;   // 0xe8
    void* pUnkf0;   // 0xf0
    void* pUnkf8;   // 0xf8
    void* pUnk100;   // 0x100
    void* pUnk108;   // 0x108
    void* pUnk110;   // 0x110
    void* pUnk118;   // 0x118
    void* pUnk120;   // 0x120
    void* pUnk128;   // 0x128
    void* pUnk130;   // 0x130
    void* pUnk138;   // 0x138
    void* pUnk140;   // 0x140
    void* pUnk148;   // 0x148
    void* pUnk150;   // 0x150
    void* pUnk158;   // 0x158
    void* pUnk160;   // 0x160
    void* pUnk168;   // 0x168
    void* pUnk170;   // 0x170
    NiPointer<Actor> spCachedAttacker;   // 0x178
};

// src: PC_PDB_2019 (CombatAimController: the base of the aim controllers, 0x40 bytes)
class CombatAimController
{
public:
    enum PRIORITY
    {
        kPriority_Low
    };

    CombatAimController(CombatController* apCombatController, PRIORITY aePriority);
    virtual ~CombatAimController();

    CombatActorReference GetAttacker() const
    {
        return pCombatController ? pCombatController->GetAttacker() : CombatActorReference();
    }

    void* pUnk08;                         // 0x08
    CombatController* pCombatController;  // 0x10
    void* pUnk18;                         // 0x18
    void* pUnk20;                         // 0x20
    void* pUnk28;                         // 0x28
    unsigned int uiUnk30;                 // 0x30
    unsigned int uiFlags;                 // 0x34
    void* pUnk38;                         // 0x38
};

struct CombatRange
{
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}

    float fMinRange;   // 0x00
    float fMaxRange;   // 0x04
};

class MagicItem : public TESForm
{
public:
    int GetLargestArea() const;
};

// The explosion a projectile makes: its radius at 0x128
class BGSExplosion
{
public:
    void* pUnk00;   // 0x00
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    void* pUnk18;   // 0x18
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    void* pUnk68;   // 0x68
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    void* pUnkd0;   // 0xd0
    void* pUnkd8;   // 0xd8
    void* pUnke0;   // 0xe0
    void* pUnke8;   // 0xe8
    void* pUnkf0;   // 0xf0
    void* pUnkf8;   // 0xf8
    void* pUnk100;   // 0x100
    void* pUnk108;   // 0x108
    void* pUnk110;   // 0x110
    void* pUnk118;   // 0x118
    void* pUnk120;   // 0x120
    float fRadius;   // 0x128
};

// src: PC_PDB_2019 (BGSProjectile: its data at 0xc0, the explosion at 0xe8)
class BGSProjectile
{
public:
    void* pUnk00;   // 0x00
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    void* pUnk18;   // 0x18
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    void* pUnk68;   // 0x68
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    void* pUnkd0;   // 0xd0
    void* pUnkd8;   // 0xd8
    void* pUnke0;   // 0xe0
    BGSExplosion* pExplosionType;   // 0xe8
};

// The weapon form: its enchantment at 0xd0
class TESObjectWEAP : public TESForm
{
public:
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    void* pUnk68;   // 0x68
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    MagicItem* pFormEnchanting;   // 0xd0
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    TESForm* pObject;       // 0x00
    void* spInstanceData;   // 0x08
};

class CombatUtilities
{
public:
    static float CalculateProjectileSpeed(Actor* apActor, BGSProjectile* apProjectile, const BGSObjectInstance& arItem);
};

extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
extern SettingT<GameSettingCollection> fCombatRangedDistance;

// A time stamp never set
static const AITimeStamp kNeverTimeStamp = { -FLT_MAX };

// src: PC_PDB_2019 (CombatProjectileAimController: aims a projectile weapon, 0xd0 bytes)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController(CombatController* apCombatController, BGSProjectile* apProjectile, const BGSObjectInstance& arItem, NiAVObject* apFireNode, float afMaxRange, CombatAimController::PRIORITY aePriority);
    virtual ~CombatProjectileAimController();

    BGSProjectile* pProjectile;           // 0x40
    float fProjectileSpeed;               // 0x48
    float fProjectileRadius;              // 0x4c
    float fProjectileDelay;               // 0x50
    NiPoint3 AnticipatedLocation;         // 0x54
    NiPoint3 AnticipatedRotation;         // 0x60
    NiPoint2 AnticipatedAimAngles;        // 0x6c
    NiPoint3 AnticipatedFireLocation;     // 0x74
    NiPoint3 TargetLocation;              // 0x80
    NiPoint3 TargetLocationOffset;        // 0x8c
    NiPoint3 AimOffset;                   // 0x98
    float fImpactTime;                    // 0xa4
    float fFireTime;                      // 0xa8
    CombatRange Range;                    // 0xac
    float fAimVariance;                   // 0xb4
    NiPointer<NiAVObject> spFireNode;     // 0xb8
    AITimeStamp fBlockedTimeStamp;        // 0xc0
    BSFixedString FireNodeName;           // 0xc8
};

// src: PC_PDB_2019 0x140ff1a00
CombatProjectileAimController::CombatProjectileAimController(CombatController* apCombatController, BGSProjectile* apProjectile, const BGSObjectInstance& arItem, NiAVObject* apFireNode, float afMaxRange, CombatAimController::PRIORITY aePriority)
    : CombatAimController(apCombatController, aePriority)
    , pProjectile(apProjectile)
    , fProjectileSpeed(FLT_MAX)
    , fProjectileRadius(0.0f)
    , fProjectileDelay(0.0f)
    , AnticipatedLocation(DAT_145c08da0)
    , AnticipatedRotation(DAT_145c08da0)
    , AnticipatedAimAngles(DAT_145c08fd8)
    , AnticipatedFireLocation(DAT_145c08da0)
    , TargetLocation(DAT_145c08da0)
    , TargetLocationOffset(DAT_145c08da0)
    , AimOffset(DAT_145c08da0)
    , fImpactTime(0.0f)
    , fFireTime(0.0f)
    , Range(0.0f, afMaxRange)
    , fAimVariance(0.0f)
    , spFireNode(apFireNode)
    , fBlockedTimeStamp(kNeverTimeStamp)
{
    if (apProjectile)
    {
        CombatActorPointer spattacker(GetAttacker());
        fProjectileSpeed = CombatUtilities::CalculateProjectileSpeed(spattacker, apProjectile, arItem);
        fProjectileRadius = apProjectile->pExplosionType ? apProjectile->pExplosionType->fRadius : 0.0f;

        MagicItem* pMagicItem = 0;
        if (arItem.pObject->IsMagicItem())
            pMagicItem = static_cast<MagicItem*>(arItem.pObject);
        else if (arItem.pObject->cFormType == 0x2b)
            pMagicItem = static_cast<TESObjectWEAP*>(arItem.pObject)->pFormEnchanting;

        float& rfRadius = fProjectileRadius;
        if (pMagicItem)
        {
            const float fUnitsPerFoot = fMagicUnitsPerFoot.uValue.f;
            const float fArea = static_cast<float>(pMagicItem->GetLargestArea()) * fUnitsPerFoot;
            rfRadius = rfRadius > fArea ? rfRadius : fArea;
        }
    }

    uiFlags |= 0x884;
    if (!(fCombatRangedDistance.uValue.f >= Range.fMaxRange))
        uiFlags |= 8;
    else
        uiFlags &= ~8;

    NiPointer<NiAVObject>& rspFireNode = spFireNode;
    FireNodeName = rspFireNode ? rspFireNode->GetName() : BSShaderDataEmptyPath();
}
}   // namespace f4m_140ff1a00
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
