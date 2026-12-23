// src/f4staging/f4blk_140d70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140d71160
namespace f4m_140d71160 {
class Object;
struct Arg1;

class Object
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
	virtual void V97(unsigned int);
	char pad08[0x2c8];
	unsigned int u2d0;
	char pad2d4[0x2c];
	unsigned __int64 u300;
};

struct Arg1
{
	char pad00[0x20];
	unsigned __int64 u20;
};

extern unsigned char DAT_1437926e8;
void FUN_140e2aaa0(unsigned __int64, Object*, unsigned __int64, Arg1*, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned __int64 FUN_140e3ce90(unsigned __int64, float);

void FUN_140d71160(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	apThis->V97(0);
	unsigned __int64 v0 = apArg1->u20;
	FUN_140e2aaa0(apThis->u300, apThis, v0, apArg1, 0, 0, (unsigned char)DAT_1437926e8, 0);
	}
	unsigned __int64 r2 = FUN_140e3ce90(apThis->u300, 3.0f);
	unsigned __int64 v1 = r2;
	apThis->u2d0 = apThis->u2d0 | 0x1000;
}
}   // namespace f4m_140d71160

// @f4 0x140d711e0
namespace f4m_140d711e0 {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class ActorPackage;
class ActorPackageData;
class BGSDialogueBranch;
class BGSKeyword;
class BGSStoryTeller;
class BGSTopicSubtypeUnion;
enum DIALOGUE_SUBTYPE {};
enum DIALOGUE_TYPE {};
class ExtraDataList;
class TESObjectREFR;
class TESPackage;
class TESTopic;
class TESTopicInfo;
class AIProcess {
public:
    ActorPackage * GetActorPackageThatIsRunning();
};
class Actor {
public:
    TESTopicInfo * GetForceGreetTopic();
    TESPackage * GetCurrentEditorPackage();
};
class BGSStoryTeller {
public:
    TESTopicInfo * GetRunningQuestTopicInfo(DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR *, TESObjectREFR *, TESTopic *, BGSDialogueBranch *, BGSKeyword *);
};
class BGSTopicSubtypeUnion {
public:
    TESTopicInfo * GetTopicInfo(TESObjectREFR *, TESObjectREFR *, bool &) const;
};
class ExtraDataList {
public:
    ActorPackageData * GetActorPackageData();
};

extern uint8_t * DAT_1458d0778;
extern uint8_t * DAT_145aa4388;

uint8_t * FUN_14061a820(uint8_t *, bool *, uint8_t *, uint8_t *, bool, uint8_t *, uint8_t *, uint8_t *);
int64_t FUN_140718000(uint8_t *);

// src: PC_PDB_2019 0x140d711e0
TESTopicInfo * Actor::GetForceGreetTopic()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint8_t *v2;
    int64_t *v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint8_t *v5;
    int64_t v6;
    uint8_t *this_01;
    uint8_t *v7;
    bool home_8;

    if (*(uint8_t **)(self + 0x300) != (uint8_t *)0x0) {
        v1 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetActorPackageThatIsRunning()));
        if (v1 != (uint8_t *)0x0) {
            v7 = *(uint8_t **)(v1 + 0x10);
        }
        else {
            v7 = (uint8_t *)0x0;
        }
        v2 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->GetActorPackageData()));
        if (v2 != (uint8_t *)0x0) {
            v7 = v2;
        }
        if (((v7 != (uint8_t *)0x0) && (v3 = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v7 + 0x10)))(v7), v3 != (int64_t *)0x0)) && (this_00 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*v3 + 0x18)))(v3), this_00 != (uint8_t *)0x0)) {
            home_8 = false;
            v4 = ((uint8_t *)(((BGSTopicSubtypeUnion *)(this_00))->GetTopicInfo((TESObjectREFR *)((uint8_t *)self), (TESObjectREFR *)(DAT_145aa4388), *(bool *)(&home_8))));
            if (v4 != (uint8_t *)0x0) {
                return (TESTopicInfo *)(v4);
            }
        }
    }
    v5 = ((uint8_t *)(((Actor *)(self))->GetCurrentEditorPackage()));
    if ((v5 != (uint8_t *)0x0) && (v6 = FUN_140718000(v5), v6 != 0)) {
        home_8 = false;
        this_01 = (uint8_t *)FUN_140718000(v5);
        v4 = FUN_14061a820(this_01,&home_8,(uint8_t *)self,DAT_145aa4388,false, (uint8_t *)0x0,(uint8_t *)0x0, (uint8_t *)0x0);
        return (TESTopicInfo *)(v4);
    }
    v4 = ((uint8_t *)(((BGSStoryTeller *)(DAT_1458d0778))->GetRunningQuestTopicInfo((DIALOGUE_TYPE)(0), (DIALOGUE_SUBTYPE)(1), (TESObjectREFR *)((uint8_t *)self), (TESObjectREFR *)(DAT_145aa4388), (TESTopic *)((uint8_t *)0x0), (BGSDialogueBranch *)((uint8_t *)0x0), (BGSKeyword *)((uint8_t *)0x0))));
    return (TESTopicInfo *)(v4);
}
}   // namespace f4m_140d711e0

// @f4 0x140d714d0
namespace f4m_140d714d0 {
struct Part;
int FUN_140e352b0(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140d714d0();
};

// Hands the part on when there is one.
int Owner::FUN_140d714d0()
{
    if (part)
        return FUN_140e352b0(part);
    return 0;
}
}   // namespace f4m_140d714d0

// @f4 0x140d714f0
namespace f4m_140d714f0 {
void FUN_140dd0640(__int64, __int64, int);
__int64 FUN_140e352b0(__int64);

void FUN_140d714f0(void* a0)
{
    __int64 process = *(__int64*)((uint8_t*)a0 + 0x300);
    if (process != 0)
    {
        __int64 delays = FUN_140e352b0(process);
        if (delays != 0)
        {
            if ((unsigned int)*(int*)((uint8_t*)delays + 0x18) > 0)
            {
                __int64 scratchAddr;
                {
                    __int64 scratch;
                    scratchAddr = (__int64)&scratch;
                }
                return FUN_140dd0640(delays, scratchAddr, 0);
            }
        }
    }
}
}   // namespace f4m_140d714f0

// @f4 0x140d71530
namespace f4m_140d71530 {
float FUN_140d71530(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xc8);
}
}   // namespace f4m_140d71530

// @f4 0x140d71540
namespace f4m_140d71540 {
struct ActorStateBlock140d71540 {
    char unk000[0x1a0];
    uint32_t flags;
    bool HasFlag14() const { return ((flags >> 14) & 1) != 0; }
    bool HasFlag13() const { return ((flags >> 13) & 1) != 0; }
};

struct ActorBase140d71540 {
    char unk00[0x72];
    uint8_t baseFlags;
};

class Actor140d71540 {
public:
    virtual void Virtual000();
    char unk008[0xd8];
    ActorBase140d71540* baseObject;
    char unk0e8[0x290];
    int32_t pendingCount;
    char unk37c[0x9c];
    ActorStateBlock140d71540* state;
};

extern bool DAT_1437928c8;

struct ActorVtbl140d71540 {
    void* slots[0x7e];
    bool (*IsBlocked)(Actor140d71540* actor);
};

// src: reasoned name (all disabling conditions must be clear)
bool FUN_140d71540(Actor140d71540* actor) {
    if (!DAT_1437928c8 && !(*reinterpret_cast<ActorVtbl140d71540**>(actor))->IsBlocked(actor) && actor->pendingCount == 0) {
        ActorStateBlock140d71540* state = actor->state;
        if ((!state->HasFlag14() || !state->HasFlag13()) && !(actor->baseObject->baseFlags & 1))
            return true;
    }
    return false;
}
}   // namespace f4m_140d71540

// @f4 0x140d715b0
namespace f4m_140d715b0 {
extern "C" void* FUN_140d716f0(void* self, uint32_t a);
extern "C" void* FUN_1404acde0(void* self, void* b);

struct Cls_140d715b0 {
    void* vtable;
};

struct Cls_140d715b0_ret {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

struct Cls_1404acde0_ret {
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void* FUN_140d715b0(Cls_140d715b0* self, void* a2, uint32_t a3)
{
    if (a2 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self);
        Cls_140d715b0_ret* r = static_cast<Cls_140d715b0_ret*>(
            reinterpret_cast<void* (*)(Cls_140d715b0*)>(vtbl[0x488 / 8])(self));
        unsigned int v = r->flags;
        if (((unsigned char)(v >> 0xe) & 1) == 0) {
            void* rax = FUN_140d716f0(self, a3);
            if (rax != nullptr) {
                Cls_1404acde0_ret* r2 = static_cast<Cls_1404acde0_ret*>(FUN_1404acde0(a2, rax));
                if (r2 != nullptr) {
                    return r2->unk68;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140d715b0

// @f4 0x140d71640
namespace f4m_140d71640 {
// Flags word of the form record reached through the owner's virtual accessor.
struct FormFlags {
    char pad[0x1a0];
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 13) & 1) != 0; }
};

struct Component {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void* Query();
};

struct Target {
    char pad[0x20];
    Component component;
};

struct Owner {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Vfunc12();
    virtual void Vfunc13();
    virtual void Vfunc14();
    virtual void Vfunc15();
    virtual void Vfunc16();
    virtual void Vfunc17();
    virtual void Vfunc18();
    virtual void Vfunc19();
    virtual void Vfunc20();
    virtual void Vfunc21();
    virtual void Vfunc22();
    virtual void Vfunc23();
    virtual void Vfunc24();
    virtual void Vfunc25();
    virtual void Vfunc26();
    virtual void Vfunc27();
    virtual void Vfunc28();
    virtual void Vfunc29();
    virtual void Vfunc30();
    virtual void Vfunc31();
    virtual void Vfunc32();
    virtual void Vfunc33();
    virtual void Vfunc34();
    virtual void Vfunc35();
    virtual void Vfunc36();
    virtual void Vfunc37();
    virtual void Vfunc38();
    virtual void Vfunc39();
    virtual void Vfunc40();
    virtual void Vfunc41();
    virtual void Vfunc42();
    virtual void Vfunc43();
    virtual void Vfunc44();
    virtual void Vfunc45();
    virtual void Vfunc46();
    virtual void Vfunc47();
    virtual void Vfunc48();
    virtual void Vfunc49();
    virtual void Vfunc50();
    virtual void Vfunc51();
    virtual void Vfunc52();
    virtual void Vfunc53();
    virtual void Vfunc54();
    virtual void Vfunc55();
    virtual void Vfunc56();
    virtual void Vfunc57();
    virtual void Vfunc58();
    virtual void Vfunc59();
    virtual void Vfunc60();
    virtual void Vfunc61();
    virtual void Vfunc62();
    virtual void Vfunc63();
    virtual void Vfunc64();
    virtual void Vfunc65();
    virtual void Vfunc66();
    virtual void Vfunc67();
    virtual void Vfunc68();
    virtual void Vfunc69();
    virtual void Vfunc70();
    virtual void Vfunc71();
    virtual void Vfunc72();
    virtual void Vfunc73();
    virtual void Vfunc74();
    virtual void Vfunc75();
    virtual void Vfunc76();
    virtual void Vfunc77();
    virtual void Vfunc78();
    virtual void Vfunc79();
    virtual void Vfunc80();
    virtual void Vfunc81();
    virtual void Vfunc82();
    virtual void Vfunc83();
    virtual void Vfunc84();
    virtual void Vfunc85();
    virtual void Vfunc86();
    virtual void Vfunc87();
    virtual void Vfunc88();
    virtual void Vfunc89();
    virtual void Vfunc90();
    virtual void Vfunc91();
    virtual void Vfunc92();
    virtual void Vfunc93();
    virtual void Vfunc94();
    virtual void Vfunc95();
    virtual void Vfunc96();
    virtual void Vfunc97();
    virtual void Vfunc98();
    virtual void Vfunc99();
    virtual void Vfunc100();
    virtual void Vfunc101();
    virtual void Vfunc102();
    virtual void Vfunc103();
    virtual void Vfunc104();
    virtual void Vfunc105();
    virtual void Vfunc106();
    virtual void Vfunc107();
    virtual void Vfunc108();
    virtual void Vfunc109();
    virtual void Vfunc110();
    virtual void Vfunc111();
    virtual void Vfunc112();
    virtual void Vfunc113();
    virtual void Vfunc114();
    virtual void Vfunc115();
    virtual void Vfunc116();
    virtual void Vfunc117();
    virtual void Vfunc118();
    virtual void Vfunc119();
    virtual void Vfunc120();
    virtual void Vfunc121();
    virtual void Vfunc122();
    virtual void Vfunc123();
    virtual void Vfunc124();
    virtual void Vfunc125();
    virtual bool IsDisabled();
    virtual void Vfunc127();
    virtual void Vfunc128();
    virtual void Vfunc129();
    virtual void Vfunc130();
    virtual void Vfunc131();
    virtual void Vfunc132();
    virtual void Vfunc133();
    virtual void Vfunc134();
    virtual void Vfunc135();
    virtual void Vfunc136();
    virtual void Vfunc137();
    virtual void Vfunc138();
    virtual void Vfunc139();
    virtual void Vfunc140();
    virtual void Vfunc141();
    virtual void Vfunc142();
    virtual void Vfunc143();
    virtual void Vfunc144();
    virtual FormFlags* GetForm();
};

Target* FUN_1404acde0(void* source, void* key);
void* FUN_140d716f0(Owner* owner, uint32_t index);

// Resolves the target for the given index through the owner and returns its component query result.
void* FUN_140d71640(Owner* owner, void* source, uint32_t index)
{
    if (owner->IsDisabled()) {
        return 0;
    }
    void* result = 0;
    if (source) {
        if (!owner->GetForm()->IsDeleted()) {
            void* key = FUN_140d716f0(owner, index);
            if (key) {
                Target* target = FUN_1404acde0(source, key);
                if (target) {
                    result = target->component.Query();
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d71640

// @f4 0x140d716f0
namespace f4m_140d716f0 {
class Actor;
class ActorValueInfo;
class BGSMaterialType;

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1 };
}

class BGSBodyPart {
public:
    enum { kExplodable = 1u << 5 };

    char beforeActorValue[0x100];
    ActorValueInfo* actorValue;
    char beforeFlags[0x114 - 0x108];
    uint8_t flags;
    char beforeDestroyedMaterial[0x138 - 0x115];
    BGSMaterialType* destroyedBloodImpactMaterial;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM limb) const;
    bool UsesNonzeroLimbThreshold() const { return (raceFlags >> 12) & 1; }

private:
    char beforeRaceFlags[0x1d8];
    uint32_t raceFlags;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

protected:
    char beforeActorValueOwner[0x58 - sizeof(void*)];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
protected:
    TESRace* GetRace() const
    {
        return (*reinterpret_cast<const VTable* const*>(this))->getRace(this);
    }

private:
    struct VTable {
        void* beforeGetRace[0x488 / sizeof(void*)];
        TESRace* (*getRace)(const TESObjectREFR*);
    };
};

class Actor : public TESObjectREFR {
public:
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM limb);

private:
    BGSBodyPartData* GetBodyPartData() const;
    char beforeRace[0x418 - sizeof(TESObjectREFR)];
    TESRace* pRace;
};

namespace PowerArmor {
bool IsLimbCoveredByPowerArmor(const Actor&, const BGSBodyPartDefs::LIMB_ENUM&);
}

extern "C" Actor* DAT_1459d6fd0;
extern "C" BGSBodyPartData* DAT_1459da308; // Player's body part data override.
extern "C" BGSBodyPartData* DAT_1459da300; // Default body part data.
extern "C" uint32_t DAT_143729180; // Nonzero limb actor value cutoff.

inline BGSBodyPartData* Actor::GetBodyPartData() const
{
    BGSBodyPartData* data = 0;
    if (DAT_1459da308 && this == DAT_1459d6fd0)
        data = DAT_1459da308;
    const TESRace* race = GetRace();
    if (!data) {
        if (race)
            data = race->GetBodyPartData();
        if (!data)
            data = DAT_1459da300;
    }
    return data;
}

// src: PC_PDB_2019 0x140d716f0
BGSMaterialType* Actor::GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM limb)
{
    BGSMaterialType* material = 0;
    if (limb != BGSBodyPartDefs::kNone) {
        BGSBodyPartData* data = GetBodyPartData();
        if (data) {
            BGSBodyPart* part = data->GetBodyPart(limb);
            if (part && (part->flags & BGSBodyPart::kExplodable) && part->destroyedBloodImpactMaterial) {
                const TESRace* race = GetRace();
                const float threshold = race && race->UsesNonzeroLimbThreshold() ? static_cast<float>(DAT_143729180) : 0.0f;
                if (!(GetActorValue(*part->actorValue) > threshold))
                    material = part->destroyedBloodImpactMaterial;
            }
        }
    }
    if (!material) {
        TESRace* race = pRace;
        if (PowerArmor::IsLimbCoveredByPowerArmor(*this, limb))
            race = GetRace();
        if (race)
            return race->GetBloodImpactMaterial(limb);
    }
    return material;
}
}   // namespace f4m_140d716f0

// @f4 0x140d71890
namespace f4m_140d71890 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};



unsigned char FUN_140d71890(Object* apThis)
{
	unsigned int v0 = apThis->p418->u1a0;
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	if (((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_140d71890

// @f4 0x140d718d0
namespace f4m_140d718d0 {
struct ResourceLimit;

struct ResourceOwner
{
    std::aligned_storage<0x300, 8>::type ownerState;
    ResourceLimit* limit;

    bool FUN_140d718d0();
};

float FUN_1406646f0(ResourceOwner* owner);
float FUN_140e3b2d0(ResourceLimit* limit);

bool ResourceOwner::FUN_140d718d0()
{
    bool withinLimit = true;
    const float value = FUN_1406646f0(this);
    if (limit)
    {
        const float maximum = FUN_140e3b2d0(limit);
        if (value > maximum)
            withinLimit = false;
    }
    return withinLimit;
}
}   // namespace f4m_140d718d0

// @f4 0x140d71940
namespace f4m_140d71940 {
extern "C" void* FUN_1403b53d0(void* self);
extern "C" void FUN_140e10a60(void* self, void* arg);

struct Cls_140d71940 {
    uint8_t unk00[0xb8];
    void* ptr0b8;
    uint8_t unk0c0[0x30];
    void* ptr0f0;
};

extern "C" void FUN_140d71940(Cls_140d71940* self)
{
    void* rax = self->ptr0f0;
    if (rax != nullptr) {
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x10);
        if (rax != nullptr) {
            goto label34;
        }
    }
    {
        void* rcx = self->ptr0b8;
        if (rcx == nullptr) {
            return;
        }
        rax = FUN_1403b53d0(rcx);
        if (rax == nullptr) {
            return;
        }
    }
label34:
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x1c8);
    if (rdx == nullptr) {
        return;
    }
    FUN_140e10a60(self, rdx);
}
}   // namespace f4m_140d71940

// @f4 0x140d719a0
namespace f4m_140d719a0 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};



unsigned char FUN_140d719a0(Object* apThis)
{
	unsigned int v0 = apThis->p418->u1a0;
	if (!((unsigned char)(v0 >> 8) & 1))
	{
	if (((unsigned char)(v0 >> 6) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140d719a0

// @f4 0x140d719e0
namespace f4m_140d719e0 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};



unsigned int FUN_140d719e0(Object* apThis)
{

	return (apThis->p418->u1a0 >> 6) & 1;
}
}   // namespace f4m_140d719e0

// @f4 0x140d71a00
namespace f4m_140d71a00 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};



unsigned int FUN_140d71a00(Object* apThis)
{

	return (apThis->p418->u1a0 >> 8) & 1;
}
}   // namespace f4m_140d71a00

// @f4 0x140d71a20
namespace f4m_140d71a20 {
// Whether the actor floats: bit 2 of its race's second data flags.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESRace.h (RACE_DATA)
struct RACE_DATA
{
    unsigned char unknown000[0x58];
    uint32_t flags2;   // 058
};

// src: RTTI (TESRace), data after CommonLibF4 TESRace.h
class TESRace
{
public:
    virtual ~TESRace();

    unsigned char unknown008[0x178];
    RACE_DATA data;   // 180
};

// src: RTTI (Actor), race after CommonLibF4 Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool DoesFloat() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 5A; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x410];
    TESRace* race;   // 418
};

bool Actor::DoesFloat() const
{
    return (race->data.flags2 & 0x4) != 0;
}
}   // namespace f4m_140d71a20

// @f4 0x140d71a40
namespace f4m_140d71a40 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
};



unsigned int FUN_140d71a40(Object* apThis)
{

	return (apThis->p418->u1a0 >> 7) & 1;
}
}   // namespace f4m_140d71a40

// @f4 0x140d71ad0
namespace f4m_140d71ad0 {
struct FUN_140d71ad0_Data
{
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return b ? true : false; }
    uint8_t  unk00[0x1a0];
    uint32_t unkLow : 6;
    uint32_t a      : 1;
    uint32_t unkMid : 4;
    uint32_t b      : 1;
    uint32_t unkHigh : 20;
};

// Reasoned: whether the data (0x418) has flag 6 and not flag 11 (0x1a0).
struct FUN_140d71ad0_Object
{
    bool FUN_140d71ad0() const;

    uint8_t             unk00[0x418];
    FUN_140d71ad0_Data* data; // 0x418
};

bool FUN_140d71ad0_Object::FUN_140d71ad0() const
{
    if (!data->IsA())
        return false;
    return data->IsB() ? false : true;
}
}   // namespace f4m_140d71ad0

// @f4 0x140d71b00
namespace f4m_140d71b00 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1a0];
	unsigned int u1a0;
	char pad1a4[0x34];
	unsigned int u1d8;
};



unsigned char FUN_140d71b00(Object* apThis)
{
	Type1_418* v0 = apThis->p418;
	if (!((unsigned char)(v0->u1a0 >> 7) & 1))
	{
	unsigned int v1 = v0->u1d8 >> 2;
	if (!((unsigned char)(v1) & 1))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140d71b00

// @f4 0x140d71b30
namespace f4m_140d71b30 {
struct FUN_140d71b30_Data
{
    uint8_t unk000[0x1a0];
    int32_t flags; // 0x1a0
};

// Reasoned: the top flag bit of the data at 0x418.
struct FUN_140d71b30_Owner
{
    bool FUN_140d71b30() const;

    uint8_t             unk000[0x418];
    FUN_140d71b30_Data* data; // 0x418
};

bool FUN_140d71b30_Owner::FUN_140d71b30() const
{
    return (data->flags & (int32_t)0x80000000) != 0;
}
}   // namespace f4m_140d71b30

// @f4 0x140d71b50
namespace f4m_140d71b50 {
struct Object;
struct Type1_418;

struct Object
{
	char pad00[0x418];
	Type1_418* p418;
};

struct Type1_418
{
	char pad00[0x1d8];
	unsigned int u1d8;
};



unsigned int FUN_140d71b50(Object* apThis)
{

	return (apThis->p418->u1d8 >> 0xb) & 1;
}
}   // namespace f4m_140d71b50

// @f4 0x140d71b70
namespace f4m_140d71b70 {
class TESRace {
public:
    char pad0[0x1a0];
    uint32_t flags1;
    char pad1[0x1d8 - 0x1a4];
    uint32_t flags2;
};

class Actor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual bool VFunc90() const;
    bool IsAllowedToSwim() const;
    // src: PC_PDB_2019 0x140d71b70
    unsigned char GetTraversalFlags() const;
    char pad[0x418 - 8];
    TESRace* pRace;
};

unsigned char Actor::GetTraversalFlags() const
{
    unsigned char result = 0;
    bool a = (pRace->flags1 >> 8) & 1;
    bool swim = IsAllowedToSwim();
    bool b = (pRace->flags1 >> 7) & 1;
    bool c = VFunc90();
    bool d = (pRace->flags2 >> 11) & 1;
    if (a)
        result |= 1;
    if (swim)
        result |= 2;
    if (b)
        result |= 4;
    if (c)
        result |= 8;
    if (d)
        result |= 0x10;
    return result;
}
}   // namespace f4m_140d71b70

// @f4 0x140d71c30
namespace f4m_140d71c30 {
extern "C" void* FUN_140e72d50(void* self);

extern "C" bool FUN_140d71c30(void* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    if (p != nullptr) {
        void* q = FUN_140e72d50(p);
        if (q != nullptr) {
            if ((*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(q) + 0x300) & 1) != 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140d71c30

// @f4 0x140d71c70
namespace f4m_140d71c70 {
struct ActorProcess;
inline bool IsProcessFlag7(const ActorProcess* p) {
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(p) + 0x1A0) >> 7) & 1;
}

struct KeywordForm;
extern KeywordForm DAT_1458d50f0;

// The keyword lookup interface at +0x48.
class KeywordSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual bool HasKeyword(const KeywordForm* keyword, bool* found);
};

class ActorValueInfo;
// The actor value interface at +0x58.  src: modding community (ActorValueOwner)
class ActorValueOwner {
public:
    virtual void Unk00();
    virtual float GetActorValue(const ActorValueInfo* info);
};

struct PlayerCharacter;
PlayerCharacter* FUN_14006b1f0();
inline const ActorValueInfo* WatchedValue(const PlayerCharacter* player) {
    return *reinterpret_cast<const ActorValueInfo* const*>(reinterpret_cast<const char*>(player) + 0xD8);
}

class CheckedActor {
public:
    bool FUN_140d71c70();

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    KeywordSource keywords;
    uint64_t unk50;
    ActorValueOwner values;
};

inline uint32_t Flags134(const CheckedActor* a) {
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(a) + 0x134);
}
inline bool IsFlag8(const CheckedActor* a) { return (Flags134(a) >> 8) & 1; }
inline bool IsFlag5(const CheckedActor* a) { return (Flags134(a) >> 5) & 1; }
inline ActorProcess* Process(const CheckedActor* a) {
    return *reinterpret_cast<ActorProcess* const*>(reinterpret_cast<const char*>(a) + 0x418);
}

// True when the process flag is set, the keyword is absent, flag 8 is set and flag 5 clear, and the watched value is positive.
bool CheckedActor::FUN_140d71c70() {
    if (IsProcessFlag7(Process(this))) {
        bool found = false;
        keywords.HasKeyword(&DAT_1458d50f0, &found);
        if (!found) {
            if (IsFlag8(this) && !IsFlag5(this)) {
                if (values.GetActorValue(WatchedValue(FUN_14006b1f0())) > 0.0f) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140d71c70

// @f4 0x140d71d10
namespace f4m_140d71d10 {
void* FUN_14040f290(void);
void FUN_140497300(void*);

void FUN_140d71d10(void)
{
    void* result = FUN_14040f290();
    if (result != 0)
    {
        FUN_140497300(result);
    }
}
}   // namespace f4m_140d71d10

// @f4 0x140d71d40
namespace f4m_140d71d40 {
// The setting name looked up here.  src: reasoned name
extern "C" char DAT_1458d50f0[];

// The settings interface reached through the object at +0x48.
// src: reasoned name
struct SettingsInterface
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void unused28();
    virtual void unused30();
    virtual void unused38();
    virtual void unused40();
    virtual void unused48();
    virtual void unused50();
    virtual void unused58();
    virtual void unused60();
    virtual void unused68();
    virtual void unused70();
    virtual void unused78();
    virtual void unused80();
    virtual void unused88();
    virtual void unused90();
    virtual void unused98();
    virtual void unusedA0();
    virtual void GetBool(const char* name, bool* value);
};

// An object that exposes a settings interface at +0x48.  src: reasoned name
struct SettingOwner
{
    uint8_t unknown000[0x48];        // 0x00
    SettingsInterface settings;      // 0x48
};

// src: reasoned name
bool FUN_140d71d40(SettingOwner* self)
{
    bool value = false;
    self->settings.GetBool(DAT_1458d50f0, &value);
    return value;
}
}   // namespace f4m_140d71d40

// @f4 0x140d71d80
namespace f4m_140d71d80 {
extern "C" {
    extern uint8_t DAT_1458d50f0;
    extern void FUN_14081d3d0(void* rcx, void* rdx, uint32_t r8, uint64_t r9);
}

extern "C" void FUN_140d71d80(void* rcx, uint8_t rdx_in, uint32_t r8_in, uint64_t r9_in) {
    uint32_t r8_val = static_cast<uint32_t>(rdx_in);
    void* rdx_target = (void*)&DAT_1458d50f0;
    void* rcx_target = (void*)((uint8_t*)rcx + 0x48);

    FUN_14081d3d0(rcx_target, rdx_target, r8_val, r9_in);
}
}   // namespace f4m_140d71d80

// @f4 0x140d71da0
namespace f4m_140d71da0 {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x13 and
// returns the bool it writes back, false if it writes nothing).
bool FUN_140d71da0(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x13, &result);
    return result;
}
}   // namespace f4m_140d71da0

// @f4 0x140d71de0
namespace f4m_140d71de0 {
struct LockObject
{
    uint32_t state;
};

struct ExtraRecord
{
    uint8_t header[0x18];
    bool value;
};

struct ExtraContainer
{
    uint8_t reserved[8];
    uint64_t list;
    uint8_t reserved2[0x10];
    LockObject lock;
};

struct BaseForm
{
    uint8_t reserved[0x70];
    uint32_t flags;
};

struct Reference
{
    uint8_t reserved[0xe0];
    BaseForm* form;
    uint8_t reserved2[0x18];
    ExtraContainer* extra;

    bool FUN_140d71de0();
};

void FUN_141b10930(LockObject* lock);
void FUN_141b10bf0(LockObject* lock);
ExtraRecord* FUN_140080680(uint64_t* list, uint8_t type);

// Holds a lock for the duration of a scope.
struct LockHolder
{
    LockObject* held;

    void Enter(LockObject* target)
    {
        held = target;
        FUN_141b10930(target);
    }
    void Leave()
    {
        if (held)
        {
            FUN_141b10bf0(held);
        }
    }
};

// Reads the type-0x4d extra-data flag, falling back to bit 13 of the base form's flags.
bool Reference::FUN_140d71de0()
{
    ExtraContainer* container = extra;
    LockHolder holder;
    holder.Enter(&container->lock);
    ExtraRecord* record = FUN_140080680(&container->list, 0x4d);
    holder.Leave();
    if (record)
    {
        return record->value;
    }
    return (form->flags & 0x2000) ? true : false;
}
}   // namespace f4m_140d71de0

// @f4 0x140d71e60
namespace f4m_140d71e60 {
extern "C" bool FUN_14009b900(void* self, bool* out);
extern "C" bool FUN_14009b940(void* self, bool* out);
extern "C" void* FUN_14008f820(void* self);
extern "C" bool FUN_140098b40(const void* self);
extern "C" bool FUN_140098b70(const void* self);

struct Cls_140d71e60 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x18];
    void* unk_100;
    uint8_t unk_108[0x28];
    uint32_t unk_130;
    uint8_t unk_134[0x308];
    uint32_t unk_43c;
};

extern "C" void FUN_140d71e60(Cls_140d71e60* self)
{
    bool essential = false;
    bool protectedFlag = false;
    uint32_t v = self->unk_130 & 0x1e0000U;
    if (v != 0x80000U) {
        bool gotEssential = FUN_14009b900(self->unk_100, &essential);
        bool gotProtected = FUN_14009b940(self->unk_100, &protectedFlag);
        if (!gotEssential || !gotProtected) {
            void* obj = FUN_14008f820(self->unk_100);
            if (obj == nullptr) {
                obj = self->unk_e0;
            }
            if (obj != nullptr) {
                if (!gotEssential) {
                    essential = ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x70) >> 1) & 1) != 0;
                }
                if (!gotProtected) {
                    protectedFlag = ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x70) >> 0xb) & 1) != 0;
                }
            }
            if (!essential && !gotEssential) {
                essential = FUN_140098b40(self->unk_100);
            }
            if (!protectedFlag && !gotProtected) {
                protectedFlag = FUN_140098b70(self->unk_100);
            }
        }
    }
    if (essential) {
        self->unk_43c |= 0x40000U;
    } else {
        self->unk_43c &= 0xfffbffffU;
    }
    if (protectedFlag) {
        self->unk_43c |= 0x80000U;
    } else {
        self->unk_43c &= 0xfff7ffffU;
    }
}
}   // namespace f4m_140d71e60

// @f4 0x140d71fa0
namespace f4m_140d71fa0 {
// Reasoned: whether the first flag (bit 18 at 0x43c) is set, or with the option the second flag (bit 19).
struct FUN_140d71fa0_Object
{
    bool FUN_140d71fa0(bool alsoSecond) const;
    bool IsFirst() const { return first ? true : false; }
    bool IsSecond() const { return second ? true : false; }

    uint8_t  unk00[0x43c];
    uint32_t unkLow : 18;
    uint32_t first  : 1;
    uint32_t second : 1;
    uint32_t unkHigh : 12;
};

bool FUN_140d71fa0_Object::FUN_140d71fa0(bool alsoSecond) const
{
    bool result = IsFirst();
    if (!result && alsoSecond)
        return IsSecond();
    return result;
}
}   // namespace f4m_140d71fa0

// @f4 0x140d71fd0
namespace f4m_140d71fd0 {
// src: PC_PDB_2019 0x140d71fd0

extern void* DAT_1459d6fd0;

class Actor;

struct ActorVTable {
    void* padding[126];
    bool (*CheckVital)(const Actor*);
};

class Actor {
public:
    unsigned char pad0[0x130];
    unsigned int statusFlags;
    unsigned char pad1[0x308];
    unsigned int uiFlags;

    bool CanKillMe(Actor* apActor) const;
};

bool Actor::CanKillMe(Actor* apActor) const
{
    if ((statusFlags & 0x1e0000) == 0x80000)
        goto returnTrue;
    bool bCannotKill = ((uiFlags >> 18) & 1) != 0;
    if (bCannotKill)
        goto returnFalse;
    ActorVTable* vtable = *(ActorVTable**)this;
    if (vtable->CheckVital(this))
        goto returnFalse;
    bool bMustCheckTarget = ((uiFlags >> 19) & 1) != 0;
    if (!bMustCheckTarget)
        goto returnTrue;
    if (apActor == nullptr)
        goto returnFalse;
    if (apActor == reinterpret_cast<Actor*>(DAT_1459d6fd0))
        goto returnTrue;
    goto returnFalse;

returnFalse:
    return false;
returnTrue:
    return true;
}
}   // namespace f4m_140d71fd0
