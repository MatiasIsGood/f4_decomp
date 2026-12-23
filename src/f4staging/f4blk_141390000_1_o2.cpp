// src/f4staging/f4blk_141390000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESForm.h"
#include "IMovementInterface.h"
#include "MagicTarget.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x141391000
namespace f4m_141391000 {
struct Record_141391000
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char FUN_141391000(void*, void*, const Record_141391000* self)
{
    return (self->value & 0x20u) != 0;
}
}   // namespace f4m_141391000

// @f4 0x141391020
namespace f4m_141391020 {
struct Record_141391020
{
    unsigned char unknown[0x418];
    unsigned __int64 value;
};

unsigned __int64 FUN_141391020(void*, void*, const Record_141391020* self)
{
    return self->value;
}
}   // namespace f4m_141391020

// @f4 0x141391030
namespace f4m_141391030 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsAIEnabled" (native function of the script class Actor)
bool IsAIEnabled(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const unsigned int actorFlags = reinterpret_cast<const unsigned int&>(apActor->m_uFlags);
    return ((actorFlags >> 1) & 1) != 0;   // the actor is processed
}

}
}   // namespace f4m_141391030

// @f4 0x141391050
namespace f4m_141391050 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d73e10(void*, void*, void*);

void FUN_141391050(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d73e10(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391050

// @f4 0x141391060
namespace f4m_141391060 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d85080(void*, void*, void*);

void FUN_141391060(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d85080(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391060

// @f4 0x141391070
namespace f4m_141391070 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1404de3d0(void*, void*, void*);

void FUN_141391070(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1404de3d0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391070

// @f4 0x141391080
namespace f4m_141391080 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    bool IsBeingRiddenBy(Actor* apRider) const;
};

namespace GameScript {

// src: STRING "IsBeingRiddenBy" (native function of the script class Actor)
bool IsBeingRiddenBy(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, Actor* apRider)
{
    return apActor->IsBeingRiddenBy(apRider);
}

}
}   // namespace f4m_141391080

// @f4 0x1413910a0
namespace f4m_1413910a0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d736b0(void*, void*, void*);

void FUN_1413910a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d736b0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413910a0

// @f4 0x1413910b0
namespace f4m_1413910b0 {
namespace BSScript {
class IVirtualMachine;
}

class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
class DialogueResponse;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiPoint3;
enum RESET_3D_FLAGS;
class TESPackage;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class ExtraDataList;
class TESBoundObject;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0, class T1> class BSPointerHandle;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
};

class Actor : public TESObjectREFR
{
};

namespace GameScript {

// src: STRING "IsChild" (native function of the script class Actor)
bool IsChild(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    return apActor->IsChild();
}

}
}   // namespace f4m_1413910b0

// @f4 0x1413910d0
namespace f4m_1413910d0 {
struct Record_1413910d0
{
    unsigned char unknown[0x43e];
    unsigned char value;
};

unsigned char FUN_1413910d0(void*, void*, const Record_1413910d0* self)
{
    return (self->value & 0x1u) != 0;
}
}   // namespace f4m_1413910d0

// @f4 0x1413910f0
namespace f4m_1413910f0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d8a610(void*, void*, void*);

void FUN_1413910f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d8a610(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413910f0

// @f4 0x141391100
namespace f4m_141391100 {
struct Record_141391100
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char FUN_141391100(void*, void*, const Record_141391100* self)
{
    return (self->value & 0x40000u) != 0;
}
}   // namespace f4m_141391100

// @f4 0x141391120
namespace f4m_141391120 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141391120;

struct Object_141391120
{
    uint8_t pad0[0x130];
    int m130; // +0x130
};


bool FUN_141391120(void* apArg1, void* apArg2, Object_141391120* apArg3)
{
    if ((((unsigned int)apArg3->m130 >> 0xe) & 7) != 0 && (((unsigned int)apArg3->m130 >> 0xe) & 7) != 5)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141391120

// @f4 0x141391140
namespace f4m_141391140 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d73f50(void*, void*, void*);

void FUN_141391140(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d73f50(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391140

// @f4 0x141391150
namespace f4m_141391150 {
struct Record_141391150
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned FUN_141391150(void*, void*, const Record_141391150* self)
{
    return (self->value >> 0x1e) & 1;
}
}   // namespace f4m_141391150

// @f4 0x141391170
namespace f4m_141391170 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    bool GetHostileToActor(Actor* apOther);
};

namespace GameScript {

// src: STRING "IsHostileToActor" (native function of the script class Actor)
bool IsHostileToActor(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, Actor* apOther)
{
    return apActor->GetHostileToActor(apOther);
}

}
}   // namespace f4m_141391170

// @f4 0x141391190
namespace f4m_141391190 {
struct Object_141391190;
struct Operations_141391190
{
    void* preceding[254];
    void (*invoke)(Object_141391190*);
};
struct Object_141391190 { Operations_141391190* operations; };

void FUN_141391190(void*, void*, Object_141391190* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141391190

// @f4 0x1413911b0
namespace f4m_1413911b0 {
namespace BSScript {
class IVirtualMachine;
}

enum ACTOR_LIFE_STATE;
class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSAnimationUpdateData;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class CombatGroup;
class DialogueResponse;
class Explosion;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class Projectile;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESContainer;
class TESFaction;
class TESModel;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class hkVector4f;
struct hknpBodyId;
class Actor;
class ExtraDataList;
class NiAVObject;
class TESObjectCELL;
class TESBoundObject;
class BSFixedString;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BGSObjectInstanceT;
template <class T0, class T1> class BSPointerHandle;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0, int I1> class BSTSmallArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
};

// The virtual functions an actor adds, in the order of its table
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController);
    virtual void KillDying();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    virtual bool PutActorOnMountQuick();
    virtual void Update(float afDelta);
    virtual void UpdateNoAI(float);
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController& arCharController);
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(float);
    virtual bool ShouldHandleEquipNow() const;
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool, unsigned int aiValue);
    virtual unsigned int ModCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void GoToPrison(TESFaction*, bool, bool);
    virtual void ServePrisonTime();
    virtual void PayFine(TESFaction*, bool, bool);
    virtual float GetCurrentEyeLevel() const;
    virtual void SetInDialoguewithPlayer(bool abFlag);
    virtual bool GetCannibal();
    virtual void SetCannibal(bool);
    virtual bool GetVampireFeed();
    virtual void SetVampireFeed(bool);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void InitiateCannibalPackage(Actor* apTarget);
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    virtual float GetAcrobatics() const;
    virtual bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);
    virtual void PickUpObject(TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds);
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    virtual CombatGroup* GetCombatGroup() const;
    virtual void SetCombatGroup(CombatGroup* apGroup);
    virtual bool CheckValidTarget(TESObjectREFR& arRef) const;
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc);
    virtual void EndDialogue();
    virtual Actor* SetUpTalkingActivatorActor(Actor* apTarget, Actor*& aptalkingactivator);
    virtual void InitiateFlee(TESObjectREFR* apFleeRef, bool abrunonce, bool abknows, bool abCombatMode, TESObjectCELL* apcell, TESObjectREFR* apRef, float affleeFromDist, float affleeToDist);
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
    virtual void UpdateAlpha();
    virtual void SetAlpha(float afNewAlpha);
    virtual float GetAlpha();
    virtual bool IsInCombat() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual bool GetUsesAttackPercents();
    virtual unsigned char GetPowerAttackPercent(POWER_ATTACK_TYPE);
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void UseSkill(const ActorValueInfo*, float, TESForm*);
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);
    virtual bool IsInFaction(const TESFaction* apFaction) const;
};

namespace GameScript {

// src: STRING "IsInFaction" (native function of the script class Actor)
bool IsInFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, TESFaction* apFaction)
{
    return apActor->IsInFaction(apFaction);
}

}
}   // namespace f4m_1413911b0

// @f4 0x1413911d0
namespace f4m_1413911d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413911d0;

struct Object_1413911d0
{
    uint8_t pad0[0x134];
    int m134; // +0x134
};


bool FUN_1413911d0(void* apArg1, void* apArg2, Object_1413911d0* apArg3)
{
    return ((((((unsigned int)apArg3->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
}
}   // namespace f4m_1413911d0

// @f4 0x1413911f0
namespace f4m_1413911f0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140e03e20(void*, void*, void*);

void FUN_1413911f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e03e20(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413911f0

// @f4 0x141391200
namespace f4m_141391200 {
struct Record_141391200
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned FUN_141391200(void*, void*, const Record_141391200* self)
{
    return (self->value >> 3) & 1;
}
}   // namespace f4m_141391200

// @f4 0x141391220
namespace f4m_141391220 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d73610(void*, void*, void*);

void FUN_141391220(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d73610(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391220

// @f4 0x141391230
namespace f4m_141391230 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140024370(void*, void*, void*);

void FUN_141391230(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140024370(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391230

// @f4 0x141391240
namespace f4m_141391240 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d87240(void*, void*, void*);

void FUN_141391240(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d87240(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391240

// @f4 0x141391250
namespace f4m_141391250 {
struct Record_141391250
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned FUN_141391250(void*, void*, const Record_141391250* self)
{
    return (self->value >> 0x1a) & 1;
}
}   // namespace f4m_141391250

// @f4 0x141391270
namespace f4m_141391270 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d72290(void*, void*, void*);

void FUN_141391270(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d72290(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391270

// @f4 0x141391280
namespace f4m_141391280 {
void FUN_140e0fd50(void*, void*);

void FUN_141391280(void*, void*, void* object, void* value)
{
    FUN_140e0fd50(object, value);
}
}   // namespace f4m_141391280

// @f4 0x1413912a0
namespace f4m_1413912a0 {
struct ActorStateView {
    uint8_t reserved[0xC];
};

struct ActorView {
    uint8_t reserved[0x128];
    ActorStateView actorState;
    uint32_t moveFlags;
};

bool FUN_140e23070(const ActorStateView* state, unsigned int mode);
bool FUN_1409cc980(const ActorView* actor);
bool FUN_140024370(const ActorView* actor);

bool FUN_1413912a0(void*, void*, const ActorView* actor)
{
    if ((actor->moveFlags & 0x3800u) != 0x800u)
        goto fail;

    if (FUN_140e23070(&actor->actorState, 0x400u)) {
        if (!FUN_1409cc980(actor))
            goto fail;
    }

    if (FUN_140024370(actor))
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace f4m_1413912a0

// @f4 0x141391300
namespace f4m_141391300 {
namespace BSScript {
class IVirtualMachine;
}

namespace Movement
{
    struct MaxSpeeds;
}

// The movement state of an actor: its virtual functions in the order of the table, up to the one called here
struct IMovementState : public IMovementInterface
{
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual void unresolved_vfunc_15();
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual float DoGetFlightAngleGain() const;
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual bool DoCanRotate() const;
    virtual void unresolved_vfunc_25();
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;
    virtual void unresolved_vfunc_27();
    virtual bool DoShouldDecelerateToStop(float afCurrentSpeed, float& arfStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arMaxAngles) const;
    virtual void unresolved_vfunc_30();
    virtual bool DoGetSprinting() const;
};
class ActorState : public IMovementState
{
public:
    unsigned int uiMovementFlags;
    unsigned int uiWeaponFlags;
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

namespace GameScript {

// src: STRING "IsSprinting" (native function of the script class Actor)
bool IsSprinting(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    return apActor->DoGetSprinting();
}

}
}   // namespace f4m_141391300

// @f4 0x141391320
namespace f4m_141391320 {
struct Object_141391320;
struct Operations_141391320
{
    void* preceding[78];
    void (*invoke)(Object_141391320*);
};
struct Object_141391320 { Operations_141391320* operations; };

void FUN_141391320(void*, void*, Object_141391320* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141391320

// @f4 0x141391340
namespace f4m_141391340 {
struct Record_141391340
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char FUN_141391340(void*, void*, const Record_141391340* self)
{
    return (self->value & 0x1000u) != 0;
}
}   // namespace f4m_141391340

// @f4 0x141391360
namespace f4m_141391360 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsUnconscious" (native function of the script class Actor)
bool IsUnconscious(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const unsigned int unconsciousState = 3;
    return apActor->nLifeState == unconsciousState ? true : false;
}

}
}   // namespace f4m_141391360

// @f4 0x141391380
namespace f4m_141391380 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsWeaponDrawn" (native function of the script class Actor)
bool IsWeaponDrawn(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const int drawnState = 3;
    const int weaponState = apActor->nWeaponState;
    return weaponState >= drawnState;
}

}
}   // namespace f4m_141391380

// @f4 0x1413913a0
namespace f4m_1413913a0 {
namespace BSScript {
class IVirtualMachine;
}

class TESFaction;

class Actor
{
public:
    void RemoveFaction(TESFaction* apFaction);
};

namespace GameScript {

// src: STRING "RemoveFromFaction" (native function of the script class Actor)
void RemoveFromFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, TESFaction* apFaction)
{
    apActor->RemoveFaction(apFaction);
}

}
}   // namespace f4m_1413913a0

// @f4 0x1413913c0
namespace f4m_1413913c0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d7a370(void*, void*, void*);

void FUN_1413913c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d7a370(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413913c0

// @f4 0x1413913d0
namespace f4m_1413913d0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetAlert(bool abAlerted);
};

namespace GameScript {

// src: STRING "SetAlert" (native function of the script class Actor)
void SetAlert(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abAlerted)
{
    apActor->SetAlert(abAlerted);
}

}
}   // namespace f4m_1413913d0

// @f4 0x1413913f0
namespace f4m_1413913f0 {
void SetDwordBitAt43CMask8000(unsigned*, bool);

void FUN_1413913f0(void*, void*, unsigned* flags, bool enabled)
{
    SetDwordBitAt43CMask8000(flags, enabled);
}
}   // namespace f4m_1413913f0

// @f4 0x141391410
namespace f4m_141391410 {
void FUN_140d73710(void*, bool);

void FUN_141391410(void*, void*, void* object, bool value)
{
    FUN_140d73710(object, value);
}
}   // namespace f4m_141391410

// @f4 0x141391430
namespace f4m_141391430 {
void FUN_140da7530(void*, bool);

void FUN_141391430(void*, void*, void* object, bool value)
{
    FUN_140da7530(object, value);
}
}   // namespace f4m_141391430

// @f4 0x141391450
namespace f4m_141391450 {
void FUN_140dfcbb0(void*, void*);

void FUN_141391450(void*, void*, void* object, void* value)
{
    FUN_140dfcbb0(object, value);
}
}   // namespace f4m_141391450

// @f4 0x141391470
namespace f4m_141391470 {
namespace BSScript {
class IVirtualMachine;
}

class TESFaction;

class Actor
{
public:
    void SetCrimeTrackingFaction(TESFaction* apFaction);
};

namespace GameScript {

// src: STRING "SetCrimeFaction" (native function of the script class Actor)
void SetCrimeFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, TESFaction* apFaction)
{
    apActor->SetCrimeTrackingFaction(apFaction);
}

}
}   // namespace f4m_141391470

// @f4 0x141391490
namespace f4m_141391490 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetCommandState(bool abCommanded, bool abWorkshopMode);
};

namespace GameScript {

// src: STRING "SetDoingFavor" (native function of the script class Actor)
void SetDoingFavor(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abDoingFavor, bool abWorkshopMode)
{
    apActor->SetCommandState(abDoingFavor, abWorkshopMode);
}

}
}   // namespace f4m_141391490

// @f4 0x1413914b0
namespace f4m_1413914b0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetGhost(bool abGhost);
};

namespace GameScript {

// src: STRING "SetGhost" (native function of the script class Actor)
void SetGhost(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abGhost)
{
    apActor->SetGhost(abGhost);
}

}
}   // namespace f4m_1413914b0

// @f4 0x1413914d0
namespace f4m_1413914d0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetHasChargenSkeleton(bool abHasSkeleton, bool abUpdate);
};

namespace GameScript {

// src: STRING "SetHasChargenSkeleton" (native function of the script class Actor)
void SetHasChargenSkeleton(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abHasSkeleton)
{
    apActor->SetHasChargenSkeleton(abHasSkeleton, true);
}

}
}   // namespace f4m_1413914d0

// @f4 0x1413914f0
namespace f4m_1413914f0 {
void FUN_140d73660(void*, bool);

void FUN_1413914f0(void*, void*, void* object, bool value)
{
    FUN_140d73660(object, value);
}
}   // namespace f4m_1413914f0

// @f4 0x141391510
namespace f4m_141391510 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetNoBleedoutRecovery(bool abNoRecovery);
};

namespace GameScript {

// src: STRING "SetNoBleedoutRecovery" (native function of the script class Actor)
void SetNoBleedoutRecovery(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abNoRecovery)
{
    apActor->SetNoBleedoutRecovery(abNoRecovery);
}

}
}   // namespace f4m_141391510

// @f4 0x141391530
namespace f4m_141391530 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void FUN_140da7490(bool abNotShown);   // sets or clears the flag
};

namespace GameScript {

// src: STRING "SetNotShowOnStealthMeter" (native function of the script class Actor)
void SetNotShowOnStealthMeter(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abNotShown)
{
    apActor->FUN_140da7490(abNotShown);
}

}
}   // namespace f4m_141391530

// @f4 0x141391550
namespace f4m_141391550 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetPlayerTeammate(bool abTeammate, bool abCanDoFavor, bool abGivePlayerXP);
};

namespace GameScript {

// src: STRING "SetPlayerTeammate" (native function of the script class Actor)
void SetPlayerTeammate(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abTeammate, bool abCanDoFavor, bool abGivePlayerXP)
{
    apActor->SetPlayerTeammate(abTeammate, abCanDoFavor, abGivePlayerXP);
}

}
}   // namespace f4m_141391550

// @f4 0x141391570
namespace f4m_141391570 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d8bee0(void*, void*, void*);

void FUN_141391570(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d8bee0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391570

// @f4 0x141391580
namespace f4m_141391580 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d8a6d0(void*, void*, void*);

void FUN_141391580(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d8a6d0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391580

// @f4 0x141391590
namespace f4m_141391590 {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct Singleton {
    virtual ~Singleton();
};

extern Singleton* DAT_145adcf30;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void FUN_141391590()
{
    AllocationContext context(0x17);
    if (DAT_145adcf30) {
        DAT_145adcf30->~Singleton();
        DAT_145adcf30 = 0;
    }
    context.Restore();
}
}   // namespace f4m_141391590

// @f4 0x141391600
namespace f4m_141391600 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141391600(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141391600

// @f4 0x141391680
namespace f4m_141391680 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141391680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141391680

// @f4 0x141391700
namespace f4m_141391700 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141391700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141391700

// @f4 0x141391780
namespace f4m_141391780 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141391780(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141391780

// @f4 0x141391800
namespace f4m_141391800 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141391800(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141391800

// @f4 0x141391890
namespace f4m_141391890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141391890(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141391890

// @f4 0x1413918e0
namespace f4m_1413918e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413918e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413918e0

// @f4 0x141391980
namespace f4m_141391980 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141391980(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141391980

// @f4 0x1413919a0
namespace f4m_1413919a0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1413919a0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1413919a0

// @f4 0x1413919d0
namespace f4m_1413919d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413919d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413919d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413919d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1413919d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413919d0(void* context, Entry1413919d0** item)
{
    EntryManager1413919d0* manager = DAT_1458cd0a0;
    Entry1413919d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413919d0

// @f4 0x141391a20
namespace f4m_141391a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141391a20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141391a20

// @f4 0x141391ac0
namespace f4m_141391ac0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141391ac0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141391ac0

// @f4 0x141391ae0
namespace f4m_141391ae0 {
struct Receiver;
extern Receiver* DAT_1458d0800;

void FUN_1400ee6d0(Receiver* receiver, void* item);

// Passes the item to the global receiver; always reports success.
bool FUN_141391ae0(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141391ae0

// @f4 0x141391b10
namespace f4m_141391b10 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_141391b10(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141391b10

// @f4 0x141391b30
namespace f4m_141391b30 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141391b30(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_141391b30

// @f4 0x141391b60
namespace f4m_141391b60 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_1413930a0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x19: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_141391b60(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x19, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x19, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_1413930a0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141391b60
