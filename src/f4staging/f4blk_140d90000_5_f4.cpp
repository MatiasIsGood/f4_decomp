// src/f4staging/f4blk_140d90000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d95a50
namespace f4m_140d95a50 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct TESObjectREFR;
struct TESQuest;
struct TESCombatStyle;
struct TESCustomPackageData;

// A package: what an actor is doing.  src: RTTI (TESPackage)
struct TESPackage {
    bool GetPackFlag(uint32_t bit) const { return (packFlags >> bit) & 1; }

    uint8_t unknown00[0x20];
    uint32_t packFlags;
    uint8_t unknown24[0x44];
    TESCombatStyle* combatStyle;
    TESQuest* ownerQuest;
    uint8_t unknown78[0x48];
    int32_t procedureType;
};

// The process that runs an actor's AI.  src: RTTI (AIProcess)
struct AIProcess {
    uint8_t unknown00[0x20];
    TESPackage* currentPackage;
};

TESPackage* FUN_140717660(int32_t packageType);
void FUN_140718190(TESPackage* package, int32_t packageType);
void FUN_140718f90(TESPackage* package, TESQuest* quest);
int32_t FUN_140718fc0(TESPackage* package);
void FUN_140718fd0(TESPackage* package, int32_t speed);
TESCustomPackageData* FUN_14071a080(TESPackage* package);
void FUN_1407218e0(TESCustomPackageData* data);
void FUN_140721a80(TESCustomPackageData* data, TESObjectREFR* fleeFrom, float fleeDistance, float goalRadius,
                   float avoidRadius, bool quiet, bool faceTarget);

// Switches the thread's allocation context for one scope.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};

// An actor.  src: RTTI (Actor)
class Actor {
public:
    void FUN_140d95a50(TESObjectREFR* fleeFrom, float fleeDistance, float goalRadius, float avoidRadius, bool quiet, bool faceTarget);

    void** vtable;
    uint8_t unknown008[0x2f8];
    AIProcess* currentProcess;
};

typedef void (*PutCreatedPackageCall)(Actor* actor, TESPackage* package, bool tempPackage, bool createdPackage, bool allowFromFurniture);

// Starts a temporary flee package built from the actor's current package.
void Actor::FUN_140d95a50(TESObjectREFR* fleeFrom, float fleeDistance, float goalRadius, float avoidRadius, bool quiet, bool faceTarget)
{
    MemoryContextScope context(109);
    TESPackage* current = currentProcess ? currentProcess->currentPackage : 0;

    TESPackage* package = FUN_140717660(0x12);
    FUN_140718190(package, 0x12);
    package->packFlags |= 6;
    if (current) {
        package->combatStyle = current->combatStyle;
        if (current->GetPackFlag(23)) {
            package->packFlags |= 0x800000;
        } else {
            package->packFlags &= ~0x800000u;
        }
        FUN_140718f90(package, current->ownerQuest);
        FUN_140718fd0(package, FUN_140718fc0(current));
    }
    package->procedureType = 0x32;
    FUN_1407218e0(FUN_14071a080(package));
    FUN_140721a80(FUN_14071a080(package), fleeFrom, fleeDistance, goalRadius, avoidRadius, quiet, faceTarget);
    reinterpret_cast<PutCreatedPackageCall>(vtable[0x7d0 / 8])(this, package, true, true, false);
}
}   // namespace f4m_140d95a50

// @f4 0x140d95e40
namespace f4m_140d95e40 {
class AIProcess;
class Actor;
enum PACK_TARG_TYPE {};
enum PTYPE {};
class PackageLocation;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
unsigned char * InitializeFields0And8And10(unsigned char *);
class AIProcess {
public:
    void ComputeLastTimeProcessed();
    void SavePackageToExtraData(Actor *);
    void ClearActionHeadTrackTarget(Actor *, bool);
    void ClearRunOncePackage(Actor &);
};
class Actor {
public:
    void InitiatePickPocketWarning(Actor * apActor);
};
class PackageLocation {
public:
    void SetLocReference(TESObjectREFR *);
};
class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR *);
    void SetTargValue(int);
};
class TESPackage {
public:
    static TESPackage * CreatePackage(PTYPE);
    void SetPackType(PTYPE);
    void SetPackageLocation(PackageLocation const *);
    void SetPackageTarget(PackageTarget *);
    bool IsInterruptPackage();
};

extern uint64_t DAT_145aa4388;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_1407264f0(uint8_t *);
void FUN_1407265f0(uint8_t *);

void FUN_1407293e0(uint8_t *);

int64_t FUN_140e2a710(int64_t);

uint8_t FUN_140eb1d00(uint64_t);
inline bool bit_21(uint32_t f) { return (f >> 21) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140d95e40
void Actor::InitiatePickPocketWarning(Actor * apActor)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    int64_t v2;
    char v3;
    bool v4;
    uint64_t v5;
    uint8_t *v6;
    uint8_t s58[24];
    uint8_t s40[40];

    MemoryContextScope ctx0(0x6d);
    v3 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x7f0))(self);
    if (v3 == '\0') {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearRunOncePackage(*(Actor *)(self));
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearActionHeadTrackTarget((Actor *)(self), true);
        v5 = *(int64_t *)(self + 0x300);
        v2 = *(int64_t *)(v5 + 0x20);
        if (v5 > 0) {
            v5 = FUN_140e2a710(v5);
            if (v5 != 0) {
                v6 = (uint8_t *)0x0;
                if (*(int64_t *)(self + 0x300) != 0) {
                    v6 = (uint8_t *)FUN_140e2a710(*(int64_t *)(self + 0x300));
                }
                v4 = ((TESPackage *)(v6))->IsInterruptPackage();
                if (v4) {
                    (*(void (**)(uint8_t *))(*(int64_t *)self + 0x7b0))(self);
                }
            }
        }
        v6 = ((uint8_t *)(TESPackage::CreatePackage((PTYPE)(0x23))));
        ((TESPackage *)(v6))->SetPackType((PTYPE)(0x23));
        *(uint32_t *)(v6 + 0x20) = *(uint32_t *)(v6 + 0x20) | 6;
        FUN_1407264f0(s40);
        ((PackageLocation *)(s40))->SetLocReference((TESObjectREFR *)((uint8_t *)a1));
        ((TESPackage *)(v6))->SetPackageLocation((PackageLocation const *)(s40));
        InitializeFields0And8And10((uint8_t *)s58);
        ((TESPackage *)(v6))->SetPackageTarget((PackageTarget *)(s58));
        *(uint32_t *)(v6 + 0xc0) = 0x29;
        ((PackageTarget *)(*(uint8_t **)(v6 + 0x40)))->SetTargType((PACK_TARG_TYPE)(0));
        ((PackageTarget *)(*(uint8_t **)(v6 + 0x40)))->SetTargReference((TESObjectREFR *)((uint8_t *)a1));
        ((PackageTarget *)(*(uint8_t **)(v6 + 0x40)))->SetTargValue(0);
        if (v2 != 0) {
            if (bit_21(*(uint32_t *)(v2 + 0x20))) {
                *(uint32_t *)(v6 + 0x20) = *(uint32_t *)(v6 + 0x20) | 0x200000;
            }
            else {
                *(uint32_t *)(v6 + 0x20) = *(uint32_t *)(v6 + 0x20) & 0xffdfffff;
            }
        }
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ComputeLastTimeProcessed();
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SavePackageToExtraData((Actor *)(self));
        (*(void (**)(uint8_t *, uint8_t *, uint64_t, bool, uint8_t))(*(int64_t *)self + 2000))(self,v6,0,true,0);
        FUN_140eb1d00(DAT_145aa4388);
        FUN_1407293e0(s58);
        FUN_1407265f0(s40);
    }
    return;
}
}   // namespace f4m_140d95e40
