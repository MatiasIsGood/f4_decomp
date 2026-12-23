// src/f4staging/f4blk_140f10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <Windows.h>

// @f4 0x140f19090
namespace f4m_140f19090 {
class DispatchInterface140f19090_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_140f14710(uint64_t, uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint64_t FUN_140f19090(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult261 = reinterpret_cast<DispatchInterface140f19090_1a*>(value131)->Invoke(value231);
    if (static_cast<uint8_t>(callResult261) == 0) {
        return callResult261;
    } else {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value331 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value331)->value);
        }
        const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
        outputValue1 = value331;
        const uint64_t callResult581 = FUN_140f14710(value451, reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult581;
    }
}
}   // namespace f4m_140f19090

// @f4 0x140f190f0
namespace f4m_140f190f0 {
extern "C" void FUN_140e8ceb0(void* self, void* arg);

struct Obj_140f190f0 {
    void* unk00;
    void* unk08;
};

struct Vtbl_140f190f0 {
    void* unk00;
    bool (*fn08)(void* self, void* arg);
};

extern "C" void FUN_140f190f0(Obj_140f190f0* self, void* arg)
{
    void* inner = self->unk08;
    Vtbl_140f190f0* vtbl = *reinterpret_cast<Vtbl_140f190f0**>(inner);
    void* a = *reinterpret_cast<void**>(arg);
    if (vtbl->fn08(inner, a)) {
        FUN_140e8ceb0(self->unk00, arg);
    }
}
}   // namespace f4m_140f190f0

// @f4 0x140f19130
namespace f4m_140f19130 {
// src: PC_PDB_2019 0x140f19130

namespace
{
struct TopicRefCounted { void** vtable; long refCount; };
struct Topic {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t marker;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    TopicRefCounted ref;
    uint64_t pad[0x5a];
    void* unk300;
};
struct Context { uint64_t unk00, unk08, unk10, unk18; uint8_t flag20, flag21, flag22; };
struct CheckResult { uint8_t unk00; };
struct QueryResult { uint8_t unk00; };
struct FoundRef { Topic* topic; };
struct Sink;

extern Topic* DAT_145aa4388;
extern Topic* DAT_1459d6fd0;
extern Sink* DAT_1458cee98;

void FUN_140da87d0(Topic*, unsigned int);
bool FUN_140d8c020(Topic*, CheckResult*, bool, uint32_t);
void FUN_140d9a9f0(Topic*, int);
int FUN_140d73dd0(Topic*);
void* FUN_140d89690(Topic*, QueryResult*);
void FUN_140f03950(Sink*, void*, int);
void FUN_140d96440(Topic*);
void FUN_140f14650(Context*, FoundRef*);
}

int FUN_140f19130(Context* context, Topic** handle)
{
    int result = 1;
    CheckResult checkResult;
    QueryResult queryResult;
    FoundRef foundRef;

    Topic* candidate = *handle;
    if (candidate != 0)
    {
        Topic* found = candidate->marker == 0x41 ? candidate : 0;
        if (found != 0)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&found->ref.refCount));
            if (context->flag21)
                FUN_140da87d0(found, 0xffffffffu);

            if (context->flag22)
            {
                uint32_t flags = found->flags;
                uint8_t bits = (uint8_t)(flags >> 5);
                if ((bits & result) != 0 || ((uint8_t)(flags >> 11) & result) != 0)
                {
                    if (found->unk300 != 0)
                    {
                        FUN_140d9a9f0(found, 0);
                        Sink* sink = DAT_1458cee98;
                        int code = FUN_140d73dd0(found);
                        void* data = FUN_140d89690(found, &queryResult);
                        FUN_140f03950(sink, data, code);
                        FUN_140d96440(found);
                    }
                }
                else
                {
                    if (found != DAT_145aa4388 && found->unk300 != 0)
                    {
                        if (!FUN_140d8c020(found, &checkResult, result != 0, 0))
                        {
                            result = 0;
                            context->flag20 = true;
                        }
                    }
                }
            }
            else
            {
                if (found != DAT_1459d6fd0)
                {
                    _InterlockedIncrement(reinterpret_cast<long*>(&found->ref.refCount));
                    foundRef.topic = found;
                    FUN_140f14650(context, &foundRef);
                }
            }

            TopicRefCounted* ref = &found->ref;
            uint32_t previous = _InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1) - 1;
            if ((previous & 0x3ff) == 0)
                ((void (*)(TopicRefCounted*))ref->vtable[1])(ref);
        }
    }
    return result;
}
}   // namespace f4m_140f19130

// @f4 0x140f19280
namespace f4m_140f19280 {
struct Arg1;
class Type1_0;
struct Object;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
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
	virtual unsigned char V45();
};

struct Object
{
	unsigned int u0;
};



unsigned int FUN_140f19280(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apArg1->p0->V45();
	if ((unsigned char)r0)
	{
	++apThis->u0;
	}
	return 1;
}
}   // namespace f4m_140f19280

// @f4 0x140f192b0
namespace f4m_140f192b0 {
extern "C" void FUN_140d5d630(void* self);
extern "C" void* DAT_145ac64f0;

struct Vtbl_140f192b0 {
    uint8_t unk00[0x150];
    void* (__fastcall* fn150)(void* self);
};

struct Obj_140f192b0 {
    Vtbl_140f192b0* vtable;
};

extern "C" int FUN_140f192b0(uint8_t* self, Obj_140f192b0* obj)
{
    if (obj != nullptr) {
        if (*self != 0) {
            obj->vtable->fn150(obj);
            return 1;
        }
        FUN_140d5d630(DAT_145ac64f0);
    }
    return 1;
}
}   // namespace f4m_140f192b0

// @f4 0x140f192f0
namespace f4m_140f192f0 {
typedef uint64_t (*MemberCallback140f192f0_28)(uint64_t);

uint64_t FUN_140f192f0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint32_t value211 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!(value231 != value211)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        } else {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback140f192f0_28*>(value341 + 0x178))(arg2);
            if (!(static_cast<uint32_t>(callResult401) != 9)) {
                const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
                if (!(value541 != value511)) {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb8);
                    if (!(value631 != value591)) {
                        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
                    }
                }
            }
        }
    }
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return static_cast<uint8_t>(value831 == static_cast<uint64_t>(0));
}
}   // namespace f4m_140f192f0

// @f4 0x140f19350
namespace f4m_140f19350 {
struct Cls_140f19350_rdi {
    void* ptr;
};

struct Cls_140f19350_rbx {
    void* ptr;
};

extern "C" int FUN_140f19350(Cls_140f19350_rdi* a, Cls_140f19350_rbx* b)
{
    void* obj = b->ptr;
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef bool (*Fn168)(void*);
    bool result = reinterpret_cast<Fn168>(vtbl[0x168 / 8])(obj);
    if (result) {
        void* obj2 = b->ptr;
        void* arg = a->ptr;
        void** vtbl2 = *reinterpret_cast<void***>(obj2);
        typedef void (*Fn190)(void*, void*);
        reinterpret_cast<Fn190>(vtbl2[0x190 / 8])(obj2, arg);
    }
    return 1;
}
}   // namespace f4m_140f19350

// @f4 0x140f193e0
namespace f4m_140f193e0 {
// FUN_140f193e0: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140f193e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_140f193e0 {
    uint64_t unk00;  // 00
    Inner_140f193e0* inner;  // 08

    void FUN_140f193e0();
};

void Object_140f193e0::FUN_140f193e0()
{
    inner->Unk01();
}
}   // namespace f4m_140f193e0

// @f4 0x140f193f0
namespace f4m_140f193f0 {
struct Cls_140f193f0 {
    void* vtable;
};

extern "C" int FUN_140f193f0(Cls_140f193f0* self, Cls_140f193f0* other)
{
    if (other != nullptr) {
        typedef bool (*Fn1a8)(void*);
        if (reinterpret_cast<Fn1a8>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1a8))(other)) {
            typedef bool (*Fn1b0)(void*, void*);
            if (reinterpret_cast<Fn1b0>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1b0))(other, self->vtable)) {
                typedef void (*Fn1c0)(void*);
                reinterpret_cast<Fn1c0>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1c0))(other);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f193f0

// @f4 0x140f19450
namespace f4m_140f19450 {
// Visitor over references: for each actor other than the player that has a process, is not disabled or deleted and
// passes the remaining checks, re-registers the actor with its process when needed; then clears the actor's pending
// flag (bit 28 at +43C).  Always continues.

class AIProcess
{
public:
	int32_t FUN_140e75750();
	void FUN_140e28d10(class Actor* a_actor);
};

class TESObjectREFR  // src: RTTI
{
public:
	virtual void Unk000();

	uint64_t unk08;     // 08
	uint32_t flags;     // 10
	uint32_t unk14;     // 14
	uint16_t unk18;     // 18
	uint8_t formType;   // 1A
	uint8_t unk1B;      // 1B
	uint32_t unk1C;     // 1C
};

class Actor  // src: RTTI
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	virtual bool Check192(bool a_flag);   // slot 192
	virtual void Unk0C1();
	virtual void Unk0C2();
	virtual void Unk0C3();
	virtual void Unk0C4();
	virtual void Unk0C5();
	virtual void Unk0C6();
	virtual void Unk0C7();
	virtual void Unk0C8();
	virtual void Unk0C9();
	virtual void Unk0CA();
	virtual void Unk0CB();
	virtual void Unk0CC();
	virtual void Unk0CD();
	virtual void Unk0CE();
	virtual void Unk0CF();
	virtual void Unk0D0();
	virtual void Unk0D1();
	virtual void Unk0D2();
	virtual void Unk0D3();
	virtual void Unk0D4();
	virtual void Unk0D5();
	virtual void Unk0D6();
	virtual void Unk0D7();
	virtual void Unk0D8();
	virtual void Unk0D9();
	virtual void Unk0DA();
	virtual void Unk0DB();
	virtual void Unk0DC();
	virtual void Unk0DD();
	virtual void Unk0DE();
	virtual void Unk0DF();
	virtual void Unk0E0();
	virtual void Unk0E1();
	virtual void Unk0E2();
	virtual void Unk0E3();
	virtual void Unk0E4();
	virtual void Unk0E5();
	virtual void Unk0E6();
	virtual void Unk0E7();
	virtual void Unk0E8();
	virtual void Unk0E9();
	virtual void Unk0EA();
	virtual void Unk0EB();
	virtual void Unk0EC();
	virtual void Unk0ED();
	virtual void Unk0EE();
	virtual void Unk0EF();
	virtual void Unk0F0();
	virtual void Unk0F1();
	virtual void Unk0F2();
	virtual void Unk0F3();
	virtual void Unk0F4();
	virtual void Unk0F5();
	virtual void Unk0F6();
	virtual void Unk0F7();
	virtual void Unk0F8();
	virtual void Unk0F9();
	virtual void Unk0FA();
	virtual void Unk0FB();
	virtual void Unk0FC();
	virtual void Unk0FD();
	virtual bool Check254();              // slot 254

	bool FUN_140da7080();
	bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }
	bool IsDisabled() const { return ((flags >> 11) & 1) != 0; }
	bool IsRefreshPending() const { return ((actorFlags >> 28) & 1) != 0; }
	bool FUN_140da6f10(Actor* a_other);

	uint64_t unk08;          // 008
	uint32_t flags;          // 010
	uint32_t unk14;          // 014
	uint16_t unk18;          // 018
	uint8_t formType;        // 01A
	uint8_t unk1B;           // 01B
	uint32_t unk1C;          // 01C
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	AIProcess* currentProcess;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint32_t unk438;         // 438
	uint32_t actorFlags;     // 43C
};

extern Actor* DAT_145aa4388;  // the player

struct ProcessRefreshVisitor
{
	uint32_t FUN_140f19450(TESObjectREFR** a_ref);  // 1: continue
};

uint32_t ProcessRefreshVisitor::FUN_140f19450(TESObjectREFR** a_ref)
{
	TESObjectREFR* ref = *a_ref;
	if (!ref)
		return 1;
	Actor* actor = ref->formType == 0x41 ? reinterpret_cast<Actor*>(ref) : 0;
	if (actor && actor != DAT_145aa4388 && actor->currentProcess && !actor->IsDeleted() &&
	    !actor->IsDisabled() && !actor->Check254() && !actor->Check192(true)) {
		if (!actor->FUN_140da7080() && !actor->FUN_140da6f10(DAT_145aa4388)) {
			AIProcess* process = actor->currentProcess;
			if (!actor->IsRefreshPending() && process->FUN_140e75750() == -1)
				process->FUN_140e28d10(actor);
		}
		actor->actorFlags &= ~0x10000000;
	}
	return 1;
}
}   // namespace f4m_140f19450

// @f4 0x140f19540
namespace f4m_140f19540 {
typedef uint64_t (*MemberCallback140f19540_1b)(uint64_t);
typedef uint64_t (*MemberCallback140f19540_2e)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140f19540_3e)(uint64_t);

uint32_t FUN_140f19540(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult271 = (*reinterpret_cast<const MemberCallback140f19540_1b*>(value211 + 0x1a8))(arg2);
        if (!(static_cast<uint8_t>(callResult271) == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult461 = (*reinterpret_cast<const MemberCallback140f19540_2e*>(value371 + 0x1b0))(arg2, value401);
            if (!(static_cast<uint8_t>(callResult461) == 0)) {
                const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140f19540_3e*>(value561 + 0x1b8))(arg2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f19540

// @f4 0x140f195d0
namespace f4m_140f195d0 {
typedef uint64_t (*MemberCallback140f195d0_16)(uint64_t);
typedef uint64_t (*MemberCallback140f195d0_26)(uint64_t);
uint64_t FUN_140d09eb0(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
typedef uint64_t (*MemberCallback140f195d0_57)(uint64_t, uint64_t);

uint32_t FUN_140f195d0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value131);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback140f195d0_16*>(value191 + 0x168))(value131);
    if (!(static_cast<uint8_t>(callResult221) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult381 = (*reinterpret_cast<const MemberCallback140f195d0_26*>(value351 + 0x178))(value321);
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1);
        outputValue1 = static_cast<uint32_t>(callResult381);
        FUN_140d09eb0(value441, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4, 0);
        const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value781);
        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1);
        (*reinterpret_cast<const MemberCallback140f195d0_57*>(value811 + 0x180))(value781, value841);
    }
    return 1;
}
}   // namespace f4m_140f195d0

// @f4 0x140f19640
namespace f4m_140f19640 {
struct Obj_140f19640
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual int GetType();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58();
    virtual void Action();
    char pad[0x38 - 8];
    int id;
};

struct Closure_140f19640
{
    int target;
};

int FUN_140f19640(Closure_140f19640* c, Obj_140f19640* o)
{
    if (o && (o->GetType() == 9 || o->GetType() == 10) && o->id == c->target)
        o->Action();
    return 1;
}
}   // namespace f4m_140f19640

// @f4 0x140f197e0
namespace f4m_140f197e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f1b770(void*, int, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f197e0(void* apArg1, int apArg2)
{
    FUN_140f1b770(apArg1, 0, 0);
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
}   // namespace f4m_140f197e0

// @f4 0x140f19840
namespace f4m_140f19840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f1b840(void*, int, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f19840(void* apArg1, int apArg2)
{
    FUN_140f1b840(apArg1, 0, 0);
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
}   // namespace f4m_140f19840

// @f4 0x140f198a0
namespace f4m_140f198a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f1b910(void*, int, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f198a0(void* apArg1, int apArg2)
{
    FUN_140f1b910(apArg1, 0, 0);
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
}   // namespace f4m_140f198a0

// @f4 0x140f19900
namespace f4m_140f19900 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f19900(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f19900

// @f4 0x140f19970
namespace f4m_140f19970 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_140f19970(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140f19970

// @f4 0x140f199f0
namespace f4m_140f199f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d46848[];
extern char* DAT_145ad27f8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140f199f0(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d46848;
    DAT_145ad27f8 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140f199f0

// @f4 0x140f19a50
namespace f4m_140f19a50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

class IMovementControllerNPCFunctor
{
public:
    virtual ~IMovementControllerNPCFunctor() {}
    virtual void Invoke() = 0;
};

class MovementControllerAIAdapter : public IMovementControllerNPCFunctor
{
public:
    virtual ~MovementControllerAIAdapter() {}
    virtual void Invoke() {}
};

MovementControllerAIAdapter* FUN_140f19a50(MovementControllerAIAdapter* adapter, unsigned int flags)
{
    adapter->IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, adapter, false);
    }
    return adapter;
}
}   // namespace f4m_140f19a50

// @f4 0x140f19aa0
namespace f4m_140f19aa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14000da30(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f19aa0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m0) == 0)
        {
            FUN_14000da30(value, 1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace f4m_140f19aa0

// @f4 0x140f19b30
namespace f4m_140f19b30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class IMovementFormIDManager;
extern IMovementFormIDManager* DAT_145ad27f8;

class IMovementFormIDManager
{
public:
    virtual ~IMovementFormIDManager() throw()
    {
        DAT_145ad27f8 = 0;
    }

    IMovementFormIDManager* FUN_140f19b30(uint32_t flags);
};

IMovementFormIDManager* IMovementFormIDManager::FUN_140f19b30(uint32_t flags)
{
    this->IMovementFormIDManager::~IMovementFormIDManager();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f19b30

// @f4 0x140f19b90
namespace f4m_140f19b90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ProcessLists;

void FUN_140f03160(ProcessLists* object);  // ProcessLists's destructor

// src: RTTI (slot 0 of ProcessLists's vtable, .?AVProcessLists@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists* object, unsigned int flags)
{
    FUN_140f03160(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f19b90

// @f4 0x140f19c00
namespace f4m_140f19c00 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};



unsigned int FUN_140f19c00(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = apArg1->u8;
	}
	return r0;
}
}   // namespace f4m_140f19c00

// @f4 0x140f19c60
namespace f4m_140f19c60 {
// The same machine code as BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData,BSScrapArrayAllocator>::Add(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData&&) (0x1403d7ac0); the declarations below are named after that copy's types.

// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_140f19c60(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::FUN_140f19c60(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&&>(item));
    return index;
}
}   // namespace f4m_140f19c60

// @f4 0x140f19cc0
namespace f4m_140f19cc0 {
class Actor;  // src: PDB 1.10.155

// NiPointer<Actor>: one raw pointer member; its default constructor clears it.
// src: PDB 1.10.155
struct NiPointer
{
    Actor* pObject;
};

// ProcessListJobs::ActorProcessData  src: PDB 1.10.155
struct ActorProcessData
{
    NiPointer spActor;
    float fDelta;
    bool bRunMovement;
};

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>: the heap block, then the element count.
// src: PDB 1.10.155
struct ActorProcessArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
uint32_t FUN_140f19cc0(ActorProcessArray* this_)
{
    uint32_t allocSize = this_->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&this_->allocator);
    uint32_t index = this_->base.AddUninitialized(functor, allocSize, sizeof(ActorProcessData));
    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* element = &((ActorProcessData*)this_->allocator.data)[index];
        if (element)
        {
            element->spActor.pObject = 0;
            element->fDelta = 0.0f;
            element->bRunMovement = false;
        }
    }
    return index;
}
}   // namespace f4m_140f19cc0

// @f4 0x140f19d20
namespace f4m_140f19d20 {
struct RefCountedA_140f19d20
{
    void* pad00;
    uint32_t refCount;      // 0x08
};

struct RefCountedB_140f19d20
{
    uint32_t refCount;      // 0x00
};

struct PtrA_140f19d20
{
    PtrA_140f19d20(const PtrA_140f19d20& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement((long*)&other.ptr->refCount);
    }
    RefCountedA_140f19d20* ptr;
};

struct PtrB_140f19d20
{
    PtrB_140f19d20(const PtrB_140f19d20& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement((long*)&other.ptr->refCount);
    }
    RefCountedB_140f19d20* ptr;
};

struct Element_140f19d20
{
    Element_140f19d20(const Element_140f19d20& other) : id(other.id), first(other.first), second(other.second) {}

    uint32_t id;                        // 0x00
    PtrA_140f19d20 first;               // 0x08
    PtrB_140f19d20 second;              // 0x10
};

struct Array_140f19d20 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t FUN_140f19d20(Array_140f19d20* array, const Element_140f19d20* element)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_140f19d20));
    if (index != 0xffffffff)
        new ((Element_140f19d20*)array->data + index) Element_140f19d20(*element);
    return index;
}
}   // namespace f4m_140f19d20

// @f4 0x140f19db0
namespace f4m_140f19db0 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140f19db0(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_140f19db0

// @f4 0x140f19e20
namespace f4m_140f19e20 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSTempEffect : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct BSTempEffectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSTempEffect>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTempEffectNiPtrArray::Add(const NiPointer<BSTempEffect>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSTempEffect>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSTempEffect>*>(data)[index]) NiPointer<BSTempEffect>(item);
    }
    return index;
}
}   // namespace f4m_140f19e20

// @f4 0x140f19e90
namespace f4m_140f19e90 {
void* FUN_140f1be20(void*, void*);

int FUN_140f19e90(void* apArg1, void* apArg2)
{
    void* result = FUN_140f1be20(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140f19e90

// @f4 0x140f19ec0
namespace f4m_140f19ec0 {
struct LockFreeQueue_140f19ec0 {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_140f19ec0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140f19ec0::FUN_140f19ec0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = item;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace f4m_140f19ec0

// @f4 0x140f19f90
namespace f4m_140f19f90 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140f19f90(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140f19f90
