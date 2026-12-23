// src/f4staging/f4blk_140330000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14033d010
namespace f4m_14033d010 {
class Actor;
class TESBoundObject;
class DoorTeleportData;
class BGSDialogueBranch;
class ActorValueInfo;
enum LOCK_LEVEL : int { KeyRequired = 4 };
enum PACKAGE_OBJECT_TYPE : int { AnyPackageObject };
enum COMMAND_REFUSAL_TYPE : int { CommandAccepted, RefuseTeleport, CannotUseDoor, RefuseCrime };
struct REFR_LOCK;
class TESObjectREFR {
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor*, bool, bool) const;
};
struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESBoundObject* pKey;
    unsigned char cFlags;
    LOCK_LEVEL GetLockLevel(TESObjectREFR*) const;
    int GetLevel(TESObjectREFR*) const;
};
enum DIALOGUE_TYPE { CommandDialogue = 4 };
enum DIALOGUE_SUBTYPE { RefuseAction = 20, RefuseOwned = 22 };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
    void SetPCapLineFired(bool);
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class ActorValue {
public:
    char beforeLockpicking[0x138];
    ActorValueInfo* pLOCKPICKING;
};
template<class T> struct BSTSingletonImplicit { static T& QInstance(); };
struct RACE_DATA {
    char attributes[0x20];
    unsigned iFlags;
    bool GetFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class TESRace {
public:
    char raceForm[0x180];
    RACE_DATA Data;
};
class Actor {
public:
    char referenceBases[0x58];
    ActorValueOwner values;
    char processState[0x300 - 0x60];
    AIProcess* pCurrentProcess;
    char actorData[0x418 - 0x308];
    TESRace* pRace;
    bool HasObjects(TESBoundObject*, PACKAGE_OBJECT_TYPE, int, unsigned, PACKAGE_OBJECT_TYPE&) const;
};
extern const float DAT_142c49180;
extern TESObjectREFR* DAT_145aa4388;
extern TESBoundObject* DAT_1459d6f60;

class TESObjectDOOR {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                   float afMoralityMult) const;
};

// src: PC_PDB_2019 0x14033d010
COMMAND_REFUSAL_TYPE TESObjectDOOR::CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                       float afMoralityMult) const {
    COMMAND_REFUSAL_TYPE eUseItem = CommandAccepted;
    DoorTeleportData* teleport = apItemActivated->GetTeleport();
    REFR_LOCK* lock = apItemActivated->GetLock();
    if (apActor->pRace->Data.GetFlag(20)) {
        eUseItem = CannotUseDoor;
    } else if (lock && (lock->cFlags & 1)) {
        if (abOwned && afMoralityMult > DAT_142c49180) {
            apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseOwned, DAT_145aa4388, 0, false, false, true, false);
            eUseItem = RefuseCrime;
            goto done;
        }
        PACKAGE_OBJECT_TYPE matchId = AnyPackageObject;
        if (!lock->pKey || apActor->HasObjects(lock->pKey, AnyPackageObject, 1, 0, matchId) ||
            lock->GetLockLevel(apItemActivated) != KeyRequired) {
            if (apItemActivated->IsAnOwner(apActor, true, true))
                goto done;
            if (apActor->HasObjects(DAT_1459d6f60, AnyPackageObject, 1, 0, matchId)) {
                const ActorValueInfo& lockpicking = *BSTSingletonImplicit<ActorValue>::QInstance().pLOCKPICKING;
                float skill = apActor->values.GetActorValue(lockpicking);
                if (skill >= lock->GetLevel(apItemActivated))
                    goto done;
            }
        }
        eUseItem = CannotUseDoor;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, DAT_145aa4388, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    } else if (teleport) {
        eUseItem = RefuseTeleport;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, DAT_145aa4388, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    }
done:
    return eUseItem;
}
}   // namespace f4m_14033d010

// @f4 0x14033d280
namespace f4m_14033d280 {
class Arg1;
struct Object;
struct Type2_e0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0xc];
	unsigned int u14;
	char pad18[0xc8];
	Type2_e0* pe0;
};

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

struct Type2_e0
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 DAT_145aa4388;
unsigned __int64 FUN_14047fc20(Arg1*);
unsigned char FUN_140e99520(unsigned __int64);
void FUN_1404108a0(Arg1*, unsigned __int64);
unsigned __int64 FUN_1427b0320(unsigned int, unsigned char);

void FUN_14033d280(Object* apThis, Arg1* apArg1, void*, unsigned char auiArg3)
{
	if (apArg1)
	{
	unsigned __int64 r0 = FUN_14047fc20(apArg1);
	unsigned __int64 v2;
	v2 = r0;
	if (!r0)
	{
	if (!(unsigned char)((unsigned char)auiArg3))
	{
	if (apThis->u50)
	{
	unsigned char r1 = FUN_140e99520(DAT_145aa4388);
	if (!(unsigned char)r1)
	{
	FUN_1404108a0(apArg1, apThis->u50);
	}
	}
	}
	unsigned __int64 r3 = apArg1->V140();
	unsigned __int64 v1;
	v1 = r3;
	if (r3)
	{
	unsigned __int64 v0;
	v0 = (unsigned __int64)apArg1->pe0;
	if (!((unsigned char)(apArg1->pe0->u10 >> 4) & 1))
	{
	unsigned __int64 r4 = FUN_1427b0320(apArg1->u14, 1);
	v0 = r4;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	}
}
}   // namespace f4m_14033d280

// @f4 0x14033d4a0
namespace f4m_14033d4a0 {
extern "C" void* FUN_14047fc20(void* self);
extern "C" bool FUN_140e99520(void* self);
extern "C" void FUN_1404108a0(void* self, void* arg);
extern "C" void* DAT_145aa4388;

struct Cls_14033d4a0 {
    uint8_t unk00[0x58];
    void* ptr58;
};

extern "C" void FUN_14033d4a0(Cls_14033d4a0* self, void* arg, uint8_t flag, uint8_t flag2)
{
    if (flag2 != 0) {
        return;
    }
    if (self->ptr58 != nullptr && arg != nullptr) {
        if (FUN_14047fc20(arg) == nullptr) {
            if (!FUN_140e99520(DAT_145aa4388)) {
                FUN_1404108a0(arg, self->ptr58);
            }
        }
    }
}
}   // namespace f4m_14033d4a0

// @f4 0x14033dd80
namespace f4m_14033dd80 {
class TESForm;
class TESActorBase;
class TESWorldSpace;
class TESObjectCELL;
class DoorTeleportData;
class Actor;

class TESObjectDOOR {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint8_t cFlags;  // +0x130
    static bool CanActorIgnoreLock(class DoorLock* apDoorLock, Actor* apActor, class TESObjectREFR* apDoorRef,
                                   bool abactivate, bool abmovement);
};

class TESObjectCELL {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cCellFlags;  // +0x40
    bool IsActorTrespassing(class TESObjectREFR* apActor);
    TESForm* GetOwner() const;
    static bool CheckOwnership(TESActorBase* apActorBase, TESForm* apOwner, int aiRank);
};

class DoorTeleportData {
public:
    TESObjectCELL* GetTeleportCell();
    TESWorldSpace* GetTeleportWorldSpace();
};

struct OBJ_REFR {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    TESObjectDOOR* pObjectReference;  // +0x20
};

class TESObjectREFR {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;  // +0xb8
    OBJ_REFR data;               // +0xc0
    DoorTeleportData* GetTeleport() const;
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad_e8[0x354];  // +0xe8 .. +0x43c
    uint32_t uiFlags;  // +0x43c
    bool IsFollowing(Actor* apLeader);
    TESActorBase* GetActorBase() const;
};

class DoorLock {
public:
    bool CanActorIgnoreDoorLock(Actor* apActor, bool abactivate, bool abmovement) const;
};

struct WorldSpaceOwnerData {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    TESForm* pOwner;  // +0x20
};

void* ResolveCachedOrCreatedData(void* apData);

extern Actor* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;

// src: PC_PDB_2019 0x14033dd80
bool TESObjectDOOR::CanActorIgnoreLock(DoorLock* apDoorLock, Actor* apActor, TESObjectREFR* apDoorRef, bool abactivate,
                                       bool abmovement)
{
    if (apDoorRef->data.pObjectReference->cFlags & 2)
        return true;
    if (!apActor || !apDoorLock)
        return false;

    DoorTeleportData* pTeleport = apDoorRef->GetTeleport();
    if (pTeleport) {
        if (apActor->IsFollowing(DAT_145aa4388))
            return true;

        if ((uint8_t)(apActor->uiFlags >> 12) & 1) {
            TESObjectCELL* pCell = pTeleport->GetTeleportCell();
            if (pCell) {
                if (!pCell->IsActorTrespassing(apActor))
                    return true;
            } else {
                TESWorldSpace* pWorld = pTeleport->GetTeleportWorldSpace();
                if (!pWorld)
                    return true;
                WorldSpaceOwnerData* pData = (WorldSpaceOwnerData*)ResolveCachedOrCreatedData(pWorld);
                if (!pData)
                    return true;
                TESForm* pOwner = pData->pOwner;
                if (!pOwner || TESObjectCELL::CheckOwnership(apActor->GetActorBase(), pOwner, -1))
                    return true;
            }
        } else if (apActor == DAT_1459d6fd0 && pTeleport->GetTeleportWorldSpace()) {
            TESObjectCELL* pParent = apDoorRef->pParentCell;
            if (pParent && (pParent->cCellFlags & 1)) {
                if (TESObjectCELL::CheckOwnership(apActor->GetActorBase(), pParent->GetOwner(), -1))
                    return true;
            }
        }
    }
    return apDoorLock->CanActorIgnoreDoorLock(apActor, abactivate, abmovement);
}
}   // namespace f4m_14033dd80

// @f4 0x14033dee0
namespace f4m_14033dee0 {
struct ObjectReference;
struct Actor;
typedef std::aligned_storage<0x40, 8>::type InteractionContext;

void FUN_14030a360(InteractionContext* context, ObjectReference* object);
bool FUN_14033dd80(InteractionContext* context, Actor* actor, ObjectReference* object,
                   bool allowInteraction, bool notify);

struct ObjectReference {
    bool FUN_14033dee0(Actor* actor, bool allowInteraction, bool notify);
};

bool ObjectReference::FUN_14033dee0(Actor* actor, bool allowInteraction, bool notify)
{
    InteractionContext context;
    FUN_14030a360(&context, this);
    return FUN_14033dd80(&context, actor, this, allowInteraction, notify);
}
}   // namespace f4m_14033dee0

// @f4 0x14033df70
namespace f4m_14033df70 {
extern "C" void FUN_14030a360(void* self, void* src);
extern "C" void FUN_14030a610(void* self, void* a, void* b, void* c);

extern "C" void FUN_14033df70(void* a, void* b, void* c)
{
    uint8_t buf[0x40];
    FUN_14030a360(buf, a);
    FUN_14030a610(buf, b, a, c);
}
}   // namespace f4m_14033df70
