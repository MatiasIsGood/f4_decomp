// src/f4staging/f4blk_141380000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x141389110
namespace f4m_141389110 {
struct ScriptVM;
struct ScriptObject;
struct Form;

bool FUN_14135b850(ScriptObject* object, Form* form, ScriptVM* vm, uint32_t stackId);
bool FUN_14135b680(ScriptObject* object, Form* form, bool* isActor);

bool FUN_141389110(ScriptVM* vm, uint32_t stackId, ScriptObject* object, Form* form)
{
    if (FUN_14135b850(object, form, vm, stackId))
    {
        bool isActor = false;
        return FUN_14135b680(object, form, &isActor);
    }
    return false;
}
}   // namespace f4m_141389110

// @f4 0x141389170
namespace f4m_141389170 {
void* FUN_140d702a0(void* p) throw();
void* FUN_1405891a0(void* a, void* b) throw();
bool FUN_1405888b0(void* p) throw();
bool FUN_1405b3b20(void* p) throw();

bool FUN_141389170(void* unused1, void* unused2, void* a, void* c)
{
    void* x = FUN_140d702a0(a);
    if (c) {
        void* h = FUN_1405891a0(x, FUN_140d702a0(c));
        if (h) { if (FUN_1405888b0(h)) return true; }
        return false;
    }
    return FUN_1405b3b20(x);
}
}   // namespace f4m_141389170

// @f4 0x1413892c0
namespace f4m_1413892c0 {
// True when the actor's current package is of package type 21; the package is looked up again for the test.
// Written after the matched Skyrim SE source of a function with the same shape (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;   // src: RTTI (the callee reads its process at +0x300, CommonLibF4 Actor.h currentProcess)

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage
{
public:
    uint8_t unknown000[0x20];
    PACKAGE_DATA data;   // 20
};

// The actor's current package; null when the actor has no process.
TESPackage* FUN_140da8e60(const Actor* actor);

bool FUN_1413892c0(void*, uint32_t, Actor* actor)
{
    return FUN_140da8e60(actor) && FUN_140da8e60(actor)->data.packType == 21;
}
}   // namespace f4m_1413892c0

// @f4 0x141389300
namespace f4m_141389300 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d71c70(void*, void*, void*);

void FUN_141389300(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d71c70(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141389300

// @f4 0x141389310
namespace f4m_141389310 {
struct Arg2;

struct Arg2
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char FUN_140e447f0(unsigned __int64);

unsigned char FUN_141389310(void*, void*, Arg2* apArg2)
{
	unsigned __int64 v0 = apArg2->u300;
	if (v0)
	{
	unsigned char r0 = FUN_140e447f0(v0);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141389310

// @f4 0x141389340
namespace f4m_141389340 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsBleedingOut" (native function of the script class Actor)
bool IsBleedingOut(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const unsigned int essentialDownState = 7;
    const unsigned int bleedoutState = 8;
    const unsigned int lifeState = apActor->nLifeState;
    return lifeState == essentialDownState || lifeState == bleedoutState;
}

}
}   // namespace f4m_141389340

// @f4 0x141389360
namespace f4m_141389360 {
namespace BSScript {
class IVirtualMachine;
}

class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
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
};

class Actor : public TESObjectREFR
{
};

namespace GameScript {

// src: STRING "IsDead" (native function of the script class Actor)
bool IsDead(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    return apActor->IsDead(true);
}

}
}   // namespace f4m_141389360

// @f4 0x141389380
namespace f4m_141389380 {
struct FixedString_1413e9170
{
    const char* data;
};

void FUN_141b41ca0(FixedString_1413e9170* self) throw();
void FUN_141b41e60(FixedString_1413e9170* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413e9170 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_141389380
{
public:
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
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Actor_141389380
{
    uint8_t pad00[0x300];
    void* handle;               // 0x300
};

int FUN_140daa580(Actor_141389380* a, Actor_141389380* b, int mode);

bool FUN_141389380(BSScript::Logger_141389380* vm, uint32_t stackId, Actor_141389380* observer, Actor_141389380* target)
{
    if (target)
    {
        if (observer->handle && target->handle)
            return FUN_140daa580(target, observer, 3) > 0;
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot be detected by a None actor");
        vm->Log(&msg, stackId, 2);
        FUN_141b41e60(&msg.text);
        FUN_14270a140(&msg);
    }
    return false;
}
}   // namespace f4m_141389380

// @f4 0x141389440
namespace f4m_141389440 {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class BSFixedString;

extern const char* DAT_1437118c0[];
extern const char DAT_142d94390[];

extern bool FUN_141b42120(const char* a, const BSFixedString& b);
extern uint32_t FUN_141b42170(const BSFixedString* s);
extern const char* FUN_141b41fe0(const BSFixedString* s);
extern bool FUN_1404099d0(Actor* self, int limb);
extern int FUN_1400431d0(char* buf, size_t size, const char* fmt, ...);
extern void FUN_141359110(const Actor* form, const char* msg, BSScript::IVirtualMachine* vm, unsigned int stackId, int severity);

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141389440
bool mem_Actor_IsDismembered(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, const BSFixedString& arg1) {
    bool bDismembered = false;
    int i;
    for (i = 0; !bDismembered && i < 26; ++i) {
        if (FUN_141b42120(DAT_1437118c0[i], arg1) || FUN_141b42170(&arg1) == 0) {
            if (FUN_1404099d0(apSelf, i)) {
                bDismembered = true;
            }
        }
    }
    if (FUN_141b42170(&arg1) != 0 && i == 26) {
        char smessageBuffer[256];
        FUN_1400431d0(smessageBuffer, sizeof(smessageBuffer), DAT_142d94390, FUN_141b41fe0(&arg1));
        FUN_141359110(apSelf, smessageBuffer, apVM, auiStackID, 2);
    }
    return bDismembered;
}

} // namespace
} // namespace GameScript
}   // namespace f4m_141389440

// @f4 0x141389540
namespace f4m_141389540 {
class Actor;

struct ICachedErrorMessage
{
    const void* vftable;
    const char* message;
};

class IVirtualMachine
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0a() = 0;
    virtual void Slot0b() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot0d() = 0;
    virtual void Slot0e() = 0;
    virtual void Slot0f() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1a() = 0;
    virtual void Slot1b() = 0;
    virtual void Slot1c() = 0;
    virtual void Slot1d() = 0;
    virtual void Slot1e() = 0;
    virtual void Slot1f() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2a() = 0;
    virtual void Slot2b() = 0;
    virtual void Slot2c() = 0;
    virtual void Slot2d() = 0;
    virtual void Slot2e() = 0;
    virtual void Slot2f() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot3a() = 0;
    virtual void Slot3b() = 0;
    virtual void PostError(ICachedErrorMessage* message, unsigned int stackID, int severity) = 0;
    virtual ~IVirtualMachine() {}
};

struct FormArrayBuffer
{
    TESForm** pData;
    uint32_t capacity;
};

struct FormArray
{
    FormArrayBuffer buffer;
    uint32_t count;

    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : buffer.pData; }
    TESForm** end() const { return empty() ? 0 : buffer.pData + count; }
};

struct FormList : TESForm
{
    FormArray arrayOfForms;
};

extern unsigned char DAT_142d8dce0[];

void FUN_14270a120(void*) throw();
void* FUN_141b41ca0(void*);
void FUN_141b41e60(void*) throw();
void FUN_14270a140(void*) throw();
void FUN_141359110(const TESForm*, const char*, IVirtualMachine*, unsigned int, int);
bool FUN_1403fb100(Actor*, TESBoundObject*, unsigned int*);

bool FUN_141389540(IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1)
{
    ICachedErrorMessage cachedMessage;
    BSFixedString fixedString[2];

    if (arg1 != 0)
    {
        if (arg1->cFormType == 0x5e)
        {
            FormList* list = static_cast<FormList*>(arg1);
            for (TESForm* object : list->arrayOfForms)
            {
                if (object->IsBoundObject())
                {
                    if (FUN_1403fb100(apSelf, reinterpret_cast<TESBoundObject*>(object), 0))
                        return true;
                }
            }
        }
        else
        {
            if (arg1->IsBoundObject())
                return FUN_1403fb100(apSelf, reinterpret_cast<TESBoundObject*>(arg1), 0);
            FUN_141359110(arg1, "has no 3d and cannot be equipped", apVM, auiStackID, 2);
        }
    }
    else
    {
        FUN_14270a120(&cachedMessage);
        cachedMessage.vftable = DAT_142d8dce0;
        cachedMessage.message = "Cannot check to for a None item to be equipped";
        FUN_141b41ca0(fixedString);
        apVM->PostError(&cachedMessage, auiStackID, 2);
        FUN_141b41e60(fixedString);
        FUN_14270a140(&cachedMessage);
    }
    return false;
}
}   // namespace f4m_141389540

// @f4 0x1413896b0
namespace f4m_1413896b0 {
struct Form;
struct FormCollection;

struct FormDispatch
{
    void (*baseMethods[46])();
    bool (*IsEligible)(Form*);
};

struct Form
{
    const FormDispatch* dispatch;
};

struct CollectionHandle
{
    FormCollection* collection;
};

struct SearchVisitor
{
    const CollectionHandle* source;
    bool* found;
};

bool FUN_1403fb100(FormCollection*, Form*, uint32_t*);

uint32_t FUN_1413896b0(const SearchVisitor* visitor, Form* candidate)
{
    if (candidate->dispatch->IsEligible(candidate) &&
        FUN_1403fb100(visitor->source->collection, candidate, 0))
    {
        *visitor->found = true;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1413896b0

// @f4 0x141389710
namespace f4m_141389710 {
char* FUN_140411410(char*, uint64_t*);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_141389710(char* arg0, char* arg1, char* arg2)
{
    uint64_t out1;
    uint64_t out2;
    char* value1 = DAT_145aa4388;
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint64_t*)>(value1))[285](value1, &out2);
    char* result4 = FUN_140411410(arg2, &out1);
    uint32_t value5 = *reinterpret_cast<uint32_t*>(result3);
    uint32_t value6 = *reinterpret_cast<uint32_t*>(result4);
    bool value7 = value6 == value5;
    return value7;
}
}   // namespace f4m_141389710

// @f4 0x141389760
namespace f4m_141389760 {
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

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct Actor;

void* FUN_140d702a0(Actor* actor);
int FUN_140588c20(void* a, void* b);
void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
extern char DAT_142d8dce0;
extern char DAT_142d943f8;
extern int DAT_143714428[];

// Papyrus native: returns the relationship rank between the actor and akOther.
int FUN_141389760(VirtualMachine* vm, unsigned int stackId, Actor* self, Actor* other)
{
    int rank = 4;
    if (other != 0) {
        void* a = FUN_140d702a0(self);
        void* b = FUN_140d702a0(other);
        if (a != 0 && b != 0) {
            rank = FUN_140588c20(a, b);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = (const char*)&DAT_142d943f8;
        FUN_141b41ca0(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
    }
    return DAT_143714428[rank];
}
}   // namespace f4m_141389760

// @f4 0x141389840
namespace f4m_141389840 {
class Actor;
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {

struct SitStateVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    unsigned int(__fastcall* GetSitState)(void*);
};

struct ActorStateView {
    SitStateVtable* vtable;
};

unsigned int mem_Actor_GetSitState(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf) // src: PC_PDB_2019 0x141389840
{
    ActorStateView* stateView = reinterpret_cast<ActorStateView*>(reinterpret_cast<char*>(apSelf) + 0x128);
    int sitState = static_cast<int>(stateView->vtable->GetSitState(stateView));

    unsigned int result = 0;
    switch (sitState) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        break;
    }
    return result;
}

} // namespace
} // namespace GameScript
}   // namespace f4m_141389840

// @f4 0x1413898a0
namespace f4m_1413898a0 {
// The vtable, with the entry this function uses.  src: reasoned name
struct VT
{
    char pad000[0x120];
    int (*m_pVf120)(void* aObj);   // 0x120
};

// The queried object.  src: reasoned name
struct Obj
{
    VT* m_pVtable;   // 0x00
};

// Maps the queried state to a code.
// src: reasoned name
int FUN_1413898a0(void* a1, void* a2, char* a3, void* a4)
{
    Obj* o = (Obj*)(a3 + 0x128);
    int r = o->m_pVtable->m_pVf120(o);

    switch (r)
    {
    case 5:
    case 6:
        return 2;
    case 7:
        return 3;
    case 8:
        return 4;
    default:
        return 0;
    }
}
}   // namespace f4m_1413898a0

// @f4 0x141389900
namespace f4m_141389900 {
struct FixedString_1413e9170
{
    const char* data;
};

void FUN_141b41ca0(FixedString_1413e9170* self) throw();
void FUN_141b41e60(FixedString_1413e9170* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413e9170 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_141389900
{
public:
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
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Cell_141389900;

struct Actor_141389900
{
    uint8_t pad00[0xb8];
    Cell_141389900* cell;       // 0xb8
};

bool FUN_141389900(BSScript::Logger_141389900* vm, uint32_t stackId, Actor_141389900* actor, Cell_141389900* cell)
{
    bool result = false;
    if (cell)
    {
        result = actor->cell == cell;
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Actor can not be inside a None cell");
        vm->Log(&msg, stackId, 2);
        FUN_141b41e60(&msg.text);
        FUN_14270a140(&msg);
    }
    return result;
}
}   // namespace f4m_141389900

// @f4 0x141389b50
namespace f4m_141389b50 {
void FUN_1413899a0(void*, void*, int, void*, uint32_t);

void FUN_141389b50(void* object, uint32_t value, void* object2, void* object3)
{
    FUN_1413899a0(object2, object3, 0, object, value);
}
}   // namespace f4m_141389b50

// @f4 0x141389b80
namespace f4m_141389b80 {
void FUN_1413899a0(void*, void*, bool, void*, uint32_t);

void FUN_141389b80(void* object, uint32_t value, void* object2, void* object3)
{
    FUN_1413899a0(object2, object3, true, object, value);
}
}   // namespace f4m_141389b80

// @f4 0x141389e50
namespace f4m_141389e50 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : handle(o.handle) {}
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class BSStorage;

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);

    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class Actor : public TESForm
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class RefCounted
{
public:
    virtual ~RefCounted();
    volatile long refCount;     // 0x08
};

struct GameVM
{
    char pad00[0xb0];
    RefCounted* spField;        // 0xb0
};

extern GameVM* DAT_1458d3308;       // GameVM* pinstanceS

namespace GameScript {
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

struct MoveToPackLocFunctor_FUN_141389e50
{
    char pad00[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;      // 0x10
    RefCounted* spVM;                                                   // 0x18
};

// src: PC_PDB_2019 0x141389e50
bool FUN_141389e50(MoveToPackLocFunctor_FUN_141389e50* self, const BSStorage& aStorage, uint32_t, bool& arDataValid)
{
    uint32_t formID = 0;
    bool bRead = GameScript::ReadFormIDFromSave(aStorage, formID);
    if (formID)
    {
        bool bFound;
        TESForm* form = TESForm::GetFormByNumericID(formID);
        if (form && form->formType == 0x41)
        {
            bFound = true;
            self->hActor = static_cast<Actor*>(form)->GetActorHandle();
        }
        else
            bFound = false;
        arDataValid = arDataValid && bFound;
    }
    RefCounted* newVM = DAT_1458d3308->spField;
    RefCounted* oldVM = self->spVM;
    if (newVM != oldVM)
    {
        if (newVM)
            _InterlockedIncrement(&newVM->refCount);
        self->spVM = newVM;
        if (oldVM && AtomicDecrement(&oldVM->refCount) == 0)
            delete oldVM;
    }
    return bRead;
}
}   // namespace f4m_141389e50
