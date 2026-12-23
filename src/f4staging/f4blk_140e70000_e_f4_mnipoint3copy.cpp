// src/f4staging/f4blk_140e70000_e_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "IMovementState.h"
#include "OBJ_REFR.h"
#include <float.h>

// @f4 0x140e7ec20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140e7ec20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e7ec20 (function name, parameter names and the locals sptarget and arrestevent)
// src: PDB 1.10.155 (class, member, method, enumeration and layout names of the stand-in types; untouched
// ranges are gaps named by their offset; members the kit headers lack are in private stand-ins of the
// flag-only kit classes TESForm, TESObjectREFR, Actor, ActorState and AIProcess)

// src: PDB 1.10.155 (the enumerator used here)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

namespace PackageNS
{
    // src: PDB 1.10.155 (enumerators)
    enum CRIME_TYPE
    {
        CRIME_TYPE_NONE = -1,
        CRIME_TYPE_STEAL = 0,
        CRIME_TYPE_PICKPOCKET = 1,
        CRIME_TYPE_TRESPASS = 2,
        CRIME_TYPE_ATTACK = 3,
        CRIME_TYPE_MURDER = 4,
        CRIME_TYPE_ESCAPE = 5,
        CRIME_TYPE_UNUSED = 6,
        CRIME_TYPE_COUNT = 7
    };
}

// src: PDB 1.10.155 (enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PDB 1.10.155 (enumerators)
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
    SIT_SLEEP_COUNT = 9
};

class Actor;
class TESObjectCELL;
class TESObjectREFR;
class TESBoundObject;
class TESWorldSpace;
class TESForm;
class BGSLocation;
class BGSScene;
class TESTopicInfo;

// src: PDB 1.10.155 (base, virtual slots 7 to 73, IsActor, members; the size, 0x20)
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

    Actor* IsActor();
    const Actor* IsActor() const;

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the
// low ten bits of the count are the references, the bits from eleven up the object's handle entry; a private
// stand-in because the shared header declares no QHandleEntryIndex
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

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer,
// the dereference, getPtr, the conversion, Acquire and Release); the bodies as the game's own copies of the
// reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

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

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its member, IsBitwiseNull, QIndex and QAge); the bodies as the
// game's own copies of the 21 / 5 instance have them; a private stand-in because the shared header declares
// none of the three
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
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

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table:
// one instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance: the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; the non-const form
// also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the handle constructor)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

class MagicCaster;
class Crime;

namespace MagicSystem
{
    // src: PDB 1.10.155 (enumerators)
    enum CastingSource
    {
        LEFT_HAND = 0,
        RIGHT_HAND = 1,
        OTHER = 2,
        INSTANT = 3,
        CASTING_SOURCE_COUNT = 4
    };
}

// src: PDB 1.10.155 (class, virtual slots 74 to 197, members, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual bool SetDialoguewithPlayer(bool abDialogue, bool abForce, TESTopicInfo* apTopicInfo);
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual BGSScene* GetCurrentScene() const;
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void StopCurrentDialogue(bool abStop);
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
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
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
    virtual void unknown528();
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

    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abPersp, bool abAirPassenger, bool abUse3D) const;
    BGSLocation* GetCurrentLocation() const;
    TESWorldSpace* GetWorldSpace() const;

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class, virtual slots, the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();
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

private:
    void* pPostUpdateDispelList;
    unsigned char ucFlags;
    uint8_t unknown011[0x7];
};

// src: PDB 1.10.155 (the flag word)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int aMask) const { return (Flags & aMask) != 0; }

    unsigned int Flags;
};

// src: PDB 1.10.155 (base, DoGetSitSleepState, GetSitSleepState, members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(unsigned int aeState);
    virtual void unknown118();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
    virtual void unknown128();
    virtual void SetReloadingImpl(bool abReloading);

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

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
};

class AIProcess;
class TESFaction;
class TESPackage;

// src: PDB 1.10.155 (class, virtual slots 198 to 249, members, the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual ~Actor();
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
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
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
    virtual void InitiateGetUpPackage();

    bool IsProcessingTresPassAlarm();
    bool IsAlarmed();
    void StopAlarmOnActor();
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140daf7c0() const;
    bool RequestRotate(NiPoint3 aRotateTarget, float afSpeed);
    void ForceDetect(Actor* apTarget, bool abGlobal, float afCrime);
    void TrespassAlarm(TESObjectREFR* apOther, TESForm* apOwner, int aiCrimeNumber);
    TESFaction* GetCrimeTrackingFaction() const;
    void EndInterruptPackage(bool abInterrupt);
    bool IsPlayerResistingArrest();
    bool Request360LOS(Actor* apTarget, DETECTION_PRIORITY aePriority);

    uint8_t unknown138[0x198];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t unknown2d4[0x2c];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x134];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    uint8_t unknown444[0x4c];
};

// src: PDB 1.10.155 (class, IsSleepingorResting, InterruptSleep, members, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    void InterruptSleep();

    uint8_t unknown490[0x96c];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    uint8_t unknown0dfe[0x112];
};

// src: PDB 1.10.155 (class, GetOffLimits)
class TESObjectCELL
{
public:
    bool GetOffLimits();
};

// src: PDB 1.10.155 (class)
class TESWorldSpace
{
};

// src: PDB 1.10.155 (class, SetPCAnEnemy)
class TESFaction
{
public:
    void SetPCAnEnemy(bool abPCEnemy, bool abGuard);
};

// src: PDB 1.10.155 (base, virtual slots 74 to 78, the size, 0xc8)
class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageOwner, bool abIgnoreDistance,
                                         float afOtherRadius, bool abInFurniture);
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    virtual bool IsPackageOwner(Actor* apActor);

    uint8_t unknown020[0xa8];
};

// src: PDB 1.10.155 (class, members, the size, 0xe8)
class TrespassPackage : public TESPackage
{
public:
    void ModWarningTimer(float aftime) { fwarningtimer += aftime; }

    float fwarningtimer;
    int iwarning;
    TESForm* pOwner;
    int iCrimeNumber;
    int iwarninglevel;
    int iNumberActors;
};

// src: PDB 1.10.155 (class, members, the size, 0xe0)
class AlarmPackage : public TESPackage
{
public:
    BSSimpleList<Crime*>* GetCrimeList() { return &Crimes; }

    BSSimpleList<Crime*> Crimes;
    bool bForceGreet;
    uint8_t unknown0d9[0x7];
};

// src: PDB 1.10.155 (class, members, the size, 0x88)
class Crime
{
public:
    unsigned int iRefCount;
    PackageNS::CRIME_TYPE ecrime;
    uint8_t unknown008[0x44];
    bool bguardrespond;
    uint8_t unknown04d[0x3b];
};

// src: PDB 1.10.155 (class, GetCrimeinGlobalCrimeList)
class ProcessLists
{
public:
    Crime* GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE aeCrimeType, unsigned int auiCrimeNumber);
};

// src: PDB 1.10.155 (class, the constructor, members, the size, 0x18)
class BGSArrestEvent
{
public:
    BGSArrestEvent(TESObjectREFR* apArrestingGuard, TESObjectREFR* apCriminal, BGSLocation* apLocation,
                   unsigned int aiCrimeType);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArrestingGuard;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCriminal;
    BGSLocation* pLocation;
    unsigned int iCrimeType;
};

// src: PDB 1.10.155 (class template, QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (class, AddEvent and its parameters)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    uint8_t unknown000[0x68];

protected:
    unsigned int AddEvent(unsigned int auiEventIndex, const void* apEventData);

    friend class AIProcess;
};

// src: PDB 1.10.155 (class, GetActorIsInDialogue, SpeakerShutMenu, members, the size, 0x60)
class MenuTopicManager
{
public:
    TESObjectREFR* GetActorIsInDialogue();
    void SpeakerShutMenu(TESObjectREFR* apSpeaker, BGSScene* apScene, bool abShut);

    uint8_t unknown000[0x4c];
    bool bMenuOpen;
    uint8_t unknown04d[0x13];
};

// src: PDB 1.10.155 (class, StopCombatWithActor)
class CombatManager
{
public:
    void StopCombatWithActor(Actor* apActor);
};

struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct HighProcessData;

// src: PDB 1.10.155 (class, members, the size, 0xe8)
class AIProcess
{
public:
    void ProcessPursue_MiddleHigh(Actor* apActor, int emovemode);
    void ProcessFlee_MiddleHigh(Actor* apActor);

    bool SetTargetForPackage(Actor* apActor);
    bool GetEndAlarm() const;
    void SetEndAlarm(bool abEndAlarm);
    bool QTalkingtoPC() const;
    void ProcessFollow(Actor* apActor, bool abPersist, int aiCSpeed, bool abUsePleading);
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apTeammate);
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* FUN_140e2a710();
    bool SetupPathFinding(Actor* apActor, const NiPoint3& arDestination, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xac];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    uint8_t unknown0c0[0x28];
};

// src: PDB 1.10.155 (IsActor)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (IsActor)
inline const Actor* TESForm::IsActor() const
{
    return cFormType == ACHR_ID ? static_cast<const Actor*>(this) : 0;
}

// The singleton instance pointers (src: PDB 1.10.155), read at each use through their placeholders.
extern ProcessLists* DAT_1458cee98;
extern MenuTopicManager* DAT_1458ceb30;
extern CombatManager* DAT_1459d9dc8;
extern NiPointer<PlayerCharacter> DAT_145aa4388;
// The frame-time delta (src: PDB 1.10.155: the delta of the global timer at 0x145b5b6c0) and the trespass
// warning timer setting's value (src: PDB 1.10.155: fAITrespassWarningTimer at 0x14371b490, its float value).
extern float DAT_145b5b6d0;
extern float DAT_14371b498;
// BGSArrestEvent::uiIndex (src: PDB 1.10.155), the arrest event's index for AddEvent.
extern unsigned int DAT_14374ab44;

// src: PC_PDB_2019 0x140e7ec20
void AIProcess::ProcessPursue_MiddleHigh(Actor* apActor, int emovemode)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (!sptarget)
            return;
    }

    TrespassPackage* pTrespassPackage = 0;
    AlarmPackage* pAlarmPackage = 0;
    if (apActor->IsProcessingTresPassAlarm())
        pTrespassPackage = static_cast<TrespassPackage*>(FUN_140e2a710());
    else if (apActor->IsAlarmed())
        pAlarmPackage = static_cast<AlarmPackage*>(FUN_140e2a710());

    Actor* pTargetActor = sptarget->IsActor();
    if (pTargetActor && pTargetActor->pCurrentProcess)
    {
        if (pTargetActor->pCurrentProcess->GetEndAlarm())
        {
            apActor->StopAlarmOnActor();
            return;
        }
    }

    if (apActor->GetDistanceSqFromReference(sptarget, false, false, true) > 250000.0f)
    {
        ProcessFollow(apActor, false, 128, true);
        return;
    }

    apActor->FUN_140daf7c0();
    if (apActor->GetSitSleepState() == SIT_SLEEP_NORMAL)
        apActor->RequestRotate(sptarget->data.Location, FLT_MIN);

    if (pTrespassPackage && pTargetActor)
    {
        if (apActor->pParentCell->GetOffLimits() || pTrespassPackage->iwarninglevel == 0 ||
            (pTrespassPackage->iwarning > pTrespassPackage->iwarninglevel && pTrespassPackage->fwarningtimer <= 0.0f))
        {
            apActor->ForceDetect(pTargetActor, false, -1.0f);
            if (pTrespassPackage->iCrimeNumber > -1)
            {
                Crime* pCrime = DAT_1458cee98->GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE_TRESPASS,
                                                                           (unsigned int)pTrespassPackage->iCrimeNumber);
                if (!pCrime || !pCrime->bguardrespond)
                    EnterCombat(apActor, pTargetActor, 0);
            }
            else
            {
                pTargetActor->TrespassAlarm(apActor, pTrespassPackage->pOwner, pTrespassPackage->iCrimeNumber);
            }
            pTrespassPackage->fwarningtimer += DAT_14371b498;
            return;
        }

        if (!(pTrespassPackage->fwarningtimer > 0.0f))
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
        pTrespassPackage->fwarningtimer -= DAT_145b5b6d0;
        if (pTrespassPackage->fwarningtimer > DAT_14371b498)
            pTrespassPackage->ModWarningTimer(pTrespassPackage->fwarningtimer * -1.0f);
        bool bTargetFlag = (pTargetActor->uiFlags >> 12) & 1; // Q14: bit 12 of the target actor's flags, kept for the bytes (the PDB lists no such local); 1409 B with it, 1408 B without
        if (!bTargetFlag)
        {
            AddToProcedureIndexRunning(pTargetActor, 2);
            return;
        }
    }

    if (!pAlarmPackage || !pTargetActor)
        return;

    BGSLocation* pLocation = pTargetActor->GetCurrentLocation();
    BSSimpleList<Crime*>* pCrimeList = pAlarmPackage->GetCrimeList();
    Crime* pCrime = 0;
    if (pCrimeList)
        pCrime = pCrimeList->m_item;
    unsigned int uiCrimeType = 0;
    if (pCrime)
        uiCrimeType = (unsigned int)pCrime->ecrime;
    BGSArrestEvent arrestevent(apActor, pTargetActor, pLocation, uiCrimeType);
    BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(DAT_14374ab44, &arrestevent);

    if (pTargetActor == static_cast<Actor*>(DAT_145aa4388))
    {
        if (DAT_145aa4388->GetCrimeGoldValue(apActor->GetCrimeTrackingFaction()) == 0)
        {
            apActor->EndInterruptPackage(false);
            return;
        }
    }
    else
    {
        TESFaction* pFaction = apActor->GetCrimeTrackingFaction();
        if (pFaction)
            pFaction->SetPCAnEnemy(true, true);
        EnterCombat(apActor, pTargetActor, 0);
        return;
    }

    if (pTargetActor == static_cast<Actor*>(DAT_145aa4388) && DAT_145aa4388->IsSleepingorResting() &&
        !DAT_145aa4388->bTransporting)
    {
        DAT_145aa4388->InterruptSleep();
        return;
    }

    if (apActor->IsPlayerResistingArrest())
    {
        TESFaction* pFaction = apActor->GetCrimeTrackingFaction();
        if (pFaction)
            pFaction->SetPCAnEnemy(true, true);
        EnterCombat(apActor, static_cast<Actor*>(DAT_145aa4388), 0);
        return;
    }

    if (!apActor->Request360LOS(static_cast<Actor*>(DAT_145aa4388), DETECTION_PRIORITY_NORMAL))
        return;

    if (pAlarmPackage->bForceGreet || QTalkingtoPC())
    {
        pAlarmPackage->bForceGreet = DAT_1458ceb30->bMenuOpen != false;
        return;
    }

    TESObjectREFR* pActorInDialogue = DAT_1458ceb30->GetActorIsInDialogue();
    if (pActorInDialogue)
    {
        Actor* pDialogueActor = pActorInDialogue->IsActor();
        if (!pDialogueActor || pDialogueActor->m_uFlags.GetBit(1u << 30))
        {
            pAlarmPackage->bForceGreet = true;
            return;
        }
        MenuTopicManager* pMenuTopicManager = DAT_1458ceb30; // Q14: the menu topic manager, kept for the bytes (the PDB lists no such local); 1409 B with it, 1406 B without
        pMenuTopicManager->SpeakerShutMenu(pActorInDialogue, DAT_145aa4388->GetCurrentScene(), true);
        return;
    }

    if (DAT_1458ceb30->bMenuOpen)
        return;

    apActor->StopCurrentDialogue(false);
    if (!apActor->SetDialoguewithPlayer(true, true, 0))
        return;
    bool bMoreFlag = (apActor->uiMoreFlags >> 3) & 1; // Q14: bit 3 of the actor's more flags, kept for the bytes (the PDB lists no such local); 1409 B with it, 1405 B without
    if (!bMoreFlag)
        return;
    apActor->GetCrimeTrackingFaction()->SetPCAnEnemy(false, false);
    DAT_145aa4388->pCurrentProcess->SetEndAlarm(true);
    DAT_1459d9dc8->StopCombatWithActor(static_cast<Actor*>(DAT_145aa4388));
    pAlarmPackage->bForceGreet = true;
}
}   // namespace f4m_140e7ec20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
