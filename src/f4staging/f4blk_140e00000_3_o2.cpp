// src/f4staging/f4blk_140e00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e03ce0
namespace f4m_140e03ce0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const Handle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
};

class AIProcess {
public:
    void StartDeferredKill(bool abFlag);
};

class Actor;
int FUN_140db8920(Actor* apActor);
void FUN_140e79d60(AIProcess* apProcess);
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class Actor : public TESObjectREFR {
public:
    void StartKillMove(Actor* apAttacker);

    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    AIProcess* pCurrentProcess;   // +300
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    uint64_t uiUnknown338;   // meaning unknown
    uint64_t uiUnknown340;   // meaning unknown
    uint64_t uiUnknown348;   // meaning unknown
    uint64_t uiUnknown350;   // meaning unknown
    uint64_t uiUnknown358;   // meaning unknown
    uint64_t uiUnknown360;   // meaning unknown
    uint64_t uiUnknown368;   // meaning unknown
    uint64_t uiUnknown370;   // meaning unknown
    uint64_t uiUnknown378;   // meaning unknown
    uint32_t uiUnknown380;   // meaning unknown
    BSPointerHandle<Actor> hMyKiller;   // +384
    uint64_t uiUnknown388;   // meaning unknown
    uint64_t uiUnknown390;   // meaning unknown
    uint64_t uiUnknown398;   // meaning unknown
    uint64_t uiUnknown3A0;   // meaning unknown
    uint64_t uiUnknown3A8;   // meaning unknown
    uint64_t uiUnknown3B0;   // meaning unknown
    uint64_t uiUnknown3B8;   // meaning unknown
    uint64_t uiUnknown3C0;   // meaning unknown
    uint64_t uiUnknown3C8;   // meaning unknown
    uint64_t uiUnknown3D0;   // meaning unknown
    uint64_t uiUnknown3D8;   // meaning unknown
    uint64_t uiUnknown3E0;   // meaning unknown
    uint64_t uiUnknown3E8;   // meaning unknown
    uint64_t uiUnknown3F0;   // meaning unknown
    uint64_t uiUnknown3F8;   // meaning unknown
    uint64_t uiUnknown400;   // meaning unknown
    uint64_t uiUnknown408;   // meaning unknown
    uint64_t uiUnknown410;   // meaning unknown
    uint64_t uiUnknown418;   // meaning unknown
    uint64_t uiUnknown420;   // meaning unknown
    uint64_t uiUnknown428;   // meaning unknown
    uint64_t uiUnknown430;   // meaning unknown
    uint32_t uiUnknown438;   // meaning unknown
    uint32_t uiFlags;   // +43C
};

// src: PC_PDB_2019 0x140e03ce0
void Actor::StartKillMove(Actor* apAttacker)
{
    if (FUN_140db8920(this) == 0 || FUN_140db8920(this) == 1) {
        FUN_140e79d60(pCurrentProcess);
        if (pCurrentProcess)
            pCurrentProcess->StartDeferredKill(false);
        uiFlags |= 0x4000;
        hMyKiller = apAttacker ? apAttacker->GetHandle() : DAT_1438cce04;
    }
}
}   // namespace f4m_140e03ce0

// @f4 0x140e03e20
namespace f4m_140e03e20 {
// src: reasoned name (a flag test: bit 14 of the uint32_t at offset 0x43c; its real name is not known yet).
uint8_t FUN_140e03e20(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x43c) & 0x4000) != 0;
}
}   // namespace f4m_140e03e20

// @f4 0x140e03e40
namespace f4m_140e03e40 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e79b40(Part* part);

// Passes the part on when there is one.
void FUN_140e03e40(Owner* owner)
{
    if (owner->part)
        FUN_140e79b40(owner->part);
}
}   // namespace f4m_140e03e40

// @f4 0x140e03e60
namespace f4m_140e03e60 {
extern "C" void FUN_140e79b90(void* obj, void* param);

struct FUN_140da21b0_Class
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk_300;
};

extern "C" void FUN_140e03e60(FUN_140da21b0_Class* instance)
{
    void* target = instance->unk_300;

    if (target != nullptr)
    {
        FUN_140e79b90(target, instance);
    }
}
}   // namespace f4m_140e03e60

// @f4 0x140e03e80
namespace f4m_140e03e80 {
struct FUN_140e03e80_Process;
void FUN_140e79ca0(FUN_140e03e80_Process* process, void* value, void* actor);

// Reasoned: forwards to the actor's process (0x300) with the actor, when there is one.
struct FUN_140e03e80_Actor
{
    void FUN_140e03e80(void* value);

    uint8_t                 unk000[0x300];
    FUN_140e03e80_Process* process; // 0x300
};

void FUN_140e03e80_Actor::FUN_140e03e80(void* value)
{
    if (process)
        FUN_140e79ca0(process, value, this);
}
}   // namespace f4m_140e03e80

// @f4 0x140e03ea0
namespace f4m_140e03ea0 {
struct Part;
bool FUN_140e79d00(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140e03ea0();
};

// Hands the part on when there is one.
bool Owner::FUN_140e03ea0()
{
    if (part)
        return FUN_140e79d00(part);
    return false;
}
}   // namespace f4m_140e03ea0

// @f4 0x140e03ec0
namespace f4m_140e03ec0 {
// addr: 0x140e03ec0
// src: reasoned name from call targets

extern float DAT_142c4b7a8;
extern void* DAT_1459d6fd0;
extern "C" void FUN_140e07ed0();
extern "C" float FUN_141b12e50(float minValue, float maxValue);
extern "C" float FUN_140665fc0(int level);

struct Params140e03ec0 {
    void* source;
    void* target;
    void* a;
    void* b;
    int c;
    char d;
};

extern "C" void FUN_140402270(void* self, const Params140e03ec0& params);

class Item140e03ec0 {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual int GetType();
};

void FUN_140e03ec0(void* self, Item140e03ec0* spell, void* target)
{
    bool isDisease = spell->GetType() == 1;
    bool apply = true;
    if (isDisease) {
        float roll = FUN_141b12e50(0.0f, DAT_142c4b7a8);
        apply = FUN_140665fc0(100) > roll;
    }
    if (!apply) {
        return;
    }
    Params140e03ec0 p;
    p.source = spell;
    p.target = target;
    p.a = 0;
    p.b = 0;
    p.c = 0;
    p.d = 0;
    if (isDisease && target) {
        if (target == DAT_1459d6fd0) {
            p.b = (void*)FUN_140e07ed0;
        }
    }
    FUN_140402270(self, p);
}
}   // namespace f4m_140e03ec0

// @f4 0x140e03f90
namespace f4m_140e03f90 {
struct Cls_140e03f90 {
    uint8_t unk00[0x48];
    void* vtable;
};

extern "C" bool FUN_140e03f90(Cls_140e03f90* self)
{
    void** obj = &self->vtable;
    uint8_t a = 0;
    uint8_t b = 0;
    void* vt = *obj;
    typedef void (*Fn)(void*, int, uint8_t*);
    reinterpret_cast<Fn>((reinterpret_cast<void**>(vt))[0x11])(obj, 0x1a, &a);
    vt = *obj;
    reinterpret_cast<Fn>((reinterpret_cast<void**>(vt))[0x11])(obj, 0x1b, &b);
    if (a != 0 && b == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e03f90
