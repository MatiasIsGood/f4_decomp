// src/f4staging/f4blk_140f50000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x140f53c40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f53c40 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectCELL : public TESForm {};
class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    char eLocType;
    unsigned iRad, uiRefCollectionIndex;
    TESForm* pObject;
    void SetLocReference(TESObjectREFR*);
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
extern void FUN_1407268b0(PackageLocation*, TESForm*);

enum PACK_TARG_TYPE { kReference };
class PackageTarget {
public:
    PackageTarget();
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    unsigned char eTargType;
    TESForm* pObject;
    int iValue;
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);
    void operator delete(void* mem) { MemoryManager::Instance().Deallocate(mem, false); }
};
enum PTYPE { kFlee = 22 };
class TESPackage : public TESForm {
public:
protected:
    TESPackage();
public:
    void SetPackageLocation(const PackageLocation*);
    void SetPackageTarget(PackageTarget*);
    void SetPackType(PTYPE);
    void SetIsCreated(bool);
    struct { unsigned flags; char data[12]; } PackData;
    void* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    void* pIdleCollection;
    char packSched[16];
    void *packConditions, *pCombatStyle, *pOwnerQuest;
    char OnBegin[24], OnEnd[24], OnChange[24];
    int ePROCEDURE_TYPE;
    unsigned uiRefCount;
};

class FleePackage : public TESPackage {
public:
    FleePackage(TESObjectREFR* apActor, TESObjectCELL* pcell, TESObjectREFR* apRef);
    virtual ~FleePackage();
    struct AvoidRefs : BSTArrayHeapAllocator, BSTArrayBase {} AvoidRefsA;
    NiPoint3 pFleePoint;
    float fFleeTimer;
    unsigned hTeleportDoor, hRefFleeTo;
    bool bEvaluatePoint, bCombatMode, bFleeSucceeded, bknowstarget, busehorse;
};
extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x140f53c40
FleePackage::FleePackage(TESObjectREFR* apActor, TESObjectCELL* pcell, TESObjectREFR* apRef)
    : hTeleportDoor(0), hRefFleeTo(0)
{
    SetPackType(kFlee);
    PackData.flags |= 6;
    bEvaluatePoint = true;
    if (apActor) {
        PackageLocation* location = new PackageLocation;
        if (!pcell && !apRef) {
            location->SetLocReference(apActor);
            bEvaluatePoint = true;
        } else {
            if (apRef)
                location->SetLocReference(apRef);
            else
                FUN_1407268b0(location, pcell);
            bEvaluatePoint = false;
        }
        SetPackageLocation(location);
        delete location;
        PackageTarget* target = new PackageTarget;
        SetPackageTarget(target);
        delete target;
        ePROCEDURE_TYPE = 17;
        pPackTarg->SetTargType(kReference);
        pPackTarg->SetTargReference(apActor);
    }
    SetIsCreated(true);
    pFleePoint.x = DAT_145c08da0.x;
    pFleePoint.y = DAT_145c08da0.y;
    // Q14: The component subscript preserves the order of the final point store.
    (&pFleePoint.z)[0] = DAT_145c08da0.z;
    fFleeTimer = -1.0f;
    bFleeSucceeded = bknowstarget = false;
    hTeleportDoor = hRefFleeTo = 0;
    busehorse = false;
    bCombatMode = true;
}
}   // namespace f4m_140f53c40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
