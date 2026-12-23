#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"

class BGSIdleCollection;
class PackageLocation;
class PackageTarget;
class TESCombatStyle;
class TESIdleForm;
class TESPackageData;
class TESQuest;
class TESTopic;
class TESWorldSpace;
struct ConditionItem;

// src: PDB 1.10.155
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

// src: reasoned names from package scheduling and event action types.
struct PackageSchedule
{
    signed char month;
    signed char dayOfWeek;
    signed char dayOfMonth;
    signed char hour;
    int duration;
};

struct PackageEventAction
{
    unsigned int actionType;
    TESIdleForm* idle;
    TESTopic* topic;
};

// src: PDB 1.10.155 for the destination fields.
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarget;
    BGSIdleCollection* pIdleCollection;
    PackageSchedule schedule;
    ConditionItem* conditions;
    TESQuest* pOwnerQuest;
    TESCombatStyle* pCombatStyle;
    PackageEventAction onBegin;
    PackageEventAction onEnd;
    PackageEventAction onChange;
    PackageLocation* pPackSecondLoc;
    int ePROCEDURE_TYPE;

    TESWorldSpace* GetLocationWorld(Actor* apActor) throw();  // Q14: No unwind path for the target pointer.  // src: PC_PDB_2019 0x14071a150
};

static_assert(offsetof(TESPackage, pPackLoc) == 0x38, "Package location");
static_assert(offsetof(TESPackage, ePROCEDURE_TYPE) == 0xc0, "Package procedure type");

// src: PC_PDB_2019
bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle,
                   TESObjectREFR*& result) throw();  // Q14: No unwind path for the target pointer.
TESWorldSpace* FUN_14040f290(TESObjectREFR* reference) throw();  // Q14: No unwind path for the target pointer.
TESPackage* FUN_140e72b90(AIProcess* process) throw();  // Q14: No unwind path for the target pointer.
int FUN_140e72cd0(const AIProcess* process) throw();  // Q14: No unwind path for the target pointer.

// src: reasoned from the lookup by package procedure type and index.
extern const int* const DAT_143797790[];

// src: reasoned from the acquired reference returned by the handle manager.
class ScopedTargetReference
{
public:
    explicit ScopedTargetReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ScopedTargetReference() throw()
    {
        if (reference)
            reference->DecRefCount();
    }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 0x140e29cb0
TESWorldSpace* GetCurrentDestinationWorldSpace(AIProcess* process, Actor* apActor)
{
    TESWorldSpace* destination = nullptr;
    TESObjectREFR* sptarget = nullptr;
    FUN_14000ab60(process->hTarget, sptarget);

    TESPackage* package = process->CurrentPackage.pPackage;
    TESObjectREFR* target = sptarget;
    const ScopedTargetReference targetReference(target);
    if (!package || !apActor)
        return nullptr;

    destination = FUN_14040f290(apActor);
    const int procedureType = package->ePROCEDURE_TYPE;
    const int procedureIndex = FUN_140e72b90(process) ? FUN_140e72cd0(process) :
                                                       process->CurrentPackage.iCurrentProcedureIndex;
    switch (DAT_143797790[procedureType][procedureIndex])
    {
    case 0:
    case 0x31:
        if (package->pPackLoc)
            destination = package->GetLocationWorld(apActor);
        break;
    case 0x2e:
    {
        // Q14: Keep the package's flag byte through the flag extraction.
        unsigned char useLocation = static_cast<unsigned char>(package->PackData.iPackageSpecificFlags);
        useLocation >>= 2;
        useLocation = static_cast<unsigned char>(~useLocation);
        if ((useLocation & 1) && package->pPackLoc)
            destination = package->GetLocationWorld(apActor);
        else if (target)
            destination = FUN_14040f290(target);
        else
            destination = FUN_14040f290(apActor);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 6:
    case 8:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0x1d:
        if (target)
            destination = FUN_14040f290(target);
        else
            destination = FUN_14040f290(apActor);
        break;
    case 4:
    case 5:
    case 7:
        if (package->pPackLoc)
            destination = package->GetLocationWorld(apActor);
        else
            destination = FUN_14040f290(apActor);
        break;
    case 0x1a:
    case 0x37:
        destination = FUN_14040f290(apActor);
        break;
    }
    return destination;
}
