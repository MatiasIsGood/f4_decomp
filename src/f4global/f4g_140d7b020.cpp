#define NIPOINT3_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
// src: PC_PDB_2019 0x140e2a2a0. The shared layout lacks the by-value handle copy constructor.
template<class T> class BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() : BSUntypedPointerHandle<21, 5>() {}
    BSPointerHandle(const BSPointerHandle& h) : BSUntypedPointerHandle<21, 5>(h) {}
};
// src: PC_PDB_2019 and the shared Actor layout, with the target member declared.
#include "f4_common.h"
#include "NiPoint3.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "Modifiers.h"
#include "TESObjectREFR.h"

class AIProcess;
struct ActorCPMEvent;
class ActorMagicCaster;
class ActorMover;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class TESForm;
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template<class T0, class T1> class BSPointerHandle;
template<class T0> class BSTEventSink;
template<class T0> class BSTEventSource;
template<class T0, int V1> class BSTSmallArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<int V0, int V1> class BSUntypedPointerHandle;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    float GetEyeLevel() const;              // 0x140d896e0
    bool UseScreenSpaceMovement() const;    // 0x140db0240
    __declspec(align(4)) unsigned char m_uFlags[0x4];   // 0x2d0: NiTFlags<unsigned int,Actor> (bytes: its template argument names a nested type of this class, a definition cycle)
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    ActorMover* pActorMover;   // 0x308
    BGSKeyword* pSpeakingAnimArchType;   // 0x310
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
    TESPackage* pInitialPackage;   // 0x320
    CombatController* pCombatController;   // 0x328
    TESFaction* pVendorFaction;   // 0x330
    ActorValueStorage AVStorage;   // 0x338
    BGSDialogueBranch* pExclusiveBranch;   // 0x370
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 0x378
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;   // 0x37c
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;   // 0x380
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;   // 0x384
    float fCheckMyDeadBodyTimer;   // 0x388
    float fVoiceTimer;   // 0x38c
    float fVoiceLengthTotal;   // 0x390
    float fUnderWaterTimer;   // 0x394
    int iThiefCrimeStamp;   // 0x398
    int iActionValue;   // 0x39c
    float fTimeronAction;   // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer;   // 0x3a4
    unsigned int iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;   // 0x3ac
    BSTSmallArray<SpellItem *,1> AddedSpellsA;   // 0x3b0
    ActorMagicCaster* pMagicCastersA[4];   // 0x3c8
    MagicItem* pSelectedSpell[4];   // 0x3e8
    CastPowerItem* pCastPowerItems;   // 0x408
    TESForm* pSelectedPower;   // 0x410
    TESRace* pRace;   // 0x418
    Perks* pPerks;   // 0x420
    BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> spBiped;   // 0x428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;   // 0x430
    BSReadWriteLock PerkArrayLock;   // 0x434
    unsigned int uiFlags;   // 0x43c
    unsigned int uiMoreFlags;   // 0x440
    Modifiers HealthModifiers;   // 0x444
    Modifiers ActionPointsModifiers;   // 0x450
    Modifiers StaminaModifiers;   // 0x45c
    Modifiers RadsModifiers;   // 0x468
    float fLastUpdate;   // 0x474
    unsigned int iLastSeenTime;   // 0x478
    float fArmorRating;   // 0x47c
    float fArmorBaseFactorSum;   // 0x480
    unsigned int nVisFlags : 4;   // 0x484
    bool bRaceSwitchPending : 1;   // 0x488
    char cSoundCallBackSet;   // 0x489
    bool bTrespassing;   // 0x48a
    unsigned char pad_048b[0x5];
public:
    virtual void Update(float afDelta);
};
#include "AIProcess.h"
#include "ActorPackage.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "ENUM_FORM_ID.h"
#include "NiMatrix3.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

class ActorValueInfo;
class BGSAction;
class BGSInventoryList;
class BGSScene;
class BSAudioManager;
class NiNode;
class SpellItem;
class TESActionData;
class TESIdleForm;
class TESObjectCELL;
class TESPackage;
class TESProgress;
class TESRace;
class TESWaterForm;
class HandleManager;
class TBO_InstanceData;
class ExtraDataList;
class BSISoundDescriptor;


class NiAVObject;
class PlayerCharacter;
class SpellItem;

extern "C"
{
extern const __m128 DAT_142c5af30;   // (-1, 1, 1, 1)
extern const __m128 DAT_142c5aed0;   // (0, 0, 1, 0)
extern const __m128 DAT_142c49190;   // the sign bit of each lane
}
extern const float DAT_142d411dc;    // 900.0f


namespace DirectX
{
    void XMScalarSinCos(float* apSin, float* apCos, float afAngle);
}

extern "C" void FUN_1424891c0(BSPathingLocation* apLocation);        // BSPathingLocation::~BSPathingLocation

// The virtual table of an object (the shared headers give the data layout only).
template <class T>
inline void** GetVtable(T* apObject)
{
    return *reinterpret_cast<void***>(apObject);
}

#include "NiPointer.h"

template<class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern HandleManager::Entry DAT_1438cd030[];

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (const handle); proven body, kept copy 0x140023870
// @f4-second-body 0x140023870
bool FUN_140023870(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<Actor>& result)
{
    const unsigned int bits = handle.iBits;
    if (bits) {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int age = bits & 0x3e00000;
        const HandleManager::Entry& entry = DAT_1438cd030[index];
        BSHandleRefObject* object = entry.spPointer;
        result = static_cast<Actor*>(object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
            || (result->m_uiRefCount >> 11) != index)
            result = nullptr;
    } else {
        result = nullptr;
    }
    return result != nullptr;
}

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer (non-const handle: clears a stale one);
// proven body, kept copy 0x14000ab60
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        HandleManager::Entry& entry = DAT_1438cd030[index];
        BSHandleRefObject* object = entry.spPointer;
        result = static_cast<TESObjectREFR*>(object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}

// A pointer that drops its intrusive reference when it goes out of scope.
template <class T>
class RefPointer
{
public:
    RefPointer() : pObject(0) {}
    ~RefPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSDefaultObjectManager: its objects from 0x20)
class BGSDefaultObjectManager
{
public:
    enum
    {
        ACTION_INSTANT_INITIALIZE_TO_BASE_STATE_SLOT = 68,
        ACTION_SNEAK_SLOT = 48,
    };

    char cForm[0x20];
    BGSAction* pObjectArray[69];
};

// src: PC_PDB_2019 (ActionInput, 0x28 bytes)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_IMPERATIVE = 0,
        ACTIONPRIORITY_REQUEST = 1,
        ACTIONPRIORITY_TRY = 2,
    };

    struct Data
    {
        Data() {}
        Data(float afData) : fData(afData) {}

        union
        {
            unsigned int uiData;
            float fData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;          // 0x08
    NiPointer<TESObjectREFR> spTargetRef;    // 0x10
    BGSAction* pAction;           // 0x18
    ACTIONPRIORITY ePriority;     // 0x20
    Data ActionData;              // 0x24
};

// BSFixedString's constructor and destructor are out of line in the game (the shared header gives the layout only).
extern "C" void FUN_141b41ca0(BSFixedString* apString);              // BSFixedString::BSFixedString
extern "C" void FUN_141b41e60(BSFixedString* apString);              // BSFixedString::~BSFixedString

// A string whose lifetime the game's out-of-line BSFixedString constructor and destructor manage.
struct FixedString
{
    FixedString() { FUN_141b41ca0(&value); }
    ~FixedString() { FUN_141b41e60(&value); }

    BSFixedString value;
};

// src: PC_PDB_2019 (ActionOutput, 0x30 bytes)
class ActionOutput
{
public:
    FixedString AnimEvent;           // 0x00
    FixedString TargetAnimEvent;     // 0x08
    int iResult;                     // 0x10
    TESIdleForm* pSequence;          // 0x18
    TESIdleForm* pAnimObjIdle;       // 0x20
    unsigned int uiSequenceIndex;    // 0x28

    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};

// src: PC_PDB_2019 (BGSActionData, 0x60 bytes)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual bool DoIt();

    unsigned int uiFlags;   // 0x58
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }
    virtual bool DoIt();
};

// src: ActionInput constructor and destructor confirm both owning references.
static_assert(sizeof(ActionInput) == 0x28, "ActionInput");
static_assert(sizeof(ActionOutput) == 0x30, "ActionOutput");
static_assert(sizeof(TESActionData) == 0x60, "TESActionData");

// src: PC_PDB_2019 (BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PC_PDB_2019 (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PC_PDB_2019 (BGSSoundDescriptorForm: a form and a sound descriptor at 0x20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
};

// src: PC_PDB_2019 (CFilter: a collision filter word, its system group in the high half)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    CFilter(const CFilter& arOther) : uiFilter(arOther.uiFilter) {}

    unsigned int GetSystemGroup() const { return usSystemGroup; }

    union
    {
        unsigned int uiFilter;
        struct
        {
            unsigned short usLayerAndFlags;
            unsigned short usSystemGroup;
        };
    };
};

// src: PC_PDB_2019 (hknpCharacterState, hknpCharacterContext)
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_SWIMMING = 5,
        HK_CHARACTER_USER_STATE_0 = 6,
    };
};

class hknpCharacterContext
{
public:
    char cContext[0x60];
};

// src: PC_PDB_2019 (bhkCharacterController: the fields this update uses)
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30(); virtual void unresolved_vfunc_31(); virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35(); virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37(); virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39(); virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41(); virtual void unresolved_vfunc_42(); virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45(); virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50();
    virtual void GetPositionImpl(NiPoint3A& arPosition, bool abApplyCenterOffset) const;   // slot 51 (+0x198)

    CFilter FUN_141d80640() const;   // bhkNPCollisionObject::GetCollisionFilterInfo


    // Keeps collisions with one collision group sticky; a new group restarts the count.
    void SetStickyCollisionGroup(unsigned int auiGroup)
    {
        bStickyCollisions = true;
        if (auiGroup != uiStickyCollisionGroup)
            iNumCollisions = 0;
        uiStickyCollisionGroup = auiGroup;
    }
    void ClearStickyCollisions()
    {
        bStickyCollisions = false;
        iNumCollisions = 0;
        uiStickyCollisionGroup = 0;
    }

    char cBody[0x168 - 0x8];
    float fVerticalVelocity;                 // 0x168
    char cBody2[0x1a8 - 0x16c];
    float fCenterOffset;                     // 0x1a8
    char cBody3[0x2a0 - 0x1ac];
    hknpCharacterContext Context;            // 0x2a0
    unsigned int uiFlags;                    // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState;   // 0x304
    float fVelocityTime;                     // 0x308
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;                      // 0x320
    float fJumpHeight;
    float fFallStartHeight;                  // 0x328
    float fFallTime;                         // 0x32c
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;                            // 0x340
    float fSwimFloatHeight;                  // 0x344
    char cBody4[0x434 - 0x348];
    unsigned int iNumCollisions;             // 0x434
    unsigned int uiStickyCollisionGroup;     // 0x438
    bool bAllSurfacesStopped;                // 0x43c
    bool bStickyCollisions;                  // 0x43d
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 24 bytes)
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int uiTraversalFlags;
    unsigned char ucFlags;       // 0x14
    unsigned char ucCoverFlags;
};

// src: PC_PDB_2019 (BSNavmesh: reference counted, its triangles at 0x28)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    const BSNavmeshTriangle* GetTriangle(unsigned short ausIndex) const { return ausIndex < uiTriangleCount ? &pTriangles[ausIndex] : 0; }

    char cVertices[0x18];
    BSNavmeshTriangle* pTriangles;   // 0x28: the triangle array (data, capacity, count)
    unsigned __int64 uiTriangleCapacity;
    unsigned int uiTriangleCount;    // 0x38
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
};

// src: PC_PDB_2019 (TBO_InstanceData: its reference count at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    RefPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESWaterForm: its contact spell at 0x1c8)
class TESWaterForm : public TESForm
{
public:
    char cWater[0x1c8 - 0x20];
    SpellItem* pContactSpell;
};

// src: PC_PDB_2019 (TESObjectCELL: its state at 0x44)
class TESObjectCELL
{
public:
    enum CELL_STATE
    {
        CELL_STATE_ATTACHED = 8,
    };

    char cForm[0x44];
    unsigned char cCellState;
};

// src: PC_PDB_2019 (TES)
class TES
{
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    char cHandles[0x10];
    TESWaterForm* pCurrentWaterType;   // 0x10
    float fRelevantWaterHeight;        // 0x18
};

// src: PC_PDB_2019 (NiAVObject: its world bound radius at 0xbc)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3();
    virtual NiNode* IsNode();   // slot 4 (+0x20)

    char cObject[0xbc - 0x8];
    float fWorldBoundRadius;
};

// src: PC_PDB_2019 (TESRace: the biped slot of its weapon at 0x1c0)
class TESRace
{
public:
    char cRace[0x1c0];
    int eWeaponBipedObject;
};

enum ACTOR_ACTION_TYPE
{
    ACTOR_ACTION_NONE = 0,
    ACTOR_ACTION_UPDATE = 1,
};

// src: PC_PDB_2019 (BGSScene)
class BGSScene
{
public:
    void EvaluateOutsideActorAction(const TESObjectREFR* apActor, ACTOR_ACTION_TYPE aeAction, bool abValue);
};

enum BIPED_OBJECT {};
enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_LEAVE_WATER_BREATH = 0x70,
};
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_HIGH = 7,
};
enum ACTOR_SOUND_HANDLE
{
    ACTOR_SOUND_HANDLE_VOICE = 0,
};
enum RESET_3D_FLAGS
{
    RESET_3D_MODEL = 1,
};
enum ArchetypePendingChangeType : char
{
    ARCHETYPE_CHANGE_NONE = 0,
    ARCHETYPE_CHANGE_ARCHETYPE = 1,
    ARCHETYPE_CHANGE_FLAVOR = 2,
};
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_SLEEPING = 7,
};

// The lambdas this update hands to the equipped-item walks.
struct EnterWaterItemLambda
{
    Actor* pActor;
};
struct LeaveWaterItemLambda
{
    Actor* pActor;
};
struct EquippedWeaponResult
{
    bool bFound;
};
struct EquippedWeaponLambda
{
    EquippedWeaponResult* pResult;
};
struct EquippedWeaponItemLambda
{
    EquippedWeaponLambda* pLambda;
};

// src: PC_PDB_2019 (VATS: its mode at 0x40, its target at 0x90)
class VATS
{
public:
    float FUN_140fe3da0(const TESObjectREFR* apRef) const;   // VATS::GetUpdateMult

    char cVATS[0x40];
    int eMode;
    char cVATS2[0x90 - 0x44];
    Actor* spVATSTarget;
};

// src: PC_PDB_2019 (UI: the count of menus that pause the game at 0x1e0)
class UI
{
public:
    bool IsMenuMode() const { return uiMenuMode > 0; }

    char cUI[0x1e0];
    unsigned int uiMenuMode;
};

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    bool IsInFurnitureMode() const;
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    float GetTimeScale() const;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueActorTriggerPain(Actor* apActor, bool abValue, bool abForce);
};

// src: PC_PDB_2019 (BGSSynchronizedAnimationManager)
class BGSSynchronizedAnimationManager
{
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReference) const;
};

class BSTempEffectParticle
{
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apModel, const NiMatrix3& arRotation,
                                       const NiPoint3& arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);
};

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActor(Actor& arActor, TESActionData& arActionData, bool abForce);
}
namespace BGSWaterCollisionManager
{
    void PlaySplashEffects(float afSize, const NiPoint3& arPosition);
}
namespace BSRandom
{
    float FloatTwoPi();
}
namespace GamePlayFormulas
{
    float SwimBreathDamage(int aiHealth);
    float SwimBreathTime(TESObjectREFR& arRef);
}
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}
namespace TESObjectREFR_Events
{
    void SendOnPlayerSwimming();
}

extern "C"
{
// The shared classes' members this update calls, by their addresses.
bool FUN_1400243e0(Actor* apActor);                                  // Actor::IsSneaking
bool FUN_140d89f00(Actor* apActor);                                  // Actor::IsMovementAnimationDriven
bool FUN_140dff2b0(Actor* apActor);                                  // Actor::IsInActiveCombat
bool FUN_140e00c30(Actor* apActor);                                  // Actor::IsMidMeleeAttack
bool FUN_140e0fe20(Actor* apActor);                                  // Actor::IsPassengerOnMount
bool FUN_140d71850(Actor* apActor);                                  // Actor::BreathesUnderwater
bool FUN_140d71890(Actor* apActor);                                  // Actor::BreathesAboveWater
bool FUN_140d719a0(Actor* apActor);                                  // Actor::SwimsOnly
bool FUN_140d72a90(Actor* apActor);                                  // Actor::IsSurfacing
bool FUN_140d8a160(Actor* apActor);                                  // Actor::ShouldBeRagdolled
bool FUN_140db80d0(Actor* apActor, bool abSwimming);                 // Actor::SetSwimming
bool FUN_140e10890(Actor* apActor, SpellItem* apSpell);              // Actor::AddSpell
bool FUN_140e10a60(Actor* apActor, SpellItem* apSpell);              // Actor::RemoveSpell
void FUN_140d972a0(Actor* apActor);                                  // Actor::SetTrespassing
void FUN_140d80b30(Actor* apActor);                                  // Actor::InitiateSurfacePackage
void FUN_140d94090(Actor* apActor, DIALOGUE_SUBTYPE aeSubtype, bool abForce);   // Actor::HeavyBreath
void FUN_140daeec0(Actor* apActor);                                  // Actor::ClearPath
void FUN_140d73ea0(Actor* apActor);                                  // Actor::UpdateCombatData
void FUN_140d744b0(Actor* apActor);                                  // Actor::UpdateWeaponState
void FUN_140dc2c40(Actor* apActor);                                  // Actor::UpdateSprinting
void FUN_140dc4c10(Actor* apActor, bool abQueued);                   // Actor::PollItemEquip
void FUN_140d79eb0(Actor* apActor, float afDamage, Actor* apAttacker);   // Actor::DoDamage
void FUN_140153b50(TESForm* apForm, bool abDeath);                   // TESForm::SetHavokDeath
float FUN_140d97b30(Actor* apActor);                                 // Actor::GetWalkSpeed
float FUN_140d86f30(Actor* apActor, const NiPoint3* apPoint, TESObjectCELL* apCell,
                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apWaterRef);     // Actor::IsPointDeepUnderWater
bool FUN_140e23070(ActorState* apState, unsigned short ausBits);      // ActorState::DoGetMoveModeBits
float FUN_140410b80(TESObjectREFR* apRefr);                          // TESObjectREFR::GetRelevantWaterHeight
bool FUN_140023f90(TESObjectREFR* apRefr);                           // TESObjectREFR::HasInteraction
bool FUN_1424898f0(BSPathingLocation* apLocation, BSNavmesh** apNavMesh, unsigned short* apusTriangle);   // BSPathingLocation::GetNavMeshAndTriangle

// AIProcess
void FUN_140e78120(AIProcess* apProcess, bool abValue);              // AIProcess::SetIsSummonedCreature
void FUN_140e78580(AIProcess* apProcess);                            // AIProcess::TryReserveProjectileClones
void FUN_140e78710(AIProcess* apProcess, Actor* apActor, float afDelta);   // AIProcess::UpdateDeferredHideDismemberedLimbs
void FUN_140e78bf0(AIProcess* apProcess, Actor* apActor);            // AIProcess::OpenEyes
void FUN_140e78c30(AIProcess* apProcess, Actor* apActor);            // AIProcess::CloseEyes
void FUN_140e74920(AIProcess* apProcess, RESET_3D_FLAGS aeFlags);              // AIProcess::Set3DUpdateFlag
void FUN_140e49790(AIProcess* apProcess, Actor* apActor);            // AIProcess::UpdateGunState
void FUN_140e3b2b0(AIProcess* apProcess, float afTimer);             // AIProcess::SetBreathTimer
void FUN_140e3ce90(AIProcess* apProcess, float afTimer);             // AIProcess::SetGreetingTimer
void FUN_140e785f0(AIProcess* apProcess, const ArchetypePendingChangeType& aeType);   // AIProcess::SetArchetypeChangeType
void FUN_140e38ca0(AIProcess* apProcess, Actor* apActor);            // AIProcess::ClearUnusedDefaultAnimationSet
void FUN_140dd7450(AIProcess* apProcess, unsigned char aucFormType, EnterWaterItemLambda& arFunctor);   // AIProcess::ForEachEquippedItem
void FUN_140dd7530(AIProcess* apProcess, unsigned char aucFormType, LeaveWaterItemLambda& arFunctor);   // AIProcess::ForEachEquippedItem
void FUN_140dd7620(AIProcess* apProcess, unsigned char aucFormType, EquippedWeaponItemLambda& arFunctor);   // AIProcess::ForEachEquippedItem
float FUN_140e3b2d0(AIProcess* apProcess);                           // AIProcess::GetBreathTimer
float FUN_140e3ce70(AIProcess* apProcess);                           // AIProcess::GetGreetingTimer
bool FUN_140e38ff0(AIProcess* apProcess);                            // AIProcess::IsItemEquipQueued
bool FUN_140e729d0(AIProcess* apProcess);                            // whether the default animation set waits for its subgraphs
bool FUN_140e785d0(AIProcess* apProcess);                            // AIProcess::GetArchetypeChangeType
bool FUN_140e78da0(AIProcess* apProcess, Actor* apActor);            // AIProcess::DidFaceChangeLastUpdate
bool FUN_140e386a0(AIProcess* apProcess, const Actor* apActor, IO_TASK_PRIORITY aePriority);   // AIProcess::AreInitialSubGraphsLoaded
bool FUN_140e38b20(AIProcess* apProcess, const Actor* apActor);      // AIProcess::IsDefaultSubgraphFinishedLoading
bhkCharacterController* FUN_140e72d50(AIProcess* apProcess);         // AIProcess::GetCharController
ActorPackage* FUN_140e72d30(AIProcess* apProcess);                   // AIProcess::GetActorPackageThatIsRunning
TESPackage* FUN_140e2a710(AIProcess* apProcess);                     // AIProcess::GetPackageThatIsRunning
BSSoundHandle* FUN_140e3cb10(AIProcess* apProcess, ACTOR_SOUND_HANDLE aeHandle);   // AIProcess::GetSoundHandle


// These three return class types, so they keep C++ linkage.

// The rest of the game's entry points this update calls.
void FUN_14008b4a0(ExtraDataList* apExtra, BSSoundHandle* apHandle);   // ExtraDataList::GetSound
void FUN_140087510(ExtraDataList* apExtra, const BSSoundHandle* apHandle);   // ExtraDataList::SetSound
void FUN_140d5bd90(TaskQueueInterface* apQueue, Actor* apActor, bool abValue, bool abForce);   // TaskQueueInterface::QueueActorTriggerPain
void FUN_140438aa0();                                                // TESObjectREFR_Events::SendOnPlayerSwimming
void FUN_140eb5da0(PlayerCharacter* apPlayer, Actor* apActor);       // PlayerCharacter::SetActorDoingPlayerCommand
bool FUN_141ac81f0(const BSSoundHandle* apHandle);                   // BSSoundHandle::GetSoundType
BSAudioManager* FUN_141ac9a70();                                     // BSAudioManager::QPlatformInstance
BGSSoundDescriptorForm* FUN_14082f700(const char* apEditorID);        // BGSAudio::GetSoundDescriptor
ActorValue* FUN_14006b1f0();                                         // BSTSingletonImplicit<ActorValue>::QInstance
BGSDefaultObjectManager* FUN_14006b2a0();                            // BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance
void FUN_1403b4d90(TESObjectCELL* apCell, const NiPoint3* apPosition, float* apfHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apWaterRef);   // TESObjectCELL::GetWaterHeight
TESWaterForm* FUN_1403b53d0(TESObjectCELL* apCell);                  // TESObjectCELL::GetWaterType
float FUN_1400fae30(TES* apTES, const NiPoint3* apPosition);         // TES::GetWaterHeight
void FUN_140768570(Pathing* apPathing, BSPathingLocation* apLocation, const Actor* apActor);   // Pathing::MakePathingLocation
float FUN_142936d92(float afValue, float afPower);                   // powf
BGSAction* FUN_140802c30();                                          // for the base state
BGSAction* FUN_140802cb0();                                          // for a flavour change
BGSAction* FUN_140802cd0();                                          // for an archetype change
void FUN_1407d6760(float afSize, const NiPoint3* apPosition);        // BGSWaterCollisionManager::PlaySplashEffects
BSTempEffectParticle* FUN_140734770(TESObjectCELL* apCell, float afLifetime, const char* apModel, const NiMatrix3* arRotation,
                                    const NiPoint3* arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);   // BSTempEffectParticle::Spawn
bool FUN_141ac8150(const BSSoundHandle* apHandle);                   // BSSoundHandle::IsPlaying
void FUN_141ac8680(BSSoundHandle* apHandle, const NiPoint3* apPosition);   // BSSoundHandle::SetPosition
bool FUN_141ac8450(BSSoundHandle* apHandle, float afVolume);         // BSSoundHandle::SetVolume
bool FUN_141ac8040(BSSoundHandle* apHandle);                         // BSSoundHandle::Play
void FUN_141ac8720(BSSoundHandle* apHandle, NiAVObject* apObject);   // BSSoundHandle::SetObjectToFollow
void FUN_141aca5d0(BSAudioManager* apManager, BSSoundHandle* apHandle, const BSISoundDescriptor* apDescriptor, float afDistance,
                   unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);   // BSAudioManager::GetSoundHandle
void FUN_141aca530(BSAudioManager* apManager, BSSoundHandle* apHandle, const char* apName, float afDistance, unsigned int auiFlags,
                   BSISoundDescriptor::ExtraResolutionData* apExtra);   // BSAudioManager::GetSoundHandleByName
float FUN_141accf10(BSAudioManager* apManager, const NiPoint3* apPosition);   // BSAudioManager::GetListenerDistance
float FUN_141b12f80();                                               // BSRandom::FloatTwoPi
float FUN_1406646f0(TESObjectREFR* apRefr);                          // GamePlayFormulas::SwimBreathTime
bool FUN_1409cc980(const Actor* apActor);                            // PowerArmor::QActorInPowerArmor
bool FUN_141249d70(PlayerCamera* apCamera, NiPoint3* apPosition, bool abWorld);   // PlayerCamera::GetCameraPosition
bool FUN_14124b0f0(PlayerCamera* apCamera);                          // PlayerCamera::IsInFurnitureMode
float FUN_140d1dae0(const Calendar* apCalendar);                           // Calendar::GetHour
int FUN_1416a60d0(hknpCharacterContext* apContext);                  // hknpCharacterContext::getState
void FUN_141d997a0(bhkCharacterController* apController, const NiPoint3* apCameraPosition, const NiAVObject* apObject);
void FUN_141d9a6c0(bhkCharacterController* apController, const NiPoint3* apVelocity, float afTime);   // bhkCharacterController::SetVelocityModifier
void FUN_14016a990(ActionInput* apInput, ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction,
                   TESObjectREFR* apTargetRef, ActionInput::Data aData);   // ActionInput::ActionInput
void FUN_14016a880(ActionInput* apInput);                            // ActionInput::~ActionInput


extern const void* const DAT_142c4a270[];   // the vtable an action keeps while its base part is destroyed
extern const void* const DAT_142c4a2a8[];   // the vtable of an action data object

}

extern "C"
{
// This one writes its result through the buffer the caller passes in rdx, as the game's members do.
NiPoint3A* FUN_140d703b0(Actor* apActor, NiPoint3A* apPoint);         // Actor::GetUnderWaterLocationOnReference
}

// The reference's equipped-object lookup, returned by value.
class EquippedReference : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140411410(); // TESObjectREFR::GetHandle
    BGSObjectInstance FUN_1403fe2f0(BIPED_OBJECT aeObject, ENUM_FORM_ID aeFormType) const;   // TESObjectREFR::GetEquippedObject
};


extern "C"
{
extern float DAT_14372a9b0;     // fFeetUnderwaterDepth: how deep counts as standing in water
extern float DAT_14372a9c8;     // fShouldersUnderwaterDepth: how deep counts as swimming depth
extern float DAT_14372a9e0;     // fNeckUnderwaterDepth: how deep counts as under water
extern float DAT_14372ada0;     // fLeaveWaterBreathTime: time under water before surfacing makes the actor gasp
extern const char* DAT_14372b550;   // sWaterSplashModel
extern const char DAT_142d40d38[];  // "NPCHumanDrowning"
extern const char DAT_142d40d50[];  // "CWaterHumanoid"
extern float DAT_14372b568;     // fWaterSplashScale
extern float DAT_143792c38;     // fheight: the swim float height of land creatures
extern Pathing* DAT_1458cd038;        // Pathing::pinstanceS
extern unsigned DAT_1467347b4;          // the calling thread's slot in the memory manager's thread data
extern UI* DAT_1458d0898;             // UI::pinstanceS
extern Calendar* DAT_1458d0ac0;       // Calendar::pinstanceS
extern VATS* DAT_1458e2a30;           // VATS::pinstanceS
extern Actor* DAT_1459d6fd0;          // the player reference
extern BGSSynchronizedAnimationManager* DAT_1459d7608;   // BGSSynchronizedAnimationManager::pinstanceS
extern TES* DAT_145aa4288;            // TES::pinstanceS
extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface::pinstanceS
extern const float DAT_145ac66f4;     // fBS2HkScaleSC
extern BSFixedString DAT_145ac6798;   // ManualGraphChange
extern float DAT_145b5b6d0;           // the frame's time delta
extern bool DAT_145c0a900;            // whether the next animation update blends everything
}
extern unsigned __int64 DAT_1458ceb28;
extern unsigned __int64 DAT_145aa4388;

// BGSSynchronizedAnimationManager::QInstance
inline BGSSynchronizedAnimationManager* QSynchronizedAnimationManager()
{
    return DAT_1459d7608;
}

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    bool IsActorFollowingEscortingPlayer(Actor* apActor);
    void SetActorDoingPlayerCommand(Actor* apActor);
};

static_assert(sizeof(Actor) == 0x490, "Actor size");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor process pointer");
static_assert(offsetof(Actor, m_uFlags) == 0x2d0, "Actor flags");
static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "Reference cell");
static_assert(offsetof(TESObjectCELL, cCellState) == 0x44, "Cell state");
static_assert(sizeof(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) == 4, "Reference handle");

inline unsigned int& FlagWord(Actor* apActor)
{
    return *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
}

inline bool TestBit(unsigned int auiFlags, int aiBit)
{
    return (auiFlags >> aiBit) & 1;
}

inline void SetBit(unsigned int& aruiFlags, int aiBit, bool abSet)
{
    if (abSet)
        aruiFlags |= 1u << aiBit;
    else
        aruiFlags &= ~(1u << aiBit);
}

// The character controller's current movement state.
inline hknpCharacterState::hknpCharacterStateType GetState(hknpCharacterContext* apContext)
{
    return static_cast<hknpCharacterState::hknpCharacterStateType>(FUN_1416a60d0(apContext));
}

enum
{
    ACTOR_IN_WATER_BIT = 18,                 // m_uFlags
    ACTOR_FOLLOWS_PLAYER_SNEAK_BIT = 26,     // m_uFlags
    FLAG_MOUNTED_BIT = 3,                    // uiFlags
    FLAG_PENDING_BASE_STATE_BIT = 6,         // uiFlags
    FLAG_UNDER_WATER_BIT = 31,               // uiFlags
    MORE_FLAG_IN_DIALOGUE_BIT = 3,           // uiMoreFlags
    MORE_FLAG_ON_WATER_NAVMESH_BIT = 11,     // uiMoreFlags
    MORE_FLAG_SCENE_ACTION_BIT = 14,         // uiMoreFlags
    MOVE_MODE_SWIMMING = 0x400,
    FORM_ID_WATER_ACTIVATOR = 0x1b,
    FORM_ID_WEAPON = 0x1d,
    BIPED_FORM_ARMOR = 0x22,
    BIPED_FORM_WEAPON = 0x2b,
};

struct XMMatrixRows
{
    __m128 r[4];
};

// DirectX::XMMatrixRotationZ
static inline XMMatrixRows MatrixRotationZ(float afAngle)
{
    float fsin;
    float fcos;
    DirectX::XMScalarSinCos(&fsin, &fcos, afAngle);
    XMMatrixRows M;
    __m128 V = _mm_unpacklo_ps(_mm_set_ss(fcos), _mm_set_ss(fsin));
    M.r[0] = V;
    M.r[1] = _mm_mul_ps(_mm_shuffle_ps(V, V, 0xe1), DAT_142c5af30);
    M.r[2] = DAT_142c5aed0;
    return M;
}

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActor(Actor& arActor, TESActionData& arAction, bool abForce);
}

struct PathingMemoryContext
{
    unsigned int previous;
    PathingMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
    ~PathingMemoryContext() { DAT_146a8c9c0 = previous; }
};

// Runs the per-frame update of a loaded actor: pending animation actions, sneaking, water, breath and drowning, death,
// combat and weapon state, and the pending change of its animation archetype.
// src: PC_PDB_2019 0x140d7b020
void Actor::Update(float afDelta)
{
    AIProcess* pprocess = this->pCurrentProcess;
    NiAVObject* p3d = ((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this);
    TESObjectCELL* pcell = this->pParentCell;
    if (!p3d || !pcell || pcell->cCellState != TESObjectCELL::CELL_STATE_ATTACHED)
        return;
    if (afDelta >= DAT_142d411dc)
    {
        if (pprocess)
            FUN_140e78120(pprocess, true);
        return;
    }

    if (TestBit(this->uiFlags, FLAG_PENDING_BASE_STATE_BIT))
    {
        if (this->nLifeState == 7 || this->nLifeState == 8)
        {
            BGSDefaultObjectManager* pdefaults = FUN_14006b2a0();
            TESActionData actionData(ActionInput::ACTIONPRIORITY_IMPERATIVE, this,
                          pdefaults->pObjectArray[BGSDefaultObjectManager::ACTION_INSTANT_INITIALIZE_TO_BASE_STATE_SLOT],
                          0, 0.0f);
            actionData.DoIt();
        }
        this->uiFlags &= ~(1u << FLAG_PENDING_BASE_STATE_BIT);
    }

    FUN_140d972a0(this);
    if (TestBit(this->uiMoreFlags, MORE_FLAG_IN_DIALOGUE_BIT)
        && !((BGSScene* (__fastcall*)(Actor*))GetVtable(this)[0x2e0 / 8])(this))
        ((void (__fastcall*)(Actor*, bool))GetVtable(this)[0x6f0 / 8])(this, false);
    FUN_140dc2c40(this);

    bhkCharacterController* pcontroller;
    if (this->pCurrentProcess)
    {
        pcontroller = FUN_140e72d50(this->pCurrentProcess);
        if (pcontroller)
        {
            if (this != reinterpret_cast<PlayerCharacter*>(DAT_145aa4388))
            {
                NiPoint3 cameraPos;
                FUN_141249d70(reinterpret_cast<PlayerCamera*>(DAT_1458ceb28), &cameraPos, true);
                FUN_141d997a0(pcontroller, &cameraPos, p3d);
            }
            if (FUN_140e00c30(this) && FUN_140d89f00(this))
            {
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle = this->hCurrentCombatTarget;
                NiPointer<Actor> sptarget;
                FUN_140023870(actorHandle, sptarget);
                unsigned int uigroup;
                if (sptarget)
                {
                    bhkCharacterController* ptargetController = sptarget->pCurrentProcess ? FUN_140e72d50(sptarget->pCurrentProcess) : 0;
                    uigroup = (ptargetController ? ptargetController->FUN_141d80640() : CFilter()).GetSystemGroup();
                }
                else
                {
                    uigroup = 0;
                }
                pcontroller->SetStickyCollisionGroup(uigroup);
            }
            else
            {
                pcontroller->ClearStickyCollisions();
            }
        }
    }
    else
    {
        pcontroller = 0;
    }

    if (this->pCurrentProcess)
    {
        if (TestBit(this->uiMoreFlags, MORE_FLAG_SCENE_ACTION_BIT))
        {
            BGSScene* pscene = ((BGSScene* (__fastcall*)(Actor*))GetVtable(this)[0x2e0 / 8])(this);
            if (pscene)
                pscene->EvaluateOutsideActorAction(this, ACTOR_ACTION_UPDATE, true);
            this->uiMoreFlags &= ~(1u << MORE_FLAG_SCENE_ACTION_BIT);
        }
        FUN_140e78580(this->pCurrentProcess);
        if (((SIT_SLEEP_STATE (__fastcall*)(ActorState*))GetVtable(static_cast<ActorState*>(this))[0x120 / 8])(static_cast<ActorState*>(this))
                != SIT_SLEEP_STATE_SLEEPING
            && this->nLifeState != 3)
        {
            if (!((bool (__fastcall*)(Actor*, bool))GetVtable(this)[0x600 / 8])(this, false))
                FUN_140e78bf0(this->pCurrentProcess, this);
        }
        else
        {
            FUN_140e78c30(this->pCurrentProcess, this);
        }

        VATS* pvats = DAT_1458e2a30;
        if (pvats->eMode == 1 && this == pvats->spVATSTarget)
        {
            float fframeDelta = DAT_145b5b6d0;
            FUN_140e78710(this->pCurrentProcess, this, pvats->FUN_140fe3da0(this) * fframeDelta);
        }
        else
        {
            FUN_140e78710(this->pCurrentProcess, this, DAT_145b5b6d0);
        }
    }

    if (this != reinterpret_cast<PlayerCharacter*>(DAT_145aa4388) && !FUN_140dff2b0(this))
    {
        if (this->pCurrentProcess)
            FUN_140e2a710(this->pCurrentProcess);
        bool bshouldSneak = false;
        ActorPackage* ppackage = FUN_140e72d30(this->pCurrentProcess);
        // The flag is read as a bool, as ActorState's bit getters return it (GetTalkingToPlayer, src: PC_PDB_2019 0x140deb800).
        if (static_cast<bool>(this->bForceSneak) || (ppackage && TestBit(ppackage->iModifiedPackageFlag, 17))
            || (TestBit(FlagWord(this), ACTOR_FOLLOWS_PLAYER_SNEAK_BIT)
                && FUN_1400243e0(reinterpret_cast<PlayerCharacter*>(DAT_145aa4388))
                && reinterpret_cast<PlayerCharacter*>(DAT_145aa4388)->IsActorFollowingEscortingPlayer(this)))
            bshouldSneak = true;
        if (bshouldSneak != FUN_1400243e0(this))
        {
            BGSDefaultObjectManager* pdefaults = FUN_14006b2a0();
            TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, pdefaults->pObjectArray[BGSDefaultObjectManager::ACTION_SNEAK_SLOT], 0, 0.0f);
            actionData.DoIt();
        }
    }

    DAT_145c0a900 = false;
    if (pcontroller && !DAT_1458d0898->IsMenuMode()
        && !((bool (__fastcall*)(Actor*, bool))GetVtable(this)[0x600 / 8])(this, true)
        && (this != DAT_1459d6fd0 || !FUN_14124b0f0(reinterpret_cast<PlayerCamera*>(DAT_1458ceb28))))
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcollidedWater;
        __declspec(align(16)) NiPoint3A arPoint;   // NiPoint3A is 16-byte aligned in the engine (the shared header omits it)
        float fdepth = FUN_140d86f30(this, FUN_140d703b0(this, &arPoint), pcell, &hcollidedWater);
        bool bfeetInWater = fdepth >= DAT_14372a9b0;
        bool bshouldersInWater = fdepth >= DAT_14372a9c8;
        bool bneckInWater = fdepth >= DAT_14372a9e0;
        float fbreathTime = FUN_1406646f0(this);
        bool benteredWater = !TestBit(FlagWord(this), ACTOR_IN_WATER_BIT) && bfeetInWater;
        bool bleftWater = TestBit(FlagWord(this), ACTOR_IN_WATER_BIT) && !bfeetInWater;
        bool binPowerArmor = FUN_1409cc980(this);
        if ((!FUN_140023f90(this) && !TestBit(this->uiFlags, FLAG_MOUNTED_BIT)) || (FUN_140023f90(this) && !FUN_140e0fe20(this)) || bleftWater)
        {
            if (((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this)
                && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_USER_STATE_0)
                pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_USER_STATE_0;
            SetBit(pcontroller->uiFlags, 23, bshouldersInWater);

            bool bwasUnderWater = TestBit(this->uiFlags, FLAG_UNDER_WATER_BIT);
            if (this == DAT_1459d6fd0 && !bwasUnderWater && bneckInWater)
            {
                FUN_140438aa0();
                reinterpret_cast<PlayerCharacter*>(DAT_145aa4388)->SetActorDoingPlayerCommand(0);
            }
            SetBit(FlagWord(this), ACTOR_IN_WATER_BIT, bfeetInWater);
            SetBit(this->uiFlags, FLAG_UNDER_WATER_BIT, bneckInWater);

            bool bonWaterNavmesh = false;

            if (pprocess && pprocess->ucProcessLevel <= 1)
            {
                {
                    // The calling thread's memory context while the pathing location is built and read.
                    PathingMemoryContext context;
                    BSPathingLocation actorLocation;

                    FUN_140768570(DAT_1458cd038, &actorLocation, this);
                    {
                        RefPointer<BSNavmesh> spmesh;
                        unsigned short triangle;
                        FUN_1424898f0(&actorLocation, &spmesh.pObject, &triangle);
                        BSNavmesh* pmesh = spmesh.pObject;
                        if (pmesh)
                        {
                            const BSNavmeshTriangle* ptriangle = pmesh->GetTriangle(triangle);
                            if (ptriangle)
                                bonWaterNavmesh = (ptriangle->ucFlags >> 2) & 1;
                        }
                    }
                    FUN_1424891c0(&actorLocation);


                }
            }
            if (bonWaterNavmesh)
                this->uiMoreFlags |= 1u << MORE_FLAG_ON_WATER_NAVMESH_BIT;
            else
                this->uiMoreFlags &= ~(1u << MORE_FLAG_ON_WATER_NAVMESH_BIT);

            if (benteredWater || bleftWater)
            {
                TESWaterForm* pwaterType = this->pLoadedData ? this->pLoadedData->pCurrentWaterType : 0;
                if (!pwaterType)
                {
                    {
                        NiPointer<TESObjectREFR> spwater;
                        FUN_14000ab60(hcollidedWater, spwater);
                        if (spwater && spwater->IsWater())
                        {
                            TESBoundObject* pbase = spwater->data.pObjectReference;
                            if (pbase && pbase->cFormType == FORM_ID_WATER_ACTIVATOR)
                                pwaterType = ((TESWaterForm* (__fastcall*)(TESBoundObject*))GetVtable(pbase)[0x258 / 8])(pbase);
                        }
                    }
                    if (!pwaterType)
                        pwaterType = FUN_1403b53d0(pcell);
                }
                if (pwaterType)
                {
                    if (benteredWater)
                        FUN_140e10890(this, pwaterType->pContactSpell);
                    else if (bleftWater)
                        FUN_140e10a60(this, pwaterType->pContactSpell);
                }
            }

            if (bwasUnderWater)
            {
                if (!bneckInWater)
                {
                    if (DAT_14372ada0 <= this->fUnderWaterTimer && !FUN_140d71850(this))
                        FUN_140d94090(this, DIALOGUE_SUBTYPE_LEAVE_WATER_BREATH, true);
                    this->fUnderWaterTimer = 0.0f;
                    this->uiFlags &= ~(1u << FLAG_UNDER_WATER_BIT);
                }
                else
                {
                    this->fUnderWaterTimer = DAT_145b5b6d0 + this->fUnderWaterTimer;
                }
            }
            else
            {
                this->fUnderWaterTimer = 0.0f;
            }

            bool bcanBreathe;
            if (fdepth <= 0.0f)
                bcanBreathe = FUN_140d71890(this);
            else
                bcanBreathe = !bneckInWater
                    || ((bool (__fastcall*)(MagicTarget*))GetVtable(static_cast<MagicTarget*>(this))[0x20 / 8])(static_cast<MagicTarget*>(this))
                    || FUN_140d71850(this);
            if (bcanBreathe)
            {
                FUN_140e3b2b0(this->pCurrentProcess, fbreathTime);
            }
            else
            {
                float fbreath = FUN_140e3b2d0(this->pCurrentProcess) - DAT_145b5b6d0;
                if (fbreath < 0.0f && this == DAT_1459d6fd0)
                {
                    // The player is out of breath: drowning damage, the drowning sound and a pain reaction.
                    ActorValueInfo* phealth = FUN_14006b1f0()->pHEALTH;
                    float fdelta = DAT_145b5b6d0;
                    float fhealth = static_cast<ActorValueOwner*>(this)->GetBaseActorValue(*phealth);
                    FUN_140d79eb0(this, GamePlayFormulas::SwimBreathDamage(static_cast<int>(fhealth)) * fdelta, 0);
                    BSSoundHandle actorHandle;
                    FUN_14008b4a0(this->spExtraList.pPtr, &actorHandle);
                    if (!FUN_141ac81f0(&actorHandle))
                    {
                        BSSoundHandle soundHand;
                        BGSSoundDescriptorForm* pdescriptor = FUN_14082f700(DAT_142d40d38);
                        if (pdescriptor)
                        {
                            bool bhas3D;
                            float fdistance;
                            if (((NiAVObject* (__fastcall*)(Actor*, bool))GetVtable(this)[0x458 / 8])(this, false))
                            {
                                bhas3D = true;
                                fdistance = FUN_141accf10(FUN_141ac9a70(), &this->data.Location);
                            }
                            else
                            {
                                bhas3D = false;
                                fdistance = 0.0f;
                            }
                            FUN_141aca5d0(FUN_141ac9a70(), &soundHand, pdescriptor, fdistance, 0x11, 0);
                            if (bhas3D)
                                FUN_141ac8720(&soundHand, ((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this));
                            FUN_141ac8040(&soundHand);
                        }
                        actorHandle = soundHand;
                        FUN_140087510(this->spExtraList.pPtr, &actorHandle);
                    }
                    FUN_140d5bd90(DAT_145ac64f0, this, false, true);
                    fbreath = 0.0f;
                }
                else
                {
                    if (fbreath < 0.0f)
                        fbreath = 0.0f;
                    else if (fbreath > fbreathTime)
                        fbreath = fbreathTime;
                    // Head for the surface while the breath left still covers the way up.
                    float fwalkSpeed = FUN_140d97b30(this);
                    if (fbreath < (FUN_140410b80(this) - this->data.Location.z) / fwalkSpeed * 1.5f + 1.0f
                        && !FUN_140d719a0(this) && !FUN_140d72a90(this))
                        FUN_140d80b30(this);
                }
                FUN_140e3b2b0(this->pCurrentProcess, fbreath);
            }

            if (((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this))
            {
                pcontroller->fSwimFloatHeight = 0.1f;
                if (GetState(&pcontroller->Context) == hknpCharacterState::HK_CHARACTER_SWIMMING
                    && -FLT_MAX == this->pLoadedData->fRelevantWaterHeight)
                {
                    if (this->pParentCell)
                        FUN_1403b4d90(this->pParentCell, &this->data.Location, &this->pLoadedData->fRelevantWaterHeight, 0);
                    else
                        this->pLoadedData->fRelevantWaterHeight = FUN_1400fae30(DAT_145aa4288, &this->data.Location);
                }
            }

            bool bcanSwim = false;
            if (!((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this))
            {
                ActorValueInfo* pwaterWalking = FUN_14006b1f0()->pWATER_WALKING;
                bcanSwim = ((float (__fastcall*)(ActorValueOwner*, ActorValueInfo*))GetVtable(static_cast<ActorValueOwner*>(this))[0x8 / 8])(
                    static_cast<ActorValueOwner*>(this), pwaterWalking) != 0.0f;
            }
            if (bcanSwim)
            {
                hknpCharacterContext* pcontext = &pcontroller->Context;
                pcontroller->fSwimFloatHeight = 0.1f;
                if (GetState(pcontext) == hknpCharacterState::HK_CHARACTER_SWIMMING && -FLT_MAX == this->pLoadedData->fRelevantWaterHeight)
                {
                    if (this->pParentCell)
                        FUN_1403b4d90(this->pParentCell, &this->data.Location, &this->pLoadedData->fRelevantWaterHeight, 0);
                    else
                        this->pLoadedData->fRelevantWaterHeight = FUN_1400fae30(DAT_145aa4288, &this->data.Location);
                }
                if (FUN_140db80d0(this, bshouldersInWater))
                {
                    if (GetState(pcontext) == hknpCharacterState::HK_CHARACTER_SWIMMING && !bfeetInWater)
                    {
                        pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
                        this->pLoadedData->fRelevantWaterHeight = -FLT_MAX;
                    }
                    else if (GetState(pcontext) != hknpCharacterState::HK_CHARACTER_SWIMMING && bfeetInWater
                        && 1.0f > pcontroller->fVerticalVelocity)
                    {
                        if (FUN_140410b80(this) == -FLT_MAX)
                        {
                            if (this->pParentCell)
                                FUN_1403b4d90(this->pParentCell, &this->data.Location, &this->pLoadedData->fRelevantWaterHeight, 0);
                            else
                                this->pLoadedData->fRelevantWaterHeight = FUN_1400fae30(DAT_145aa4288, &this->data.Location);
                        }
                        if (!binPowerArmor)
                            pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_SWIMMING;
                    }
                    if (GetState(pcontext) == hknpCharacterState::HK_CHARACTER_SWIMMING && 0.01f > pcontroller->fVelocityTime && bfeetInWater
                        && !bshouldersInWater)
                    {
                        // Wading: push the controller up or down towards the height it floats at.
                        float fcenter = pcontroller->fCenterOffset;
                        __declspec(align(16)) NiPoint3A hkpos;
                        pcontroller->GetPositionImpl(hkpos, false);
                        float foffset = fcenter * 0.1f * pcontroller->fScale + (hkpos.z - fcenter)
                            - (pcontroller->fWaterHeight - 5.0f) * DAT_145ac66f4;
                        if (foffset < 0.1f)
                        {
                            __declspec(align(16)) NiPoint3A arUp;
                            arUp.x = 0.0f;
                            arUp.y = 0.0f;
                            arUp.z = 5.0f;
                            FUN_141d9a6c0(pcontroller, &arUp, 1.0f);
                        }
                        else if (foffset > 0.1f)
                        {
                            __declspec(align(16)) NiPoint3A arDown;
                            arDown.x = 0.0f;
                            arDown.y = 0.0f;
                            arDown.z = -5.0f;
                            FUN_141d9a6c0(pcontroller, &arDown, 1.0f);
                        }
                    }
                }
            }
            else
            {
                if (!((bool (__fastcall*)(Actor*))GetVtable(this)[0x470 / 8])(this))
                    pcontroller->fSwimFloatHeight = DAT_143792c38;
                else
                    pcontroller->fSwimFloatHeight = 1.6f;

                if (!((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this) && bshouldersInWater)
                {
                    if (!FUN_140e23070(static_cast<ActorState*>(this), MOVE_MODE_SWIMMING))
                    {
                        FUN_140db80d0(this, true);
                        if (!binPowerArmor)
                            pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_SWIMMING;
                        EnterWaterItemLambda lambda = { this };
                        FUN_140dd7450(this->pCurrentProcess, BIPED_FORM_ARMOR, lambda);
                    }
                    else
                    {
                        if (!binPowerArmor && GetState(&pcontroller->Context) == hknpCharacterState::HK_CHARACTER_ON_GROUND)
                            pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_SWIMMING;
                    }
                    pcontroller->fFallStartHeight = 0.0f;
                }
                else if (!FUN_140e23070(static_cast<ActorState*>(this), MOVE_MODE_SWIMMING)
                    && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_SWIMMING)
                {
                    if (benteredWater && 0.5f < pcontroller->fFallTime && pcontroller->fVerticalVelocity < -1.0f)
                    {
                        // A fall into water: the splash sound, louder for a faster fall, and the splash itself.
                        float fvolume = 1.0f;
                        if (pcontroller->fVerticalVelocity > -50.0f)
                            fvolume = pcontroller->fVerticalVelocity * -1.0f * 0.02f;
                        if (((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this))
                        {
                            const NiPoint3& rlocation = this->data.Location;
                            float fdistance = FUN_141accf10(FUN_141ac9a70(), &rlocation);
                            BSSoundHandle soundHand;
                            FUN_141aca530(FUN_141ac9a70(), &soundHand, DAT_142d40d50, fdistance, 0x11, 0);
                            if (!FUN_141ac8150(&soundHand))
                            {
                                FUN_141ac8680(&soundHand, &rlocation);
                                FUN_141ac8450(&soundHand, FUN_142936d92(fvolume, 3.0f));
                                FUN_141ac8040(&soundHand);
                                if (FUN_1403b53d0(pcell)
                                    && !FUN_1403b53d0(pcell)->GetDangerous())
                                {
                                    NiPoint3 location;
                                    location = rlocation;
                                    location.z = FUN_140410b80(this);
                                    NiMatrix3 rotation;
                                    XMMatrixRows M = MatrixRotationZ(-FUN_141b12f80());
                                    _mm_store_ps(rotation.m_pEntry[0].m_pt, M.r[0]);
                                    _mm_store_ps(rotation.m_pEntry[1].m_pt, M.r[1]);
                                    _mm_store_ps(rotation.m_pEntry[2].m_pt, M.r[2]);
                                    FUN_140734770(pcell, 1.0f, DAT_14372b550, &rotation, &location, DAT_14372b568, 1, 0);
                                    FUN_1407d6760(((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this)->fWorldBoundRadius,
                                                  &rlocation);
                                }
                            }
                        }
                    }
                }
                else if (!TestBit(pcontroller->uiFlags, 8) && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_IN_AIR)
                {
                    if (!bfeetInWater)
                        pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_IN_AIR;
                }
                else
                {
                    if (FUN_140db80d0(this, false) && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_IN_AIR)
                        pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
                    LeaveWaterItemLambda lambda = { this };
                    FUN_140dd7530(this->pCurrentProcess, BIPED_FORM_ARMOR, lambda);
                    bool bweaponEquipped = this->pCurrentProcess && this->pInventoryList
                        && static_cast<EquippedReference*>(static_cast<TESObjectREFR*>(this))->FUN_1403fe2f0(
                               static_cast<BIPED_OBJECT>(this->pRace->eWeaponBipedObject), static_cast<ENUM_FORM_ID>(FORM_ID_WEAPON)).pObject;
                    if (bweaponEquipped)
                        FUN_140e74920(this->pCurrentProcess, RESET_3D_MODEL);
                }
            }
        }
    }

    if (this->nLifeState == 1)
    {
        float felapsed = this->pCurrentProcess->fHourLastProcessed;
        float fhour = FUN_140d1dae0(DAT_1458d0ac0);
        if (fhour < felapsed)
            felapsed = felapsed + 23.0f - fhour;
        else
            felapsed = fhour - felapsed;
        bool bdiedRecently = DAT_1458d0ac0->GetTimeScale() * 0.0025f > felapsed;
        NiAVObject* pbody = ((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this);
        if (pbody && pbody->IsNode())
            FUN_140daeec0(this);
        if (this->pCurrentProcess && !FUN_141ac81f0(FUN_140e3cb10(this->pCurrentProcess, ACTOR_SOUND_HANDLE_VOICE)))
            FUN_140e78c30(this->pCurrentProcess, this);
        if (!bdiedRecently || !this->pCurrentProcess || !FUN_140e78da0(this->pCurrentProcess, this))
            FUN_140153b50(this, true);
    }
    else if (((bool (__fastcall*)(Actor*, bool))GetVtable(this)[0x600 / 8])(this, false))
    {
        if (FUN_140e3ce70(this->pCurrentProcess) == FLT_MAX)
            FUN_140e3ce90(this->pCurrentProcess, 0.0f);
        float fdelta = DAT_145b5b6d0;
        FUN_140e3ce90(this->pCurrentProcess, FUN_140e3ce70(this->pCurrentProcess) - fdelta);
    }

    FUN_140d73ea0(this);
    FUN_140d744b0(this);
    if (pprocess)
    {
        FUN_140e49790(pprocess, this);
        EquippedWeaponResult result = EquippedWeaponResult();
        EquippedWeaponLambda lambda = { &result };
        EquippedWeaponItemLambda itemLambda = { &lambda };
        FUN_140dd7620(pprocess, BIPED_FORM_WEAPON, itemLambda);
        if (FUN_140e729d0(pprocess) && FUN_140e386a0(pprocess, this, IO_TASK_PRIORITY_HIGH))
            ((void (__fastcall*)(IAnimationGraphManagerHolder*, bool))GetVtable(static_cast<IAnimationGraphManagerHolder*>(this))[0x18 / 8])(
                static_cast<IAnimationGraphManagerHolder*>(this), false);
    }

    if (this->pCurrentProcess && FUN_140e38b20(this->pCurrentProcess, this))
    {
        FUN_140e38ca0(this->pCurrentProcess, this);
        bool bmanualGraphChange = false;
        int iWeaponState = this->nWeaponState;
        if (iWeaponState < 3 && this->nInteractingState == 0 && !FUN_140d8a160(this)
            && !QSynchronizedAnimationManager()->IsReferenceInSynchronizedScene(static_cast<EquippedReference*>(static_cast<TESObjectREFR*>(this))->FUN_140411410())
            && (!
            ((bool (__fastcall*)(IAnimationGraphManagerHolder*, const BSFixedString*, bool*))GetVtable(
                 static_cast<IAnimationGraphManagerHolder*>(this))[0xa8 / 8])(static_cast<IAnimationGraphManagerHolder*>(this),
                                                                               &DAT_145ac6798, &bmanualGraphChange)
            || !bmanualGraphChange))
        {
            ArchetypePendingChangeType etype = static_cast<ArchetypePendingChangeType>(FUN_140e785d0(this->pCurrentProcess));
            if (etype != ARCHETYPE_CHANGE_NONE)
            {
                BGSAction* paction = etype == ARCHETYPE_CHANGE_ARCHETYPE ? FUN_140802cd0() : FUN_140802cb0();
                bool bfailed;
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, paction, 0, 0.0f);
                    bfailed = !BGSAnimationSystemUtils::RunActionOnActor(*this, actionData, true);
                }
                if (bfailed)
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, FUN_140802c30(), 0, 0.0f);
                    actionData.DoIt();
                }
            }
        }
        ArchetypePendingChangeType enext = ARCHETYPE_CHANGE_NONE;
        FUN_140e785f0(this->pCurrentProcess, enext);
    }

    FUN_140dc4c10(this, FUN_140e38ff0(this->pCurrentProcess));
}





