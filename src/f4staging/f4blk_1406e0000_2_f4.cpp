// src/f4staging/f4blk_1406e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406e2450
namespace f4m_1406e2450 {
class Actor;
class BGSKeyword;
class IAIWorldLocation;
class PackageTarget;
class TESObjectREFR;
class TESQuest;

// src: field locations inferred from the reference and actor layouts.
template <size_t Words>
struct UnmappedObjectState
{
    uint64_t : 64;
    UnmappedObjectState<Words - 1> remainder;
};

template <>
struct UnmappedObjectState<1>
{
    uint64_t : 64;
};

// src: modding community, with the reference count mask inferred from its use.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool HasReferences() const { return (refCount & 0x3ff) != 0; }
    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef()
    {
        const unsigned long remaining = static_cast<unsigned long>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 0x14000aac0.
extern unsigned int DAT_1438cce04;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(DAT_1438cce04) {}

private:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}


private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object);
};

template <>
BSPointerHandle<TESObjectREFR>
BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(TESObjectREFR* object);

template <class T, class Manager>
BSPointerHandle<T> BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* object)
{
    if (!object->HasReferences())
        return BSPointerHandle<T>();
    return CreateHandle(object);
}

// src: checks whether the actor has the target's keyword link.
inline bool HasLinkedTarget(Actor* actor, const PackageTarget* target);

// src: PC_PDB_2019 0x14008b660 and 0x1400975b0.
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
    void AddGuard(Actor* guard, uint64_t guardTime, bool hostile);
};

// src: modding community. Unknown virtual slots and state retain their positions.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnmappedFormFunction01();
    virtual void UnmappedFormFunction02();
    virtual void UnmappedFormFunction03();
    virtual void UnmappedFormFunction04();
    virtual void UnmappedFormFunction05();
    virtual void UnmappedFormFunction06();
    virtual void UnmappedFormFunction07();
    virtual void UnmappedFormFunction08();
    virtual void UnmappedFormFunction09();
    virtual void UnmappedFormFunction10();
    virtual void UnmappedFormFunction11();
    virtual void UnmappedFormFunction12();
    virtual bool AddChange(int flags);

private:
    UnmappedObjectState<3> formState;
};

// src: PC_PDB_2019 0x140481000. The extra data location follows from its use.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

private:
    UnmappedObjectState<26> referenceState;

public:
    ExtraDataList* extraList;
};

namespace GuardUtils
{
    struct FindActorToWarn;
}

// src: PC_PDB_2019 0x1406e3240, 0x140e2a2a0 and 0x140e760d0.
class AIProcess
{
public:
    template <class Visitor>
    void ForEachActorKnowledge(Visitor& visitor);

    void SetTarget(Actor* actor, BSPointerHandle<TESObjectREFR> target);
    void SetHostileGuard(bool hostile);
};

// src: PC_PDB_2019 0x140d806e0. The current process location follows from its use.
class Actor : public TESObjectREFR
{
public:
    void InitiateImmediateWarningGuardPackage(BSPointerHandle<Actor> warnedActor,
        const IAIWorldLocation* warnAndAttackArea, BSPointerHandle<TESObjectREFR> guardedRef,
        PackageTarget* suspiciousOf, const IAIWorldLocation* warnFromLoc,
        const IAIWorldLocation* warnOnlyArea, const IAIWorldLocation* attackImmediatelyArea);

private:
    UnmappedObjectState<63> actorState;

public:
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140729520 and 0x140729550. Enumerator names reflect the target checks.
enum PACK_TARG_TYPE
{
    kTargetNone = -1,
    kTargetObject = 1,
    kTargetObjectType = 2,
    kTargetLinkedReference = 3
};

enum PACKAGE_OBJECT_TYPE
{
    kObjectTypeNone
};

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};

int FUN_140db8920(Actor* actor);
const void* FUN_140729530(const PackageTarget* target);
BGSKeyword* FUN_1407295e0(const PackageTarget* target);
bool FUN_140e760b0(const AIProcess* process);

inline bool HasLinkedTarget(Actor* actor, const PackageTarget* target)
{
    return actor->GetLinkedRef(FUN_1407295e0(target)) != nullptr;
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = nullptr) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject) {
            T* pOld = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRef();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

 __declspec(noalias) bool FUN_14000ab60(BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& result);
 __declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& result);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(arHandle, spResult);
    return spResult;
}

// src: the location tests the actor and supplies the guarded reference.
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnmappedLocationFunction01();
    virtual void UnmappedLocationFunction02();
    virtual bool IsRefAt(TESObjectREFR* reference) const;
    virtual void UnmappedLocationFunction04();
    virtual void UnmappedLocationFunction05();
    virtual void UnmappedLocationFunction06();
    virtual void UnmappedLocationFunction07();
    virtual void UnmappedLocationFunction08();
    virtual void UnmappedLocationFunction09();
    virtual void UnmappedLocationFunction10();
    virtual void UnmappedLocationFunction11();
    virtual void UnmappedLocationFunction12();
    virtual void UnmappedLocationFunction13();
    virtual void UnmappedLocationFunction14();
    virtual void UnmappedLocationFunction15();
    virtual void UnmappedLocationFunction16();
    virtual void UnmappedLocationFunction17();
    virtual BSPointerHandle<TESObjectREFR> GetReference() const;
};

// src: PC_PDB_2019 0x1406a2310 and 0x1406a2610.
namespace GuardUtils
{
    struct FindActorToWarn
    {
        bool CheckSuspicions(Actor* actor);

        UnmappedObjectState<3> searchState;
        Actor* actorToWarn;
        UnmappedObjectState<6> locationState;
    };
}

void FUN_1406a2310(GuardUtils::FindActorToWarn* functor, Actor& guard, TESQuest* quest,
    TESObjectREFR* guardedRef, PackageTarget* suspiciousOf, TESObjectREFR* warningTarget,
    const IAIWorldLocation* warnOnlyArea, const IAIWorldLocation* warnAndAttackArea,
    const IAIWorldLocation* attackImmediatelyArea);

// src: PC_PDB_2019 0x140717070. The guard and quest offsets follow from their use.
class BGSProcessParams
{
public:
    Actor& rActor;
    TESQuest* quest;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 0x1406e2450.
class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureGuardExecState : public IProcedureTreeExecState
{
public:
    void ProcessHigh(BGSProcessContext& arContext) const;

    const IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* pAttackImmediatelyArea;
    const IAIWorldLocation* pWarnFromLoc;
    PackageTarget* pSuspiciousOf;
};

extern uint64_t DAT_145b5b6d8;
extern Actor* DAT_145aa4388;

// src: PC_PDB_2019 0x1406e2450.
void BGSProcedureGuardExecState::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* guard = &arContext.rParams.rActor;
    AIProcess* process = guard->currentProcess;
    if (!process || FUN_140db8920(guard) != 0 || !pWarnAndAttackArea->IsRefAt(guard))
        return;

    PackageTarget* suspiciousOf = pSuspiciousOf;
    if (suspiciousOf) {
        const PACK_TARG_TYPE type = suspiciousOf->GetTargType();
        if (type == kTargetNone ||
            (type == kTargetObject && !FUN_140729530(pSuspiciousOf)) ||
            (type == kTargetObjectType && pSuspiciousOf->GetTargObjectType() == kObjectTypeNone) ||
            (type == kTargetLinkedReference && !HasLinkedTarget(&arContext.rParams.rActor, pSuspiciousOf))) {
            suspiciousOf = nullptr;
        }
    }

    BSPointerHandle<TESObjectREFR> hguardedRef = pWarnAndAttackArea->GetReference();
    NiPointer<TESObjectREFR> spguardedRef;
    FUN_14000ab60(hguardedRef, spguardedRef);
    if (spguardedRef) {
        NiPointer<TESObjectREFR> spholder =
            GetRefSmartPointer(spguardedRef->extraList->GetContainerReferenceHandle());
        if (spholder) {
            spguardedRef = spholder;
            process->SetTarget(guard,
                BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(spguardedRef));
        }
        spguardedRef->extraList->AddGuard(guard, DAT_145b5b6d8, false);
        spguardedRef->AddChange(INT32_MIN);
    }

    GuardUtils::FindActorToWarn functor;
    FUN_1406a2310(&functor, *guard, arContext.rParams.quest, spguardedRef,
        suspiciousOf, nullptr, pWarnOnlyArea, pWarnAndAttackArea, pAttackImmediatelyArea);
    process->ForEachActorKnowledge(functor);
    if (!FUN_140e760b0(process) && functor.CheckSuspicions(DAT_145aa4388))
        process->SetHostileGuard(true);

    if (functor.actorToWarn) {
        BSPointerHandle<Actor> hwarnedActor =
            BSPointerHandleManagerInterface<Actor>::GetHandle(functor.actorToWarn);
        guard->InitiateImmediateWarningGuardPackage(hwarnedActor, pWarnAndAttackArea, hguardedRef,
            suspiciousOf, pWarnFromLoc, pWarnOnlyArea, pAttackImmediatelyArea);
    }
}
}   // namespace f4m_1406e2450
