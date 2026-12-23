// src: PC_PDB_2019 0x140e2e200 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "ActorPackage.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "AITimer.h"

// Private stand-ins until include/ has the types.

class Actor;
class AIProcess;
class CombatController;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class HandleManager;
struct ObjectstoAcquire;
struct Owner_140e33e70;
class TESPackage;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_0 = 0 };
enum PACK_TARG_TYPE { PACK_TARG_TYPE_0 = 0, PACK_TARG_TYPE_3 = 3 };
enum PACK_LOC_TYPE { PACK_LOC_TYPE_3 = 3 };
enum PROCESS_TYPE { PROCESS_TYPE_3 = 3 };

#include "NiPointer.h"

class HandleManager
{
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

// Q14: stand-in for the engine's handle smart pointer: a NiPointer filled by the handle look-up.
template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() : NiPointer<TESObjectREFR>() {}
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) : NiPointer<TESObjectREFR>()
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    BSPointerHandleSmartPointer& operator=(const NiPointer<TESObjectREFR>& arPtr)
    {
        NiPointer<TESObjectREFR>::operator=(arPtr);
        return *this;
    }
};

// src: PDB 1.10.155 (the simple list node and its Remove)
template <class T>
class BSSimpleList
{
public:
    void Remove(const T& arItem, void (*apRemoveFunc)(BSSimpleList<T>*, void*), void* apArg);
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// src: PDB 1.10.155 (the bound object's virtuals up to the slot this function calls)
class TESBoundObject
{
public:
virtual ~TESBoundObject();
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
virtual bool unknown0f0();
};

// src: PDB 1.10.155 (TESObjectREFR's fields and methods; its further virtual slots named by offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject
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
virtual void unknownVirtual308();
virtual void unknown310();
virtual void unknown318();
virtual void unknown320();
virtual void unknown328();
virtual void unknown330();
virtual void unknown338();
virtual void unknown340();
virtual NiPoint3 unknown348();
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
virtual void unknown440(bool abArg, bool abArg2);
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
virtual void unknown630();
virtual void unknown638();
virtual void unknown640();
virtual void unknown648();
virtual void unknown650(NiPoint3* apLocation, bool abArg);
virtual void unknown658();
virtual void unknown660(bool abArg, bool abArg2);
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
virtual void unknown7c8();
virtual void unknown7d0();
virtual void unknown7d8();
virtual void unknown7e0();
virtual void unknown7e8();
virtual void unknown7f0();
virtual void unknown7f8();
virtual void unknown800();
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR* apReference, bool abArg1, bool abArg2, bool abArg3) const;
    static void MoveRefToNewSpace(TESObjectREFR* apReference, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

// src: PDB 1.10.155 (AIProcess's layout fields, from the shared header)
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
class CachedValues;
class BGSListForm;

// src: PDB 1.10.155 (Actor's fields and methods over TESObjectREFR, MagicTarget and ActorState)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR* apTarget);
    void SetHeading(float afHeading);
    void AlertAccompanyToPackageChange();
    bool SetPathfindingGoal(const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afArg, BSPathingAvoidNodeArray* apAvoidNodes);
    void EndInterruptPackage(bool abArg);
    PROCESS_TYPE GetCurrentProcessType() const;
    void SetRunOnceExtraPackage(TESPackage* apPackage, char acDay);

    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    uint64_t unk318;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    int GetTargValue() const;
};

// src: PDB 1.10.155 (TESPackage's fields and methods; its virtual slots named by offset)
class TESPackage
{
public:
virtual ~TESPackage();
virtual void unknownVirtual008();
virtual void unknown010();
virtual void unknown018();
virtual void unknown020();
virtual void unknown028();
virtual void unknownVirtual030();
virtual void unknownVirtual038();
virtual void unknownVirtual040();
virtual void unknownVirtual048();
virtual void unknownVirtual050();
virtual void unknownVirtual058();
virtual void unknownVirtual060();
virtual void unknownVirtual068();
virtual void unknownVirtual070();
virtual void unknownVirtual078();
virtual void unknownVirtual080();
virtual void unknownVirtual088();
virtual void unknownVirtual090();
virtual void unknownVirtual098();
virtual void unknownVirtual0a0();
virtual void unknownVirtual0a8();
virtual void unknownVirtual0b0();
virtual void unknownVirtual0b8();
virtual void unknownVirtual0c0();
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
virtual bool unknown250(Actor* apActor, bool abArg, float afArg, bool abArg2);
virtual bool unknown258(TESObjectREFR* apReference, Actor* apActor, bool abArg, float afArg, bool abArg2);
    int GetInitialTargetCount();
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    PackageLocation* GetPackageSecondLocation();
    void SetWaiting(bool abWaiting);
    bool GetOncePerDay();
    bool GetIsCreated();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint16_t unk020;
    uint8_t unknown022;
    uint8_t unknown023;
    signed char unknown024;
    uint8_t unk025;
    uint16_t unk026;
    uint64_t unk028;
    uint64_t unk030;
    PackageLocation* unknown038;
    PackageTarget* unknown040;
    uint64_t unk048;
    uint64_t unk050;
    int unknown058;
    uint32_t unk05c;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    int unknown0c0;
};

// src: PDB 1.10.155 (the classifiers and loaders this function calls)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abArg);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apArg);
};

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apReference, IO_TASK_PRIORITY aePriority, bool abArg);
};

class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    bool IsPlayerFollower(Actor* apActor);
    int GetNumberOfFollowers();
};

// src: PDB 1.10.155 (AIProcess's fields and methods)
class AIProcess
{
public:
    private:
    void UpdateLow(Actor* apActor);
    public:
    void ClearAll3DUpdateFlags();
    // Q14: the process's inline accessor for its current package (not a kept copy in the symbol map; always inlined).
    TESPackage* GetCurrentPackage() const { return CurrentPackage.pPackage; }
    bool CheckforNewPackage(Actor* apActor, bool abArg);
    void ClearCurrentDataforProcess(Actor* apActor);
    private:
    TESObjectREFR* GetLocationForPackage(Actor* apActor, TESPackage* apPackage, bool abArg);
    public:
    bool SetTargetForPackage(Actor* apActor);
    bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
    int GetProcedureIndexRunning() const;
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void SetProcedureIndexRunning(int aiIndex);
    void PackageDone(Actor* apActor, TESPackage* apPackage);
    void ProcessFlee(Actor* apActor);
    private:
    void ProcessFleeNonCombat_Low(Actor* apActor);
    public:
    void ProcessRemoveWorn(Actor* apActor, bool abArg);
    private:
    void ProcessNotify(Actor* apActor);
    public:
    void ProcessGuard(Actor* apActor);
    private:
    void ProcessFollow_Low(Actor* apActor);
    public:
    private:
    bool ProcessUseItem_Low_Generic(Actor* apActor);
    public:
    private:
    bool ProcessActivate_Low(Actor* apActor, bool abArg);
    public:
    private:
    void ProcessAcquire_Low(Actor* apActor);
    public:
    private:
    void ProcessAlarm_Low(Actor* apActor);
    public:
    private:
    void ProcessPursue_MiddleHigh(Actor* apActor, int aiArg);
    public:
    private:
    void ProcessPursue_Low(Actor* apActor, int aiArg);
    public:
    private:
    void ProcessMovementBlocked(Actor* apActor);
    public:
    private:
    void ProcessAmbushWait_Low(Actor* apActor);
    public:
    private:
    void ProcessEscort_Low(Actor* apActor);
    public:
    private:
    void ProcessCustom(Actor* apActor, bool abArg1, bool abArg2, float afArg);
    public:
    void CreateFollowforEscort(Actor* apActor, TESPackage* apPackage);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern TES* tes;
extern ModelLoader* DAT_1458cee90;
extern float DAT_145ac73e4;
extern unsigned int DAT_145ac73ec;
extern signed char DAT_145ac73e1;
extern int DAT_145ac73e8;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > DAT_1438cce04;
extern float DAT_145b5b6d0;
extern unsigned int DAT_14371af28;
extern void* DAT_1458d0ac0;
extern int* DAT_143797790[];

bool FUN_140daf860(Actor* apActor);
bool FUN_140daf800(Actor* apActor);
TESObjectCELL* FUN_14071a3c0(TESPackage* apPackage, Actor* apActor);
int FUN_140db8920(Actor* apActor);
char FUN_140d1dac0(void* apCalendar);
bool FUN_140daf7e0(Actor* apActor);
Owner_140e33e70* ReleaseOwner(Owner_140e33e70* apOwner, unsigned int auiFlags);

// Q14: stand-in for the engine's inline handle creation from a reference (a released reference gives the null handle).
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > CreateRefHandle(TESObjectREFR* apObject)
{
    if (apObject && (apObject->m_uiRefCount & 0x3ff) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

// Low-level processing of the actor's current package: sleeping and life-state handling, a new-package
// setup, then dispatch on the running procedure.
void AIProcess::UpdateLow(Actor* apActor)
{
    if (apActor->pCombatController && pPlayer->IsSleepingorResting())
        apActor->unknown800();

    if (apActor->nLifeState == 5)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef(apActor->GetCurrentTarget());
        apActor->SetCurrentTarget(0);
        if (sptargetRef)
        {
            apActor->unknown650(&sptargetRef->data.Location, true);
            TESObjectCELL* pCell = sptargetRef->pParentCell;
            TESObjectREFR::MoveRefToNewSpace(apActor, pCell, sptargetRef->GetWorldspace());
        }
        apActor->unknown660(true, true);
        ClearAll3DUpdateFlags();
        TESObjectCELL* pCell = apActor->pParentCell;
        if (pCell && tes->IsCellLoaded(pCell, false))
        {
            apActor->unknown440(false, true);
            ModelLoader* pLoader = DAT_1458cee90;
            pLoader->QueueReference(apActor, tes->GetCellPriority(pCell, 0), false);
        }
        return;
    }
    else if (apActor->nLifeState == 3)
    {
        AIProcess* pAIProcess = apActor->pCurrentProcess; 
        pAIProcess->fHourLastProcessed = DAT_145ac73e4;
        pAIProcess->fTimeAdjustmentsMade = 0;
        pAIProcess->iDateLastProcessed = (DAT_145ac73ec << 4 | (unsigned int)DAT_145ac73e8) << 9 | (signed char)DAT_145ac73e1;
        return;
    }

    TESPackage* pPackage = CurrentPackage.pPackage;
    bool bNewPackage = false;
    if (CheckforNewPackage(apActor, false))
    {
        bNewPackage = true;
        ClearCurrentDataforProcess(apActor);
        apActor->AlertAccompanyToPackageChange();
        if (CurrentPackage.pPackage)
        {
            TESObjectREFR* pLocation = GetLocationForPackage(apActor, CurrentPackage.pPackage, false);
            hGenericLocation = CreateRefHandle(pLocation);
        }
        pPackage = CurrentPackage.pPackage;
        if (pPackage)
        {
            PackageTarget* pPkgTarget = pPackage->unknown040;
            if (pPkgTarget && (int)pPkgTarget->GetTargType() != 0 && (int)pPkgTarget->GetTargType() != 3)
                iNumberItemsActivate = pPackage->GetInitialTargetCount();
        }
    }

    bool bPathingFailed = bSkippedTimeStampForPathing && FUN_140daf860(apActor);

    if (pPackage && pPackage->unknown0c0 != -1 && (pPackage->unknown022 & 1) == 0)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGenericLocation, spref);
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (!sptarget)
        {
            SetTargetForPackage(apActor);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        }
        TESObjectREFR* pTarget = sptarget;
        if (CanProcessPackage(apActor, CurrentPackage.pPackage))
        {
            int iProcType = CurrentPackage.pPackage->unknown0c0;
            switch (DAT_143797790[iProcType][GetProcedureIndexRunning()])
            {
            case 0:
                sptargetRef = spref;
                if (!CurrentPackage.pPackage->unknown250(apActor, false, -1.0f, false))
                {
                    if (!FUN_140daf800(apActor))
                    {
                        if (!apActor->SetPathfindingGoal(GetCurrentPackage()->GetLocationCoord(apActor), FUN_14071a3c0(GetCurrentPackage(), apActor), GetCurrentPackage()->GetLocationWorld(apActor), -1.0f, 0))
                            break;
                    }
                    if (FUN_140db8920(apActor) != 3)
                        break;
                    if (!CurrentPackage.pPackage->unknown250(apActor, false, -1.0f, false))
                        break;
                    AddToProcedureIndexRunning(apActor, 1);
                    if ((sptargetRef && sptargetRef->data.pObjectReference->unknown0f0()) ||
                        (CurrentPackage.pPackage->unknown038 && (int)CurrentPackage.pPackage->unknown038->GetLocType() == 3))
                    {
                        apActor->SetHeading(sptargetRef ? sptargetRef->data.Angle.z : apActor->unknown348().z);
                    }
                    break;
                }
                else
                {
                    if ((sptargetRef && sptargetRef->data.pObjectReference->unknown0f0()) ||
                        (CurrentPackage.pPackage->unknown038 && (int)CurrentPackage.pPackage->unknown038->GetLocType() == 3))
                    {
                        apActor->SetHeading(sptargetRef ? sptargetRef->data.Angle.z : apActor->unknown348().z);
                    }
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
            case 53:
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 40:
                AddToProcedureIndexRunning(apActor, 2);
                break;
            case 9:
                ProcessFlee(apActor);
                break;
            case 33:
                ProcessFleeNonCombat_Low(apActor);
                break;
            case 34:
                ProcessRemoveWorn(apActor, true);
                break;
            case 25:
                ProcessNotify(apActor);
                break;
            case 46:
                ProcessGuard(apActor);
                break;
            case 6:
            case 26:
                ProcessFollow_Low(apActor);
                break;
            case 27:
            case 49:
                ProcessUseItem_Low_Generic(apActor);
                break;
            case 16:
                if (pTarget && pTarget != pPlayer)
                {
                    TESObjectREFR* pReference = (pTarget->cFormType == 0x41) ? pTarget : 0;
                    if (pReference)
                        CreateFollowforEscort(apActor, CurrentPackage.pPackage);
                }
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 13:
                ProcessActivate_Low(apActor, false);
                break;
            case 3:
                ProcessAcquire_Low(apActor);
                break;
            case 11:
                apActor->EndInterruptPackage(false);
                break;
            case 48:
                if (pTarget)
                {
                    TESObjectREFR* pReference = (pTarget->cFormType == 0x41) ? pTarget : 0;
                    if (pReference)
                    {
                        NiPointer<TESObjectREFR> spReference(pReference);
                        if (!CurrentPackage.pPackage->GetPackageSecondLocation() || CurrentPackage.pPackage->unknown258(pReference, apActor, false, -1.0f, true))
                            ProcessActivate_Low(apActor, true);
                    }
                }
                break;
            case 8:
                ProcessAlarm_Low(apActor);
                break;
            case 14:
                if (pMiddleHigh)
                    ProcessPursue_MiddleHigh(apActor, 0);
                else
                    ProcessPursue_Low(apActor, 0);
                break;
            case 2:
                ProcessActivate_Low(apActor, true);
                break;
            case 1:
                if (CurrentPackage.pPackage->unknown0c0 == 0x18)
                    AddToProcedureIndexRunning(apActor, -1);
                break;
            case 50:
                ProcessMovementBlocked(apActor);
                break;
            case 29:
                ProcessAmbushWait_Low(apActor);
                break;
            case 12:
                if (!pTarget)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                if ((uint8_t)(pTarget->iFormFlags >> 5) & 1)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                if (pPackage->unknown022 & 1)
                {
                    if (!pPlayer->IsPlayerFollower(apActor))
                    {
                        int iMaxFollowers = (int)DAT_14371af28;
                        if (pPlayer->GetNumberOfFollowers() < iMaxFollowers)
                            CurrentPackage.pPackage->SetWaiting(false);
                    }
                    break;
                }
                if (pPackage->unknown024 == 0x1c)
                    break;
                if (pPackage->unknown024 == 1)
                {
                    int iValue = pPackage->unknown040->GetTargValue();
                    if (!(apActor->GetDistanceSqFromReference(pTarget, false, false, true) > (float)iValue * (float)iValue))
                        AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                pPackage->unknown040->GetTargValue();
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 7:
            {
                int iSubType = CurrentPackage.pPackage->unknown024;
                if (iSubType == 1 || iSubType == 2 || iSubType == 7 || iSubType == 22)
                    ProcessEscort_Low(apActor);
                break;
            }
            case 52:
                ProcessCustom(apActor, bNewPackage, false, DAT_145b5b6d0);
                break;
            case 55:
                ProcessCustom(apActor, bNewPackage, true, DAT_145b5b6d0);
                break;
            }
        }

        if ((int)apActor->GetCurrentProcessType() == 3 && CurrentPackage.pPackage)
        {
            int iDoneProcType = CurrentPackage.pPackage->unknown0c0;
            if (DAT_143797790[iDoneProcType][GetProcedureIndexRunning()] == 55)
        {
            if ((ucLowProcessFlags & 0x20) == 0)
            {
                PackageDone(apActor, CurrentPackage.pPackage);
                ucLowProcessFlags |= 0x20;
            }
            ucLowProcessFlags &= ~4;
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->unknown0c0 == 0 && !CurrentPackage.pPackage->unknown250(apActor, false, -1.0f, false))
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetOncePerDay())
            {
                TESPackage* pOncePkg = CurrentPackage.pPackage;
                apActor->SetRunOnceExtraPackage(pOncePkg, (char)FUN_140d1dac0(DAT_1458d0ac0));
            }
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetIsCreated())
                apActor->EndInterruptPackage(false);
            if (pAcquireObject)
                ReleaseOwner((Owner_140e33e70*)pAcquireObject, 1);
            pAcquireObject = 0;
            ObjectstoAcquire* pobj;
            while (ObjectList.m_pkNext || ObjectList.m_item)
            {
                pobj = ObjectList.m_item;
                if (pobj)
                    ReleaseOwner((Owner_140e33e70*)pobj, 1);
                ObjectList.Remove(pobj, 0, 0);
            }
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->unknown058 == 0)
            {
                TESPackage* pSavedPackage = CurrentPackage.pPackage;
                CheckforNewPackage(apActor, true);
                if (pSavedPackage != CurrentPackage.pPackage)
                    SetProcedureIndexRunning(0);
            }
            }
        }
    }

    if (FUN_140daf7e0(apActor) && !bPathingFailed)
    {
        bSkippedTimeStampForPathing = true;
    }
    else
    {
        AIProcess* pAIProcess = apActor->pCurrentProcess; 
        pAIProcess->fHourLastProcessed = DAT_145ac73e4;
        pAIProcess->fTimeAdjustmentsMade = 0;
        pAIProcess->iDateLastProcessed = (DAT_145ac73ec << 4 | (unsigned int)DAT_145ac73e8) << 9 | (signed char)DAT_145ac73e1;
        bSkippedTimeStampForPathing = false;
    }
}
