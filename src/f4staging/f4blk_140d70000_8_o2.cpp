// src/f4staging/f4blk_140d70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x140d78200
namespace f4m_140d78200 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class __declspec(align(16)) NiMatrix3 {
public:
    void FromEulerAnglesZXY(float z, float x, float y);

private:
    float m_pEntry[3][4];
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& rotation);

    float m_fW, m_fX, m_fY, m_fZ;
};

class __declspec(align(16)) hkQuaternionf {
public:
    hkQuaternionf(float x, float y, float z, float w)
    {
        components[0] = x;
        components[1] = y;
        components[2] = z;
        components[3] = w;
    }

private:
    float components[4];
};

class bhkCharacterController {
public:
    enum { kApplyFullRotation = 1u << 17 };

    void SetPosition(const NiPoint3A& position);
    void ApplyRotation(const hkQuaternionf& rotation, bool update);

    bool GetApplyFullRotation() const { return (iFlags & kApplyFullRotation) != 0; }
    void SetApplyFullRotation(bool enable)
    {
        if (enable)
            iFlags |= kApplyFullRotation;
        else
            iFlags &= ~kApplyFullRotation;
    }

private:
    char beforeFlags[0x300];
    unsigned int iFlags;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR {
public:
    virtual void Update3DPosition(bool update);

protected:
    struct OBJ_REFR {
        NiPoint3A angle;
        NiPoint3A location;
        class TESBoundObject* objectReference;
    };

    char beforeData[0xc0 - sizeof(void*)];
    OBJ_REFR data;
    char afterData[0x20];
};

class Actor : public TESObjectREFR {
public:
    virtual void Update3DPosition(bool update);
    NiPoint3& GetActorRotation(NiPoint3& result) const;

private:
    char beforeCurrentProcess[0x300 - 0x110];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d78200
void Actor::Update3DPosition(bool update)
{
    if (pCurrentProcess) {
        if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
            controller->SetPosition(data.location);
            const bool applyFullRotation = controller->GetApplyFullRotation();
            controller->SetApplyFullRotation(true);

            NiPoint3 rotation;
            const NiPoint3& angles = GetActorRotation(rotation);
            NiMatrix3 matrix;
            matrix.FromEulerAnglesZXY(angles.z, angles.x, angles.y);
            NiQuaternion orientation;
            orientation.FromRotation(matrix);
            const hkQuaternionf hkRotation(orientation.m_fX, orientation.m_fY, orientation.m_fZ, orientation.m_fW);
            controller->ApplyRotation(hkRotation, true);

            controller->SetApplyFullRotation(applyFullRotation);
        }
    }
    TESObjectREFR::Update3DPosition(update);
}
}   // namespace f4m_140d78200

// @f4 0x140d78330
namespace f4m_140d78330 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arOther) : kHandle(arOther.kHandle) {}

    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

class BGSScene;
class AIProcess;
struct DISMEMBER_DATA;

bool HasOptionalByteAt8Offset4B3(const unsigned char* const* appProcess);   // whether the process blocks the kill

class Actor;
extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual BGSScene* GetCurrentScene() const;   // slot 92 (+0x2e0)

    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueActorKill(Actor* __restrict apActor, float afDamage, DISMEMBER_DATA* apDismember, bool abSendEvent, bool abRagdollInstant);
};

// src: PC_PDB_2019 (MenuTopicManager: the speaker's handle at 0x14)
class MenuTopicManager
{
public:
    void SpeakerShutMenu(TESObjectREFR* apSpeaker, BGSScene* apScene, bool abForce);

    char cData00[0x14];
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x14
};

extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface singleton
extern MenuTopicManager* DAT_1458ceb30;     // MenuTopicManager singleton

// src: PC_PDB_2019 (Actor: its process at 0x300, its killer at 0x384)
class Actor : public TESObjectREFR
{
public:
    void Kill(Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);

    char cData08[0x300 - 8];
    AIProcess* pCurrentProcess;               // 0x300
    char cData308[0x384 - 0x308];
    BSPointerHandle<Actor> hKiller;           // 0x384
};

// Kills the actor (queued for the main thread) and closes the dialogue menu if it was speaking.
// src: PC_PDB_2019 0x140d78330
void Actor::Kill(Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant)
{
    if (pCurrentProcess && HasOptionalByteAt8Offset4B3(reinterpret_cast<const unsigned char* const*>(pCurrentProcess)))
        return;
    hKiller = apAttacker ? BSPointerHandle<Actor>(apAttacker->GetHandle()) : DAT_1438cce04;
    DAT_145ac64f0->QueueActorKill(this, afDamage, 0, abSendEvent, abRagdollInstant);
    const BSPointerHandle<TESObjectREFR> hSpeaker = DAT_1458ceb30->hSpeaker;
    if (hSpeaker == GetHandle())
    {
        MenuTopicManager* pMenuTopicManager = DAT_1458ceb30;
        pMenuTopicManager->SpeakerShutMenu(this, GetCurrentScene(), true);
    }
}
}   // namespace f4m_140d78330

// @f4 0x140d78770
namespace f4m_140d78770 {
struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern bool FUN_140e79590(void* pointer);

bool FUN_140d78770(Object* object)
{
    void* pointer = object->unknown300;
    if (pointer != 0 && FUN_140e79590(pointer))
        return true;
    return false;
}
}   // namespace f4m_140d78770

// @f4 0x140d787a0
namespace f4m_140d787a0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e795b0(Part* part);

// Passes the part on when there is one.
void FUN_140d787a0(Owner* owner)
{
    if (owner->part)
        FUN_140e795b0(owner->part);
}
}   // namespace f4m_140d787a0

// @f4 0x140d787c0
namespace f4m_140d787c0 {
extern "C" {
    bool FUN_140e795d0(void* param_rcx);
}

bool FUN_140d787c0(void* param_rcx)
{
    
    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (FUN_140e795d0(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140d787c0

// @f4 0x140d787f0
namespace f4m_140d787f0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e795f0(Part* part);

// Passes the part on when there is one.
void FUN_140d787f0(Owner* owner)
{
    if (owner->part)
        FUN_140e795f0(owner->part);
}
}   // namespace f4m_140d787f0

// @f4 0x140d78d50
namespace f4m_140d78d50 {
class Actor;
class BGSLocationRefType;
class TESObjectCELL;
class NiAVObject;
class ActorValueInfo;
class BGSLoadFormBuffer;
class NiPoint3A : public NiPoint3 { public: char alignment[4]; };
class ActorValue {
public:
    char values[0xa8];
    ActorValueInfo* pDAMAGE_RESISTANCE;
    char specialValues[0xd8 - 0xb0];
    ActorValueInfo* pHEALTH;
};
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo const&) const;
    virtual float GetPermanentActorValue(ActorValueInfo const&) const;
    virtual float GetBaseActorValue(ActorValueInfo const&) const;
    virtual void SetBaseActorValue(ActorValueInfo const&, float);
    virtual void ModBaseActorValue(ActorValueInfo const&, float);
    virtual void ModActorValue(int, ActorValueInfo const&, float);
};
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {
public:
    char baseComponents[0x70 - sizeof(TESBoundObject)];
    unsigned iActorBaseFlags;
    bool Flag(unsigned bit) const { return (iActorBaseFlags >> bit) & 1; }
};
class ExtraDataList {
public:
    void RemoveSavedHavokData();
    void RemoveDismembermentExtra();
    void RemovePlayerCrimeListExtra(Actor*);
    TESActorBase* GetLevCreaOriginalBase() const;
};
class ReferenceBases : public TESForm { char referenceBases[0x58 - sizeof(TESForm)]; };
class TESObjectREFR : public ReferenceBases, public ActorValueOwner {
public:
    char eventSource[0xb8 - 0x60];
    TESObjectCELL* pParentCell;
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
    char loadedData[0x100 - 0xe8];
    ExtraDataList* spExtraList;
    char referenceState[8];
    bool GetEditorDead() const;
    bool GetEditorUnconscious() const;
    bool HasLocationRefType(BGSLocationRefType*) const;
    bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class MagicTarget { public: char magicState[0x18]; void DispelAllSpells(bool); };
class ActorState { public: char state[0x10]; protected: void Revert(BGSLoadFormBuffer*); };
namespace SpecialRefMetaData { enum FLAG { Dead = 0 }; }
class BGSLocation {
public:
    char locationState[0x134];
    bool bCleared;
    static void SetRefMetaDataFlag(unsigned, SpecialRefMetaData::FLAG, bool);
    static bool IsBoss(TESObjectREFR const&);
    bool CheckLocationCleared(unsigned, bool);
};
class bhkCharacterController {
public:
    char movementState[0x328];
    float fFallStartHeight, fFallTime, fGravity, fPitchAngle, fRollAngle;
    void SetPosition(NiPoint3A const&);
};
extern void* FUN_1400030d0(unsigned __int64);
class AIProcess {
public:
    char processData[0xe8];
    static void* operator new(unsigned __int64 size) throw() { return FUN_1400030d0(size); }
    AIProcess() throw();
    void FadeIn(Actor*, bool);
    bhkCharacterController* GetCharController();
    void ClearDeathDialogue();
};
class ActorValueStorage { public: char storage[0x38]; void RemoveBaseActorValue(const ActorValueInfo&); };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char eventBases[0x2d0 - 0x138];
    volatile unsigned m_uFlags;
    char editorState[0x2f8 - 0x2d4];
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    char processState[0x338 - 0x308];
    ActorValueStorage AVStorage;
    char dialogueState[8];
    int eCriticalStage;
    char actorState[0x47c - 0x37c];
    float fArmorRating, fArmorBaseFactorSum;
    char visibilityState[6];
    bool bTrespassing;
    struct Methods {
        void* formMethods[140];
        NiAVObject* (*Get3D)(Actor*);
        void* referenceMethods[177 - 141];
        void (*ResetInventory)(Actor*, bool);
        void* actorMethods[261 - 178];
        void (*SetLifeState)(Actor*, int);
    };
    Methods* methods() { return *reinterpret_cast<Methods**>(this); }
    NiAVObject* Get3D() { return methods()->Get3D(this); }
    void ClearDeathState();
    void ClearDismemberedLimbs();
    void RestoreFullHealthAndConditions();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
};
namespace hknpMotionPropertiesId { enum Preset { STATIC, DYNAMIC, KEYFRAMED }; }
class TaskQueueInterface {
public:
    void QueueActorApplyCriticalStage(Actor*);
    void QueueHavokMotionChange(NiAVObject* __restrict, hknpMotionPropertiesId::Preset, bool);
};
class ProcessLists { public: void RemoveAllCrimesforAnActor(Actor*); };
enum IO_TASK_PRIORITY {};
class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL const*, NiPoint3*);
    void ClearDeadCount(TESActorBase*);
};
class ModelLoader { public: void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool); };
namespace BGSAnimationSystemUtils { bool InitializeActorInstant(Actor&, bool); }
extern TaskQueueInterface* DAT_145ac64f0;
extern ProcessLists* DAT_1458cee98;
extern Actor* DAT_1459d6fd0;
extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;

// src: PC_PDB_2019 0x140d78d50
void Actor::Resurrect(bool abResetInventory, bool abAttach3D) {
    if (GetEditorDead())
        return;
    SetDelete(false);
    spExtraList->RemoveSavedHavokData();
    ClearDismemberedLimbs();
    spExtraList->RemoveDismembermentExtra();
    RemoveChange(0x20000);
    RestoreFullHealthAndConditions();
    DispelAllSpells(true);
    if (eCriticalStage) {
        eCriticalStage = 0;
        if (Get3D())
            DAT_145ac64f0->QueueActorApplyCriticalStage(this);
    }
    ActorState::Revert(0);
    m_uFlags &= ~(1u << 23);
    DAT_1458cee98->RemoveAllCrimesforAnActor(this);
    spExtraList->RemovePlayerCrimeListExtra(this);
    ActorValueInfo& currentHealthInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float health = GetActorValue(currentHealthInfo);
    ActorValueInfo& baseHealthInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float delta = GetBaseActorValue(baseHealthInfo) - health;
    ActorValueInfo& modifierHealthInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    ModActorValue(2, modifierHealthInfo, delta);
    RemoveChange(4);
    m_uFlags &= ~(1u << 11);
    if (this != DAT_1459d6fd0) {
        if (NiAVObject* model = Get3D()) {
            DAT_145ac64f0->QueueHavokMotionChange(model, hknpMotionPropertiesId::KEYFRAMED, false);
            pCurrentProcess->FadeIn(this, true);
        }
    }
    if (abResetInventory)
        methods()->ResetInventory(this, false);
    if (GetEditorUnconscious())
        methods()->SetLifeState(this, 3);
    else
        methods()->SetLifeState(this, 0);
    if (this != DAT_1459d6fd0 && !Get3D() && !Flag(11)) {
        TESObjectCELL* cell = pParentCell;
        if (cell && DAT_145aa4288->IsCellLoaded(cell, false)) {
            if (!pCurrentProcess)
                pCurrentProcess = new AIProcess;
            ModelLoader* loader = DAT_1458cee90;
            loader->QueueReference(this, DAT_145aa4288->GetCellPriority(cell, 0), false);
        }
    } else {
        ClearDeathState();
        if (pCurrentProcess) {
            if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
                controller->SetPosition(Location);
                controller->fFallStartHeight = 0;
                controller->fPitchAngle = controller->fRollAngle = 0;
            }
        }
    }
    if (HasLocationRefType(0)) {
        BGSLocation::SetRefMetaDataFlag(iFormID, SpecialRefMetaData::Dead, false);
        if (pEditorLocation && pEditorLocation->bCleared && BGSLocation::IsBoss(*this))
            pEditorLocation->CheckLocationCleared(0, true);
    }
    if (static_cast<TESActorBase*>(pObjectReference)->Flag(5)) {
        TESActorBase* originalBase = spExtraList->GetLevCreaOriginalBase();
        if (!originalBase)
            originalBase = static_cast<TESActorBase*>(pObjectReference);
        DAT_145aa4288->ClearDeadCount(originalBase);
    }
    if (pCurrentProcess)
        pCurrentProcess->ClearDeathDialogue();
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    AVStorage.RemoveBaseActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pDAMAGE_RESISTANCE);
    bTrespassing = false;
    m_uFlags &= ~(1u << 30);
    BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
}
}   // namespace f4m_140d78d50
