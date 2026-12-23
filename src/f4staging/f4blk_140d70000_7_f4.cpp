// src/f4staging/f4blk_140d70000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include <intrin.h>

// @f4 0x140d77690
namespace f4m_140d77690 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class NiAVObject {
public:
    char beforeLocalTranslation[0x60];
    NiPoint3 localTranslation;
};

enum MEM_CONTEXT { kCharacterPositionContext = 0x38 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;
extern const hkVector4f DAT_143828470;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class hknpBSWorld;
extern "C" void FUN_141d6d890(hknpBSWorld*);
extern "C" void FUN_141d6d8b0(hknpBSWorld*);
extern "C" void FUN_141d6d8f0(hknpBSWorld*);

class bhkWorldLock {
public:
    explicit bhkWorldLock(hknpBSWorld* world) : lockedWorld(world), mode(kWrite)
    {
        if (!DAT_146a8d539) {
            if (lockedWorld)
                FUN_141d6d890(lockedWorld);
        } else {
            lockedWorld = nullptr;
            mode = kNone;
        }
    }
    ~bhkWorldLock()
    {
        if (lockedWorld) {
            if (mode == kRead)
                FUN_141d6d8f0(lockedWorld);
            else
                FUN_141d6d8b0(lockedWorld);
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* lockedWorld;
    Mode mode;
};

class bhkNPCollisionObject {
public:
    bool SetAngularVelocity(const hkVector4f&);
    void SetLinearVelocity(const hkVector4f& velocity)
    {
        (*reinterpret_cast<const VTable* const*>(this))->setLinearVelocity(this, velocity);
    }

private:
    struct VTable {
        void* precedingSlots[0x1d0 / sizeof(void*)];
        void (*setLinearVelocity)(bhkNPCollisionObject*, const hkVector4f&);
    };
};
extern "C" hknpBSWorld* FUN_141d7f860(bhkNPCollisionObject*);

class bhkCharacterController : public bhkNPCollisionObject {
public:
    void SetPosition(const NiPoint3&);
    void ResetFallState() { flags &= ~kFalling; fallStartHeight = 0.0f; }

private:
    enum { kFalling = 0x80 };
    char beforeFlags[0x300];
    uint32_t flags;
    char beforeFallStartHeight[0x328 - 0x304];
    float fallStartHeight;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR {
public:
    virtual void SetPosition(const NiPoint3&, bool);
    void SetLocationOnReference(const NiPoint3&);
    NiAVObject* Get3D(bool firstPerson) const { return Methods()->get3DForView(this, firstPerson); }
    NiAVObject* Get3D() const { return Methods()->get3D(this); }

private:
    struct VTable {
        void* precedingSlots[0x458 / sizeof(void*)];
        NiAVObject* (*get3DForView)(const TESObjectREFR*, bool);
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* Methods() const { return *reinterpret_cast<const VTable* const*>(this); }
};

class Actor : public TESObjectREFR {
public:
    void SetPosition(const NiPoint3&, bool) override;

private:
    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140d77690
void Actor::SetPosition(const NiPoint3& position, bool updateController)
{
    SetLocationOnReference(position);
    if (updateController) {
        const AutoMemContext context(kCharacterPositionContext);
        if (currentProcess) {
            if (bhkCharacterController* controller = currentProcess->GetCharController()) {
                const bhkWorldLock lock(FUN_141d7f860(controller));
                controller->SetPosition(position);
                controller->SetLinearVelocity(DAT_143828470);
                controller->SetAngularVelocity(DAT_143828470);
                controller->ResetFallState();
            }
        }
    }
    if (NiAVObject* object = Get3D()) {
        if (object != DAT_145aa4388->Get3D(true))
            object->localTranslation = position;
    }
}
}   // namespace f4m_140d77690

// @f4 0x140d778b0
namespace f4m_140d778b0 {
// src: PC_PDB_2019 0x140d778b0 (function name, parameters and local)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class Actor;
class BGSEquipSlot;
class EquippedItemData;
class EquippedWeaponData;
class NiPoint3;
class TESObjectWEAP;
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

// src: PDB 1.10.155 (enumeration WEAPON_TYPE)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

// src: PDB 1.10.155 (class BGSEquipIndex: member, the constructor with its parameter)
class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class TBO_InstanceData: the intrusive-counted base at offset 8; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// src: PDB 1.10.155 (template NiPointer: the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject; // Q14: temporary
        if (pObject) pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class BGSObjectInstance: members, the constructor with its parameters and operator==)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    bool operator==(const BGSObjectInstance& arObjectInstance) const
    {
        return pObject == arObjectInstance.pObject && spInstanceData.pPtr == arObjectInstance.spInstanceData.pPtr;
    }

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template BGSObjectInstanceT: the constructor and QObject)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}

    T* QObject() const { return static_cast<T*>(pObject); }
    T* operator->() const { return QObject(); }
};

// src: PDB 1.10.155 (class TESObjectWEAP: the nested InstanceData with eType, the WeaponData member and QWeaponType; the size, 0x300)
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        uint8_t unknown000[0x137];
        char eType;
    };

    struct Data : InstanceData
    {
    };

    WEAPON_TYPE QWeaponType() const { return static_cast<WEAPON_TYPE>(WeaponData.eType); }

    uint8_t unknown020[0x178];
    Data WeaponData;
    uint8_t unknown2d0[0x30];
};

// src: PDB 1.10.155 (base class EquippedItemData; the size, 0x10)
class EquippedItemData : public NiRefObject
{
};

// src: PDB 1.10.155 (class EquippedWeaponData: base and GenerateFireLocationData with its parameters; the size, 0xa8)
class EquippedWeaponData : public EquippedItemData
{
public:
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    uint8_t unknown010[0x98];
};

// src: PDB 1.10.155 (class EquippedItem: members, the default constructor and QData)
class EquippedItem
{
public:
    EquippedItem() : Item(0, 0), pEquipSlot(0), EquipIndex(0xffffffff), spData(0) {}

    EquippedItemData* QData() const { return spData; }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (class EquippedWeapon: QWeapon and QData)
class EquippedWeapon : public EquippedItem
{
public:
    const BGSObjectInstanceT<TESObjectWEAP>& QWeapon() const
    {
        return static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(Item);
    }

    EquippedWeaponData* QData() const { return static_cast<EquippedWeaponData*>(EquippedItem::QData()); }
};

// src: PDB 1.10.155 (class IMovementState: virtual slots 0 to 16)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual float DoGetLookingHeight() const = 0;
};

// src: PDB 1.10.155 (class ActorState: the base and the bit-field members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

// src: PDB 1.10.155 (class MagicTarget; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class IKeywordFormBase: the virtual destructor)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PDB 1.10.155 (class ActorValueOwner: the virtual destructor)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const class ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const class ActorValueInfo&) const;
    virtual float GetBaseActorValue(const class ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class IPostAnimationChannelUpdateFunctor: the virtual destructor)
class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

// src: PDB 1.10.155 (class template BSTEventSource: the size)
template <class TEvent>
class BSTEventSource
{
public:
    uint8_t unknown000[0x58];
};

class BSAnimationGraphManager;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class NiAVObject;
class BSFixedString;
template <class TElement> class BSScrapArray;
template <class T, template <class> class TRef> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// Private declaration: the virtual functions are listed in vtable order with the PDB's access labels. The overloads of
// GetGraphVariableImpl are declared in reverse, the order in which the compiler gives them the PDB's slots.
// src: PDB 1.10.155 (class IAnimationGraphManagerHolder: the virtual functions and labels, the accessor and its parameters)
class IAnimationGraphManagerHolder
{
public:
    bool GetGraphVariable(unsigned int aGraphVarId, bool& arbOut) const { return GetGraphVariableImpl(aGraphVarId, arbOut); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();

private:
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                             const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
};

class AIProcess
{
public:
    bool UpdateWeaponCullState(const Actor& arActor);
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arEquippedWeapon) const;
};

// src: PDB 1.10.155 (class TESObjectREFR: the first bases; the new virtual slots are named by their offset; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t unknown0b8[0x58];
};

// src: PDB 1.10.155 (class Actor: the bases; the new virtual slots are named by their offset; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual float GetCurrentEyeLevel() const;
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void GetEyeVector(NiPoint3&, NiPoint3&, bool) const;
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void UpdateAlpha();
    uint8_t unknown2d0[0x30];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};

// src: PC_PDB_2019 0x140d778b0
void Actor::AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    TESObjectREFR::AttachWeapon(arWeapon, aEquipIndex);
    UpdateAlpha();
    if (pCurrentProcess)
        pCurrentProcess->UpdateWeaponCullState(*this);

    EquippedWeapon equippedWeapon;
    if (pCurrentProcess && pCurrentProcess->GetEquippedWeapon(aEquipIndex, equippedWeapon))
    {
        if (arWeapon == equippedWeapon.QWeapon() && equippedWeapon.QWeapon()->WeaponData.eType != WEAPON_GRENADE && equippedWeapon.QWeapon()->WeaponData.eType != WEAPON_MINE)
            equippedWeapon.QData()->GenerateFireLocationData(*this, equippedWeapon.QWeapon(), aEquipIndex);
    }
}
}   // namespace f4m_140d778b0
