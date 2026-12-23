// src/f4staging/f4blk_1406e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1406ef080
namespace f4m_1406ef080 {
class TESObjectREFR;
class BGSProcessContext;
class TESFile;
class BGSVisitProceduresInitActorLocation;
class BGSPackageDataList;

// src: RTTI for the engine types. Opaque members cover data outside this routine.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESObjectREFR {
public:
    bool IsSkyMarker() const;

    bool IsDeleted() const { return deleted; }

    std::aligned_storage<0x10, 8>::type formHeader;
    uint32_t : 5;
    uint32_t deleted : 1; // src: modding community (TESForm deleted flag)
    uint32_t : 26;
    std::aligned_storage<0xc, 4>::type formData;
    BSHandleRefObject handleRefObject;
    std::aligned_storage<0xe0, 8>::type referenceData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

class AIProcess {
public:
    float GetTimeDelta() const;
};

// src: modding community (flight states)
enum FLY_STATE {
    kNotFlying = 0,
    kCruising = 2,
    kPerching = 5,
};

class Actor : public TESObjectREFR {
public:
    void StartFlight(FLY_STATE state);
    void StopFlight(bool immediate);

    std::aligned_storage<0x20, 8>::type actorInterfaces;
    uint32_t actorState;
    std::aligned_storage<0x1cc, 4>::type actorData;
    AIProcess* currentProcess;
};

bool FUN_140d71a40(Actor* actor);

class PlayerCharacter {
public:
    bool IsSleepingorResting();

    std::aligned_storage<0xb6c, 4>::type playerData;
    uint32_t sleepTimeSeconds;
};

extern PlayerCharacter* DAT_145aa4388;

// src: reasoned names for the stages of the low patrol procedure.
enum PatrolStage {
    kInit,
    kStartTravel,
    kTraveling,
    kAtReference,
};

class PatrolActorPackageData {
public:
    bool QHasPatrolPoints() const;

    virtual ~PatrolActorPackageData();
    PatrolStage stage;
};

BSPointerHandle<TESObjectREFR>* FUN_140f57870(PatrolActorPackageData* patrolData, BSPointerHandle<TESObjectREFR>* handle);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    void* parentState;
};

class BGSProcedurePatrolExecState : public IProcedureTreeExecState {
public:
    PatrolActorPackageData* patrolData;
    std::aligned_storage<0x58, 8>::type patrolState;
    void* buildQueue;
};

class BGSProcessParams {
public:
    Actor* actor;
    AIProcess* process;
    BGSPackageDataList* packageData;
};

// src: PC_PDB_2019
class BGSProcessContext {
public:
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSPackageDataBool {
public:
    virtual ~BGSPackageDataBool();
    uint8_t : 1;
    uint8_t value : 1;
    uint8_t : 6;
};

class BGSProcedureBase {
public:
    struct ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {};

    virtual ~BGSProcedureBase();
    virtual void Load(TESFile* file);
    virtual void Save(TESFile* file);
    virtual void InitLoadGame(BGSProcessContext& context) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void Process(BGSProcessContext& context) const;
    virtual void InitActorLocation(BGSProcessContext& context, BGSVisitProceduresInitActorLocation& visiter) const;
    virtual void InitActorAnimPose(BGSProcessContext& context) const;
    virtual void Finish(BGSProcessContext& context) const;
    virtual void InitExecState(BGSProcessContext& context) const;

protected:
    ParameterArray parameters;
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
    void ProcessLow(BGSProcessContext& arContext) const;
    void ClearBuildQueueAndRequests(BGSProcessContext& context) const;
    void StartTravelToRefLow(BGSProcessContext& context, bool patrolOption) const;
    float TravelingToNextRefLow(BGSProcessContext& context, bool patrolOption, float elapsed) const;
    float AtRefLow(BGSProcessContext& context, bool patrolOption, float elapsed) const;
};

// src: PC_PDB_2019 0x1406ef080
void BGSProcedurePatrol::ProcessLow(BGSProcessContext& arContext) const
{
    BGSProcedurePatrolExecState& execState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    Actor* actor = arContext.rParams.actor;
    if (execState.buildQueue)
        ClearBuildQueueAndRequests(arContext);

    PatrolActorPackageData* patrolData = execState.patrolData;
    if (!patrolData)
        return arContext.SetNodeFailed();

    const BGSProcessParams& params = arContext.rParams;
    BGSPackageDataList* packageData = params.packageData;
    AIProcess* process = actor->currentProcess;
    const BGSPackageDataBool* option = static_cast<const BGSPackageDataBool*>(
        PackageDataArray_GetAt_1406c09e0(const_cast<ParameterArray*>(&parameters), 4, packageData));
    const bool patrolOption = option ? option->value : false;

    float elapsed = process->GetTimeDelta();
    if (!DAT_145aa4388->IsSleepingorResting() ||
        static_cast<int32_t>((DAT_145aa4388->sleepTimeSeconds + 3599u) / 3600u) <= 24) {
        while (elapsed > 0.0f) {
            switch (patrolData->stage) {
            case kAtReference:
                elapsed = AtRefLow(arContext, patrolOption, elapsed);
                break;
            case kTraveling:
                elapsed = TravelingToNextRefLow(arContext, patrolOption, elapsed);
                break;
            case kInit:
                InitExecState(arContext);
                // Fall through to begin travel.
            case kStartTravel:
                if (!execState.patrolData->QHasPatrolPoints())
                    goto updateFlight;
                StartTravelToRefLow(arContext, patrolOption);
                if (arContext.bNodeDone)
                    goto updateFlight;
                break;
            default:
                goto updateFlight;
            }
        }
    }

updateFlight:
    if (!actor->IsDeleted() && FUN_140d71a40(actor)) {
        BSPointerHandle<TESObjectREFR> handle;
        const BSPointerHandle<TESObjectREFR>* destinationHandle = FUN_140f57870(execState.patrolData, &handle);
        NiPointer<TESObjectREFR> sppatrolDestination;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            *destinationHandle, sppatrolDestination);
        TESObjectREFR* destination = sppatrolDestination.get();
        const bool skyMarker = destination && destination->IsSkyMarker();
        const uint32_t flyState = (actor->actorState >> 14) & 7;
        const bool flying = flyState != kNotFlying && flyState != kPerching;

        if (skyMarker) {
            if (!flying)
                actor->StartFlight(kCruising);
        } else if (flying) {
            actor->StopFlight(true);
        }
        if (destination)
            destination->handleRefObject.DecRefCount();
    }
}
}   // namespace f4m_1406ef080
