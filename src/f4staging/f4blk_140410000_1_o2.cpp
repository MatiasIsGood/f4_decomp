// src/f4staging/f4blk_140410000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140411410
namespace f4m_140411410 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_14000a8a0(void* out, void* src);

struct FUN_140411410_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" uint32_t* FUN_140411410(FUN_140411410_Struct* self, uint32_t* out)
{
    if (self != nullptr && (self->unk28 & 0x3FF) == 0) {
        *out = DAT_1438cce04;
        return out;
    }
    FUN_14000a8a0(out, self);
    return out;
}
}   // namespace f4m_140411410

// @f4 0x140411460
namespace f4m_140411460 {
struct Cls_140411460 {
    uint8_t unk00[0x460];
};

extern "C" void* FUN_140411460(Cls_140411460* self, void* obj)
{
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        void* result = reinterpret_cast<void* (__fastcall*)(void*)>(vtable[0x460 / 8])(obj);
        if (result != nullptr) {
            void** vtable2 = *reinterpret_cast<void***>(obj);
            void* result2 = reinterpret_cast<void* (__fastcall*)(void*)>(vtable2[0x460 / 8])(obj);
            bool flag = (*reinterpret_cast<uint8_t*>(self) == 0);
            void** vtable3 = *reinterpret_cast<void***>(result2);
            reinterpret_cast<void (__fastcall*)(void*, bool)>(vtable3[0x168 / 8])(result2, flag);
        }
    }
    return reinterpret_cast<void*>(1);
}
}   // namespace f4m_140411460

// @f4 0x1404115c0
namespace f4m_1404115c0 {
class TESObjectREFR;
void FUN_1401547a0(TESObjectREFR* reference, uint16_t flags, bool enabled);
bool FUN_140153cc0(TESObjectREFR* reference);
void FUN_140380a10(TESObjectREFR* reference);

// src: TESObjectREFR::SetWantsDelete in CommonLibF4 and reference-handle cleanup callers.
void SetReferenceWantsDelete(TESObjectREFR* reference, bool wantsDelete)
{
    FUN_1401547a0(reference, 1, wantsDelete);
    if (wantsDelete && FUN_140153cc0(reference))
        FUN_140380a10(reference);
}
}   // namespace f4m_1404115c0

// @f4 0x140411610
namespace f4m_140411610 {
struct Source_140411610 {
    uint8_t unk00[0x10];
    uint32_t flags;      
};

struct Event_140411610 {
    uint8_t unk00[0x30];
};

struct Sink_140411610 {
    virtual void unk00();
    virtual void unk08(Event_140411610* event, float value, int flag);
    virtual void unk10(Event_140411610* event, float value, int flag);
};

extern void* DAT_1458cd038;
extern Sink_140411610* DAT_1459d75b8;

void FUN_140768620(void* source, Event_140411610* out, Source_140411610* self);
void FUN_14248a7f0(Event_140411610* event);
void FUN_1424891c0(Event_140411610* event);

void FUN_140411610(Source_140411610* self, bool condition, float value)
{
    if (condition) {
        uint32_t flags = self->flags;
        if ((uint8_t)(flags >> 0xB) & 1)
            return;
        Event_140411610 event;
        FUN_140768620(DAT_1458cd038, &event, self);
        FUN_14248a7f0(&event);
        DAT_1459d75b8->unk08(&event, value, 1);
        FUN_1424891c0(&event);
    } else {
        Event_140411610 event;
        FUN_140768620(DAT_1458cd038, &event, self);
        FUN_14248a7f0(&event);
        DAT_1459d75b8->unk10(&event, value, 1);
        FUN_1424891c0(&event);
    }
}
}   // namespace f4m_140411610

// @f4 0x1404116d0
namespace f4m_1404116d0 {
// FUN_1404116d0: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_1404116d0 {
    uint64_t unk00;  // 00

    void FUN_14008d430();
};

struct Object_1404116d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_1404116d0* inner;  // 100

    void FUN_1404116d0();
};

void Object_1404116d0::FUN_1404116d0()
{
    inner->FUN_14008d430();
}
}   // namespace f4m_1404116d0

// @f4 0x1404116f0
namespace f4m_1404116f0 {
extern "C" bool FUN_1403468f0(void* self);

struct FUN_1404116f0_Struct {
    uint8_t unk00[0xE0];
    void* unkE0;
};

extern "C" bool FUN_1404116f0(FUN_1404116f0_Struct* self)
{
    void* p = self->unkE0;
    if (p != nullptr) {
        void* r = (reinterpret_cast<uint8_t*>(p)[0x1A] == 0x24) ? p : nullptr;
        if (r != nullptr) {
            if (FUN_1403468f0(r)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1404116f0

// @f4 0x1404117d0
namespace f4m_1404117d0 {
class Object;
struct Type1_e0;
struct Result0;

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
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual Result0* V144();
	char pad08[0xd8];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Member8_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x8];
	Member8_Result0 k8;
};

void FUN_141b42170(void*);

void FUN_1404117d0(Object* apThis)
{
	if (apThis->pe0->u1a == 0x22)
	{
	Result0* r0 = apThis->V144();
	Result0* v0 = r0;
	if (v0)
	{
	FUN_141b42170(&r0->k8);
	return;
	}
	}
}
}   // namespace f4m_1404117d0

// @f4 0x140411810
namespace f4m_140411810 {
extern "C" void* DAT_1458d0af8;
extern "C" void FUN_1407571c0(void* self, void* obj);
extern "C" void FUN_140757260(void* self, void* obj);
extern "C" void FUN_140757710(void* self, void* obj);

struct Cls_140411810 {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
};

extern "C" void FUN_140411810(Cls_140411810* self, void* obj)
{
    if (DAT_1458d0af8 == nullptr) {
        return;
    }
    if (self->unk_e0 == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef bool (*Fn_110)(Cls_140411810*);
    bool al = reinterpret_cast<Fn_110>(vtbl[0x110 / 8])(self);
    if (al) {
        if (obj != nullptr) {
            FUN_1407571c0(DAT_1458d0af8, self);
        } else {
            FUN_140757260(DAT_1458d0af8, self);
        }
    }
    if (obj != nullptr) {
        return;
    }
    uint8_t* p = self->unk_e0;
    if (p[0x1a] != 0x20) {
        return;
    }
    FUN_140757710(DAT_1458d0af8, self);
}
}   // namespace f4m_140411810

// @f4 0x140411ba0
namespace f4m_140411ba0 {
struct Data_140411ba0
{
    char pad[0x20];
    union
    {
        uint16_t flags;
        struct { uint16_t low:4; uint16_t bit4:1; } bits;
    };
    bool IsSet() const { return bits.bit4; }
};

class Obj_140411ba0
{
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
    virtual bool Process(uint32_t mode);

    void FUN_140411ba0();

    char pad[0xf0 - 8];
    Data_140411ba0* data;
};

void Obj_140411ba0::FUN_140411ba0()
{
    if (!data) { Process(2); return; }
    if (!data->IsSet()) { if (Process(2)) data->flags |= 0x10; }
}
}   // namespace f4m_140411ba0
