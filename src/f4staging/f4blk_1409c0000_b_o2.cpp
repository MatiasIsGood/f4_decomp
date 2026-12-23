// src/f4staging/f4blk_1409c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409cb090
namespace f4m_1409cb090 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409cb090(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409cb090

// @f4 0x1409cb0e0
namespace f4m_1409cb0e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409cb0e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409cb0e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409cb0e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409cb0e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409cb0e0(void* context, Entry1409cb0e0** item)
{
    EntryManager1409cb0e0* manager = DAT_1458cd0a0;
    Entry1409cb0e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409cb0e0

// @f4 0x1409cb150
namespace f4m_1409cb150 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1409cb150(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1409cb150

// @f4 0x1409cb1b0
namespace f4m_1409cb1b0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t FUN_1409cb1b0(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_1409cb1b0

// @f4 0x1409cb2b0
namespace f4m_1409cb2b0 {
void* FUN_1401e29b0(void*);
uint32_t FUN_1403ffea0(void*, void*, int, int, int64_t);

bool FUN_1409cb2b0(void* object)
{
    return FUN_1403ffea0(object, FUN_1401e29b0(object), 0, 0, 0) != 0;
}
}   // namespace f4m_1409cb2b0

// @f4 0x1409cb2f0
namespace f4m_1409cb2f0 {
// src: reasoned name unknown; kept as the placeholder.
// True when a form of one of three types carries the keyword FUN_1401e29b0 returns.

struct Keyword1409cb2f0;

Keyword1409cb2f0* FUN_1401e29b0();

// The keyword list embedded in a form; its second virtual function tests for one keyword.
class KeywordForm1409cb2f0
{
public:
    virtual void v00();
    virtual bool HasKeyword(Keyword1409cb2f0* keyword, void* instanceData);
};

struct Form1409cb2f0
{
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01b[0x80 - 0x1b];
    KeywordForm1409cb2f0 keywords80;
    uint8_t unk088[0x130 - 0x88];
    KeywordForm1409cb2f0 keywords130;
    KeywordForm1409cb2f0 keywords138;
};

bool FUN_1409cb2f0(Form1409cb2f0* form)
{
    if (form)
    {
        if ((form->formType == 0x30 && form->keywords80.HasKeyword(FUN_1401e29b0(), 0)) ||
            (form->formType == 0x2c && form->keywords138.HasKeyword(FUN_1401e29b0(), 0)) ||
            (form->formType == 0x23 && form->keywords130.HasKeyword(FUN_1401e29b0(), 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_1409cb2f0

// @f4 0x1409cb3b0
namespace f4m_1409cb3b0 {
// src: modding community (ObjectRefHandle: a 32-bit handle to a reference).
struct RefHandleValue {
    uint32_t value;  // 00
};

extern uint32_t DAT_1438cce04;  // the null reference handle

class HandleSource;

// src: reasoned name. An object whose handle source is at +0x100.
struct HandleSourceOwner {
    char unk000[0x100];
    HandleSource* source;  // 100
};

void FUN_140099b90(HandleSource* source, RefHandleValue* handle);  // fills the handle

// src: reasoned name (a getter returning a handle). Starts from the null handle and lets the source fill it.
RefHandleValue* FUN_1409cb3b0(RefHandleValue* handle, HandleSourceOwner* owner)
{
    handle->value = DAT_1438cce04;
    FUN_140099b90(owner->source, handle);
    return handle;
}
}   // namespace f4m_1409cb3b0

// @f4 0x1409cb710
namespace f4m_1409cb710 {
// addr: 0x1409cb710
// src: public symbol PowerArmor::GetInternalBodyPartForDamage(apActor, apBodyPart)

enum LIMB_1409cb710 { };
class BodyPart_1409cb710;

class BodyPartData_1409cb710 {
public:
    BodyPart_1409cb710* FUN_14055f600(LIMB_1409cb710 aeLimb) const;   // body part for a limb
};

class Race_1409cb710 {
public:
    BodyPartData_1409cb710* FUN_140602970() const;   // race body part data
};

struct ActorValueInfo_1409cb710 {
    char pad[0x170];
    int iType;                                  // +0x170
};

struct BodyPartEntry_1409cb710 {
    char pad[0x100];
    ActorValueInfo_1409cb710* pActorValue;      // +0x100
    char pad2[0x0d];
    unsigned char ucLimb;                       // +0x115
};

class ActorValueOwner_1409cb710 {
public:
    virtual ~ActorValueOwner_1409cb710();
    virtual float GetActorValue(const ActorValueInfo_1409cb710& akInfo);
};

struct Actor_1409cb710 {
    char pad[0x58];
    ActorValueOwner_1409cb710 kValueOwner;      // +0x58
    char pad2[0x418 - 0x60];
    Race_1409cb710* pRace;                      // +0x418
};

BodyPart_1409cb710* FUN_1409cb710(Actor_1409cb710* apActor, BodyPartEntry_1409cb710* apBodyPart)
{
    if (!apActor || !apBodyPart)
        return 0;
    ActorValueInfo_1409cb710* pActorValue = apBodyPart->pActorValue;
    if (!pActorValue || pActorValue->iType != 5)
        return 0;
    if (apActor->kValueOwner.GetActorValue(*pActorValue) > 0.0f)
        return 0;
    Race_1409cb710* pRace = apActor->pRace;
    if (!pRace)
        return 0;
    BodyPartData_1409cb710* pParts = pRace->FUN_140602970();
    if (!pParts)
        return 0;
    return pParts->FUN_14055f600((LIMB_1409cb710)apBodyPart->ucLimb);
}
}   // namespace f4m_1409cb710

// @f4 0x1409cb7a0
namespace f4m_1409cb7a0 {
extern "C" void* FUN_140602970(void* self);
extern "C" void* FUN_14055f600(void* self, int flag);

struct Cls_1409cb7a0 {
    uint8_t unk00[0x418];
    void* ptr418;
};

extern "C" void* FUN_1409cb7a0(Cls_1409cb7a0* self)
{
    void* a = FUN_140602970(self->ptr418);
    if (a != nullptr) {
        void* b = FUN_140602970(self->ptr418);
        void* c = FUN_14055f600(b, 1);
        if (c != nullptr) {
            return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x100);
        }
    }
    return nullptr;
}
}   // namespace f4m_1409cb7a0

// @f4 0x1409cb800
namespace f4m_1409cb800 {
struct ActorValueInfo;

// src: PDB 1.10.155
enum ACTOR_VALUE_MODIFIER
{
    AVM_PERMANENT = 0,
    AVM_TEMPORARY = 1,
    AVM_DAMAGE = 2,
};

// src: PDB 1.10.155 (vtable order)
struct ActorValueOwner
{
    virtual ~ActorValueOwner();                                                   // 00
    virtual float GetActorValue(const ActorValueInfo* apInfo) const;              // 08
    virtual float GetPermanentActorValue(const ActorValueInfo* apInfo) const;     // 10
    virtual float GetBaseActorValue(const ActorValueInfo* apInfo) const;          // 18
    virtual void SetBaseActorValue(const ActorValueInfo* apInfo, float afValue);  // 20
    virtual void ModBaseActorValue(const ActorValueInfo* apInfo, float afDelta);  // 28
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo* apInfo, float afDelta); // 30
};

// src: PDB 1.10.155
struct PlayerCharacter;

// src: PDB 1.10.155
struct ActorValue;

struct PowerArmor
{
    static void DrainPlayerBattery(float afAmountToDrain);
};

extern PlayerCharacter* DAT_145aa4388;  // pPlayer.m_pObject

// src: PDB 1.10.155, BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* FUN_14006b1f0();
// src: PDB 1.10.155, PowerArmor::GetBatteryDamageRateValue
ActorValueInfo* FUN_1401e2c90();

// Spends part of the fusion core charge keeping the power armor running:
// the requested amount is scaled by the battery's damage rate, and only a
// suit with charge left is drained.
// src: PC_PDB_2019 0x1409cb800
void PowerArmor::DrainPlayerBattery(float afAmountToDrain)
{
    PlayerCharacter* player = DAT_145aa4388;
    ActorValueInfo* battery = (*reinterpret_cast<ActorValueInfo**>(reinterpret_cast<char*>(FUN_14006b1f0()) + 0x190));
    if ((*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(player) + 0x58)).GetActorValue(battery) > 0.0f)
    {
        const ActorValueInfo* batteryDamageRate = FUN_1401e2c90();
        if (batteryDamageRate)
            afAmountToDrain = afAmountToDrain * (*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(DAT_145aa4388) + 0x58)).GetActorValue(batteryDamageRate);

        if (afAmountToDrain > 0.0f)
        {
            PlayerCharacter* drained = DAT_145aa4388;
            ActorValueInfo* batteryToDrain = (*reinterpret_cast<ActorValueInfo**>(reinterpret_cast<char*>(FUN_14006b1f0()) + 0x190));
            (*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(drained) + 0x58)).ModActorValue(AVM_DAMAGE, batteryToDrain, -afAmountToDrain);
        }
    }
}
}   // namespace f4m_1409cb800

// @f4 0x1409cbe90
namespace f4m_1409cbe90 {
extern "C" void* FUN_1409d3590(void* arg);
extern "C" void* FUN_14008a430(void* arg);
extern "C" void* FUN_1401e2a10();
extern "C" bool FUN_140080710(void* arg, uint8_t code);
extern "C" void FUN_141b10930(void* arg);
extern "C" void FUN_141b10bf0(void* arg);
extern "C" float FUN_14008b320(void* arg);

extern float DAT_142c4b7a8;

struct Inner_1409cbe90
{
    virtual void unk00();
    virtual bool unk08(void* a, void* b);
};

struct Target_1409cbe90
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg, float value);
};

struct Arg0_1409cbe90
{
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
    Target_1409cbe90 target;
};

struct Arg1_1409cbe90
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    Inner_1409cbe90 inner;
};

struct Arg2_1409cbe90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_1409cbe90(Arg0_1409cbe90* arg0, Arg1_1409cbe90* arg1, Arg2_1409cbe90* arg2)
{
    void* handle = FUN_1409d3590(arg0);
    if (!handle)
        return;

    Inner_1409cbe90* inner = &arg1->inner;
    bool accepted = inner->unk08(FUN_1401e2a10(), FUN_14008a430(arg2));

    float value2;
    if (accepted)
    {
        void* slot = &arg2->unk20;
        FUN_141b10930(slot);
        bool flag = FUN_140080710(&arg2->unk08, 0x25);
        if (slot)
            FUN_141b10bf0(slot);
        float value;
        if (flag)
            value = FUN_14008b320(arg2) * DAT_142c4b7a8;
        else
            value = DAT_142c4b7a8;
        value2 = value;
        arg0->target.unk48(handle, value2);
    }
    else
    {
        value2 = 0.0f;
        arg0->target.unk48(handle, value2);
    }
}
}   // namespace f4m_1409cbe90
