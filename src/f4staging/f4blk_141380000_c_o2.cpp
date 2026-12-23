// src/f4staging/f4blk_141380000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <emmintrin.h>
#include "TESForm.h"

// @f4 0x14138c2c0
namespace f4m_14138c2c0 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

// Stand-in for the actor class: only the virtual slots up to the one this function calls.
struct Actor {
    virtual void Slot000() {}
    virtual void Slot001() {}
    virtual void Slot002() {}
    virtual void Slot003() {}
    virtual void Slot004() {}
    virtual void Slot005() {}
    virtual void Slot006() {}
    virtual void Slot007() {}
    virtual void Slot008() {}
    virtual void Slot009() {}
    virtual void Slot010() {}
    virtual void Slot011() {}
    virtual void Slot012() {}
    virtual void Slot013() {}
    virtual void Slot014() {}
    virtual void Slot015() {}
    virtual void Slot016() {}
    virtual void Slot017() {}
    virtual void Slot018() {}
    virtual void Slot019() {}
    virtual void Slot020() {}
    virtual void Slot021() {}
    virtual void Slot022() {}
    virtual void Slot023() {}
    virtual void Slot024() {}
    virtual void Slot025() {}
    virtual void Slot026() {}
    virtual void Slot027() {}
    virtual void Slot028() {}
    virtual void Slot029() {}
    virtual void Slot030() {}
    virtual void Slot031() {}
    virtual void Slot032() {}
    virtual void Slot033() {}
    virtual void Slot034() {}
    virtual void Slot035() {}
    virtual void Slot036() {}
    virtual void Slot037() {}
    virtual void Slot038() {}
    virtual void Slot039() {}
    virtual void Slot040() {}
    virtual void Slot041() {}
    virtual void Slot042() {}
    virtual void Slot043() {}
    virtual void Slot044() {}
    virtual void Slot045() {}
    virtual void Slot046() {}
    virtual void Slot047() {}
    virtual void Slot048() {}
    virtual void Slot049() {}
    virtual void Slot050() {}
    virtual void Slot051() {}
    virtual void Slot052() {}
    virtual void Slot053() {}
    virtual void Slot054() {}
    virtual void Slot055() {}
    virtual void Slot056() {}
    virtual void Slot057() {}
    virtual void Slot058() {}
    virtual void Slot059() {}
    virtual void Slot060() {}
    virtual void Slot061() {}
    virtual void Slot062() {}
    virtual void Slot063() {}
    virtual void Slot064() {}
    virtual void Slot065() {}
    virtual void Slot066() {}
    virtual void Slot067() {}
    virtual void Slot068() {}
    virtual void Slot069() {}
    virtual void Slot070() {}
    virtual void Slot071() {}
    virtual void Slot072() {}
    virtual void Slot073() {}
    virtual void Slot074() {}
    virtual void Slot075() {}
    virtual void Slot076() {}
    virtual void Slot077() {}
    virtual void Slot078() {}
    virtual void Slot079() {}
    virtual void Slot080() {}
    virtual void Slot081() {}
    virtual void Slot082() {}
    virtual void Slot083() {}
    virtual void Slot084() {}
    virtual void Slot085() {}
    virtual void Slot086() {}
    virtual void Slot087() {}
    virtual void Slot088() {}
    virtual void Slot089() {}
    virtual void Slot090() {}
    virtual void Slot091() {}
    virtual void Slot092() {}
    virtual void Slot093() {}
    virtual void Slot094() {}
    virtual void Slot095() {}
    virtual void Slot096() {}
    virtual void Slot097() {}
    virtual void Slot098() {}
    virtual void Slot099() {}
    virtual void Slot100() {}
    virtual void Slot101() {}
    virtual void Slot102() {}
    virtual void Slot103() {}
    virtual void Slot104() {}
    virtual void Slot105() {}
    virtual void Slot106() {}
    virtual void Slot107() {}
    virtual void Slot108() {}
    virtual void Slot109() {}
    virtual void Slot110() {}
    virtual void Slot111() {}
    virtual void Slot112() {}
    virtual void Slot113() {}
    virtual void Slot114() {}
    virtual void Slot115() {}
    virtual void UnequipSlotVirtual(unsigned int slot, void* extra) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dfc8;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);

// Papyrus native: unequips the item in a slot by calling the actor's virtual, or reports a slot outside the valid range.
void FUN_14138c2c0(VirtualMachine* virtualMachine, unsigned int stackId, Actor* self, int slot)
{
    if ((unsigned int)slot < 44) {
        self->UnequipSlotVirtual((unsigned int)slot, nullptr);
    } else {
        char message[0x400];
        FormatTextBuffer(message, 0x400, "Slot of %u is out of range", slot);
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dfc8;
        errorMessage.message = message;
        FUN_141b41ca0(&errorMessage.name);
        virtualMachine->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
    }
}
}   // namespace f4m_14138c2c0

// @f4 0x14138c390
namespace f4m_14138c390 {
struct ScriptVM;
struct Position;
struct Cell;

struct ObjectReference
{
    Cell* GetParentCell() const
    {
        const size_t parentCellOffset = 0xb8;
        return *reinterpret_cast<Cell* const*>(
            reinterpret_cast<const char*>(this) + parentCellOffset);
    }
};

struct Cell
{
    bool IsInterior() const
    {
        const size_t flagsOffset = 0x40;
        return (reinterpret_cast<const uint8_t*>(this)[flagsOffset] & 1) != 0;
    }
};

const Position* FUN_140d704e0(ObjectReference* reference);
bool FUN_140e27f60(ObjectReference* candidate, ObjectReference* owner);
bool FUN_1403ba850(Cell* cell, const Position* center, float radius, const Position* origin,
                   float height, bool (*visitor)(ObjectReference*, ObjectReference*),
                   ObjectReference* owner);
void FUN_141359110(ObjectReference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

void FUN_14138c390(ScriptVM* vm, uint32_t stackId, ObjectReference* reference)
{
    Cell* cell = reference->GetParentCell();
    if (cell && cell->IsInterior())
    {
        FUN_1403ba850(cell, FUN_140d704e0(reference), FLT_MAX, FUN_140d704e0(reference),
                      FLT_MAX, FUN_140e27f60, reference);
    }
    else
    {
        FUN_141359110(reference,
            "has no parentcell or parentcell is not an interior so can not unlock any doors",
            vm, stackId, 2);
    }
}
}   // namespace f4m_14138c390

// @f4 0x14138c590
namespace f4m_14138c590 {
class Actor;
class TESObjectREFR;

extern const void* DAT_142d8dce0[];  // CachedErrorMessageImpl<const char*> vtable

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class VirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

void FUN_14270a120(CachedStringMessage* message);
void FUN_14270a140(CachedStringMessage* message);
void FUN_141b41ca0(void** text);
void FUN_141b41e60(void** text);
uint32_t FUN_14040cf00(TESObjectREFR* target, Actor* actor);

namespace PapyrusActor {
uint32_t WouldRefuseCommand(VirtualMachine* vm, uint32_t stackID, Actor* actor, TESObjectREFR* target);
}

// Actor.WouldRefuseCommand: whether the actor would refuse a command on the target.
uint32_t PapyrusActor::WouldRefuseCommand(VirtualMachine* vm, uint32_t stackID, Actor* actor,
                                      TESObjectREFR* target)  // src: STRING "WouldRefuseCommand"
{
    uint32_t result = 0;
    if (target) {
        result = FUN_14040cf00(target, actor);
    } else {
        CachedStringMessage error;
        FUN_14270a120(&error);
        error.vtable = DAT_142d8dce0;
        error.text = "Cannot check doing a command on a none ref";
        FUN_141b41ca0(&error.message);
        vm->PostError(&error, stackID, 2);
        FUN_141b41e60(&error.message);
        FUN_14270a140(&error);
    }
    return result;
}
}   // namespace f4m_14138c590

// @f4 0x14138c630
namespace f4m_14138c630 {
struct VirtualMachine;

struct Actor;

struct ScalarValue {
    float value;
};


struct DefaultObjectManager {
    unsigned char field_0000[0x1a0];
    void* field_01a0;
};

struct ActionData {
    void* vtable;
    unsigned char field_08[0x20];
    BSFixedString field_28;
    BSFixedString field_30;
    unsigned int field_38;
    unsigned char field_3c[0x04];
    __m128i field_40;
    unsigned int field_50;
    unsigned char field_54[0x04];
    unsigned int field_58;
};

extern char DAT_142c4a2a8;
extern char DAT_142c4a270;

DefaultObjectManager* FUN_14006b2a0();
void FUN_14016a990(ActionData* action, int actionType, Actor* actor, void* defaultObject, void* unused, ScalarValue value);
void FUN_14016a880(ActionData* action);
void FUN_140f1e880(ActionData* action);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);

// Papyrus native body: builds a default action record for the actor and runs it.
void FUN_14138c630(VirtualMachine* vm, unsigned int stackId, Actor* actor)
{
    DefaultObjectManager* manager = FUN_14006b2a0();
    ScalarValue zero;
    zero.value = 0.0f;
    ActionData action;
    FUN_14016a990(&action, 2, actor, manager->field_01a0, nullptr, zero);
    FUN_141b41ca0(&action.field_28);
    FUN_141b41ca0(&action.field_30);
    action.field_40 = _mm_setzero_si128();
    action.vtable = &DAT_142c4a2a8;
    action.field_38 = 0;
    action.field_50 = 0;
    action.field_58 = 0;
    FUN_140f1e880(&action);
    action.vtable = &DAT_142c4a270;
    FUN_141b41e60(&action.field_30);
    FUN_141b41e60(&action.field_28);
    FUN_14016a880(&action);
}
}   // namespace f4m_14138c630

// @f4 0x14138c700
namespace f4m_14138c700 {
namespace BSScript {
class IVirtualMachine;
}

class ActorCause;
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
class Projectile;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESContainer;
class TESModel;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class hkVector4f;
struct hknpBodyId;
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
};

namespace GameScript {

// src: STRING "DrawWeapon" (native function of the script class Actor)
void DrawWeapon(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    apActor->DrawWeaponMagicHands(true);
}

}
}   // namespace f4m_14138c700

// @f4 0x14138c920
namespace f4m_14138c920 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void StartDeferredKill(bool abDeferred);
};

namespace GameScript {

// src: STRING "StartDeferredKill" (native function of the script class Actor)
void StartDeferredKill(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    apActor->StartDeferredKill(true);
}

}
}   // namespace f4m_14138c920

// @f4 0x14138c930
namespace f4m_14138c930 {
void FUN_140e03e80(void*, bool);

void FUN_14138c930(void*, void*, void* actor)
{
    FUN_140e03e80(actor, true);
}
}   // namespace f4m_14138c930

// @f4 0x14138c940
namespace f4m_14138c940 {
// src: STRING "Actor" (the script object type name it passes); reasoned name. It forwards the type id 0x41 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_14138c940(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x41, "Actor");
}
}   // namespace f4m_14138c940

// @f4 0x14138c960
namespace f4m_14138c960 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() {}
    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void FUN_141387250();
NativeFunction* FUN_141397f90(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413876a0();
NativeFunction* FUN_141398900(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141390e90();
extern const void* const DAT_142d95078[];
void DAT_141387890();
void FUN_1413878b0();
NativeFunction* FUN_141396ab0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141387be0();
extern const void* const DAT_142d95228[];
void DAT_141390ec0();
extern const void* const DAT_142d95308[];
void FUN_141387c10();
NativeFunction* FUN_141396ff0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141387ca0();
void FUN_141387d30();
NativeFunction* FUN_141398cd0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141387e30();
void FUN_141387e90();
void DAT_141387f10();
void FUN_141387f20();
void FUN_141387f90();
NativeFunction* FUN_141399030(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141390ed0();
void DAT_141390ee0();
void FUN_141387500();
NativeFunction* FUN_1413972f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141390f00();
NativeFunction* FUN_141397890(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141390f20();
extern const void* const DAT_142d95838[];
void DAT_14138c930();
void FUN_141388140();
NativeFunction* FUN_141398e20(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141388620();
NativeFunction* FUN_1413980b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413887c0();
void FUN_1413887f0();
void FUN_1413a39d0(ScriptType *, VirtualMachine *);
extern const void* const DAT_142d95a98[];
void DAT_141390f40();
extern const void* const DAT_142d95b78[];
void DAT_141390f50();
NativeFunction* FUN_1413954e0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413889a0();
void FUN_1413889b0();
NativeFunction* FUN_141395400(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141388a10();
NativeFunction* FUN_141395860(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141388a80();
void FUN_141388af0();
NativeFunction* FUN_141396050(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141388bc0();
NativeFunction* FUN_141396160(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141390f60();
NativeFunction* FUN_1413956a0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141388c10();
extern const void* const DAT_142d96158[];
void FUN_141388d00();
NativeFunction* FUN_141395d50(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141388db0();
NativeFunction* FUN_141395e50(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141390fa0();
void DAT_141390fc0();
extern const void* const DAT_142d96398[];
void FUN_141388e50();
void FUN_141388e90();
void FUN_141388f10();
NativeFunction* FUN_141395780(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141390fd0();
void DAT_141388f70();
NativeFunction* FUN_1413955c0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141390ff0();
extern const void* const DAT_142d96638[];
void FUN_141388f90();
void DAT_141391000();
void FUN_141388fd0();
void DAT_141391020();
NativeFunction* FUN_141395940(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389760();
NativeFunction* FUN_141395c50(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389840();
void FUN_1413898a0();
void FUN_141389010();
NativeFunction* FUN_141398770(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389110();
NativeFunction* FUN_1413976f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389170();
NativeFunction* FUN_141396ef0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141387560();
NativeFunction* FUN_1413971f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141387600();
void FUN_1413891f0();
void FUN_141387360();
NativeFunction* FUN_1413970f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413877c0();
NativeFunction* FUN_1413974f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141391030();
void FUN_1413892c0();
void DAT_141391050();
void DAT_141389300();
void FUN_141389310();
void DAT_141391060();
void DAT_141391070();
void DAT_141391080();
void DAT_141389340();
void DAT_1413910a0();
void DAT_1413910b0();
void DAT_1413910d0();
void DAT_141389360();
void FUN_141389380();
void FUN_141389440();
NativeFunction* FUN_141396e50(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413910f0();
void FUN_141389540();
void DAT_141391100();
void DAT_141391120();
void DAT_141391140();
NativeFunction* FUN_141395b30(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141391150();
void DAT_141391170();
void DAT_141391190();
void DAT_1413911b0();
NativeFunction* FUN_1413973f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413911d0();
void DAT_1413911f0();
void DAT_141391200();
void DAT_141391220();
void DAT_141391230();
void DAT_141391240();
void FUN_141389710();
void DAT_141391250();
void DAT_141391270();
void DAT_141391280();
void FUN_1413912a0();
void DAT_141391300();
void DAT_141391320();
void DAT_141391340();
void DAT_141391360();
void DAT_141391380();
void FUN_141389b50();
NativeFunction* FUN_1413963b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389b80();
void FUN_141388280();
NativeFunction* FUN_1413982f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389bb0();
NativeFunction* FUN_1413981d0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141389f30();
extern const void* const DAT_142d97318[];
void DAT_14138a0d0();
NativeFunction* FUN_141396db0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138a100();
NativeFunction* FUN_141398bb0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
extern const void* const DAT_142d974c8[];
void FUN_14138a1f0();
NativeFunction* FUN_1413975f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_14138a650();
NativeFunction* FUN_1413985e0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_14138a220();
NativeFunction* FUN_141398a20(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138a250();
NativeFunction* FUN_141396270(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413913a0();
NativeFunction* FUN_1413969b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138a330();
NativeFunction* FUN_141395ab0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141387400();
NativeFunction* FUN_1413965b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413874a0();
void DAT_1413913c0();
void FUN_14138a4e0();
void FUN_14138a680();
void FUN_14138a6e0();
void DAT_1413913d0();
void FUN_14138a790();
NativeFunction* FUN_141398f60(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138a870();
NativeFunction* FUN_141397b80(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413913f0();
void FUN_14138b370();
void DAT_141391410();
void FUN_14138b3c0();
void DAT_141391430();
void DAT_141391450();
NativeFunction* FUN_1413968b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141391470();
void FUN_14138a8f0();
NativeFunction* FUN_141396310(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141391490();
NativeFunction* FUN_141398530(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138a9c0();
NativeFunction* FUN_1413964b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138ac00();
void FUN_14138aa40();
NativeFunction* FUN_1413966b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138ac30();
void DAT_1413914b0();
void DAT_1413914d0();
void DAT_14138acd0();
void FUN_14138acf0();
NativeFunction* FUN_141396bb0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_1413914f0();
void FUN_14138ad50();
NativeFunction* FUN_141398410(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_141391510();
void DAT_141391530();
void FUN_14138aed0();
NativeFunction* FUN_141397e70(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138b640();
NativeFunction* FUN_1413967b0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138aff0();
void FUN_14138b060();
void DAT_141391550();
void FUN_14138b090();
void FUN_14138b0c0();
NativeFunction* FUN_141396cb0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138b150();
NativeFunction* FUN_141397c30(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138b310();
NativeFunction* FUN_1413977f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138b430();
NativeFunction* FUN_141397a20(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138b500();
void FUN_14138b600();
void DAT_14138b680();
void FUN_14138b690();
void FUN_14138b760();
void FUN_14138b8a0();
NativeFunction* FUN_141397d50(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void DAT_14138c920();
void FUN_14138bab0();
NativeFunction* FUN_141397ad0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138bb60();
void FUN_14138bd00();
void FUN_14138bd60();
void FUN_14138bdf0();
void DAT_14138bf80();
void DAT_14138bfa0();
void FUN_14138bfb0();
void FUN_14138c2c0();
void FUN_1413886f0();
void FUN_14138c390();
void DAT_141391570();
void FUN_14138c440();
void FUN_14138c4e0();
void FUN_14138c590();
NativeFunction* FUN_141395f50(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_14138c630();
void DAT_14138c700();
void FUN_14138c720();
void DAT_141391580();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);


inline NativeFunction* ConstructTypedResult(NativeFunction* function, const char* name, const char* scriptClass,
    NativeCallback callback, const void* dispatch, void (*resolve)(ScriptType*, VirtualMachine*), VirtualMachine*& machine)
{
    FUN_14270da50(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    ScriptType result;
    resolve(&result, machine);
    function->returnType = result;
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentObjectFunction(NativeFunction *function, ObjectFunctionConstructor construct, const char* name,
    const char* scriptClass, NativeCallback callback, VirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    construct(function, name, scriptClass, callback, machine);
        function->dispatch = dispatch;
        function->returnType = ScriptType(result);
        function->isLatent = true;
    return function;
}

void* FUN_1400030d0(size_t);
MemoryManager *FUN_1400048a0();
void FUN_14138c960(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397f90(storage, "AddPerk", "Actor", FUN_141387250, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398900(storage, "AddSpell", "Actor", FUN_1413876a0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "AllowBleedoutDialogue", "Actor", DAT_141390e90, DAT_142d95078, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "AllowPCDialogue", "Actor", DAT_141387890, DAT_142d95078, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ab0(storage, "AttachAshPile", "Actor", FUN_1413878b0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "AttemptAnimationSetSwitch", "Actor", FUN_141387be0, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "CanFlyHere", "Actor", DAT_141390ec0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ff0(storage, "ChangeAnimArchetype", "Actor", FUN_141387c10, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ff0(storage, "ChangeAnimFlavor", "Actor", FUN_141387ca0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398cd0(storage, "ChangeHeadPart", "Actor", FUN_141387d30, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearArrested", "Actor", FUN_141387e30, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearExpressionOverride", "Actor", FUN_141387e90, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearExtraArrows", "Actor", DAT_141387f10, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearLookAt", "Actor", FUN_141387f20, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141399030(storage, "Dismember", "Actor", FUN_141387f90, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "Dismount", "Actor", DAT_141390ed0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "DispelAllSpells", "Actor", DAT_141390ee0, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413972f0(storage, "DispelSpell", "Actor", FUN_141387500, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397890(storage, "DoCombatSpellApply", "Actor", DAT_141390f00, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction2(storage, "EnableAI", "Actor", DAT_141390f20, DAT_142d95838, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "EndDeferredKill", "Actor", DAT_14138c930, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398e20(storage, "EquipItem", "Actor", FUN_141388140, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413980b0(storage, "EquipSpell", "Actor", FUN_141388620, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "EvaluatePackage", "Actor", DAT_1413887c0, DAT_142d95078, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructTypedResult(storage, "GetAllCombatTargets", "Actor", FUN_1413887f0, DAT_142d95a98, FUN_1413a39d0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetBribeAmount", "Actor", DAT_141390f40, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413954e0(storage, "GetCrimeFaction", "Actor", DAT_141390f50, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetCombatState", "Actor", DAT_1413889a0, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395400(storage, "GetCombatTarget", "Actor", FUN_1413889b0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395860(storage, "GetCurrentPackage", "Actor", FUN_141388a10, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395400(storage, "GetDialogueTarget", "Actor", FUN_141388a80, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396050(storage, "GetEquippedSpell", "Actor", FUN_141388af0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396160(storage, "GetEquippedWeapon", "Actor", FUN_141388bc0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413956a0(storage, "GetEquippedShield", "Actor", FUN_141390f60, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "GetEquippedItemType", "Actor", FUN_141388c10, DAT_142d96158, ScriptType::kInteger, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395d50(storage, "GetFactionRank", "Actor", FUN_141388d00, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395e50(storage, "GetFactionReaction", "Actor", FUN_141388db0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetFlyingState", "Actor", DAT_141390fa0, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetGoldAmount", "Actor", DAT_141390fc0, DAT_142d96398, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetHighestRelationshipRank", "Actor", FUN_141388e50, DAT_142d96398, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395400(storage, "GetKiller", "Actor", FUN_141388e90, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395780(storage, "GetForcedLandingMarker", "Actor", FUN_141388f10, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLevel", "Actor", FUN_141390fd0, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413955c0(storage, "GetLeveledActorBase", "Actor", DAT_141388f70, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLightLevel", "Actor", DAT_141390ff0, DAT_142d96638, ScriptType::kFloat) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLowestRelationshipRank", "Actor", FUN_141388f90, DAT_142d96398, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetNoBleedoutRecovery", "Actor", DAT_141391000, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetPlayerControls", "Actor", FUN_141388fd0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395940(storage, "GetRace", "Actor", DAT_141391020, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395c50(storage, "GetRelationshipRank", "Actor", FUN_141389760, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetSitState", "Actor", FUN_141389840, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetSleepState", "Actor", FUN_1413898a0, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398770(storage, "HasAssociation", "Actor", FUN_141389010, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413976f0(storage, "HasDetectionLOS", "Actor", FUN_141389110, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ef0(storage, "HasFamilyRelationship", "Actor", FUN_141389170, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413971f0(storage, "HasMagicEffect", "Actor", FUN_141387560, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ff0(storage, "HasMagicEffectWithKeyword", "Actor", FUN_141387600, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ef0(storage, "HasParentRelationship", "Actor", FUN_1413891f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413970f0(storage, "HasPerk", "Actor", FUN_141387360, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413974f0(storage, "HasSpell", "Actor", FUN_1413877c0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAIEnabled", "Actor", DAT_141391030, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAlarmed", "Actor", FUN_1413892c0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAlerted", "Actor", DAT_141391050, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAllowedToFly", "Actor", DAT_141389300, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsArrested", "Actor", FUN_141389310, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsArrestingTarget", "Actor", DAT_141391060, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBeingRidden", "Actor", DAT_141391070, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ef0(storage, "IsBeingRiddenBy", "Actor", DAT_141391080, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBleedingOut", "Actor", DAT_141389340, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBribed", "Actor", DAT_1413910a0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsChild", "Actor", DAT_1413910b0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsCommandedActor", "Actor", DAT_1413910d0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsDead", "Actor", DAT_141389360, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ef0(storage, "IsDetectedBy", "Actor", FUN_141389380, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396e50(storage, "IsDismembered", "Actor", FUN_141389440, machine) : 0);
    }
    {
        MemoryManager *manager = FUN_1400048a0();
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_141b0efd0(manager, sizeof(NativeFunction), 0, false));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsDoingFavor", "Actor", DAT_1413910f0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        MemoryManager *manager = FUN_1400048a0();
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_141b0efd0(manager, sizeof(NativeFunction), 0, false));
        machine->BindNativeMethod(storage ? FUN_1413974f0(storage, "IsEquipped", "Actor", FUN_141389540, machine) : 0);
    }
    {
        MemoryManager *manager = FUN_1400048a0();
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_141b0efd0(manager, sizeof(NativeFunction), 0, false));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsEssential", "Actor", DAT_141391100, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsFlying", "Actor", DAT_141391120, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsGhost", "Actor", DAT_141391140, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsGuard", "Actor", DAT_141391150, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ef0(storage, "IsHostileToActor", "Actor", DAT_141391170, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsInCombat", "Actor", DAT_141391190, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413973f0(storage, "IsInFaction", "Actor", DAT_1413911b0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsInIronSights", "Actor", DAT_1413911d0, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsInKillMove", "Actor", DAT_1413911f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsInScene", "Actor", DAT_141391200, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsIntimidated", "Actor", DAT_141391220, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsOnMount", "Actor", DAT_141391230, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsOverEncumbered", "Actor", DAT_141391240, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsPlayersLastRiddenHorse", "Actor", FUN_141389710, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsPlayerTeammate", "Actor", DAT_141391250, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsRunning", "Actor", DAT_141391270, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ff0(storage, "IsSeatOccupied", "Actor", DAT_141391280, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsSneaking", "Actor", FUN_1413912a0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsSprinting", "Actor", DAT_141391300, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "IsTalking", "Actor", DAT_141391320, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsTrespassing", "Actor", DAT_141391340, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsUnconscious", "Actor", DAT_141391360, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsWeaponDrawn", "Actor", DAT_141391380, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413963b0(storage, "KillSilent", "Actor", FUN_141389b50, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413963b0(storage, "Kill", "Actor", FUN_141389b80, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413982f0(storage, "MarkItemAsFavorite", "Actor", FUN_141388280, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413981d0(storage, "ModFactionRank", "Actor", FUN_141389bb0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, FUN_141395b30, "MoveToPackageLocation", "Actor", FUN_141389f30, machine, DAT_142d97318, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "OpenInventory", "Actor", DAT_14138a0d0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, FUN_141398bb0, "PathToReference", "Actor", FUN_14138a100, machine, DAT_142d974c8, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413975f0(storage, "PlayIdle", "Actor", FUN_14138a1f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413985e0(storage, "PlayIdleAction", "Actor", DAT_14138a650, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398a20(storage, "PlayIdleWithTarget", "Actor", DAT_14138a220, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396270(storage, "PlaySubGraphAnimation", "Actor", FUN_14138a250, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413969b0(storage, "RemoveFromFaction", "Actor", DAT_1413913a0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "RemoveFromAllFactions", "Actor", FUN_14138a330, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413965b0(storage, "RemovePerk", "Actor", FUN_141387400, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413972f0(storage, "RemoveSpell", "Actor", FUN_1413874a0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "ResetHealthAndLimbs", "Actor", DAT_1413913c0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, FUN_141395b30, "Resurrect", "Actor", FUN_14138a4e0, machine, DAT_142d97318, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "SendAssaultAlarm", "Actor", FUN_14138a680, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413963b0(storage, "SendTrespassAlarm", "Actor", FUN_14138a6e0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetAlert", "Actor", DAT_1413913d0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398f60(storage, "SetAllowFlying", "Actor", FUN_14138a790, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397b80(storage, "SetAlpha", "Actor", FUN_14138a870, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetAttackActorOnSight", "Actor", DAT_1413913f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetAvoidPlayer", "Actor", FUN_14138b370, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetBribed", "Actor", DAT_141391410, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetCommandState", "Actor", FUN_14138b3c0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetCanDoCommand", "Actor", DAT_141391430, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413968b0(storage, "SetCombatStyle", "Actor", DAT_141391450, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413969b0(storage, "SetCrimeFaction", "Actor", DAT_141391470, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396310(storage, "SetCriticalStage", "Actor", FUN_14138a8f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398530(storage, "SetDoingFavor", "Actor", DAT_141391490, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413964b0(storage, "ChangeAnimFaceArchetype", "Actor", FUN_14138a9c0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetEssential", "Actor", FUN_14138ac00, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413966b0(storage, "SetEyeTexture", "Actor", FUN_14138aa40, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413981d0(storage, "SetFactionRank", "Actor", FUN_14138ac30, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetGhost", "Actor", DAT_1413914b0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetHasChargenSkeleton", "Actor", DAT_1413914d0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetHeadTracking", "Actor", DAT_14138acd0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396bb0(storage, "SetForcedLandingMarker", "Actor", FUN_14138acf0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetIntimidated", "Actor", DAT_1413914f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398410(storage, "SetLookAt", "Actor", FUN_14138ad50, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetNoBleedoutRecovery", "Actor", DAT_141391510, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetNotShowOnStealthMeter", "Actor", DAT_141391530, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397e70(storage, "SetOutfit", "Actor", FUN_14138aed0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413967b0(storage, "SetOverrideVoiceType", "Actor", FUN_14138b640, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetPlayerControls", "Actor", FUN_14138aff0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "SetPlayerResistingArrest", "Actor", FUN_14138b060, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398f60(storage, "SetPlayerTeammate", "Actor", DAT_141391550, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396db0(storage, "SetProtected", "Actor", FUN_14138b090, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396cb0(storage, "SetRace", "Actor", FUN_14138b0c0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397c30(storage, "SetRelationshipRank", "Actor", FUN_14138b150, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413977f0(storage, "SetRestrained", "Actor", FUN_14138b310, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397a20(storage, "SetSubGraphFloatVariable", "Actor", FUN_14138b430, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413977f0(storage, "SetUnconscious", "Actor", FUN_14138b500, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413963b0(storage, "SetVehicle", "Actor", FUN_14138b600, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "ShowBarterMenu", "Actor", DAT_14138b680, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413976f0(storage, "SnapIntoInteraction", "Actor", FUN_14138b690, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413963b0(storage, "StartCannibal", "Actor", FUN_14138b760, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397d50(storage, "StartCombat", "Actor", FUN_14138b8a0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "StartDeferredKill", "Actor", DAT_14138c920, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141397ad0(storage, "StartFrenzyAttack", "Actor", FUN_14138bab0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413963b0(storage, "StartVampireFeed", "Actor", FUN_14138bb60, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "StopCombat", "Actor", FUN_14138bd00, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "StopCombatAlarm", "Actor", FUN_14138bd60, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396bb0(storage, "SwitchToPowerArmor", "Actor", FUN_14138bdf0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ef0(storage, "TrapSoul", "Actor", DAT_14138bf80, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "UnequipAll", "Actor", DAT_14138bfa0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141398e20(storage, "UnequipItem", "Actor", FUN_14138bfb0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396310(storage, "UnequipItemSlot", "Actor", FUN_14138c2c0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413980b0(storage, "UnequipSpell", "Actor", FUN_1413886f0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "UnlockOwnedDoorsInCell", "Actor", FUN_14138c390, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395b30(storage, "WillIntimidateSucceed", "Actor", DAT_141391570, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ff0(storage, "WornHasKeyword", "Actor", FUN_14138c440, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_1413976f0(storage, "WouldBeStealing", "Actor", FUN_14138c4e0, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395f50(storage, "WouldRefuseCommand", "Actor", FUN_14138c590, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "StartSneaking", "Actor", FUN_14138c630, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "DrawWeapon", "Actor", DAT_14138c700, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141396ab0(storage, "DogPlaceInMouth", "Actor", FUN_14138c720, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(FUN_1400030d0(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? FUN_141395ab0(storage, "DogDropItems", "Actor", DAT_141391580, machine) : 0);
    }
    context.Leave();
}
}   // namespace f4m_14138c960
