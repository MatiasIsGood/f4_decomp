// src/f4staging/f4blk_140d80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140d81060
namespace f4m_140d81060 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_ACTOR = 0x6d };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return uiHandle != arOther.uiHandle; }
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
};

class TESObjectREFR;
class Actor;
class BGSDialogueBranch;

enum PTYPE { PTYPE_MOVEMENT_BLOCKED = 0x24, PTYPE_COMMAND = 0x18 };
enum DIALOGUE_TYPE { DIALOGUE_TYPE_MISC = 4 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_MOVEMENT_BLOCKED = 0x18 };
enum COMMAND_TYPE { COMMAND_TYPE_NONE = 0 };

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void CalculateProcedureType(TESObjectREFR* apTarget);
    void CopyAllFlags(TESPackage* apSource);

    char pad00[0x20];
    uint32_t uiPackFlags;
    uint8_t cPackageType;
};

struct ActorPackage
{
    char pad00[0x20];
    TESPackage* pPackage;
};

enum PROCESS_LEVEL { PROCESS_LEVEL_NONE = -1, PROCESS_LEVEL_HIGH = 0, PROCESS_LEVEL_MIDDLE_HIGH = 1, PROCESS_LEVEL_MIDDLE_LOW = 2 };

class AIProcess
{
public:
    COMMAND_TYPE QCommandType();
    TESPackage* GetCommandPackage() const;
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;
    bool ProcessGreet(Actor* apSpeaker, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abComplete, bool abCheckTopics, bool abForce);
    void SetCommandType(COMMAND_TYPE aeType);
    bool IsRunningRunOnce() const;
    TESPackage* FUN_140e2a710();

    char pad00[0x20];
    TESPackage* pCurrentPackage;
    char pad28[0xdf - 0x28];
    uint8_t cProcessLevel;

    int GetProcessLevel() const { return cProcessLevel; }
};

bool HasOptionalByteAt10Offset575(const unsigned char* const* apProcess);

class PlayerCharacter;

class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097(bool abArg);
    virtual void Slot098();
    virtual void Slot099();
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
    virtual void Slot136();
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
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual void Slot199();
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual void Slot204();
    virtual void Slot205();
    virtual void Slot206();
    virtual void Slot207();
    virtual void Slot208();
    virtual void Slot209();
    virtual void Slot210();
    virtual void Slot211();
    virtual void Slot212();
    virtual void Slot213();
    virtual void Slot214();
    virtual void Slot215();
    virtual void Slot216();
    virtual void Slot217();
    virtual void Slot218();
    virtual void Slot219();
    virtual void Slot220();
    virtual void Slot221();
    virtual void Slot222();
    virtual void Slot223();
    virtual void Slot224();
    virtual void Slot225();
    virtual void Slot226();
    virtual void Slot227();
    virtual void Slot228();
    virtual void Slot229();
    virtual void Slot230();
    virtual void Slot231();
    virtual void Slot232();
    virtual void Slot233();
    virtual void Slot234();
    virtual void Slot235();
    virtual void Slot236();
    virtual void Slot237();
    virtual void Slot238();
    virtual void Slot239();
    virtual void Slot240();
    virtual void Slot241();
    virtual void Slot242();
    virtual void Slot243();
    virtual void Slot244();
    virtual void Slot245();
    virtual void Slot246();
    virtual void Slot247();
    virtual void Slot248();
    virtual void Slot249();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);
};

class Actor : public TESObjectREFR
{
public:
    void InitiateMovementBlockedPackage();
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void StopMoving(float afDelta);
    bool IsInActiveCombat() const;

    PROCESS_LEVEL GetProcessLevel() const { return currentProcess ? (PROCESS_LEVEL)currentProcess->cProcessLevel : PROCESS_LEVEL_NONE; }
    uint32_t GetLifeState() const { return (uiActorStateFlags >> 14) & 7; }

    char pad08[0x130 - 8];
    uint32_t uiActorStateFlags;
    char pad134[0x300 - 0x134];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
};

extern PlayerCharacter* DAT_145aa4388;
extern const float DAT_142c48d60;
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;

// src: PC_PDB_2019 0x140d81060
void Actor::InitiateMovementBlockedPackage()
{
    AutoMemContext context(MEM_CONTEXT_ACTOR);
    TESPackage* pPackage = currentProcess ? currentProcess->pCurrentPackage : 0;
    if (DAT_145aa4388->GetActorDoingPlayerCommand() == this && currentProcess->QCommandType() && currentProcess->GetCommandPackage() && currentProcess->FUN_140e2a230() != DAT_145aa4390)
    {
        Slot097(false);
        currentProcess->ProcessGreet(this, DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_MOVEMENT_BLOCKED, DAT_145aa4388, 0, false, false, true, false);
        currentProcess->SetCommandType(COMMAND_TYPE_NONE);
        EvaluatePackage(false, false);
    }
    else if (!pPackage || pPackage->cPackageType != PTYPE_MOVEMENT_BLOCKED)
    {
        uint32_t uiLifeState = GetLifeState();
        if (uiLifeState == 0 || uiLifeState == 5)
        {
            if (currentProcess && HasOptionalByteAt10Offset575((const unsigned char* const*)currentProcess))
                return;
            if (currentProcess->IsRunningRunOnce())
                return;
            if (currentProcess)
            {
                TESPackage* pRunning = currentProcess->FUN_140e2a710();
                if (pRunning && pRunning->cPackageType == PTYPE_COMMAND)
                    return;
            }
            if (IsInActiveCombat())
                return;
            StopMoving(DAT_142c48d60);
            TESPackage* pNewPackage = TESPackage::CreatePackage(PTYPE_MOVEMENT_BLOCKED);
            pNewPackage->CalculateProcedureType(0);
            if (currentProcess->pCurrentPackage)
                pNewPackage->CopyAllFlags(currentProcess->pCurrentPackage);
            if (GetProcessLevel() > PROCESS_LEVEL_MIDDLE_HIGH)
            {
                pNewPackage->uiPackFlags |= 4;
                PutCreatedPackage(pNewPackage, false, false, false);
            }
            else
                PutCreatedPackage(pNewPackage, true, true, false);
        }
    }
}
}   // namespace f4m_140d81060

// @f4 0x140d812f0
namespace f4m_140d812f0 {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x08];
    uint32_t formFlags;
    uint32_t formID;
    char pad18[0x08];
};

class TESObjectCELL : public TESForm {
public:
    bool IsAttached() const { return (formFlags >> 13) & 1; }
};

class TESObjectREFR;

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR* apRef);

    uint32_t eLocType;
    uint32_t iRadius;
    void* pData;
};

enum PTYPE {
    PTYPE_LAND = 0x27
};

class TESPackage {
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);
    void FUN_140718fd0(int aeSpeed);

    void SetPackFlag(uint16_t auiFlag, bool abSet)
    {
        if (abSet)
            usPackFlags |= auiFlag;
        else
            usPackFlags &= ~auiFlag;
    }

    char pad00[0x20];
    uint32_t iPackFlags;
    char pad24[0x06];
    uint16_t usPackFlags;
    char pad2c[0x94];
    uint32_t eProcedureType;
};

extern int DAT_14372bb98;

class AIProcess {
public:
    void ComputeLastTimeProcessed();

    char pad00[0xdf];
    uint8_t ucProcessLevel;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetType() const;

    uint32_t uiRefCount;
};

class PathingRequestFlyLand {
public:
    static uint32_t FUN_140795140();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arRequest) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void Unk0EF();
    virtual void Unk0F0();
    virtual void Unk0F1();
    virtual void Unk0F2();
    virtual void Unk0F3();
    virtual void Unk0F4();
    virtual void Unk0F5();
    virtual void Unk0F6();
    virtual void Unk0F7();
    virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void InitiatePackage(TESPackage* apPackage, bool abA, bool abB, bool abC);

    char pad20[0x98];
    TESObjectCELL* pParentCell;
    char padc0[0x50];
};

class Actor : public TESObjectREFR {
public:
    void InitiateLandingPackage(TESObjectREFR* apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest, bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
    ActorMover* GetCurrentActorMover() const;
    void ClearPath();
    void WarpActorAndFollowers(TESObjectREFR* apTarget, bool abA, bool abB, bool abC);
    void StopFlight(bool abImmediate);

    char pad110[0x1f0];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d812f0
void Actor::InitiateLandingPackage(TESObjectREFR* apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest, bool abUseFlightHeightOffset, bool abProceduralCrashLandC)
{
    MemoryContextScope context(0x6d);
    if (pParentCell && pParentCell->IsAttached() && pCurrentProcess) {
        if (pCurrentProcess->ucProcessLevel <= 1) {
            TESPackage* ppackage = TESPackage::CreatePackage(PTYPE_LAND);
            ppackage->SetPackFlag(0x800, abAllowSearch);
            ppackage->SetPackFlag(0x8000, abAllowSearchNearDest);
            ppackage->SetPackFlag(0x1000, abUseFlightHeightOffset);
            if (abProceduralCrashLandC) {
                ppackage->usPackFlags |= 0x2000;
                ppackage->iPackFlags |= 0x100000;
            } else {
                ppackage->usPackFlags &= ~0x2000;
                ppackage->iPackFlags &= ~0x100000;
            }
            ppackage->iPackFlags &= ~2;
            ppackage->iPackFlags |= 0x2004;
            ppackage->FUN_140718fd0(DAT_14372bb98);
            if (apLandingMarker) {
                PackageLocation loc;
                loc.SetLocReference(apLandingMarker);
                ppackage->SetPackageLocation(&loc);
            }
            ppackage->eProcedureType = 0x2f;
            pCurrentProcess->ComputeLastTimeProcessed();
            InitiatePackage(ppackage, true, true, false);
            BSTSmartPointer<BSPathingRequest> sprequest;
            GetCurrentActorMover()->GetCurrentRequest(sprequest);
            if (sprequest.pPtr && sprequest->GetType() == PathingRequestFlyLand::FUN_140795140())
                ClearPath();
        } else {
            if (apLandingMarker)
                WarpActorAndFollowers(apLandingMarker, false, false, true);
            StopFlight(true);
        }
    }
}
}   // namespace f4m_140d812f0

// @f4 0x140d81530
namespace f4m_140d81530 {
class Actor;
class PackageLocation;

enum MEM_CONTEXT { kActorPackageMemory = 0x6d };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
private:
    MEM_CONTEXT previous;
};

enum PTYPE { kFlyLand = 0x27 };
enum PACKAGE_PROCEDURE_TYPE { kFlyLandProcedure = 0x2f };

class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4, kAlwaysRun = 0x2000 };
    static TESPackage* CreatePackage(PTYPE);
    void SetPackageLocation(const PackageLocation*);

    char formFields[0x20];
    uint32_t packFlags;
    char beforeFlightFlags[6];
    uint16_t flightFlags;
    char beforeProcedure[0xc0 - 0x2c];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

class AIProcess {
public:
    void ComputeLastTimeProcessed();
};

struct BSIntrusiveRefCounted {
    mutable volatile long refCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetType() const;
    long DecRefCount() { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount {
    template<class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() { Policy::Release(ptr); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>&) const;
};

class TESObjectCELL {
public:
    bool IsSkyCell() const { return ((formFlags >> 13) & 1) != 0; }
private:
    char beforeFormFlags[0x10];
    uint32_t formFlags;
};

class TESObjectREFR {
protected:
    struct VTable {
        void* beforeSetPackage[0x7d0 / sizeof(void*)];
        void (*SetPackage)(Actor*, TESPackage*, bool, bool, bool);
    };
    const VTable* vtable;
    char beforeParentCell[0xb8 - sizeof(void*)];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    void InitiateLandingPackageAtLocation(const PackageLocation*, bool, bool, bool);
    ActorMover* GetCurrentActorMover() const;
    void ClearPath();
private:
    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

extern "C" const int DAT_14372bb98;
extern "C" void FUN_140718fd0(TESPackage*, int);
extern "C" uint32_t FUN_140795140();

// src: PC_PDB_2019 0x140d81530
void Actor::InitiateLandingPackageAtLocation(const PackageLocation* location, bool landImmediately, bool avoidCombat,
                                             bool useExactLocation)
{
    AutoMemContext context(kActorPackageMemory);
    if (!parentCell || !parentCell->IsSkyCell())
        return;

    TESPackage* package = TESPackage::CreatePackage(kFlyLand);
    if (landImmediately)
        package->flightFlags |= 0x0800;
    else
        package->flightFlags &= ~0x0800;
    if (avoidCombat)
        package->flightFlags |= 0x8000;
    else
        package->flightFlags &= ~0x8000;
    if (useExactLocation)
        package->flightFlags |= 0x1000;
    else
        package->flightFlags &= ~0x1000;
    package->packFlags &= ~TESPackage::kMustReachLocation;
    package->packFlags |= TESPackage::kMustComplete;
    package->SetPackageLocation(location);
    package->packFlags |= TESPackage::kAlwaysRun;
    package->procedureType = kFlyLandProcedure;
    FUN_140718fd0(package, DAT_14372bb98);
    pCurrentProcess->ComputeLastTimeProcessed();
    vtable->SetPackage(this, package, true, true, false);

    BSTSmartPointer<BSPathingRequest> request;
    GetCurrentActorMover()->GetCurrentRequest(request);
    if (BSPathingRequest* path = request.get()) {
        if (path->GetType() == FUN_140795140())
            ClearPath();
    }
}
}   // namespace f4m_140d81530

// @f4 0x140d81840
namespace f4m_140d81840 {
class Actor;
class TESObjectREFR;
class TESCombatStyle;
class TESQuest;
class IPackageDataAIWorldLocationHandle;
class TESCustomPackageData;
class TESPackage;

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

enum PTYPE { kCustomPackage = 0x12 };
enum PACKAGE_PROCEDURE_TYPE { kWarnToLeaveProcedure = 0x31 };

extern "C" void FUN_140718f90(TESPackage* package, TESQuest* ownerQuest);

class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4, kNoCombatAlert = 1u << 23 };

    static TESPackage* CreatePackage(PTYPE type);
    void SetPackType(PTYPE type);
    TESCustomPackageData* GetCustomPackageData() const;

    bool GetNoCombatAlert() const { return ((packFlags >> 23) & 1) != 0; }

    char beforePackFlags[0x20];
    unsigned int packFlags;
    char beforeCombatStyle[0x68 - 0x24];
    TESCombatStyle* pCombatStyle;
    TESQuest* pOwnerQuest;
    char beforeProcedure[0xc0 - 0x78];
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;
};

class TESCustomPackageData {
public:
    void BuildWarnToLeaveProcedureTree();
    void InitWarnToLeavePackageData(Actor* target, const IPackageDataAIWorldLocationHandle* destination);
};

struct ActorPackage {
    char beforePackage[8];
    TESPackage* pPackage;
};

class AIProcess {
public:
    void SetActionHeadTrackTarget(Actor* actor, TESObjectREFR* target);

    char beforeCurrentPackage[0x18];
    ActorPackage CurrentPackage;
};

class TESObjectREFR {
protected:
    struct VTable {
        void* beforeSetPackage[0x7d0 / sizeof(void*)];
        void (*SetPackage)(Actor*, TESPackage*, bool, bool, bool);
    };
    const VTable* vtable;
};

class Actor : public TESObjectREFR {
public:
    void InitiateWarnToLeavePackage(Actor* target, const IPackageDataAIWorldLocationHandle* destination);
    void StopMoving(float speed);

private:
    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d81840
void Actor::InitiateWarnToLeavePackage(Actor* target, const IPackageDataAIWorldLocationHandle* destination)
{
    ScopedMemoryContext context(0x6d);
    AIProcess* process = pCurrentProcess;
    TESPackage* currentPackage = process ? process->CurrentPackage.pPackage : nullptr;
    TESPackage* package = TESPackage::CreatePackage(kCustomPackage);
    package->SetPackType(kCustomPackage);
    package->packFlags |= TESPackage::kMustReachLocation | TESPackage::kMustComplete;
    if (currentPackage) {
        package->pCombatStyle = currentPackage->pCombatStyle;
        if (currentPackage->GetNoCombatAlert())
            package->packFlags |= TESPackage::kNoCombatAlert;
        else
            package->packFlags &= ~TESPackage::kNoCombatAlert;
        FUN_140718f90(package, currentPackage->pOwnerQuest);
    }
    package->GetCustomPackageData()->BuildWarnToLeaveProcedureTree();
    package->GetCustomPackageData()->InitWarnToLeavePackageData(target, destination);
    package->ePROCEDURE_TYPE = kWarnToLeaveProcedure;
    vtable->SetPackage(this, package, true, true, false);
    if (process)
        process->SetActionHeadTrackTarget(this, target);
    StopMoving(1.0f);
}
}   // namespace f4m_140d81840

// @f4 0x140d81990
namespace f4m_140d81990 {
class TESCustomPackageData;
class IPackageDataAIWorldLocationHandle;

enum PTYPE { PTYPE_KEEP_AN_EYE_ON = 0x12 };

class TESPackage {
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    TESCustomPackageData* GetCustomPackageData() const;

    void* vtbl;                 // +0x00
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iPackFlags;        // +0x20
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;             // +0x68
    uint64_t unk70;             // +0x70
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint32_t unkc0;             // +0xc0
};

void FUN_140718f90(TESPackage* apPackage, uint64_t aValue);

class TESCustomPackageData {
public:
    void BuildKeepAnEyeOnProcedureTree();
    void InitKeepAnEyeOnPackageData(class Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);
};

struct ActorPackage {
    BSSpinLock PackageLock;     // +0x00
    TESPackage* pPackage;       // +0x08
};

class Actor;
class TESObjectREFR;

class AIProcess {
public:
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);

    void* pMiddleLow;           // +0x00
    void* pMiddleHigh;          // +0x08
    void* pHigh;                // +0x10
    ActorPackage CurrentPackage; // +0x18
};

class TESObjectREFR {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b();
    virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b(); virtual void v01c(); virtual void v01d();
    virtual void v01e(); virtual void v01f(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v02a(); virtual void v02b(); virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v03a(); virtual void v03b();
    virtual void v03c(); virtual void v03d(); virtual void v03e(); virtual void v03f(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v04a(); virtual void v04b(); virtual void v04c(); virtual void v04d();
    virtual void v04e(); virtual void v04f(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v05a(); virtual void v05b(); virtual void v05c(); virtual void v05d(); virtual void v05e(); virtual void v05f();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065();
    virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v06a(); virtual void v06b();
    virtual void v06c(); virtual void v06d(); virtual void v06e(); virtual void v06f(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v07a(); virtual void v07b(); virtual void v07c(); virtual void v07d();
    virtual void v07e(); virtual void v07f(); virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v08a(); virtual void v08b(); virtual void v08c(); virtual void v08d(); virtual void v08e(); virtual void v08f();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v09a(); virtual void v09b();
    virtual void v09c(); virtual void v09d(); virtual void v09e(); virtual void v09f(); virtual void v0a0(); virtual void v0a1();
    virtual void v0a2(); virtual void v0a3(); virtual void v0a4(); virtual void v0a5(); virtual void v0a6(); virtual void v0a7();
    virtual void v0a8(); virtual void v0a9(); virtual void v0aa(); virtual void v0ab(); virtual void v0ac(); virtual void v0ad();
    virtual void v0ae(); virtual void v0af(); virtual void v0b0(); virtual void v0b1(); virtual void v0b2(); virtual void v0b3();
    virtual void v0b4(); virtual void v0b5(); virtual void v0b6(); virtual void v0b7(); virtual void v0b8(); virtual void v0b9();
    virtual void v0ba(); virtual void v0bb(); virtual void v0bc(); virtual void v0bd(); virtual void v0be(); virtual void v0bf();
    virtual void v0c0(); virtual void v0c1(); virtual void v0c2(); virtual void v0c3(); virtual void v0c4(); virtual void v0c5();
    virtual void v0c6(); virtual void v0c7(); virtual void v0c8(); virtual void v0c9(); virtual void v0ca(); virtual void v0cb();
    virtual void v0cc(); virtual void v0cd(); virtual void v0ce(); virtual void v0cf(); virtual void v0d0(); virtual void v0d1();
    virtual void v0d2(); virtual void v0d3(); virtual void v0d4(); virtual void v0d5(); virtual void v0d6(); virtual void v0d7();
    virtual void v0d8(); virtual void v0d9(); virtual void v0da(); virtual void v0db(); virtual void v0dc(); virtual void v0dd();
    virtual void v0de(); virtual void v0df(); virtual void v0e0(); virtual void v0e1(); virtual void v0e2(); virtual void v0e3();
    virtual void v0e4(); virtual void v0e5(); virtual void v0e6(); virtual void v0e7(); virtual void v0e8(); virtual void v0e9();
    virtual void v0ea(); virtual void v0eb(); virtual void v0ec(); virtual void v0ed(); virtual void v0ee(); virtual void v0ef();
    virtual void v0f0(); virtual void v0f1(); virtual void v0f2(); virtual void v0f3(); virtual void v0f4(); virtual void v0f5();
    virtual void v0f6(); virtual void v0f7(); virtual void v0f8(); virtual void v0f9();
};

class Actor : public TESObjectREFR {
public:
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);

    void InitiateKeepAnEyeOnPackage(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);

    uint8_t unk08[0x2f8];
    AIProcess* pCurrentProcess; // +0x300
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) { uiPrevious = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x140d81990
void Actor::InitiateKeepAnEyeOnPackage(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                       const IPackageDataAIWorldLocationHandle* apUntilWithinLoc)
{
    MemoryContextScope Context(0x6d);

    AIProcess* pProcess = pCurrentProcess;
    TESPackage* pCurrent = pProcess ? pProcess->CurrentPackage.pPackage : 0;

    TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_KEEP_AN_EYE_ON);
    pPackage->SetPackType(PTYPE_KEEP_AN_EYE_ON);
    pPackage->iPackFlags |= 6;
    if (pCurrent) {
        pPackage->unk68 = pCurrent->unk68;
        if ((uint8_t)(pCurrent->iPackFlags >> 23) & 1)
            pPackage->iPackFlags |= 0x800000;
        else
            pPackage->iPackFlags &= ~0x800000u;
        FUN_140718f90(pPackage, pCurrent->unk70);
    }
    pPackage->unkc0 = 0x30;
    pPackage->GetCustomPackageData()->BuildKeepAnEyeOnProcedureTree();
    pPackage->GetCustomPackageData()->InitKeepAnEyeOnPackageData(apActorToPursue, apWhileWithinLoc, apUntilWithinLoc);
    PutCreatedPackage(pPackage, true, true, false);
    if (pProcess)
        pProcess->SetActionHeadTrackTarget(this, apActorToPursue);

}
}   // namespace f4m_140d81990

// @f4 0x140d81ad0
namespace f4m_140d81ad0 {
class Actor;
class TESObjectREFR;
class IPackageDataAIWorldLocationHandle;
class TESCustomPackageData;
class HandleManager;
class TESCombatStyle;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const uint32_t DAT_1438cce04;

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    explicit BSUntypedPointerHandle(uint32_t value) : bits(value) {}

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
public:
    explicit BSPointerHandle(uint32_t value) : handle(value) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

enum PTYPE { kEscortFollower = 0x12 };

class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4, kNoCombatAlertBit = 23, kNoCombatAlert = 1u << kNoCombatAlertBit };
    enum ProcedureType { kEscortFollowerProcedure = 0x2e };

    static TESPackage* CreatePackage(PTYPE);
    void SetPackType(PTYPE);
    TESCustomPackageData* GetCustomPackageData() const;
    void CopyAllFlags(TESPackage*);
    bool GetNoCombatAlert() const { return ((packFlags >> kNoCombatAlertBit) & 1) != 0; }

    char formFields[0x20];
    uint32_t packFlags;
    char packageFields[0x44];
    TESCombatStyle* combatStyle;
    char procedureFields[0x50];
    ProcedureType procedureType;
};

class TESCustomPackageData {
public:
    void CreateEscortFollowerPackage(Actor&, const IPackageDataAIWorldLocationHandle*, float, float, bool, bool);
};

class AIProcess {
public:
    void ComputeLastTimeProcessed();
    void SavePackageToExtraData(Actor*);
    void SetTarget(Actor*, ObjectRefHandle);
    void SetActionHeadTrackTarget(Actor*, TESObjectREFR*);
};

class ExtraDataList {
public:
    void AddFollower(ActorHandle, float);
};

class TESForm;
struct BGSChangeFlags { uint32_t bits; };

class TESForm {
protected:
    struct VTable {
        void* beforeAddChange[0x68 / sizeof(void*)];
        bool (*addChange)(TESForm*, BGSChangeFlags);
    };
    const VTable* vtable;
    char formFields[0x18];

    bool AddChange(BGSChangeFlags flags) { return vtable->addChange(this, flags); }
};

class BSHandleRefObject {
protected:
    unsigned int GetRefCount() const { return refCount & 0x3ff; }

private:
    const void* handleMethods;
    uint32_t refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle GetHandle();

protected:
    char referenceFields[0xd0];
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESPackage* InitiateEscortFollowerPackage(Actor&, const IPackageDataAIWorldLocationHandle*, TESPackage*, float, float, bool, bool);

private:
    struct VTable {
        void* beforeSetPackage[0x7d0 / sizeof(void*)];
        void (*setPackage)(Actor*, TESPackage*, bool, bool, bool);
    };

    void SetPackage(TESPackage* package, bool replace, bool runOnce, bool reset)
    {
        reinterpret_cast<const VTable*>(vtable)->setPackage(this, package, replace, runOnce, reset);
    }

    ActorHandle GetActorHandle()
    {
        if (GetRefCount() == 0)
            return ActorHandle(DAT_1438cce04);
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    char actorFields[0x1f8];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d81ad0
TESPackage* Actor::InitiateEscortFollowerPackage(Actor& escorted, const IPackageDataAIWorldLocationHandle* destination,
                                            TESPackage* templatePackage, float minDistance, float maxDistance,
                                            bool stayClose, bool waitForEscort)
{
    MemoryContext context(0x6d);
    if (AIProcess* process = currentProcess) {
        TESPackage* package = TESPackage::CreatePackage(kEscortFollower);
        package->SetPackType(kEscortFollower);
        package->procedureType = TESPackage::kEscortFollowerProcedure;
        package->GetCustomPackageData()->CreateEscortFollowerPackage(escorted, destination, minDistance, maxDistance,
                                                                    stayClose, waitForEscort);
        package->packFlags |= TESPackage::kMustReachLocation | TESPackage::kMustComplete;
        if (templatePackage) {
            package->CopyAllFlags(templatePackage);
            package->combatStyle = templatePackage->combatStyle;
            if (templatePackage->GetNoCombatAlert())
                package->packFlags |= TESPackage::kNoCombatAlert;
            else
                package->packFlags &= ~TESPackage::kNoCombatAlert;
        }

        process->ComputeLastTimeProcessed();
        process->SavePackageToExtraData(this);
        escorted.spExtraList->AddFollower(GetActorHandle(), (minDistance + maxDistance) * 0.5f);
        const BGSChangeFlags followerChange = {0x800};
        escorted.AddChange(followerChange);
        SetPackage(package, false, true, false);
        process->SetTarget(this, escorted.GetHandle());
        process->SetActionHeadTrackTarget(this, &escorted);
        return package;
    }
    return nullptr;
}
}   // namespace f4m_140d81ad0

// @f4 0x140d81ce0
namespace f4m_140d81ce0 {
extern float DAT_14371b8a0;
extern uint32_t DAT_14374ab9c;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t * FUN_14038ad70();
uint8_t * FUN_1403af4d0(uint8_t *);
uint8_t * FUN_140411410(uint8_t *, uint8_t *);
uint8_t * FUN_1405b3830(uint8_t *, uint8_t *);
void FUN_1406a7740(uint8_t *, uint32_t, uint32_t, uint64_t);
uint8_t * FUN_140717660(uint32_t);
void FUN_1407179d0(uint8_t *, uint8_t *);
void FUN_140717d00(uint8_t *, bool);
void FUN_1407186e0(uint8_t *, uint8_t *);
void FUN_140718a60(uint8_t *, uint8_t *);
void FUN_14071dfa0(uint8_t *, uint8_t *);
void FUN_1407264f0(uint8_t *);
void FUN_1407265f0(uint8_t *);
void FUN_140726620(uint8_t *, uint32_t);
void FUN_1407266d0(uint8_t *, uint32_t);
void FUN_140726850(uint8_t *, uint8_t *);
void FUN_140729200(uint8_t *);
void FUN_1407293e0(uint8_t *);
void FUN_140729620(uint8_t *, uint32_t);
void FUN_1407296a0(uint8_t *, uint8_t *);
void FUN_1407e77a0(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint32_t FUN_1407ed840(uint8_t *, uint32_t, uint8_t *);
void FUN_140d892e0(uint8_t *, bool);
void FUN_140e29120(uint8_t *);
void FUN_140e2a5f0(uint8_t *, uint8_t *, uint8_t *);
void FUN_140e3b320(uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140d81ce0(uint8_t *self,uint8_t *a1)
{
    int64_t v3;
    char v4;
    uint8_t *v5;
    uint8_t *this_00;
    uint8_t *v6;
    uint8_t *v7;
    uint64_t home_10;
    uint8_t s68[16];
    uint8_t s58[24];
    uint8_t s40[40];

    MemoryContextScope ctx0(0x6d);
    if ((a1 != (uint8_t *)0x0) && (v4 = (*(char (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x600))(a1,0), v4 != '\0')) {
        v5 = FUN_1403af4d0(*(uint8_t **)(self + 0xb8));
        FUN_1407e77a0(s68,(uint8_t *)self,(uint8_t *)a1,v5);
        this_00 = FUN_14038ad70();
        FUN_1407ed840(this_00,DAT_14374ab9c,s68);
        if (!((*(uint8_t **)(self + 0xe0) == (uint8_t *)0x0) || (v6 = FUN_1405b3830(*(uint8_t **)(self + 0xe0),self), v6 == (uint8_t *)0x0))) {
            FUN_140d892e0(self,false);
            FUN_14071dfa0(v6,self);
            FUN_140e2a5f0(*(uint8_t **)(self + 0x300),v6,self);
            if ((v6[0x24] == (uint8_t)0x12) && (v3 = *(int64_t *)(*(int64_t *)(self + 0x300) + 0x28), v3 != 0)) {
                v7 = FUN_140411410((uint8_t *)a1,(uint8_t *)(&home_10));
                FUN_1406a7740((uint8_t *)(v3 + 8),1,1,(uint64_t)v7);
            }
        }
        else {
            v6 = FUN_140717660(0x19);
            *(uint32_t *)(v6 + 0x20) = *(uint32_t *)(v6 + 0x20) | 0x400006;
            FUN_1407264f0(s40);
            FUN_140726620(s40,0);
            FUN_140726850(s40,(uint8_t *)a1);
            FUN_1407266d0(s40,100);
            FUN_1407186e0(v6,s40);
            FUN_140729200((uint8_t *)s58);
            FUN_140718a60(v6,s58);
            *(uint32_t *)(v6 + 0xc0) = 0x10;
            FUN_140729620(*(uint8_t **)(v6 + 0x40),0);
            FUN_1407296a0(*(uint8_t **)(v6 + 0x40),(uint8_t *)a1);
            FUN_140717d00(v6,true);
            FUN_140e29120(*(uint8_t **)(self + 0x300));
            if (*(uint8_t **)(*(int64_t *)(self + 0x300) + 0x20) != (uint8_t *)0x0) {
                FUN_1407179d0(v6,*(uint8_t **)(*(int64_t *)(self + 0x300) + 0x20));
            }
            (*(void (**)(uint8_t *, uint8_t *, char, bool, uint8_t))(*(int64_t *)self + 2000))(self,v6,1,true,0);
            if (*(uint8_t **)(a1 + 0x300) != (uint8_t *)0x0) {
                FUN_140e3b320(*(uint8_t **)(a1 + 0x300),true);
            }
            *(float *)(a1 + 0x388) = DAT_14371b8a0;
            FUN_1407293e0(s58);
            FUN_1407265f0(s40);
        }
    }
    return;
}
}   // namespace f4m_140d81ce0

// @f4 0x140d81f50
namespace f4m_140d81f50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_ACTOR = 0x6d, MEM_CONTEXT_MOVEMENT = 0x4a };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

enum COMMAND_TYPE
{
    COMMAND_TYPE_NONE = 0,
    COMMAND_TYPE_CALL = 1,
    COMMAND_TYPE_FOLLOW = 2,
    COMMAND_TYPE_ACTIVATE = 5,
    COMMAND_TYPE_WORKSHOP = 10,
    COMMAND_TYPE_WORKSHOP_ASSIGN = 11,
    COMMAND_TYPE_WORKSHOP_RESOURCE = 12
};

class TESObjectREFR;
class Actor;
class TESPackage;
class BGSKeyword;
class BGSLocation;
class ActorValueInfo;
class TBO_InstanceData;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline bool GetSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject) { return FUN_14000ac90(ahHandle, aspObject); }

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(ahHandle, spResult);
    return spResult;
}

class ExtraDataList
{
public:
    bool RemoveExtra(uint8_t aeType);
};

class PowerArmor
{
public:
    static BGSKeyword* FUN_1401e29d0();
    static BGSKeyword* GetPipboyLightOverrideKeyword() { return FUN_1401e29d0(); }
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue
{
public:
    char pad000[0x278];
    ActorValueInfo* pWaitingForPlayer;
};

extern uint32_t DAT_14374ab5c;

class BGSAttractionObject
{
public:
    BGSAttractionObject(TESObjectREFR* apActor, TESObjectREFR* apObject, BGSLocation* apLocation, uint32_t auiValue);
    static uint32_t GetEventIndex() { return DAT_14374ab5c; }

    char pad00[0x20];
};

class BGSStoryEventManager
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(T::GetEventIndex(), &arEvent); }

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

class TESForm
{
public:
    virtual void Unk_000();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00a();
    virtual void Unk_00b();
    virtual void Unk_00c();
    virtual void Unk_00d();
    virtual void Unk_00e();
    virtual void Unk_00f();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01a();
    virtual void Unk_01b();
    virtual void Unk_01c();
    virtual void Unk_01d();
    virtual void Unk_01e();
    virtual void Unk_01f();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02a();
    virtual void Unk_02b();
    virtual void Unk_02c();
    virtual void Unk_02d();
    virtual void Unk_02e();
    virtual void Unk_02f();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03a();
    virtual void Unk_03b();
    virtual void Unk_03c();
    virtual void Unk_03d();
    virtual void Unk_03e();
    virtual void Unk_03f();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04a();
    virtual void Unk_04b();
    virtual void Unk_04c();
    virtual void Unk_04d();
    virtual void Unk_04e();
    virtual void Unk_04f();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05a();
    virtual void Unk_05b();
    virtual void Unk_05c();
    virtual void Unk_05d();
    virtual void Unk_05e();
    virtual void Unk_05f();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06a();
    virtual void Unk_06b();
    virtual void Unk_06c();
    virtual void Unk_06d();
    virtual void Unk_06e();
    virtual void Unk_06f();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07a();
    virtual void Unk_07b();
    virtual void Unk_07c();
    virtual void Unk_07d();
    virtual void Unk_07e();
    virtual void Unk_07f();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08a();
    virtual void Unk_08b();
    virtual void Unk_08c();
    virtual void Unk_08d();
    virtual void Unk_08e();
    virtual void Unk_08f();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09a();
    virtual void Unk_09b();
    virtual void Unk_09c();
    virtual void Unk_09d();
    virtual void Unk_09e();
    virtual void Unk_09f();
    virtual void Unk_0a0();
    virtual void Unk_0a1();
    virtual void Unk_0a2();
    virtual void Unk_0a3();
    virtual void Unk_0a4();
    virtual void Unk_0a5();
    virtual void Unk_0a6();
    virtual void Unk_0a7();
    virtual void Unk_0a8();
    virtual void Unk_0a9();
    virtual void Unk_0aa();
    virtual void Unk_0ab();
    virtual void Unk_0ac();
    virtual void Unk_0ad();
    virtual void Unk_0ae();
    virtual void Unk_0af();
    virtual void Unk_0b0();
    virtual void Unk_0b1();
    virtual void Unk_0b2();
    virtual void Unk_0b3();
    virtual void Unk_0b4();
    virtual void Unk_0b5();
    virtual void Unk_0b6();
    virtual void Unk_0b7();
    virtual void Unk_0b8();
    virtual void Unk_0b9();
    virtual void Unk_0ba();
    virtual void Unk_0bb();
    virtual void Unk_0bc();
    virtual void Unk_0bd();
    virtual void Unk_0be();
    virtual void Unk_0bf();
    virtual bool GetIsCommandable(bool abCheck);

    bool GetFlag5() const { return (iInGameFlags >> 5) & 1; }

    char pad08[0x10];
    uint16_t iInGameFlags;
    uint8_t formType;
    char pad1b[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class BSTEventSinkActiveGraph { public: virtual ~BSTEventSinkActiveGraph(); };
class BSTEventSinkAnimationGraph { public: virtual ~BSTEventSinkAnimationGraph(); };
class BSTEventSinkInventoryList { public: virtual ~BSTEventSinkInventoryList(); };
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void SetActorValue(const ActorValueInfo* apInfo, float afValue);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkActiveGraph, public BSTEventSinkAnimationGraph,
                      public BSTEventSinkInventoryList, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    bool HasKeywordInline(const BGSKeyword* apKeyword) const { return IKeywordFormBase::HasKeyword(apKeyword, 0); }
    const BGSKeyword* CheckKeywordAttraction(const TESObjectREFR& arObject) const;
    BGSLocation* GetCurrentLocation() const;

    char pad060[0x100 - 0x60];
    ExtraDataList* spExtraList;
    char pad108[8];
};

inline bool HasKeywordHelper(const IKeywordFormBase* apForm, const BGSKeyword* apKeyword) { return apForm->HasKeyword(apKeyword, 0); }

class AIProcess
{
public:
    TESPackage* GetCommandPackage() const;
    void SetCommandType(COMMAND_TYPE aeType);
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;
    BSPointerHandle<TESObjectREFR> GetIdleTarget() const { return FUN_140e2a230(); }
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
    void ClearCurrentPackage(Actor& arActor);
    void ClearCurrentDataforProcess(Actor* apActor);
    void SetTargetActivated(bool abActivated);
    bool CheckforNewPackage(Actor* apActor, bool abForce);
    void SetCommandPackage(TESPackage* apPackage);
    void SetCommandState(bool abCommanded, bool abDoingFavor, Actor* apCommander);
    void SetPCapLineFired(bool abFired);
    bool StopCurrentIdle(Actor& arActor, bool abInstant, bool abKillFlavor);
    void SetCurrentActionComplete(bool abComplete);
    void SetProcedureEvalTimer(float afTime);
    void CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPackage);

    char pad00[0x20];
    TESPackage* pCurrentPackage;
};

class ActorMover
{
public:
    void ClearPath();
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;
extern TESObjectREFR* DAT_1459d6fd0;
extern Actor* DAT_145aa4388;

class Actor : public TESObjectREFR
{
public:
    void InitiateFavorPackage(TESObjectREFR* apRef, COMMAND_TYPE aeType);
    void DropDogItems();
    void EndInterruptPackage(bool abComplete);
    void InitiateCommandModeTravelPackage(TESObjectREFR* apTarget, COMMAND_TYPE aeType);
    void InitiateCommandModeActivatePackage(TESObjectREFR* apTarget, COMMAND_TYPE aeType);
    void DoCommand(TESObjectREFR* apTarget);
    bool GetShouldAttackActor(Actor* apTarget, char acLevel);
    ActorMover* GetCurrentActorMover() const;

    char pad110[0x300 - 0x110];
    AIProcess* pCurrentProcess;
};

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->formType == 0x41 ? (Actor*)apRef : 0; }

// src: PC_PDB_2019 0x140d81f50
void Actor::InitiateFavorPackage(TESObjectREFR* apRef, COMMAND_TYPE aeType)
{
    AutoMemContext context(MEM_CONTEXT_ACTOR);
    if (!apRef || apRef != DAT_1459d6fd0)
        DropDogItems();
    TESPackage* pCommandPackage = pCurrentProcess->GetCommandPackage();
    pCurrentProcess->SetCommandType(aeType);
    if (pCommandPackage && pCurrentProcess->pCurrentPackage == pCommandPackage) {
        NiPointer<TESObjectREFR> sptarget = GetRefSmartPointer(pCurrentProcess->FUN_140e2a230());
        if (sptarget) {
            BGSKeyword* pKeyword = PowerArmor::GetPipboyLightOverrideKeyword();
            if (sptarget->HasKeyword(pKeyword, 0))
                sptarget->spExtraList->RemoveExtra(0x7e);
        }
        pCurrentProcess->SetTarget(this, DAT_1438cce04);
        pCurrentProcess->ClearCurrentPackage(*this);
        pCurrentProcess->ClearCurrentDataforProcess(this);
        pCurrentProcess->SetTargetActivated(false);
        pCurrentProcess->CheckforNewPackage(this, true);
    }
    if (apRef && !AsActor(apRef) && apRef->GetFlag5() && CheckKeywordAttraction(*apRef)) {
        BGSAttractionObject attractionevent(this, apRef, apRef->GetCurrentLocation(), 1);
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(attractionevent);
    }
    if (apRef == this) {
        switch (aeType) {
        case COMMAND_TYPE_CALL:
            apRef = DAT_145aa4388;
            break;
        case COMMAND_TYPE_FOLLOW:
            EndInterruptPackage(false);
            ActorValueInfo* pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pWaitingForPlayer;
            SetActorValue(pInfo, 0.0f);
            pCurrentProcess->SetCommandPackage(0);
            pCurrentProcess->SetCommandType(COMMAND_TYPE_NONE);
            pCurrentProcess->SetCommandState(false, false, 0);
            pCurrentProcess->SetPCapLineFired(false);
            pCurrentProcess->StopCurrentIdle(*this, false, true);
            pCurrentProcess->ClearCurrentDataforProcess(this);
            pCurrentProcess->SetCurrentActionComplete(true);
            if (!pCurrentProcess->CheckforNewPackage(this, true))
                pCurrentProcess->SetProcedureEvalTimer(0.0f);
            pCurrentProcess->SetCommandState(true, false, 0);
            goto done;
        }
    } else if (aeType == COMMAND_TYPE_ACTIVATE || (aeType >= COMMAND_TYPE_WORKSHOP && aeType <= COMMAND_TYPE_WORKSHOP_RESOURCE)) {
        InitiateCommandModeActivatePackage(apRef, aeType);
        goto done;
    }
    if (apRef) {
        Actor* pActor = AsActor(apRef);
        if (pActor && !pActor->GetIsCommandable(true) && pActor->GetShouldAttackActor(DAT_145aa4388, -1))
            DoCommand(apRef);
        else
            InitiateCommandModeTravelPackage(apRef, aeType);
    }
done:
    {
        AutoMemContext moverContext(MEM_CONTEXT_MOVEMENT);
        GetCurrentActorMover()->ClearPath();
    }
    if (pCurrentProcess) {
        pCurrentProcess->SetPCapLineFired(true);
        pCurrentProcess->CalculateIgnoreCombatState(this, 0);
    }
}
}   // namespace f4m_140d81f50
