// src/f4staging/f4blk_140d80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d81290
namespace f4m_140d81290 {
extern "C" void* FUN_140e72bb0(void* self);
extern "C" void FUN_140717d00(void* self, bool flag);
extern "C" void FUN_140d892e0(void* self, uint32_t flag);

struct Cls_140d81290 {
    uint8_t unk00[0x300];
    void* ptr300;
};

struct Node_140d81290 {
    uint8_t unk00[0x20];
    Node_140d81290* ptr20;
    uint8_t unk28[0x24];
    uint8_t flag24;
};

extern "C" void FUN_140d81290(Cls_140d81290* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* rax = FUN_140e72bb0(p);
    Node_140d81290* rdx = static_cast<Node_140d81290*>(self->ptr300);
    Node_140d81290* rcx = rdx->ptr20;
    if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x24) == 0x24) {
        FUN_140d892e0(self, 0);
        return;
    }
    if (rcx == nullptr) {
        return;
    }
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x24) != 0x24) {
        return;
    }
    FUN_140717d00(rcx, true);
    FUN_140d892e0(self, 0);
}
}   // namespace f4m_140d81290

// @f4 0x140d816d0
namespace f4m_140d816d0 {
extern __declspec(thread) int DAT_146a8c9c0;

class TESForm;
class Actor;

struct SavedContext {
    int value;
};

struct ActorHandle {
    uint32_t bits;

    ActorHandle() {}
    ActorHandle(const ActorHandle& other) : bits(other.bits) {}
};

extern ActorHandle DAT_1438cce04;

struct PackageData;

void FUN_140720d40(PackageData* data);
void FUN_140721020(PackageData* data);

class TESPackage {
public:
    PackageData* GetData() { return FUN_14071a080(this); }
    static PackageData* FUN_14071a080(TESPackage* package);

    void* vtable;
    uint8_t unk08[0x18];
    uint32_t packFlags;
    uint8_t unk24[0x9c];
    uint32_t procedureType;
};

TESPackage* FUN_140717660(int procedureType);

struct DefaultObjects {
    TESForm* FormAtF8() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(this) + 0xf8); }
};

DefaultObjects* FUN_14006b2a0();

class AIProcess {
public:
    bool FUN_140e738e0();
    ActorHandle FUN_140e2a230();
    void FUN_140e29120();
    void FUN_140e2a2a0(Actor* actor, ActorHandle target);

    uint8_t GetProcessLevel() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xdf); }
};

bool FUN_140d97220(Actor* actor);

class Actor {
public:
    virtual ~Actor();
    virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008();
    virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B(); virtual void Unk00C();
    virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F(); virtual void Unk010();
    virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B(); virtual void Unk01C();
    virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F(); virtual void Unk020();
    virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028();
    virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B(); virtual void Unk02C();
    virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038();
    virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B(); virtual void Unk03C();
    virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F(); virtual void Unk040();
    virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048();
    virtual void Unk049(); virtual void Unk04A(); virtual void Unk04B(); virtual void Unk04C();
    virtual void Unk04D(); virtual void Unk04E(); virtual void Unk04F(); virtual void Unk050();
    virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058();
    virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B(); virtual void Unk05C();
    virtual void Unk05D(); virtual void Unk05E(); virtual void Unk05F(); virtual void Unk060();
    virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068();
    virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B(); virtual void Unk06C();
    virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F(); virtual void Unk070();
    virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078();
    virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B(); virtual void Unk07C();
    virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F(); virtual void Unk080();
    virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088();
    virtual void Unk089(); virtual void Unk08A(); virtual void Unk08B(); virtual void Unk08C();
    virtual void Unk08D(); virtual void Unk08E(); virtual void Unk08F(); virtual void Unk090();
    virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098();
    virtual void Unk099(); virtual void Unk09A(); virtual void Unk09B(); virtual void Unk09C();
    virtual void Unk09D(); virtual void Unk09E(); virtual void Unk09F(); virtual void Unk0A0();
    virtual void Unk0A1(); virtual void Unk0A2(); virtual void Unk0A3(); virtual void Unk0A4();
    virtual void Unk0A5(); virtual void Unk0A6(); virtual void Unk0A7(); virtual void Unk0A8();
    virtual void Unk0A9(); virtual void Unk0AA(); virtual void Unk0AB(); virtual void Unk0AC();
    virtual void Unk0AD(); virtual void Unk0AE(); virtual void Unk0AF(); virtual void Unk0B0();
    virtual void Unk0B1(); virtual void Unk0B2(); virtual void Unk0B3(); virtual void Unk0B4();
    virtual void Unk0B5(); virtual void Unk0B6(); virtual void Unk0B7(); virtual void Unk0B8();
    virtual void Unk0B9(); virtual void Unk0BA(); virtual void Unk0BB(); virtual void Unk0BC();
    virtual void Unk0BD(); virtual void Unk0BE(); virtual void Unk0BF(); virtual void Unk0C0();
    virtual void Unk0C1(); virtual void Unk0C2(); virtual void Unk0C3(); virtual void Unk0C4();
    virtual void Unk0C5(); virtual void Unk0C6(); virtual void Unk0C7(); virtual void Unk0C8();
    virtual void Unk0C9(); virtual void Unk0CA(); virtual void Unk0CB(); virtual void Unk0CC();
    virtual void Unk0CD(); virtual void Unk0CE(); virtual void Unk0CF(); virtual void Unk0D0();
    virtual void Unk0D1(); virtual void Unk0D2(); virtual void Unk0D3(); virtual void Unk0D4();
    virtual void Unk0D5(); virtual void Unk0D6(); virtual void Unk0D7(); virtual void Unk0D8();
    virtual void Unk0D9(); virtual void Unk0DA(); virtual void Unk0DB(); virtual void Unk0DC();
    virtual void Unk0DD(); virtual void Unk0DE(); virtual void Unk0DF(); virtual void Unk0E0();
    virtual void Unk0E1(); virtual void Unk0E2(); virtual void Unk0E3(); virtual void Unk0E4();
    virtual void Unk0E5(); virtual void Unk0E6(); virtual void Unk0E7(); virtual void Unk0E8();
    virtual void Unk0E9(); virtual void Unk0EA(); virtual void Unk0EB(); virtual void Unk0EC();
    virtual void Unk0ED(); virtual void Unk0EE(); virtual void Unk0EF(); virtual void Unk0F0();
    virtual void Unk0F1(); virtual void Unk0F2(); virtual void Unk0F3(); virtual void Unk0F4();
    virtual void Unk0F5(); virtual void Unk0F6(); virtual void Unk0F7(); virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void PutCreatedPackage(TESPackage* package, bool tempPackage, bool createdPackage, bool allowFromFurniture);
    virtual void Unk0FB(); virtual void Unk0FC(); virtual void Unk0FD();
    virtual bool IsInCombat();

    AIProcess* GetProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300); }
    const ActorHandle& GetCombatTarget() const { return *reinterpret_cast<const ActorHandle*>(reinterpret_cast<const uint8_t*>(this) + 0x380); }

    ActorHandle GetPackageTarget()
    {
        if (GetProcess()) {
            if (IsInCombat() && (!GetProcess()->FUN_140e738e0() || FUN_140d97220(this)))
                return GetCombatTarget();
            return GetProcess()->FUN_140e2a230();
        }
        return DAT_1438cce04;
    }
};

// Gives a high-process actor a freshly created procedure-type 18 package aimed at its current target.
void FUN_140d816d0(Actor* actor)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x6d;
    AIProcess* process = actor->GetProcess();
    if (process && process->GetProcessLevel() <= 1) {
    TESForm* form = FUN_14006b2a0()->FormAtF8();
    TESPackage* package = FUN_140717660(0x12);
    ActorHandle target = actor->GetPackageTarget();
    if (form && package) {
        FUN_140720d40(package->GetData());
        FUN_140721020(package->GetData());
        (&package->packFlags)[0]= (package->packFlags & ~2u) | 0x24;;
        package->procedureType = 0x21;
        process->FUN_140e29120();
        actor->PutCreatedPackage(package, true, true, false);
        process->FUN_140e2a2a0(actor, target);
    }
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140d816d0
