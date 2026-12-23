// src/f4staging/f4blk_141380000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x141389010
namespace f4m_141389010 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class BGSAssociationType;

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase
{
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC : public TESActorBase
{
public:
    bool HasAssociationType(BGSAssociationType* apType) const;
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

// src: PC_PDB_2019 (BGSRelationship)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);

    char pad000[0x30];
    BGSAssociationType* pAssociationType;
};

extern const char DAT_142d942f0[];

// GameScript::`anonymous namespace'::mem_Actor_HasAssociation
// src: PC_PDB_2019 0x141389010
bool FUN_141389010(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSAssociationType* arg1, Actor* arg2)
{
    bool bResult = false;
    if (arg1)
    {
        TESNPC* pSelfBase = static_cast<TESNPC*>(apSelf->GetActorBase());
        if (arg2)
        {
            const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pSelfBase, static_cast<TESNPC*>(arg2->GetActorBase()));
            bResult = pRelationship && arg1 == pRelationship->pAssociationType;
        }
        else
        {
            bResult = pSelfBase->HasAssociationType(arg1);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d942f0), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_141389010

// @f4 0x1413891f0
namespace f4m_1413891f0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase
{
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

// src: PC_PDB_2019 (BGSRelationship)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);

    char pad000[0x20];
    TESNPC* pParentNPC;
    TESNPC* pChildNPC;
};

extern const char DAT_142d94328[];

// GameScript::`anonymous namespace'::mem_Actor_HasParentRelationship
// src: PC_PDB_2019 0x1413891f0
bool FUN_1413891f0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        TESNPC* pSelfBase = static_cast<TESNPC*>(apSelf->GetActorBase());
        const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pSelfBase, static_cast<TESNPC*>(arg1->GetActorBase()));
        bResult = pRelationship && pRelationship->pParentNPC == pSelfBase;
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d94328), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_1413891f0

// @f4 0x1413899a0
namespace f4m_1413899a0 {
class TESForm;
class ActorValueInfo;
class TBO_InstanceData;
class BGSBodyPart;

namespace BSScript
{
class IVirtualMachine;
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
}
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    NiPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    HitData();
    ~HitData();

    char pad00[0xc4];
    unsigned int uiFlags;
    char padC8[0x8];
    unsigned int iDamageLimb;
    char padD4[0xc];
};

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO
};
enum CAUSE_OF_DEATH
{
    COD_NONE
};
}

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

// src: PC_PDB_2019 (BGSBodyPart)
class BGSBodyPart
{
public:
    char pad000[0x100];
    ActorValueInfo* pActorValue;
    char pad108[0xc];
    unsigned char ucFlags;
};

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT,
    ACTOR_VALUE_MODIFIER_TEMPORARY,
    ACTOR_VALUE_MODIFIER_DAMAGE
};

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (MagicTarget)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(void* arData);
    virtual void* GetTargetStatsObject();
    virtual bool MagicTargetIsActor() const;
    virtual bool IsInvulnerable() const;
};

// src: PC_PDB_2019 (TESForm)
enum ACTOR_LIFE_STATE
{
    ACTOR_ALIVE
};

// src: PC_PDB_2019 (TESForm, Actor vtable slots)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void Unk0B0();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void Unk140();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual void Unk1D0();  // 0x1d0
    virtual void Unk1D8();  // 0x1d8
    virtual void Unk1E0();  // 0x1e0
    virtual void Unk1E8();  // 0x1e8
    virtual void Unk1F0();  // 0x1f0
    virtual void Unk1F8();  // 0x1f8
    virtual void Unk200();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void Unk210();  // 0x210
    virtual void Unk218();  // 0x218
    virtual void Unk220();  // 0x220
    virtual void Unk228();  // 0x228
    virtual void Unk230();  // 0x230
    virtual void Unk238();  // 0x238
    virtual void Unk240();  // 0x240
    virtual void Unk248();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void Unk258();  // 0x258
    virtual void Unk260();  // 0x260
    virtual void GetEditorLocation();  // 0x268
    virtual void Unk270();  // 0x270
    virtual void Unk278();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void SetDialoguewithPlayer();  // 0x290
    virtual void Unk298();  // 0x298
    virtual void Unk2A0();  // 0x2a0
    virtual void Unk2A8();  // 0x2a8
    virtual void Unk2B0();  // 0x2b0
    virtual void Unk2B8();  // 0x2b8
    virtual void Unk2C0();  // 0x2c0
    virtual void Unk2C8();  // 0x2c8
    virtual void DoesFloat();  // 0x2d0
    virtual void Unk2D8();  // 0x2d8
    virtual void Unk2E0();  // 0x2e0
    virtual void SetCurrentScene();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void Unk2F8();  // 0x2f8
    virtual void Unk300();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void Unk318();  // 0x318
    virtual void Unk320();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void Unk330();  // 0x330
    virtual void Unk338();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void Unk348();  // 0x348
    virtual void CopyDword2D8To0And2DCTo4And2E0To8();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void AddWornOutfitImpl();  // 0x370
    virtual void AddWornItem();  // 0x378
    virtual void ApplyBuildData();  // 0x380
    virtual void DoTrap();  // 0x388
    virtual void SetEquipStateLocked();  // 0x390
    virtual void Unk398();  // 0x398
    virtual void UnequipArmorFromSlot();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Unk3B8();  // 0x3b8
    virtual void Unk3C0();  // 0x3c0
    virtual void AdjustItemWeight();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void Unk3E8();  // 0x3e8
    virtual void Unk3F0();  // 0x3f0
    virtual void Unk3F8();  // 0x3f8
    virtual void Unk400();  // 0x400
    virtual void GetFaceNodeSkinned();  // 0x408
    virtual void Unk410();  // 0x410
    virtual void Unk418();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void Unk450();  // 0x450
    virtual void Get3D();  // 0x458
    virtual void Unk460();  // 0x460
    virtual void Unk468();  // 0x468
    virtual void Unk470();  // 0x470
    virtual void PopulateGraphProjectsToLoad();  // 0x478
    virtual void GetTESModel();  // 0x480
    virtual void Unk488();  // 0x488
    virtual void GetPhysicsTransform();  // 0x490
    virtual void GetBoundMin();  // 0x498
    virtual void GetBoundMax();  // 0x4a0
    virtual void Unk4A8();  // 0x4a8
    virtual void Unk4B0();  // 0x4b0
    virtual void GetBehaviorRootData();  // 0x4b8
    virtual void Unk4C0();  // 0x4c0
    virtual void InitNonNPCAnimation();  // 0x4c8
    virtual void CheckAndFixSkinAndBoneOrder();  // 0x4d0
    virtual void ModifyAnimationUpdateData();  // 0x4d8
    virtual void Unk4E0();  // 0x4e0
    virtual void ShouldSaveAnimationOnSaving();  // 0x4e8
    virtual void Unk4F0();  // 0x4f0
    virtual void UpdateAnimation();  // 0x4f8
    virtual void Unk500();  // 0x500
    virtual void Unk508();  // 0x508
    virtual void Unk510();  // 0x510
    virtual void GetCurrentBiped();  // 0x518
    virtual void Unk520();  // 0x520
    virtual void AttachWeapon();  // 0x528
    virtual void RemoveWeapon();  // 0x530
    virtual void CreateInventoryList();  // 0x538
    virtual void Unk540();  // 0x540
    virtual void Unk548();  // 0x548
    virtual void Unk550();  // 0x550
    virtual void MoveHavok();  // 0x558
    virtual void GetLinearVelocity();  // 0x560
    virtual void Unk568();  // 0x568
    virtual void Unk570();  // 0x570
    virtual void Unk578();  // 0x578
    virtual void Unk580();  // 0x580
    virtual void ResetInventory();  // 0x588
    virtual void GetCurrent3D();  // 0x590
    virtual void Unk598();  // 0x598
    virtual void Unk5A0();  // 0x5a0
    virtual void Unk5A8();  // 0x5a8
    virtual void Unk5B0();  // 0x5b0
    virtual void Unk5B8();  // 0x5b8
    virtual void Unk5C0();  // 0x5c0
    virtual void TryMoveToMiddleLow();  // 0x5c8
    virtual void TryChangeSkyCellActorsProcessLevel();  // 0x5d0
    virtual void Unk5D8();  // 0x5d8
    virtual void Unk5E0();  // 0x5e0
    virtual void SaveGameTest();  // 0x5e8
    virtual void Unk5F0();  // 0x5f0
    virtual void SetParentCell();  // 0x5f8
    virtual void IsDead();  // 0x600
    virtual void ProcessInWater();  // 0x608
    virtual void ApplyCurrent();  // 0x610
    virtual void Unk618();  // 0x618
    virtual void InitDefaultWornImpl();  // 0x620
    virtual void Unk628();  // 0x628
    virtual void Unk630();  // 0x630
    virtual void Unk638();  // 0x638
    virtual void Unk640();  // 0x640
    virtual void DrawWeaponMagicHands();  // 0x648
    virtual void SetPosition();  // 0x650
    virtual void KillDying();  // 0x658
    virtual void Resurrect();  // 0x660
    virtual void PutActorInChairBedQuick();  // 0x668
    virtual void PutActorOnMountQuick();  // 0x670
    virtual void Update();  // 0x678
    virtual void UpdateNoAI();  // 0x680
    virtual void UpdateMotionDrivenState();  // 0x688
    virtual void Unk690();  // 0x690
    virtual void PotentiallyFixRagdollState();  // 0x698
    virtual void UpdateNonRenderSafe();  // 0x6a0
    virtual void ShouldHandleEquipNow();  // 0x6a8
    virtual void Unk6B0();  // 0x6b0
    virtual void Unk6B8();  // 0x6b8
    virtual void Unk6C0();  // 0x6c0
    virtual void Unk6C8();  // 0x6c8
    virtual void Unk6D0();  // 0x6d0
    virtual void Unk6D8();  // 0x6d8
    virtual void Unk6E0();  // 0x6e0
    virtual void GetCurrentEyeLevel();  // 0x6e8
    virtual void SetDwordBitAt440Mask8();  // 0x6f0
    virtual void Unk6F8();  // 0x6f8
    virtual void Unk700();  // 0x700
    virtual void Unk708();  // 0x708
    virtual void Unk710();  // 0x710
    virtual void InitiateVampireFeedPackage();  // 0x718
    virtual void InitiateCannibalPackage();  // 0x720
    virtual void GetEyeHeading();  // 0x728
    virtual void GetEyeAngles();  // 0x730
    virtual void GetEyeVector();  // 0x738
    virtual void SetRefraction();  // 0x740
    virtual void Unk748();  // 0x748
    virtual void Unk750();  // 0x750
    virtual void DropObject();  // 0x758
    virtual void PickUpObject();  // 0x760
    virtual void AttachArrow();  // 0x768
    virtual void DetachArrow();  // 0x770
    virtual void ReloadWeapon();  // 0x778
    virtual void UseAmmo();  // 0x780
    virtual void CalculateCachedOwnerIsInCombatantFaction();  // 0x788
    virtual void Unk790();  // 0x790
    virtual void Unk798();  // 0x798
    virtual void Unk7A0();  // 0x7a0
    virtual void InitiateDialogue();  // 0x7a8
    virtual void EndDialogue();  // 0x7b0
    virtual void Unk7B8();  // 0x7b8
    virtual void InitiateFlee();  // 0x7c0
    virtual void InitiateGetUpPackage();  // 0x7c8
    virtual void PutCreatedPackage();  // 0x7d0
    virtual void UpdateAlpha();  // 0x7d8
    virtual void Unk7E0();  // 0x7e0
    virtual void Unk7E8();  // 0x7e8
    virtual void Unk7F0();  // 0x7f0
    virtual void UpdateCombat();  // 0x7f8
    virtual void StopCombat();  // 0x800
    virtual void Unk808();  // 0x808
    virtual void Unk810();  // 0x810
    virtual void WeaponSwingCallBack();  // 0x818
    virtual void SetActorStartingPosition();  // 0x820
    virtual void SetLifeState(ACTOR_LIFE_STATE aeState);  // 0x828
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESForm
{
public:
    bool GetGhost() const;
    void Kill(Actor* apKiller, float afDamage, bool abSendEvent, bool abRagdollInstant);
    BGSBodyPartData* GetBodyPartData() const;
    bool IsDeferredKill();
    void DismemberLimbs(const HitData& arHitData, const BGSObjectInstance& arSource, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, bool abForce, bool abAllowDecap, bool abExplode);

    char pad008[0x50];
    ActorValueOwner avOwner;
    char pad060[0xb0];
    MagicTarget magicTarget;
    char pad118[0x18];
    unsigned int uiActorStateFlags;
};

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413899a0
void KillHelper(Actor* apSelf, Actor* apKiller, bool abSendEvent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
{
    if (apSelf->magicTarget.IsInvulnerable() && !apSelf->GetGhost())
    {
        LogFormError(apSelf, "is invulnerable and cannot be killed.", apVM, auiStackID, BSScript::ErrorLogger::kError);
        return;
    }

    if ((apSelf->uiActorStateFlags & 0x1e0000) == 0xe0000)
        apSelf->SetLifeState(ACTOR_ALIVE);

    apSelf->Kill(apKiller, 0.0f, abSendEvent, false);

    BGSBodyPartData* pBodyPartData = apSelf->GetBodyPartData();
    if (pBodyPartData)
    {
        BGSBodyPart* pPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_TORSO);
        if (pPart && (pPart->ucFlags & 8) && (pPart->ucFlags & 0x40) && !apSelf->IsDeferredKill())
        {
            ActorValueInfo* pActorValue = pPart->pActorValue;
            BGSObjectInstance source(0, 0);
            HitData hitData;
            apSelf->avOwner.ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, *pActorValue, apSelf->avOwner.GetActorValue(*pActorValue));
            hitData.uiFlags |= 0x80;
            hitData.iDamageLimb = 0;
            apSelf->DismemberLimbs(hitData, source, BGSBodyPartDefs::COD_NONE, false, false, false);
        }
    }
}
}
}   // namespace f4m_1413899a0

// @f4 0x141389bb0
namespace f4m_141389bb0 {
// src: reasoned name unknown; kept as the placeholder.

class TESFaction;

class Actor {
public:
    void ModFactionRank(TESFaction* apFaction, char acModifier, bool abIsPlayer);
};

extern Actor* DAT_1459d6fd0;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

// An error message given as a plain string, cached as a fixed string when needed.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(T apMessage) : pMessage(apMessage) {}

    T pMessage;
    BSFixedString kCachedMessage;
};

}

class IVirtualMachine {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID, int aeSeverity);
};

}

// Papyrus Actor.ModFactionRank: changes the actor's rank in the faction, reporting an error for a None faction.
void FUN_141389bb0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESFaction* arg1, int arg2)
{
    if (arg1) {
        apSelf->ModFactionRank(arg1, (char)arg2, apSelf == DAT_1459d6fd0);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> kError("Cannot modify the faction rank with a None faction");
        apVM->PostError(kError, auiStackID, 2);
    }
}
}   // namespace f4m_141389bb0

// @f4 0x141389c60
namespace f4m_141389c60 {
class HandleManager;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();                                        // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const char* apString);         // src: PC_PDB_2019 0x141b41e70
    BSFixedString& operator=(const BSFixedString& arOther); // src: PC_PDB_2019 0x141b41ed0

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bool IsInstantInteractionInProgress() const;    // src: PC_PDB_2019 0x140e38a80
    void InitActorAnimPose(Actor* apActor);         // src: PC_PDB_2019 0x140e28d10
};

// src: RTTI (Actor)
// src: modding-community layout (the current process at 300)
class Actor : public TESObjectREFR
{
public:
    void InitPackageLocations(bool abFromLoad);     // src: PC_PDB_2019 0x140d88a40

    uint64_t unk30[(0x300 - 0x30) / 8];
    AIProcess* pCurrentProcess; // 300
};
// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x140023740
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its virtual table pointer only)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();              // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();     // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& aErrorString) const = 0;
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<const char *>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            // Builds the message text on first use and hands it out.
            virtual void GetErrorMsg(BSFixedString& aErrorString) const
            {
                static BSFixedString sEmptyString("");
                if (ErrorString == sEmptyString)
                    ErrorString = Message;
                aErrorString = ErrorString;
            }

            T Message;                          // 08
            mutable BSFixedString ErrorString;  // 10
        };
    }

    // src: modding-community layout (BSScript::TypeInfo: the raw type shares its storage with the class pointer)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoType = 0
        };

        TypeInfo()
        {
            Data.uiComplexType = 0;
            Data.eRawType = kNoType;
        }

        union
        {
            RawType eRawType;
            uintptr_t uiComplexType;
        } Data;     // 00
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    // src: reasoned name (the members: its type at 00 and its value at 08)
    class Variable
    {
    public:
        Variable() { Value.pData = 0; }
        Variable(const Variable& aOther)
        {
            Value.pData = 0;
            Assign(aOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& aOther);    // src: PC_PDB_2019 0x1426f0fb0

    public:
        TypeInfo VarType;   // 00
        union
        {
            int32_t iData;
            float fData;
            bool bData;
            void* pData;
        } Value;            // 08
    };

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        // src: reasoned name (the severities of a logged script error)
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    };

    // src: RTTI (BSScript::IVirtualMachine)
    // src: reasoned name (PostError, virtual slot 3c: hands an error to the log of a script stack with its severity)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
        virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
        virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
        virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
        virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
        virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
        virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
        virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
        virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
        virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
        virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
        virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
        virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
        virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
        virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID,
            ErrorLogger::Severity aeSeverity);  // 3c

        // src: PC_PDB_2019 0x141394e60 (BSScript::IVirtualMachine::PostErrorToLogger<char const [74]>)
        template <class T>
        void PostErrorToLogger(const T& aMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<BSScript::IVirtualMachine>)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{
    // src: RTTI (GameScript::DelayFunctor; reference count at 08, the waiting script stack at 0c)
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        uint32_t uiRefCount;    // 08
        uint32_t uiStackID;     // 0c
    };

    namespace
    {
        // src: RTTI (GameScript::`anonymous namespace'::MoveToPackLocFunctor)
        class MoveToPackLocFunctor : public DelayFunctor
        {
        public:
            virtual ~MoveToPackLocFunctor();
            virtual BSScript::Variable operator()();

            BSPointerHandle<Actor> hActor;                          // 10
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 18
        };
    }
}

// The empty value handed back to the script, the guard of its one-time construction and the function that
// destroys it at exit.
extern BSScript::Variable DAT_145a69250;
extern unsigned int DAT_145a69260;
void __cdecl DAT_142bd23c0();

// src: PC_PDB_2019 0x141389c60
BSScript::Variable GameScript::MoveToPackLocFunctor::operator()()
{
    // Look the actor up and send it back to its package location, or tell the script why it cannot be moved.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder that is looked up
    // into and releases the reference itself gets another stack slot and other saved registers.
    NiPointer<Actor> spLookup;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spLookup);
    BSScopedHandleRef<Actor> spactorToMove(spLookup);
    if (!spactorToMove)
    {
        // Q14: the stack and the machine are read into locals before the message is built; passed straight to the
        // call, the saved registers change and the function is two bytes shorter.
        uint32_t uiID = uiStackID;
        BSScript::IVirtualMachine* pVM = spVM.get();
        pVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(
            "Cannot move a None actor to its package location"), uiID, BSScript::ErrorLogger::kError);
    }
    else
    {
        AIProcess* pProcess = spactorToMove->pCurrentProcess;
        if (!pProcess)
        {
            // An actor without a process has no package to move it by.
            spVM->PostErrorToLogger(
                "Cannot move an actor that does not have a process to its package location", uiStackID,
                BSScript::ErrorLogger::kError);
        }
        else
        {
            // Reset its package locations and, unless an instant interaction is running, its animation pose.
            spactorToMove->InitPackageLocations(false);
            if (!pProcess->IsInstantInteractionInProgress())
                pProcess->InitActorAnimPose(spactorToMove);
        }
    }

    // Q14: the function-local static is written out as its guard bit, construction and exit registration; a plain
    // 'static BSScript::Variable noneVar;' gets a guard and exit function of its own instead of the game's.
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        ::new (&DAT_145a69250) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141389c60

// @f4 0x141389dd0
namespace f4m_141389dd0 {
// src: PC_PDB_2019 0x141389dd0

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct ActorForm {
    virtual ~ActorForm();
    uint8_t formFields[0xc];
    uint32_t formID;
    uint8_t remainingFormFields[8];
};
struct Actor : ActorForm, BSHandleRefObject {};

class BSStorage;
namespace GameScript { namespace {
struct MoveToPackLocFunctor {
    bool SaveImpl(BSStorage& storage) const;
    uint8_t functorState[0x10];
    uint32_t handle;
};

} }
void FUN_140023870(const uint32_t* handle, Actor** object);   // handle -> object (takes a reference)
namespace GameScript { bool WriteFormIDToSave(BSStorage&, uint32_t); }

struct ActorPtr {
    Actor* actor;
    ActorPtr(Actor* value) : actor(value) {}
    ~ActorPtr() {
        if (actor) {
            BSHandleRefObject* ref = actor;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0) ref->DeleteThis();
        }
    }
};
bool GameScript::MoveToPackLocFunctor::SaveImpl(BSStorage& storage) const {
    Actor* object = 0;
    FUN_140023870(&handle, &object);
    ActorPtr ptr(object);
    uint32_t id = ptr.actor ? ptr.actor->formID : 0;
    return WriteFormIDToSave(storage, id);
}
}   // namespace f4m_141389dd0

// @f4 0x141389f30
namespace f4m_141389f30 {
// MoveToPackageLocation latent: built on the latentMem_Actor_Resurrect recipe (0x14138a4e0) with the
// hand-written noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0).


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};


class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    // slot 0xC0 (+0x600); name from the modding community
    virtual bool IsDead(bool abNotEssential) const;
};

class TESObjectREFR : public TESForm
{
public:
    bool CanBeMoved();
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the value this function uses is named; the name is a guess.
        enum Severity
        {
            kError = 2
        };
    }

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    // A script call run later on the main thread. Field names are guesses.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        unsigned int uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;   // the GameVM singleton
extern Actor* DAT_1459d6fd0;    // the player
extern const char DAT_142d945b0[];     // "cannot be moved"
extern const char DAT_142d945c0[45];   // "Cannot move the player because they are dead"

extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // Moves an actor to its package location on the main thread. Field names are guesses.
        class MoveToPackLocFunctor : public DelayFunctor
        {
        public:
            MoveToPackLocFunctor(const BSPointerHandle<Actor>& ahActor, BSScript::IVirtualMachine* apVM,
                                 unsigned int auiStackID)
                : DelayFunctor(auiStackID), hActor(ahActor), spVM(apVM)
            {
            }

            static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

            BSPointerHandle<Actor> hActor;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        // src: PC_PDB_2019 0x141389f30
        bool latentMem_Actor_MoveToPackageLocation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf)
        {
            bool bResult = true;
            bool bIsPlayer = apSelf == DAT_1459d6fd0;
            bool bReturnNone = true;
            if (!apSelf->CanBeMoved())
            {
                LogFormError(apSelf, DAT_142d945b0, apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
            else if (bIsPlayer && apSelf->IsDead(false))
            {
                apVM->PostErrorToLogger(DAT_142d945c0, auiStackID, BSScript::ErrorLogger::kError);
            }
            else
            {
                BSTSmartPointer<DelayFunctor> spFunctor(new MoveToPackLocFunctor(apSelf->GetActorHandle(), apVM, auiStackID));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
                bReturnNone = false;
            }
            if (bReturnNone)
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_141389f30
