// src/f4staging/f4blk_140e20000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140e28af0
namespace f4m_140e28af0 {
// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class Actor;
class TESQuest;
class IVisitProcedures;
class IProcedureTreeExecState;
class BGSProcessContext;

class BGSPackageDataList
{
public:
    void* head;
};

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();                                                // 00
    virtual void Copy(const IProcedureTreeItem* source, void* owner);              // 08
    virtual void InitItem();                                                      // 10
    virtual void Load(void* file);                                                // 18
    virtual void Process(BGSProcessContext& context) const = 0;                   // 20
    virtual void ValidateItem() const;                                            // 28
    virtual void GetChildren() const;                                             // 30
    virtual IProcedureTreeExecState* CreateExecState() const = 0;                 // 38
    virtual bool GetSucceedsPackage() const;                                      // 40
};

class TESCustomPackageData
{
public:
    const IProcedureTreeItem* GetProcedureTree() const;
};

class TESPackage
{
public:
    TESCustomPackageData* GetCustomPackageData() const;

    char pad00[0x70];
    TESQuest* ownerQuest;  // 70
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
};

class CustomActorPackageData : public ActorPackageData
{
public:
    BGSPackageDataList packageData;  // 08
};

class ActorPackage
{
public:
    IProcedureTreeExecState* GetProcedureExecState() const;
    void FUN_140e21be0(IProcedureTreeExecState* state);
    void ResetFlagsFromBasePackage();

    BSSpinLock packageLock;          // 00
    TESPackage* package;             // 08
    CustomActorPackageData* data;    // 10
};

class BGSProcessParams
{
public:
    BGSProcessParams(Actor& actor, ActorPackage& package, TESQuest* quest, BGSPackageDataList& packageData,
                     bool resetFlags, IVisitProcedures& visitor, float timeDelta, bool succeeded, bool initOnly);

    Actor* actor;                 // 00
    TESQuest* quest;              // 08
    BGSPackageDataList* data;     // 10
    ActorPackage* package;        // 18
    IVisitProcedures* visitor;    // 20
    float timeDelta;              // 28
    uint32_t level;               // 2c
    bool succeeded;               // 30
    bool resetFlags;              // 31
    bool reprocess;               // 32
    bool done;                    // 33
    bool initOnly;                // 34
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& params, IProcedureTreeExecState* execState, bool succeedsPackage) :
        params(&params), execState(execState), nodeDone(false), nodeSucceeded(false), succeedsPackage(succeedsPackage)
    {
    }

    BGSProcessParams* params;            // 00
    IProcedureTreeExecState* execState;  // 08
    bool nodeDone;                       // 10
    bool nodeSucceeded;                  // 11
    bool succeedsPackage;                // 12
};

class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class AIProcess
{
public:
    bool VisitProcedureTree(Actor& actor, ActorPackage& package, IVisitProcedures& visitor, float timeDelta,
                            bool resetFlags, bool succeeded, bool initOnly);
    ActorPackage* GetActorPackageThatIsRunning();
};

// src: PC_PDB_2019 0x140e28af0
bool AIProcess::VisitProcedureTree(Actor& actor, ActorPackage& package, IVisitProcedures& visitor, float timeDelta,
                                   bool resetFlags, bool succeeded, bool initOnly)
{
    MemoryContextScope scope(0x70);
    package.packageLock.Lock();
    bool result = false;
    TESPackage* basePackage = package.package;
    if (basePackage) {
        TESCustomPackageData* customData = basePackage->GetCustomPackageData();
        if (customData) {
            const IProcedureTreeItem* tree = customData->GetProcedureTree();
            if (tree && package.data) {
                BGSPackageDataList& packageData = package.data->packageData;
                IProcedureTreeExecState* execState = package.GetProcedureExecState();
                if (!execState) {
                    execState = tree->CreateExecState();
                    package.FUN_140e21be0(execState);
                }
                if (resetFlags) {
                    package.ResetFlagsFromBasePackage();
                }
                BGSProcessParams params(actor, package, basePackage->ownerQuest, packageData, resetFlags, visitor,
                                        timeDelta, succeeded, initOnly);
                BGSProcessContext context(params, execState, tree->GetSucceedsPackage());
                uint32_t passes = 0;
                bool running;
                do {
                    params.reprocess = false;
                    tree->Process(context);
                    ++passes;
                    running = GetActorPackageThatIsRunning() == &package;
                } while (params.reprocess && passes < 20 && running);
                result = running && params.succeeded;
            }
        }
    }
    package.packageLock.Unlock();
    return result;
}
}   // namespace f4m_140e28af0

// @f4 0x140e28d10
namespace f4m_140e28d10 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
	MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }

	uint32_t saved;
};

class NiAVObject;
class Actor;

// src: PC_PDB_2019 (FLY_STATE)
enum FLY_STATE
{
	FLY_STATE_NONE = 0,
	FLY_STATE_TAKEOFF = 1,
	FLY_STATE_CRUISING = 2
};

// src: PC_PDB_2019 (TESPackage; PACKAGE_DATA.cPackType at 0x24)
class TESPackage
{
public:
	char cFormHeader[0x24];  // TESForm part, not used here
	char cPackType;          // 24
};

// src: PC_PDB_2019 (class ActorPackage: lock, package, ..., the package flags copied from the base package)
class ActorPackage
{
public:
	BSSpinLock PackageLock;        // 00
	TESPackage* pPackage;          // 08
	char unk10[0x24 - 0x10];
	unsigned int uiPackageFlags;   // 24

	bool IsPackageFlagSet(unsigned int auiFlag) const { return (uiPackageFlags >> auiFlag) & 1; }
};

// src: PC_PDB_2019 (IVisitProcedures, BGSVisitProceduresInitActorAnimPose)
class IVisitProcedures
{
public:
	virtual bool VisitProcedure(void* apProcedure);
};

class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures
{
public:
	virtual bool VisitProcedure(void* apProcedure);
};

// src: PC_PDB_2019 (ActorState; slot 34 sets the pose-state bits, reasoned name)
class ActorState
{
public:
	virtual ~ActorState();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void VirtualSlot23();
		virtual void VirtualSlot24();
		virtual void VirtualSlot25();
		virtual void VirtualSlot26();
		virtual void VirtualSlot27();
		virtual void VirtualSlot28();
		virtual void VirtualSlot29();
		virtual void VirtualSlot30();
		virtual void VirtualSlot31();
		virtual void VirtualSlot32();
		virtual void VirtualSlot33();
		virtual void SetPoseState(unsigned int auiState);

	unsigned int uiFlags1;            // 08
	unsigned int bFlag0 : 1;          // 0C
	unsigned int uiPoseState : 3;
};

// src: PC_PDB_2019 (Actor; vtable slots 140 = TESObjectREFR::Get3D, 206 = PutActorOnMountQuick)
class ActorBase
{
public:
	virtual ~ActorBase();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void VirtualSlot23();
		virtual void VirtualSlot24();
		virtual void VirtualSlot25();
		virtual void VirtualSlot26();
		virtual void VirtualSlot27();
		virtual void VirtualSlot28();
		virtual void VirtualSlot29();
		virtual void VirtualSlot30();
		virtual void VirtualSlot31();
		virtual void VirtualSlot32();
		virtual void VirtualSlot33();
		virtual void VirtualSlot34();
		virtual void VirtualSlot35();
		virtual void VirtualSlot36();
		virtual void VirtualSlot37();
		virtual void VirtualSlot38();
		virtual void VirtualSlot39();
		virtual void VirtualSlot40();
		virtual void VirtualSlot41();
		virtual void VirtualSlot42();
		virtual void VirtualSlot43();
		virtual void VirtualSlot44();
		virtual void VirtualSlot45();
		virtual void VirtualSlot46();
		virtual void VirtualSlot47();
		virtual void VirtualSlot48();
		virtual void VirtualSlot49();
		virtual void VirtualSlot50();
		virtual void VirtualSlot51();
		virtual void VirtualSlot52();
		virtual void VirtualSlot53();
		virtual void VirtualSlot54();
		virtual void VirtualSlot55();
		virtual void VirtualSlot56();
		virtual void VirtualSlot57();
		virtual void VirtualSlot58();
		virtual void VirtualSlot59();
		virtual void VirtualSlot60();
		virtual void VirtualSlot61();
		virtual void VirtualSlot62();
		virtual void VirtualSlot63();
		virtual void VirtualSlot64();
		virtual void VirtualSlot65();
		virtual void VirtualSlot66();
		virtual void VirtualSlot67();
		virtual void VirtualSlot68();
		virtual void VirtualSlot69();
		virtual void VirtualSlot70();
		virtual void VirtualSlot71();
		virtual void VirtualSlot72();
		virtual void VirtualSlot73();
		virtual void VirtualSlot74();
		virtual void VirtualSlot75();
		virtual void VirtualSlot76();
		virtual void VirtualSlot77();
		virtual void VirtualSlot78();
		virtual void VirtualSlot79();
		virtual void VirtualSlot80();
		virtual void VirtualSlot81();
		virtual void VirtualSlot82();
		virtual void VirtualSlot83();
		virtual void VirtualSlot84();
		virtual void VirtualSlot85();
		virtual void VirtualSlot86();
		virtual void VirtualSlot87();
		virtual void VirtualSlot88();
		virtual void VirtualSlot89();
		virtual void VirtualSlot90();
		virtual void VirtualSlot91();
		virtual void VirtualSlot92();
		virtual void VirtualSlot93();
		virtual void VirtualSlot94();
		virtual void VirtualSlot95();
		virtual void VirtualSlot96();
		virtual void VirtualSlot97();
		virtual void VirtualSlot98();
		virtual void VirtualSlot99();
		virtual void VirtualSlot100();
		virtual void VirtualSlot101();
		virtual void VirtualSlot102();
		virtual void VirtualSlot103();
		virtual void VirtualSlot104();
		virtual void VirtualSlot105();
		virtual void VirtualSlot106();
		virtual void VirtualSlot107();
		virtual void VirtualSlot108();
		virtual void VirtualSlot109();
		virtual void VirtualSlot110();
		virtual void VirtualSlot111();
		virtual void VirtualSlot112();
		virtual void VirtualSlot113();
		virtual void VirtualSlot114();
		virtual void VirtualSlot115();
		virtual void VirtualSlot116();
		virtual void VirtualSlot117();
		virtual void VirtualSlot118();
		virtual void VirtualSlot119();
		virtual void VirtualSlot120();
		virtual void VirtualSlot121();
		virtual void VirtualSlot122();
		virtual void VirtualSlot123();
		virtual void VirtualSlot124();
		virtual void VirtualSlot125();
		virtual void VirtualSlot126();
		virtual void VirtualSlot127();
		virtual void VirtualSlot128();
		virtual void VirtualSlot129();
		virtual void VirtualSlot130();
		virtual void VirtualSlot131();
		virtual void VirtualSlot132();
		virtual void VirtualSlot133();
		virtual void VirtualSlot134();
		virtual void VirtualSlot135();
		virtual void VirtualSlot136();
		virtual void VirtualSlot137();
		virtual void VirtualSlot138();
		virtual void VirtualSlot139();
		virtual NiAVObject* Get3D() const;
		virtual void VirtualSlot141();
		virtual void VirtualSlot142();
		virtual void VirtualSlot143();
		virtual void VirtualSlot144();
		virtual void VirtualSlot145();
		virtual void VirtualSlot146();
		virtual void VirtualSlot147();
		virtual void VirtualSlot148();
		virtual void VirtualSlot149();
		virtual void VirtualSlot150();
		virtual void VirtualSlot151();
		virtual void VirtualSlot152();
		virtual void VirtualSlot153();
		virtual void VirtualSlot154();
		virtual void VirtualSlot155();
		virtual void VirtualSlot156();
		virtual void VirtualSlot157();
		virtual void VirtualSlot158();
		virtual void VirtualSlot159();
		virtual void VirtualSlot160();
		virtual void VirtualSlot161();
		virtual void VirtualSlot162();
		virtual void VirtualSlot163();
		virtual void VirtualSlot164();
		virtual void VirtualSlot165();
		virtual void VirtualSlot166();
		virtual void VirtualSlot167();
		virtual void VirtualSlot168();
		virtual void VirtualSlot169();
		virtual void VirtualSlot170();
		virtual void VirtualSlot171();
		virtual void VirtualSlot172();
		virtual void VirtualSlot173();
		virtual void VirtualSlot174();
		virtual void VirtualSlot175();
		virtual void VirtualSlot176();
		virtual void VirtualSlot177();
		virtual void VirtualSlot178();
		virtual void VirtualSlot179();
		virtual void VirtualSlot180();
		virtual void VirtualSlot181();
		virtual void VirtualSlot182();
		virtual void VirtualSlot183();
		virtual void VirtualSlot184();
		virtual void VirtualSlot185();
		virtual void VirtualSlot186();
		virtual void VirtualSlot187();
		virtual void VirtualSlot188();
		virtual void VirtualSlot189();
		virtual void VirtualSlot190();
		virtual void VirtualSlot191();
		virtual void VirtualSlot192();
		virtual void VirtualSlot193();
		virtual void VirtualSlot194();
		virtual void VirtualSlot195();
		virtual void VirtualSlot196();
		virtual void VirtualSlot197();
		virtual void VirtualSlot198();
		virtual void VirtualSlot199();
		virtual void VirtualSlot200();
		virtual void VirtualSlot201();
		virtual void VirtualSlot202();
		virtual void VirtualSlot203();
		virtual void VirtualSlot204();
		virtual void VirtualSlot205();
		virtual bool PutActorOnMountQuick();

	char cRefrData[0x120];
};

class Actor : public ActorBase, public ActorState
{
public:
	bool ShouldBeRagdolled() const;
	bool FUN_140d71a40() const;  // Actor::DoesFly
	void StartFlight(FLY_STATE aeState);
	bool IsOnMount() const;
};

namespace BGSAnimationSystemUtils
{
	bool InitializeActorInstant(Actor& arActor, bool abForce);
}

// The game settings/flags block whose bit 1 at 0x360 blocks auto take-off.
struct FlightSettings
{
	char cUnknown[0x360];
	bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags >> auiFlag) & 1; }

	unsigned int uiFlags;  // 360
};
extern FlightSettings* DAT_145a73360;
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
	void InitActorAnimPose(Actor* apActor);

	TESPackage* FUN_140e72bb0();  // AIProcess::GetRunOncePackage
	ActorPackage* GetActorPackageThatIsRunning();
	bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
	bool VisitProcedureTree(Actor& arActor, ActorPackage& arPackage, IVisitProcedures& arVisitor, float afTime, bool abFirst,
		bool abSecond, bool abThird);

	void* pMiddleLow;             // 00
	void* pMiddleHigh;            // 08
	void* pHigh;                  // 10
	ActorPackage CurrentPackage;  // 18
};

inline bool IsFlyingPackageType(int aiType)
{
	return aiType == 26 || aiType == 39;
}

// src: PC_PDB_2019 0x140e28d10
void AIProcess::InitActorAnimPose(Actor* apActor)
{
	if (pMiddleHigh && apActor && !apActor->ShouldBeRagdolled())
	{
		MemoryContextScope scope(0x70);
		TESPackage* pPackage = FUN_140e72bb0();
		if (!pPackage)
		{
			pPackage = CurrentPackage.pPackage;
		}
		ActorPackage* pRunning = GetActorPackageThatIsRunning();
		if (pPackage && pRunning && CanProcessPackage(apActor, pPackage))
		{
			if (apActor->FUN_140d71a40() && IsFlyingPackageType(pPackage->cPackType) && apActor->Get3D() &&
				!DAT_145a73360->IsFlagSet(1))
			{
				apActor->StartFlight(FLY_STATE_CRUISING);
			}
			BGSVisitProceduresInitActorAnimPose visitor;
			VisitProcedureTree(*apActor, *pRunning, visitor, DAT_145b5b6d0, true, false, !pRunning->IsPackageFlagSet(12));
		}
		if (apActor->IsOnMount())
		{
			apActor->PutActorOnMountQuick();
		}
		if (pRunning && pRunning->IsPackageFlagSet(23))
		{
			const unsigned int uiOldState = apActor->uiPoseState;
			apActor->SetPoseState(2);
			BGSAnimationSystemUtils::InitializeActorInstant(*apActor, true);
			if (apActor->uiPoseState != 3)
			{
				apActor->SetPoseState(uiOldState);
			}
		}
	}
}
}   // namespace f4m_140e28d10
