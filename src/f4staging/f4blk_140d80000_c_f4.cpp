// src/f4staging/f4blk_140d80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"

// @f4 0x140d8c020
namespace f4m_140d8c020 {
// src: PC_PDB_2019 0x140d8c020

// src: PDB 1.10.155 (field layouts, virtual slots and enumerators)
class Actor;
class ActorMover;
class ActiveEffect;
class TESObjectREFR;
class TESObjectCELL;
class TESPackage;
class NiAVObject;
class HandleManager;

enum PROCESS_TYPE {
    PROCESS_TYPE_HIGH, PROCESS_TYPE_MIDDLE_HIGH, PROCESS_TYPE_MIDDLE_LOW,
    PROCESS_TYPE_LOW, PROCESS_TYPE_COUNT
};
enum EXTRA_FLAGS_ENUM { EXTRA_FLAG_BLOCK_PLAYER_ACTIVATE = 2 };
enum PACKAGE_PROCEDURE_TYPE { PACKAGE_PROCEDURE_ESCORT_ACTOR = 8 };

class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM flag, bool set);
};

struct SpinLockGuard {
    BSSpinLock& lock;
    explicit SpinLockGuard(BSSpinLock& lock) : lock(lock) { lock.Lock(); }
    ~SpinLockGuard() { lock.Unlock(); }
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    bool operator==(T* pObject) const { return m_pObject == pObject; }
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount));
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int iBits;
    explicit BSUntypedPointerHandle(unsigned int bits) : iBits(bits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned int bits) : Handle(bits) {}
    NiPointer<T> get() const;
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};
template <class T, class Handle> inline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
template <class T> class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    BSSpinLock mLock;
    SinkArray pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void SetDelete(bool deleted);
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual TESObjectREFR* IsReference();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    const class TESFileArray* SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent {
    const char* strFullName;
};
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    enum CELL_STATE { CS_LOADINGDATA = 2 };
};

struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
struct PACK_SCHED_DATA {
    char eMonth, eDayOfWeek, cDate, cHour, cMin;
    int iDuration;
};
struct PackageEventAction {
    class TESIdleForm* pIdle;
    int eType;
    struct TopicSubtype { int eMode; unsigned int uiSpecificTopicID; } TopicSubtypeUnion;
};
class TESPackage : public TESForm {
public:
    PACKAGE_DATA PackData;
    class TESPackageData* pPackData;
    class PackageLocation* pPackLoc;
    class PackageTarget* pPackTarg;
    class BGSIdleCollection* pIdleCollection;
    PACK_SCHED_DATA packSched;
    class TESConditionItem* packConditions;
    class TESCombatStyle* pCombatStyle;
    class TESQuest* pOwnerQuest;
    PackageEventAction OnBegin, OnEnd, OnChange;
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSPointerHandle<Actor> ActorHandle;
struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    class ActorPackageData* pData;
    RefHandle hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
};
class AIProcess {
public:
    class MiddleLowProcessData* pMiddleLow;
    class MiddleHighProcessData* pMiddleHigh;
    class HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    class CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<class ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer, fDeathTime, fTrackedDamage;
    class TESBoundObject* pItemBeingUsed;
    struct AITimer { float fStartTime, fTargetTime; } fCombatDelayTimer;
    RefHandle hFollowTarget, hTarget, hGenericLocation, hGenericSecondLocation;
    class BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    RefHandle hPatrolLocation, hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags, ucProcessLevel;

    enum FADE_STATE { FADE_NORMAL = 0, FADE_OUT_DISABLE = 5, FADE_OUT_DELETE = 6 };
    TESForm* GetCurrentRetrieveTarget() const;
    FADE_STATE GetFadeState() const;
    TESPackage* FUN_140e2a710(); // GetPackageThatIsRunning
    RefHandle FUN_140e2a230() const;   // GetIdleTarget
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    class TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<class BSActiveGraphIfInactiveEvent>, public BSTEventSink<class BSAnimationGraphEvent>,
    public BSTEventSink<class InventoryListEvent>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<class ActorValueChangedEvent> {
public:
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Set3D(NiAVObject* root, bool);
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Disable();
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    class LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    bool GetEditorDead() const;
    bool FUN_1403f4da0() const; // GetPersistFlagValue
    void SetWantsDelete(bool value);
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    class SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    void Dispel(bool force);
};
class ActorState {
public:
    virtual ~ActorState();
    unsigned int nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4,
        nMeleeAttackState : 3, bTalkingToPlayer : 1, bForceRun : 1, bForceSneak : 1, bHeadTracking : 1;
    unsigned int bReanimating : 1, nWeaponState : 3, bWantBlocking : 1, bFlightBlocked : 1,
        nRecoil : 2, bAllowFlying : 1, bStaggered : 1, bInWrongProcessLevel : 1;
    void SetInWrongProcessLevel(bool value) { bInWrongProcessLevel = value; }
    bool GetInWrongProcessLevel() const { return bInWrongProcessLevel != 0; }
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<class BSMovementDataChangedEvent>, public BSTEventSink<class BSTransformDeltaEvent>,
    public BSTEventSink<class BSSubGraphActivationUpdate>, public BSTEventSink<class bhkCharacterMoveFinishEvent>,
    public BSTEventSink<class bhkNonSupportContactEvent>, public BSTEventSink<class bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<class MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<class PerkValueChangedEvent>, public BSTEventSource<class PerkEntryUpdatedEvent>,
    public BSTEventSource<class ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    class BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;

    ActorHandle GetHandle();
    bool ChangeProcessLevel(bool& abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    PROCESS_TYPE GetDesiredProcessLevel() const;
    void SetCommandState(bool command, bool immediate);
    bool MovetoHigh();
    bool MovetoMiddleHigh();
    bool MovetoMiddleLow();
    bool MovetoLow(bool immediate);
    ActorMover* GetCurrentActorMover() const;
    void StopMoving(float time);
    void DispelPermanentMagic(bool, bool, bool, bool, bool);
    ActiveEffect* CheckSummonedActor(bool);
};

class ProcessLists {
public:
    void AddReferenceUnique(ActorHandle handle, PROCESS_TYPE level);
    void RemoveReference(ActorHandle handle, PROCESS_TYPE level);
};
class TES { public: bool IsCellLoaded(TESObjectCELL* cell, bool); };
class BGSSaveLoadGame { public: void UnloadForm(TESForm* form, bool); };

extern BSSpinLock DAT_145ac6700;         // ChangeProcessLock
extern ProcessLists* DAT_1458cee98;      // ProcessLists::pinstanceS
extern Actor* DAT_1459d6fd0;
class PlayerCharacter : public Actor {
public:
    static PlayerCharacter* GetSingleton();
};
extern PlayerCharacter* DAT_145aa4388;
inline PlayerCharacter* PlayerCharacter::GetSingleton() { return DAT_145aa4388; }
extern TES* DAT_145aa4288;
extern BGSSaveLoadGame* DAT_145a73360;
extern uint32_t DAT_1438cce04;
extern const float DAT_142c48d60;

inline ActorHandle Actor::GetHandle() {
    if ((m_uiRefCount & 0x3ff) == 0)
        return ActorHandle(DAT_1438cce04);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
}

bool Actor::ChangeProcessLevel(bool& abDeleteMeOut, bool abImmediate, bool abNeedToAdd)
{
    SpinLockGuard guard(DAT_145ac6700);
    abDeleteMeOut = false;
    if (!pCurrentProcess)
        return false;

    PROCESS_TYPE current = static_cast<PROCESS_TYPE>(pCurrentProcess->ucProcessLevel);
    PROCESS_TYPE desired = GetEditorDead() ? PROCESS_TYPE_LOW : GetDesiredProcessLevel();
    if (current == desired) {
        if (abNeedToAdd) {
            if (GetInWrongProcessLevel()) {
                for (unsigned int i = 0; i < PROCESS_TYPE_COUNT; ++i) {
                    if (i != static_cast<unsigned int>(desired))
                        DAT_1458cee98->RemoveReference(GetHandle(), static_cast<PROCESS_TYPE>(i));
                }
                SetInWrongProcessLevel(false);
            }
            if (this != DAT_1459d6fd0)
                DAT_1458cee98->AddReferenceUnique(GetHandle(), desired);
        }
        return true;
    }

    if (current == PROCESS_TYPE_HIGH) {
        if (pCurrentProcess->GetCurrentRetrieveTarget()) {
            TESObjectREFR* target = pCurrentProcess->GetCurrentRetrieveTarget()->IsReference();
            if (target)
                target->spExtraList->SetExtraFlag(EXTRA_FLAG_BLOCK_PLAYER_ACTIVATE, false);
        }
        if (pCurrentProcess->GetFadeState() != AIProcess::FADE_NORMAL) {
            if (pCurrentProcess->GetFadeState() == AIProcess::FADE_OUT_DELETE) {
                if (!FUN_1403f4da0())
                    abDeleteMeOut = true;
                else
                    SetWantsDelete(true);
                Set3D(0, true);
                SetDelete(true);
                return false;
            }
            if (pCurrentProcess->GetFadeState() == AIProcess::FADE_OUT_DISABLE) {
                if (abImmediate) {
                    Set3D(0, true);
                    TESObjectREFR::Disable();
                } else {
                    Disable();
                }
                return false;
            }
        }
    }

    if (desired != PROCESS_TYPE_HIGH) {
        SetCommandState(false, false);
        TESPackage* package = pCurrentProcess->FUN_140e2a710();
        if (package && package->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_ESCORT_ACTOR &&
            pCurrentProcess->FUN_140e2a230().get() == PlayerCharacter::GetSingleton()) {
            GetCurrentActorMover();
            StopMoving(DAT_142c48d60);
        }
    }

    bool checkCell = false;
    switch (desired) {
    case PROCESS_TYPE_HIGH:
        MovetoHigh();
        break;
    case PROCESS_TYPE_MIDDLE_HIGH:
        MovetoMiddleHigh();
        break;
    case PROCESS_TYPE_MIDDLE_LOW:
        MovetoMiddleLow();
        checkCell = true;
        break;
    case PROCESS_TYPE_LOW:
        MovetoLow(false);
        checkCell = true;
        break;
    }

    if (checkCell && !FUN_1403f4da0()) {
        TESObjectCELL* cell = pParentCell;
        if (!(cell && (cell->cCellState == TESObjectCELL::CS_LOADINGDATA || DAT_145aa4288->IsCellLoaded(cell, false)))) {
            if (!CheckSummonedActor(true) && pParentCell) {
                DispelPermanentMagic(true, true, true, true, false);
                Dispel(false);
                DAT_145a73360->UnloadForm(this, false);
            }
            abDeleteMeOut = true;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140d8c020

// @f4 0x140d8c470
namespace f4m_140d8c470 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

enum EXTRA_FLAGS_ENUM {
    EXTRA_FLAG_0 = 0,
    EXTRA_FLAG_1 = 1,
    EXTRA_FLAG_2 = 2
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class HandleManager;
class Actor;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

// The handle every reference without a handle uses.
extern BSPointerHandle<Actor> DAT_1438cce04;

class ProcessLists {
public:
    void AddReference(BSPointerHandle<Actor> handle, PROCESS_TYPE level);
    void RemoveReference(BSPointerHandle<Actor> handle, PROCESS_TYPE level);
};

extern ProcessLists* DAT_1458cee98;
extern BSSpinLock DAT_145ac6700;

class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM flag, bool value);
};

class NiAVObject;
class TESObjectREFR;

class TESForm {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual TESObjectREFR* AsReference();
};

class AIProcess {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

    AIProcess();
    ~AIProcess();
    TESForm* GetCurrentRetrieveTarget() const;
    PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(processLevel); }

    char unknown00[0xdf];
    uint8_t processLevel;
    char unknownE0[0x8];
};

class TESObjectREFR : public TESForm {
public:
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void VirtualFunction061();
    virtual void VirtualFunction062();
    virtual void VirtualFunction063();
    virtual void VirtualFunction064();
    virtual void VirtualFunction065();
    virtual void VirtualFunction066();
    virtual void VirtualFunction067();
    virtual void VirtualFunction068();
    virtual void VirtualFunction069();
    virtual void VirtualFunction070();
    virtual void VirtualFunction071();
    virtual void VirtualFunction072();
    virtual void VirtualFunction073();
    virtual void VirtualFunction074();
    virtual void VirtualFunction075();
    virtual void VirtualFunction076();
    virtual void VirtualFunction077();
    virtual void VirtualFunction078();
    virtual void VirtualFunction079();
    virtual void VirtualFunction080();
    virtual void VirtualFunction081();
    virtual void VirtualFunction082();
    virtual void VirtualFunction083();
    virtual void VirtualFunction084();
    virtual void VirtualFunction085();
    virtual void VirtualFunction086();
    virtual void VirtualFunction087();
    virtual void VirtualFunction088();
    virtual void VirtualFunction089();
    virtual void VirtualFunction090();
    virtual void VirtualFunction091();
    virtual void VirtualFunction092();
    virtual void VirtualFunction093();
    virtual void VirtualFunction094();
    virtual void VirtualFunction095();
    virtual void VirtualFunction096();
    virtual void VirtualFunction097();
    virtual void VirtualFunction098();
    virtual void VirtualFunction099();
    virtual void VirtualFunction100();
    virtual void VirtualFunction101();
    virtual void VirtualFunction102();
    virtual void VirtualFunction103();
    virtual void VirtualFunction104();
    virtual void VirtualFunction105();
    virtual void VirtualFunction106();
    virtual void VirtualFunction107();
    virtual void VirtualFunction108();
    virtual void VirtualFunction109();
    virtual void VirtualFunction110();
    virtual void VirtualFunction111();
    virtual void VirtualFunction112();
    virtual void VirtualFunction113();
    virtual void VirtualFunction114();
    virtual void VirtualFunction115();
    virtual void VirtualFunction116();
    virtual void VirtualFunction117();
    virtual void VirtualFunction118();
    virtual void VirtualFunction119();
    virtual void VirtualFunction120();
    virtual void VirtualFunction121();
    virtual void VirtualFunction122();
    virtual void VirtualFunction123();
    virtual void VirtualFunction124();
    virtual void VirtualFunction125();
    virtual void VirtualFunction126();
    virtual void VirtualFunction127();
    virtual void VirtualFunction128();
    virtual void VirtualFunction129();
    virtual void VirtualFunction130();
    virtual void VirtualFunction131();
    virtual void VirtualFunction132();
    virtual void VirtualFunction133();
    virtual void VirtualFunction134();
    virtual void VirtualFunction135();
    virtual void Set3D(NiAVObject* object, bool queueAttach);
    virtual void VirtualFunction137();
    virtual void VirtualFunction138();
    virtual void VirtualFunction139();
    virtual NiAVObject* Get3D() const;

    bool GetEditorDead() const;

    char unknown08[0x20];
    uint32_t refCount;
    char unknown2C[0xd4];
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
public:
    bool ChangeProcessLevel(PROCESS_TYPE newLevel);
    bool MovetoHigh();
    bool MovetoMiddleHigh();
    bool MovetoMiddleLow();
    bool MovetoLow(bool force);

    BSPointerHandle<Actor> GetHandle() {
        if ((refCount & 0x3ff) == 0) {
            return DAT_1438cce04;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }
    PROCESS_TYPE GetCurrentProcessLevel() const {
        return currentProcess ? currentProcess->GetProcessLevel() : PROCESS_TYPE_NONE;
    }

    char unknown108[0x1f8];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d8c470
bool Actor::ChangeProcessLevel(PROCESS_TYPE newLevel)
{
    DAT_145ac6700.Lock();
    bool changed = false;
    if (newLevel == PROCESS_TYPE_NONE) {
        if (currentProcess) {
            PROCESS_TYPE oldLevel = currentProcess->GetProcessLevel();
            changed = true;
            DAT_1458cee98->RemoveReference(GetHandle(), oldLevel);
            Set3D(0, true);
            delete currentProcess;
            currentProcess = 0;
        }
    } else {
        if (!currentProcess) {
            currentProcess = new AIProcess();
            DAT_1458cee98->AddReference(GetHandle(), PROCESS_TYPE_LOW);
        }
        PROCESS_TYPE oldLevel = GetCurrentProcessLevel();
        if (oldLevel != newLevel) {
            if (oldLevel == PROCESS_TYPE_HIGH) {
                if (currentProcess->GetCurrentRetrieveTarget()) {
                    TESObjectREFR* target = currentProcess->GetCurrentRetrieveTarget()->AsReference();
                    if (target) {
                        target->extraList->SetExtraFlag(EXTRA_FLAG_2, false);
                    }
                }
            }
            if ((oldLevel == PROCESS_TYPE_HIGH || oldLevel == PROCESS_TYPE_MIDDLE_HIGH) &&
                (newLevel == PROCESS_TYPE_MIDDLE_LOW || newLevel == PROCESS_TYPE_LOW)) {
                if (!GetEditorDead() && Get3D()) {
                    Set3D(0, true);
                }
            }
            switch (newLevel) {
            case PROCESS_TYPE_HIGH:
                changed = MovetoHigh();
                break;
            case PROCESS_TYPE_MIDDLE_HIGH:
                changed = MovetoMiddleHigh();
                break;
            case PROCESS_TYPE_MIDDLE_LOW:
                changed = MovetoMiddleLow();
                break;
            case PROCESS_TYPE_LOW:
                changed = MovetoLow(false);
                break;
            }
        }
    }
    DAT_145ac6700.Unlock();
    return changed;
}
}   // namespace f4m_140d8c470

// @f4 0x140d8c870
#pragma push_macro("VSLOT")
namespace f4m_140d8c870 {
namespace InterfaceStrings
{
    const BSFixedString& QPauseMenu();
    const BSFixedString& QContainerMenu();
}

class UI;
extern UI* DAT_1458d0898;            // UI::pinstance

class UI
{
public:
    static UI* GetSingleton() { return DAT_1458d0898; }
    bool GetMenuOpen(const BSFixedString& arMenu);
};

extern const float DAT_145ac66f4;    // fBS2HkScale
extern const NiPoint3 DAT_145c08da0;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141db6400)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

#define VSLOT(n) virtual void VirtualSlot##n();

class Actor;

class bhkCharacterController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57)
    virtual void SetLinearVelocity(const hkVector4f& arVelocity);   // slot 58 (+0x1d0)

    hknpBSWorld* FUN_141d7f860();
    bool FUN_141d7fa50(const hkVector4f& arVelocity);   // SetAngularVelocity
    void SetImmobile(bool abImmobile);
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
    void SetEyeTrackingState(bool abEnable, Actor* apActor);
};

class TESRace
{
public:
    hkUint8 pad000[0x1a0];
    hkUint32 uiFlags;   // 1A0
    bool GetImmobile() const { return (uiFlags >> 9) & 1; }
};

struct DAT_145a73360_t
{
    hkUint8 pad000[0x360];
    hkUint32 uiFlags;   // 360
};
extern DAT_145a73360_t* DAT_145a73360;

// stand-in for NiTFlags<unsigned int, Actor>
template <class T, class OWNER>
class NiTFlags
{
public:
    void SetBit(T uiMask) { m_uFlags |= uiMask; }
    void SetFlag(T uiMask, bool abSet) { if (abSet) m_uFlags |= uiMask; else m_uFlags &= ~uiMask; }
    void ClearBit(T uiMask) { m_uFlags &= ~uiMask; }
    bool GetBit20() const { return (m_uFlags >> 20) & 1; }

    T m_uFlags;
};

class Actor;

class Actor
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    virtual void VirtualSlot100();   // +0x320
    VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual void* VirtualSlot140();   // +0x460

    void SetProcessMe(bool abFlags, bool abStopVoice);

    hkUint8 pad008[0x2d0 - 0x8];
    NiTFlags<unsigned int, Actor> m_uFlags;   // 2D0
    hkUint8 pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;      // 300
    hkUint8 pad308[0x418 - 0x308];
    TESRace* pRace;                  // 418
    bool IsImmobileRace() const { if (pRace) return pRace->GetImmobile(); return false; }
};

// src: PC_PDB_2019 0x140d8c870
void Actor::SetProcessMe(bool abFlags, bool abStopVoice)
{
    m_uFlags.SetFlag(2, abFlags);
    if (abFlags)
    {
        if (m_uFlags.GetBit20())
        {
            m_uFlags.ClearBit(0x100000);
            if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QPauseMenu()) && !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QContainerMenu()))
                VirtualSlot100();
        }
    }
    else if (abStopVoice)
    {
        m_uFlags.SetBit(0x100000);
        VirtualSlot99();
    }
    if (pCurrentProcess)
    {
        bhkCharacterController* pController = pCurrentProcess->GetCharController();
        if (pController)
        {
            bhkWorldLock lock(pController->FUN_141d7f860(), bhkWorldLock::kWrite);
            pController->SetImmobile(!abFlags || IsImmobileRace());
            hkVector4f velocity;
            velocity(0) = DAT_145ac66f4 * DAT_145c08da0.x;
            velocity(1) = DAT_145ac66f4 * DAT_145c08da0.y;
            velocity(2) = DAT_145ac66f4 * DAT_145c08da0.z;
            velocity(3) = 0.0f;
            pController->SetLinearVelocity(velocity);
            pController->FUN_141d7fa50(hkVector4f::getZero());
        }
    }
    if (VirtualSlot140())
        pCurrentProcess->SetEyeTrackingState(!((DAT_145a73360->uiFlags >> 1) & 1), this);
}
}   // namespace f4m_140d8c870
#pragma pop_macro("VSLOT")
