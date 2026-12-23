// src/f4staging/f4blk_140e00000_e_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "IMovementInterface.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"

// @f4 0x140e0eaa0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140e0eaa0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e0eaa0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names and the layouts of the stand-in
// types; our template parameter names; bytes no member names are gaps named by their offset)

enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9,
    SIT_SLEEP_RIDING_MOUNT = 3
};

enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL = 0,
    INTERACTION_EXIT_QUICK = 1,
    INTERACTION_EXIT_INSTANT = 2,
    INTERACTION_EXIT_COUNT = 3
};

enum EXTRA_DATA_TYPE
{
    EXTRA_ACTOR_INTERACTION = 0xa9,
    EXTRA_POWER_ARMOR = 0xbb
};

class ActionQueue;
class ActiveEffect;
class EffectItem;
class AIProcess;
class BGSAction;
class TESIdleForm;
class TESRace;
class TESActionData;
struct BSExtraData;


enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class Actor;
struct ActorCPMEvent;
class ActorCause;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorValueInfo;
class AlchemyItem;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSPreviewTransform;

class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundTagComponent;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
class BSFaceGenNiNode;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BaseFormComponent;
class BipedAnim;
enum CHUNK_ID;
class CombatGroup;
class DialogueResponse;
enum ENUM_FORM_ID;
class Explosion;
class ExtraDataList;
struct FORM;
struct FORM_GROUP;
class HandleManager;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicItem;
class MagicTarget;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessageUpdateRequestImmediate;
class NiAVObject;
class NiNode;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class PerkEntryVisitor;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESFaction;
class TESFile;
class TESForm;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class hkVector4f;
struct hknpBodyId;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem   // the PDB's BGSInventoryItem is a class: this namespace scope only names the nested type (decorated names are the same)
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace BGSMod { namespace Template
{
    class Items;
}}
namespace MagicSystem
{
    enum CannotCastReason;
    enum CastingSource;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template <class TInstanceObject> class BGSObjectInstanceT;
template <class TReferredObject, class TPointerHandle> class BSPointerHandle;
template <class TObjectType, class TManagerType> class BSPointerHandleManagerInterface;
template <class TManagerInterface> class BSPointerHandleSmartPointer;
template <class TElement> class BSScrapArray;
template <int IStringLength> class BSStaticStringT;
template <class TTableKey, class TTableValue> struct BSTDefaultScatterTable;
template <class TMapKey, class TMapValue, template <class, class> class TMapAllocator> class BSTHashMap;
template <class TElementType, int ICapacity> class BSTSmallArray;
template <class TPointerTarget, template <class> class TRefPolicy> class BSTSmartPointer;
template <class TRefTarget> struct BSTSmartPointerIntrusiveRefCount;
template <int IIndexBits, int IAgeBits> class BSUntypedPointerHandle;
template <class TCollection> class SettingT;



// src: PDB 1.10.155 (struct, members, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;  // 00
};

// src: PDB 1.10.155 (struct, Acquire and Release with their parameter)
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

// src: PDB 1.10.155 (class template, member, the destructor and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;  // 00
};

// src: PC_PDB_2019 0x141b10930 (LockForRead), 0x141b10bf0 (UnlockRead); src: PDB 1.10.155 (class, members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;  // 00
    unsigned int uiLock;  // 04
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 0x140080710 (HasExtra); src: PDB 1.10.155 (class, members)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const;

    BSExtraData* pHead;       // 00
    BSExtraData** ppTail;     // 08
    unsigned char* pFlags;    // 10
};

// src: PC_PDB_2019 0x140043ea0 (RemoveExtra), 0x140099c90 (GetPowerArmorState); src: PDB 1.10.155 (base, members,
// HasExtra with its parameter)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool HasExtra(unsigned char acType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }
    bool RemoveExtra(unsigned char acType);
    char GetPowerArmorState() const;

    BaseExtraList ExtraData;                // 08
    mutable BSReadWriteLock ExtraRWLock;    // 20
};



// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten
// bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because
// the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the
// game's own copies have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;  // 00
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's own
// copies of the 21 / 5 instance have them; a private stand-in because the shared header declares none of the three
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;  // 00
};

// src: PDB 1.10.155 (base, the copy constructor and the assignment from a handle value); a private stand-in because
// the shared header declares neither
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies
// as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (the interface: GetSmartPointer and its
// parameters); GetSmartPointer as the engine's header defines it, with the body of the game's own copy of this
// instance: the handle's entry gives the object, kept only while the entry is in use, of the handle's age, and still
// naming that entry; a stale handle is cleared before the smart pointer is emptied
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arSmartPointer)
    {
        if (!arHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = arHandle.QIndex();
            const unsigned int uiEntryAge = arHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arSmartPointer = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || arSmartPointer->QHandleEntryIndex() != uiEntryIndex)
            {
                arHandle = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template <class TManager>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (class template specialization, the base)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (class, members, virtual slots 0 to 12, the nested structs, the size, 0x18); a private stand-in
// because the shared header's handle base is the private stand-in above
class MagicTarget
{
public:
    struct AddTargetData;
    struct SpellDispelData
    {
        const MagicItem* pSpell;   // 00
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;   // 08
        BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> spActiveEffect;   // 10
        MagicTarget::SpellDispelData* pNext;   // 18
    };

    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData&);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual void unknown020();
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual void unknown030();
    virtual void unknown038();
    virtual float CheckResistance(const MagicItem*, EffectItem*, TESBoundObject*) const;

protected:
    virtual void EffectActiveStatusChanged(ActiveEffect*);
    virtual void EffectRemoved(ActiveEffect*);
    virtual bool CheckAbsorb(Actor*, MagicItem*, const EffectItem*);

public:
    virtual void unknown060();

    MagicTarget::SpellDispelData* pPostUpdateDispelList;   // 08
    unsigned char ucFlags;   // 10
    unsigned char unknown011[0x7];
};

// src: PDB 1.10.155 (enum SyncQueueObj::SYNC_STATUS, class, base, virtual slots 0 to 1)
class SyncQueueObj : public BSIntrusiveRefCounted
{
public:
    enum SYNC_STATUS
    {
        SYNC_OK = 0,
        SYNC_WAIT = 1,
        SYNC_FAIL = 2
    };

    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync() = 0;
};

// src: PC_PDB_2019 0x140f1ce20 (the static EndInteraction); src: PDB 1.10.155 (class, base, virtual slots 0 to 18,
// // the static member; the size, 0x20)
class RefrInteraction : public SyncQueueObj
{
public:
    enum INTERACT_METHOD
    {
        MOUNT = 0,
        PASSENGER_MOUNT = 1,
        COUNT = 2
    };

    virtual ~RefrInteraction();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual INTERACT_METHOD QInteractMethod() const = 0;
    virtual bool CanInteractionTeleport() const = 0;
    virtual void InitHavok();
    virtual unsigned int GetFurnMarkerIndex() const;
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool CanBeginInteractionImpl(Actor*) const;
    virtual SYNC_STATUS SyncImpl();
    virtual bool DesyncImpl(bool);
    virtual void SaveGameImpl(BGSSaveFormBuffer*) const;
    virtual bool LoadGameImpl(BGSSaveFormBuffer*);
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
    virtual SIT_SLEEP_STATE QExpectedSitSleepState() const = 0;
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData&, bool) = 0;
    virtual bool EndInteractionImpl(TESActionData&, bool);

    static bool EndInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction, INTERACTION_EXIT aeExit);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;            // 10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;  // 14
    bool bSynced;                                                            // 18
    unsigned char unknown019[0x7];
};


// src: PDB 1.10.155 (class, the destructor, virtual slots 1 to 2, the size, 0x8)

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 2 (overload groups in descending slot order), the size, 0x8)
class IKeywordFormBase
{
public:
    IKeywordFormBase(const IKeywordFormBase&);
    IKeywordFormBase();
    IKeywordFormBase& operator=(const IKeywordFormBase&);

    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>&, const TBO_InstanceData*) const = 0;
};


class BSPathingLocation;
class BSPathingRequest;
class IMovementParameters;
struct IMovementState;
enum WEAPON_STATE;
namespace Movement
{
    struct MaxSpeeds;
}

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 32 (overload groups in descending slot order), parameter names, the size, 0x8)
struct IMovementState : public IMovementInterface
{
    enum CHARACTER_STATE;

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual const IMovementParameters& DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual void DoGetFaceTargetSource(NiPoint3&, NiPoint3&) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float&) const = 0;
    virtual void DoGetMaxAngles(NiPoint3&) const = 0;
    virtual void DoGetLookingLocation(NiPoint3&) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;
};

// src: PDB 1.10.155 (base, the constructor, virtual slots 33 to 38 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x10, gaps named by their offset)
class ActorState : public IMovementState
{
protected:
    ActorState();

public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE) = 0;
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;
    virtual bool SetInIronSightsImpl(bool) = 0;
    virtual void SetReloadingImpl(bool);
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
    virtual bool DoGetSprinting() const;

    static const unsigned int uiAttackStateBits;
    static const unsigned int uiGunStateBits;

    unsigned char unknown008[0x8];
};


// src: PDB 1.10.155 (the destructor, virtual slots 1 to 6 (overload groups in descending slot order), the size, 0x8)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 7 to 73 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x20, gaps named by their offset)
class TESForm : public BaseFormComponent
{
public:
    struct AllFormsByEditorID;
    struct InitItemFunctor;

    TESForm(const TESForm&);
    TESForm();
    TESForm& operator=(const TESForm&);

    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static TESForm::InitItemFunctor InitItemFunc;
    static bool bFormIDsBashed;
    static BSReadWriteLock AllFormsMapLock;
    static BSTHashMap<unsigned int, TESForm*, BSTDefaultScatterTable>* pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID* pAllFormsByEditorID;
    static unsigned int iTotalFormCount;
    static const unsigned int uiTypeID;
    static void* pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;

    unsigned char unknown008[0x18];
};


// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), parameter names, static members, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

    virtual ~TESObjectREFR();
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
protected:
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
public:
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
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
    virtual bool HasKeywordHelper(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;

    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspOut) const;
    void ReenableInputForPlayer();

    unsigned char unknown0b8[0x48];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    unsigned char unknown108[0x8];
};


// src: PDB 1.10.155 (bases, the destructor, the constructors, virtual slots 198 to 306 (overload groups in descending slot order), parameter names, static members, the size, 0x490, gaps named by their offset)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);
    Actor(bool abAddToProcessList);

    SEX GetSex() const;
    void SetChaseBip(bool abTF);
    void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
    virtual ~Actor();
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
    virtual bool HasPerkEntries(unsigned char acEntryPoint) const;
    virtual void ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor& arVisitor) const;
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual bool IsPowerAttackCoolingDown() const;
    virtual void HandleHealthDamage(Actor* apAttacker, float afDamage);
    virtual bool QSpeakingDone() const;
    virtual void SetSpeakingDone(bool abDone);
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    virtual void CreateMovementController();
    virtual bool ShouldPivotToFaceCamera() const;
    virtual BGSKeyword* GetSpeakingAnimArchType();
protected:
    virtual void KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant);
    virtual void DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
public:
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason);
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QLastRiddenMount() const;
    virtual bool CalculateCachedOwnerIsUndead() const;
    virtual bool CalculateCachedOwnerIsNPC() const;
    virtual bool SetSneaking(bool abSneaking);
    virtual void ResetHavokPhysics();
    virtual bool ShouldDoCharacterUpdate() const;
    virtual bool GetAnimationCanBeInterpolated() const;
    virtual const BSFixedString& GetResponseString() const;
protected:
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);
public:
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings(bhkCharacterController* apCharController);
    virtual bool ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData& arData, float afDelta, ActorMotionFeedbackOutput& arRetData);
    virtual bool UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput& arData);
protected:
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
public:
    virtual void WornArmorChanged(const BGSObjectInstance& arObject);
protected:
    virtual void ProcessTracking(float afDelta, NiAVObject* ap3d);
    virtual void CreateActorMover();
    virtual void DestroyActorMover();
public:
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision&, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspOtherActor) const;
protected:
    virtual float CheckClampDamageModifier(const ActorValueInfo& arInfo, float afDelta);
public:
    virtual void ValidateNewPath(const MovementMessageNewPath&);

    static bool bAllPointsVisible;
    static const unsigned int uiTypeID;

    unsigned char unknown2d0[0x30];
    AIProcess* pCurrentProcess;  // 300
    unsigned char unknown308[0x134];
    unsigned int uiFlags;  // 43c
    unsigned char unknown440[0x50];
};



// src: PC_PDB_2019 0x140e749c0 (SetSitSleepState), 0x140e46050 (SetCurrentProcessIdle), 0x140e72c50
// (ClearRunOncePackage), 0x140e6fbc0 (ClearFurniture); src: PDB 1.10.155 (class, the size, 0xE8)
class AIProcess
{
public:
    // AIProcess::GetOccupiedFurniture (PDB name; no shared-map name at this address)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e753a0() const;
    // AIProcess::GetOccupiedFurnitureMarkerID (PDB name; no shared-map name at this address)
    unsigned int FUN_140e75330() const;
    void ClearRunOncePackage(Actor&);
    void SetSitSleepState(Actor*, SIT_SLEEP_STATE);
    void SetCurrentProcessIdle(TESIdleForm*);
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);

    unsigned char unknown000[0xe8];
};

// src: PC_PDB_2019 0x1403152e0 (IsFirstOnly); src: PDB 1.10.155 (class, the static member)
class TESFurniture
{
public:
    static bool IsFirstOnly(const TESObjectREFR&);
};

// src: PC_PDB_2019 0x14019b7b0 (GetNearestUnobstructedFurnitureExitPosition)
namespace InteractionUtils
{
    bool GetNearestUnobstructedFurnitureExitPosition(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex,
                                                     bool abForPlayer, TESObjectREFR& arInteractionRef, unsigned int aiOccupiedFurnitureMarkerIndex,
                                                     NiPoint3& arPositionOUT);
}

// src: PC_PDB_2019 0x140f925f0 (InitializeActorInstant)
namespace BGSAnimationSystemUtils
{
    bool InitializeActorInstant(Actor& arActor, bool abUpdate3d);
}

// PowerArmor::GetFurnitureKeyword (PDB name; no shared-map name at this address)
namespace PowerArmor
{
    BGSKeyword* FUN_1401e29d0();
}

// AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState (PDB name; no shared-map name at this address)
namespace AnimationSystemUtils
{
    BGSAction* FUN_140802c30();
}

// src: PC_PDB_2019 0x1412c0e20 (ShowCraftingMenu)
namespace UIUtils
{
    void ShowCraftingMenu(TESObjectREFR* apRef);
}

// src: PC_PDB_2019 0x1412b02c0 (OnExitFurniture)
class SitWaitMenu
{
public:
    static void OnExitFurniture();
};

class TESCameraState;

// src: PC_PDB_2019 0x14082e930 (SetState); src: PDB 1.10.155 (class, the member)
class TESCamera
{
public:
    friend class Actor;

protected:
    void SetState(TESCameraState*);
};

// src: PC_PDB_2019 0x14124e930 (PopState), 0x14124b320 (StopFurnitureMode); src: PDB 1.10.155 (class, the members)
class PlayerCamera : public TESCamera
{
private:
    TESCameraState* PopState();
    friend class Actor;

public:
    void StopFurnitureMode(bool);
};

// src: PC_PDB_2019 0x140eb32b0 (GetAIControlledFromPosition), 0x140eb32c0 (SetAIControlledFromPosition),
// 0x140eb3220 (GetAIControlledToPosition), 0x140eb3240 (SetAIControlledToPosition), 0x140eb1dc0 (SetAIControlledPackage);
// src: PDB 1.10.155 (base, the members)
class PlayerCharacter : public Actor
{
public:
    bool GetAIControlledFromPosition();
    void SetAIControlledFromPosition(bool);
    bool GetAIControlledToPosition();
    void SetAIControlledToPosition(bool);
    void SetAIControlledPackage(bool);
};

// a .data global with no name in the shared map: the player camera singleton's instance pointer, read at its use
// through its placeholder (the singleton base's pinstanceS, PDB name in this comment), where the code calls QInstance
extern PlayerCamera* DAT_1458ceb28;

// a .data global with no name in the shared map: pPlayer (PDB name in this comment)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// a .data global with no name in the shared map: TESObjectREFR::pPlayerRefr (PDB name in this comment)
extern TESObjectREFR* DAT_1459d6fd0;

// src: PDB 1.10.155 (class BGSKeyword, base, the size, 0x28)
class BGSKeyword : public TESForm
{
public:
    unsigned char unknown020[0x8];
};

// src: PDB 1.10.155 (class BGSAction, base, member uiIndex, the size, 0x30)
class BGSAction : public BGSKeyword
{
public:
    unsigned int uiIndex;  // 28
    unsigned char unknown02c[0x4];
};

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT, the one enumerator used)
enum DEFAULT_OBJECT
{
    DO_ACTION_INTERACTION_EXIT_QUICK = 0x8d
};

// src: PDB 1.10.155 (class, base TESForm, members, QDefaultObject)
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }

    TESForm* pObjectArray[394];  // 20
};

// src: PC_PDB_2019 0x14016a990 (the constructor), 0x14016a880 (the destructor); src: PDB 1.10.155 (class, the nested
// enum and struct, members, virtual slots 0 to 3)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };

    struct Data
    {
        Data(int aiData) : iData(aiData) {}
        Data(unsigned int auiData) : uiData(auiData) {}
        Data(float afData) : fData(afData) {}
        Data(bool abData) : iData(abData ? 1 : 0) {}

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;

    NiPointer<TESObjectREFR> spRef;         // 08
    NiPointer<TESObjectREFR> spTargetRef;   // 10
    BGSAction* pAction;                     // 18
    ACTIONPRIORITY ePriority;               // 20
    Data ActionData;                        // 24
};

// src: PDB 1.10.155 (class, members)
class ActionOutput
{
public:
    ActionOutput()
    {
        iResult = 0;
        pSequence = 0;
        pAnimObjIdle = 0;
        uiSequenceIndex = 0;
    }

    BSFixedString AnimEvent;              // 00
    BSFixedString TargetAnimEvent;        // 08
    int iResult;                          // 10
    unsigned char unknown014[0x4];
    TESIdleForm* pSequence;               // 18
    const TESIdleForm* pAnimObjIdle;      // 20
    unsigned int uiSequenceIndex;         // 28
    unsigned char unknown02c[0x4];
};

// src: PDB 1.10.155 (class, bases, members, virtual slots 0 to 5)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData);
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    unsigned int uiFlags;  // 58
};

BGSActionData::BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData)
    : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData)
{
    uiFlags = 0;
}

// src: PDB 1.10.155 (class, base, virtual slots 0 to 5, the constructor, DoIt)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();
};



// src: PC_PDB_2019 0x140e0eaa0 (function name, parameters and locals)
void Actor::StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d)
{
    uiFlags |= 0x100;
    if (!pCurrentProcess) return;

    ExtraDataList* pExtraList = spExtraList;  // Q14: read again after the lock call, kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1278 B without it
    bool bHasInteraction = false;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(pExtraList->ExtraRWLock);
        bHasInteraction = pExtraList->ExtraData.HasExtra(EXTRA_ACTOR_INTERACTION);
    }
    if (bHasInteraction)
    {
        INTERACTION_EXIT eExit = INTERACTION_EXIT_QUICK;
        if (abInstant) eExit = INTERACTION_EXIT_INSTANT;
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spinteraction;
        if (GetInteraction(spinteraction))
            RefrInteraction::EndInteraction(spinteraction, eExit);
        return;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > htarget = pCurrentProcess->FUN_140e753a0();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(htarget);
    if (sptarget)
    {
        if (abInstant && abMoveActor)
        {
            unsigned int uiMarkerIndex = pCurrentProcess ? pCurrentProcess->FUN_140e75330() : 0xffffffff;
            if (GetVisualsRace())
            {
                bool bForPlayer = this == DAT_1459d6fd0;
                SEX eSex = GetSex();
                NiPoint3 exitPosition;
                if (InteractionUtils::GetNearestUnobstructedFurnitureExitPosition(*this, *GetVisualsRace(), eSex, bForPlayer, *sptarget, uiMarkerIndex, exitPosition))
                    SetPosition(exitPosition, true);
            }
        }

        SIT_SLEEP_STATE eSitSleepState = GetSitSleepState();
        if (abInstant || (eSitSleepState != SIT_SLEEP_NORMAL && eSitSleepState != SIT_SLEEP_WANT_TO_STAND && eSitSleepState != SIT_SLEEP_WANT_TO_WAKE))
        {
            if (this == DAT_1459d6fd0)
            {
                sptarget->ReenableInputForPlayer();
                if (TESFurniture::IsFirstOnly(*sptarget))
                {
                    PlayerCamera* pCamera = DAT_1458ceb28;  // Q14: the camera is read again after the pop, kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1272 B without it
                    TESCameraState* pState = pCamera->PopState();
                    pCamera->SetState(pState);
                }
                DAT_1458ceb28->StopFurnitureMode(false);
                if (DAT_145aa4388->GetAIControlledFromPosition())
                {
                    DAT_145aa4388->SetAIControlledFromPosition(false);
                    pCurrentProcess->ClearRunOncePackage(*this);
                }
                else if (DAT_145aa4388->GetAIControlledToPosition())
                {
                    pCurrentProcess->ClearRunOncePackage(*this);
                    DAT_145aa4388->SetAIControlledToPosition(false);
                }
                DAT_145aa4388->SetAIControlledPackage(false);
                UIUtils::ShowCraftingMenu(0);
            }

            if (sptarget->HasKeyword(PowerArmor::FUN_1401e29d0(), 0) && spExtraList->GetPowerArmorState() != 2)
                spExtraList->RemoveExtra(EXTRA_POWER_ARMOR);

            if (abInstant)
            {
                pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL);
                pCurrentProcess->SetCurrentProcessIdle(0);
                BGSAnimationSystemUtils::InitializeActorInstant(*this, abUpdate3d);
                SetChaseBip(false);
            }
            else
            {
                switch (eSitSleepState)
                {
                case SIT_SLEEP_WANT_TO_SIT:
                case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
                case SIT_SLEEP_IS_SITTING:
                case SIT_SLEEP_WANT_TO_STAND:
                    eSitSleepState = SIT_SLEEP_WANT_TO_STAND;
                    break;
                case SIT_SLEEP_WANT_TO_SLEEP:
                case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
                case SIT_SLEEP_IS_SLEEPING:
                case SIT_SLEEP_WANT_TO_WAKE:
                    eSitSleepState = SIT_SLEEP_WANT_TO_WAKE;
                    break;
                }
                pCurrentProcess->SetSitSleepState(this, eSitSleepState);
                BGSAction* pExitAction = static_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().QDefaultObject(DO_ACTION_INTERACTION_EXIT_QUICK));  // Q14: kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1271 B without it, not exact (the construction's region differs)
                TESActionData actionData(ActionInput::AP_TRY, this, pExitAction, sptarget, 0.0f);
                if (!actionData.DoIt())
                {
                    pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL);
                    BGSAction* pInitAction = AnimationSystemUtils::FUN_140802c30();  // Q14: kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1271 B without it, not exact (the construction's region differs)
                    TESActionData initializeActionData(ActionInput::AP_TRY, this, pInitAction, sptarget, 0.0f);
                    initializeActionData.DoIt();
                }
            }
        }

        if (this == DAT_1459d6fd0 && eSitSleepState != SIT_SLEEP_NORMAL)
            SitWaitMenu::OnExitFurniture();
        if (abInstant || eSitSleepState == SIT_SLEEP_NORMAL)
            pCurrentProcess->ClearFurniture(*this, SIT_SLEEP_COUNT);
    }
    else
    {
        pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL);
    }
}
}   // namespace f4m_140e0eaa0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
