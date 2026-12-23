// src/f4staging/f4blk_140300000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14030a030
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030a030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSZoomData;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSZoomData, 146>* FUN_14030a030(ConcreteFormFactory<BGSZoomData, 146>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030a030
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030a0a0
namespace f4m_14030a0a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140152030(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14030a0a0(void* object, uint32_t flags)
{
    FUN_140152030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14030a0a0

// @f4 0x14030a100
namespace f4m_14030a100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14030a100(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14030a100

// @f4 0x14030a150
namespace f4m_14030a150 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct NiPoint3 { float x, y, z; NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {} };
class TESImageSpaceModifier;

class BGSZoomData : public TESForm {
    struct Data {
        float fovMult;
        unsigned overlay, isModFormID;
        NiPoint3 cameraOffset;
        Data() : fovMult(1.0f), overlay(0), isModFormID(0), cameraOffset(0.0f, 0.0f, 0.0f) {}
    };
    Data zoomData;
    TESImageSpaceModifier* isMod;
public:
    BGSZoomData() : isMod(0) { formType = 146; }
    virtual ~BGSZoomData();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x14030a150
TESForm* ConcreteFormFactory<BGSZoomData, 146>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSZoomData), 0, false);
    return new (storage) BGSZoomData;
}
}   // namespace f4m_14030a150

// @f4 0x14030a1d0
namespace f4m_14030a1d0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSZoomData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSZoomDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x92);
}
}   // namespace f4m_14030a1d0

// @f4 0x14030a1e0
namespace f4m_14030a1e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14030a1e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030a1e0

// @f4 0x14030a1f0
namespace f4m_14030a1f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSZoomData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSZoomDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_14030a1f0

// @f4 0x14030a200
namespace f4m_14030a200 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14030a200(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030a200

// @f4 0x14030a210
namespace f4m_14030a210 {
class BGSZoomData;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4> {
public:
    virtual unsigned FUN_14030a210() const;
};

unsigned ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::FUN_14030a210() const
{
    return 113;
}
}   // namespace f4m_14030a210

// @f4 0x14030a220
namespace f4m_14030a220 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14030a220(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14030a220

// @f4 0x14030a240
namespace f4m_14030a240 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14030a240(void **item);
};

bool HolderStub::FUN_14030a240(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14030a240

// @f4 0x14030a280
namespace f4m_14030a280 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14030a280(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14030a280

// @f4 0x14030a290
namespace f4m_14030a290 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030a290(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030a290

// @f4 0x14030a2e0
namespace f4m_14030a2e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030a2e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14030a2e0

// @f4 0x14030a330
namespace f4m_14030a330 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0x7];
	volatile unsigned __int64 u8;
	volatile unsigned char u10;
	char pad11[0x3];
	volatile unsigned int u14;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned int u30;
	char pad34[0x4];
	volatile unsigned __int64 u38;
};


Object* FUN_14030a330(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u38 = 0;
	apThis->u30 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_14030a330

// @f4 0x14030a360
namespace f4m_14030a360 {
class TESKey;
class TESObjectCELL;
class TESForm;
class TESGlobal;

struct REFR_LOCK
{
    REFR_LOCK() : cBaseLevel(0), pKey(0), cFlags(0), uiNumTries(0) {}

    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    TESForm* GetOwnerRawForm() const;
    int GetOwnershipRank();
    TESGlobal* GetOwnershipGlobal();

    char refState[0xB8];
    TESObjectCELL* pParentCell;
};

class DoorLock
{
public:
    DoorLock(TESObjectREFR* apDoorRef);

    REFR_LOCK LockData;
    TESObjectCELL* pDoorCell;
    TESObjectCELL* pTeleportDoorCell;
    TESForm* pOwnershipForm;
    int iOwnershipRank;
    TESGlobal* pOwnershipGlobal;
};

// src: PC_PDB_2019 0x14030a360
DoorLock::DoorLock(TESObjectREFR* apDoorRef)
{
    pDoorCell = apDoorRef->pParentCell;

    DoorTeleportData* pTeleport = apDoorRef->GetTeleport();
    if (pTeleport)
        pTeleportDoorCell = pTeleport->GetTeleportCell();
    else
        pTeleportDoorCell = 0;

    REFR_LOCK* pLock = apDoorRef->GetLock();
    if (pLock)
    {
        LockData.pKey = pLock->pKey;
        LockData.cBaseLevel = pLock->cBaseLevel;
        LockData.cFlags = pLock->cFlags;
    }
    else
    {
        memset(&LockData, 0, sizeof(LockData));
    }

    pOwnershipForm = apDoorRef->GetOwnerRawForm();
    iOwnershipRank = apDoorRef->GetOwnershipRank();
    pOwnershipGlobal = apDoorRef->GetOwnershipGlobal();
}
}   // namespace f4m_14030a360

// @f4 0x14030a420
namespace f4m_14030a420 {
struct Info_14030a420
{
    union { uint8_t b; uint64_t w; } kind;      // 0x00
    uint64_t value;                             // 0x08
    union { uint8_t b; uint64_t w; } flag;      // 0x10
};

struct Source_14030a420
{
    char pad00[0xb8];
    uint64_t field_b8;
};

void* FUN_14047fc20(Source_14030a420* src);
uint64_t FUN_1400dffb0(void* p);
Info_14030a420* FUN_14047fee0(Source_14030a420* src);
uint64_t FUN_14047eda0(Source_14030a420* src);
uint32_t FUN_14047efb0(Source_14030a420* src);
uint64_t FUN_14047eed0(Source_14030a420* src);

struct Target_14030a420
{
    Info_14030a420 info;        // 0x00
    uint64_t f18;               // 0x18
    uint64_t f20;               // 0x20
    uint64_t f28;               // 0x28
    uint32_t f30;               // 0x30
    uint32_t pad34;
    uint64_t f38;               // 0x38

    void FUN_14030a420(Source_14030a420* src);
};

void Target_14030a420::FUN_14030a420(Source_14030a420* src)
{
    f18 = src->field_b8;
    void* p = FUN_14047fc20(src);
    if (p)
        f20 = FUN_1400dffb0(p);
    else
        f20 = 0;
    Info_14030a420* q = FUN_14047fee0(src);
    if (q) {
        info.value = q->value;
        info.kind.b = q->kind.b;
        info.flag.b = q->flag.b;
    } else {
        memset(&info, 0, sizeof(info));
    }
    f28 = FUN_14047eda0(src);
    f30 = FUN_14047efb0(src);
    f38 = FUN_14047eed0(src);
}
}   // namespace f4m_14030a420

// @f4 0x14030a4c0
namespace f4m_14030a4c0 {
struct Actor;

struct ActorGroup {
    uint8_t unk00[0x40];
    uint16_t flags40;

    bool IsFlag5Set() const { return (flags40 >> 5) & 1; }
    bool IsFlag0Set() const { return flags40 & 1; }
    void* FUN_1403b3220();
    bool FUN_1403af7b0(Actor* actor);
};

struct Actor {
    uint8_t unk000[0xb8];
    ActorGroup* group;
    uint8_t unk0c0[0x210];
    uint32_t flags2d0;

    bool IsFlag30Set() const { return (flags2d0 >> 30) & 1; }
};

struct PlayerCharacter : Actor {
    uint8_t unk2d8[0x164];
    uint32_t flags43c;

    bool IsFlag12Set() const { return (flags43c >> 12) & 1; }
};

struct Requirement {
    uint8_t level;
    uint8_t unk01[0xf];
    uint8_t flags10;
    uint8_t unk11[0xf];
    ActorGroup* owner;
    void* unk28;

    bool FUN_14030a800(Actor* actor, bool checkAll);
    bool FUN_14030a4c0(Actor* actor, void* unused, bool allowUnflagged);
};

extern PlayerCharacter* DAT_145aa4388;
extern int DAT_1436d2c60;

bool FUN_140d828a0(Actor* actor);

bool Requirement::FUN_14030a4c0(Actor* actor, void* unused, bool allowUnflagged)
{
    bool result = false;
    if (actor) {
        if ((flags10 & 1) == 0 && allowUnflagged)
            result = true;
        else if (actor != DAT_145aa4388 && FUN_14030a800(actor, true))
            result = true;
        else if (actor->IsFlag30Set() && FUN_140d828a0(actor) && level < DAT_1436d2c60)
            result = true;
        else {
            if (actor != DAT_145aa4388) {
                if ((owner == 0 && FUN_14030a800(actor, true)) ||
                    ((unk28 == 0 || owner != 0) && actor->group && actor->group->FUN_1403b3220() &&
                     actor->group->FUN_1403af7b0(actor))) {
                    if (!owner || !owner->FUN_1403b3220() || owner->FUN_1403af7b0(actor))
                        result = true;
                    return result;
                }
            }
            if (actor == DAT_145aa4388 && DAT_145aa4388->IsFlag12Set()) {
                if (owner && level != 100 && (!owner->IsFlag0Set() || owner->IsFlag5Set()))
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_14030a4c0

// @f4 0x14030a610
namespace f4m_14030a610 {
class TESForm;
class TESBoundObject;

enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_TYPE_NONE = 0 };

class TESObjectCELL {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(class TESObjectREFR* apActor);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsPublicArea() const { return ((sCellFlags >> 5) & 1) != 0; }
    uint16_t sCellFlags;   // 40
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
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
    TESObjectCELL* pParentCell;   // b8
};

class Actor : public TESObjectREFR {
public:
    bool IsAlarmed();
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, uint32_t auiFlags, PACKAGE_OBJECT_TYPE& aeFoundType) const;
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
    uint64_t unk130;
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
    bool IsMovementBlocked() const { return ((m_uFlags >> 30) & 1) != 0; }
    bool IsInCombatMode() const { return ((uiFlags >> 12) & 1) != 0; }
    uint32_t m_uFlags;    // 2d0
    uint32_t unk2d4;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t uiFlags;     // 43c
};

extern Actor* DAT_145aa4388;            // PlayerCharacter::pinstanceS
extern int DAT_1436d2c60;               // highest lock level an alarmed actor may open
extern TESBoundObject* DAT_1459d6f60;   // the lockpick item

enum LOCK_LEVEL { LOCK_LEVEL_REQUIRES_KEY = 4 };

struct REFR_LOCK {
    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const;
    bool IsLocked() const { return (cFlags & 1) != 0; }
    uint8_t cBaseLevel;      // 00
    TESBoundObject* pKey;    // 08
    uint8_t cFlags;          // 10
};

class DoorLock {
public:
    bool CanActorUnlockDoorLock(Actor* apActor, TESObjectREFR* apDoorRef, bool& abOutMustPick) const;
    bool IsAnOwner(Actor* apActor, bool abCheckFaction) const;

    REFR_LOCK LockData;               // 00
    TESObjectCELL* pDoorCell;         // 18
    TESObjectCELL* pTeleportDoorCell; // 20
    TESForm* pOwnershipForm;          // 28
    int iOwnershipRank;               // 30
    void* pOwnershipGlobal;           // 38
};

// src: PC_PDB_2019 0x14030a610
bool DoorLock::CanActorUnlockDoorLock(Actor* apActor, TESObjectREFR* apDoorRef, bool& abOutMustPick) const {
    PACKAGE_OBJECT_TYPE eFoundType = PACKAGE_OBJECT_TYPE_NONE;
    abOutMustPick = false;
    if (apActor) {
        if (!LockData.IsLocked())
            return true;
        if (apActor != DAT_145aa4388 && IsAnOwner(apActor, true))
            return true;
        if (apActor->IsMovementBlocked() && apActor->IsAlarmed() && LockData.cBaseLevel < DAT_1436d2c60)
            return true;
        if (apActor != DAT_145aa4388 &&
            ((!pTeleportDoorCell && IsAnOwner(apActor, true)) ||
             ((!pOwnershipForm || pTeleportDoorCell) && apActor->pParentCell && apActor->pParentCell->GetOwner() && apActor->pParentCell->IsActorCellOwner(apActor)))) {
            if (!pTeleportDoorCell || !pTeleportDoorCell->GetOwner())
                return true;
            if (pTeleportDoorCell->IsActorCellOwner(apActor))
                goto return_true;
        } else if (apActor == DAT_145aa4388 && DAT_145aa4388->IsInCombatMode()) {
            TESObjectCELL* pCell = pTeleportDoorCell;
            if (pCell && LockData.cBaseLevel != 100) {
                if (!pCell->IsInterior() || pCell->IsPublicArea())
                    return true;
            }
        }
        if (!LockData.IsLocked())
            return true;
        if (LockData.pKey && apActor->HasObjects(LockData.pKey, PACKAGE_OBJECT_TYPE_NONE, 1, 0, eFoundType))
            return true;
        if (LockData.GetLockLevel(apDoorRef) != LOCK_LEVEL_REQUIRES_KEY && apActor->HasObjects(DAT_1459d6f60, PACKAGE_OBJECT_TYPE_NONE, 1, 0, eFoundType)) {
            abOutMustPick = true;
            return true;
        }
    }
    return false;
return_true:
    return true;
}
}   // namespace f4m_14030a610

// @f4 0x14030aaf0
namespace f4m_14030aaf0 {
// FUN_14030aaf0 - DoorLock::CanActorUnlockDoorLock
// src: PC_PDB_2019 0x14030aaf0

// src: PDB 1.10.155
struct TESKey;
struct TESForm;
struct TESObjectCELL;
struct TESGlobal;
struct TESActorBase;
struct TESObjectREFR;

// src: PDB 1.10.155
struct REFR_LOCK {
    unsigned __int8 cBaseLevel;
    TESKey *pKey;
    char cFlags;
    unsigned int uiNumTries;
};

// src: PDB 1.10.155
struct ActorLockData {
    TESActorBase *pActorBase;
    TESKey *pKey1;
    TESKey *pKey2;
    TESKey **pOtherKeysA;
    unsigned __int8 cOtherKeyCount;
    bool bHasLockPick;
    bool bIsAlarmed;
    bool bIsGuard;
};

// src: PDB 1.10.155
struct DoorLock {
    REFR_LOCK LockData;
    TESObjectCELL *pDoorCell;
    TESObjectCELL *pTeleportDoorCell;
    TESForm *pOwnershipForm;
    int iOwnershipRank;
    TESGlobal *pOwnershipGlobal;

    bool CanActorUnlockDoorLock(const ActorLockData &arActorLockData, TESObjectREFR *apDoorRef, bool &abOutMustPick) const;
};

// DoorLock::CanActorIgnoreDoorLock  // src: PC_PDB_2019
bool FUN_14030a990(const DoorLock *this_, const ActorLockData *arActorLockData, bool aFlag);

// REFR_LOCK::GetLockLevel  // src: PDB 1.10.155
int FUN_1400b7d40(const REFR_LOCK *arLock, TESObjectREFR *apDoorRef);

bool DoorLock::CanActorUnlockDoorLock(const ActorLockData &arActorLockData, TESObjectREFR *apDoorRef, bool &abOutMustPick) const
{
    abOutMustPick = false;

    if (FUN_14030a990(this, &arActorLockData, false) || (LockData.cFlags & 1) == 0)
        return true;

    TESKey *pKey = LockData.pKey;
    if (pKey != nullptr)
    {
        if (pKey == arActorLockData.pKey1 || pKey == arActorLockData.pKey2)
            return true;

        TESKey **pOtherKeysA = arActorLockData.pOtherKeysA;
        char bFound = 0;
        if (pOtherKeysA != nullptr)
        {
            unsigned int count = arActorLockData.cOtherKeyCount;
            unsigned int i = 0;
            if (count != 0)
            {
                do
                {
                    if (pOtherKeysA[i] == pKey)
                    {
                        bFound = 1;
                        i = count;
                    }
                    i = i + 1;
                } while (i < count);

                if (bFound != 0)
                    return true;
            }
        }
    }

    if (FUN_1400b7d40(&LockData, apDoorRef) != 4 && arActorLockData.bHasLockPick)
    {
        abOutMustPick = true;
        return true;
    }

    return false;
}
}   // namespace f4m_14030aaf0

// @f4 0x14030acc0
namespace f4m_14030acc0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace f4m_14030acc0

// @f4 0x14030afc0
namespace f4m_14030afc0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14030afc0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void FUN_14030afc0(Cls_14030afc0* self)
{
    void* p = self->ptr18;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
    self->ptr18 = nullptr;
}
}   // namespace f4m_14030afc0
