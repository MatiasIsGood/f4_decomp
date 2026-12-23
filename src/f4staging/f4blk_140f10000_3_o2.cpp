// src/f4staging/f4blk_140f10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140f13b80
namespace f4m_140f13b80 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

bool FUN_140023870(const uint32_t& handle, TESObjectREFR*& out);
int32_t FUN_140d79810(TESObjectREFR* ref);

struct AliveCheckFunctor {
    uint32_t FUN_140f13b80(const uint32_t& handle, uint8_t* alive);
};

// Reports whether the referenced actor is not dead (state 2).
uint32_t AliveCheckFunctor::FUN_140f13b80(const uint32_t& handle, uint8_t* alive) {
    uint32_t value = 0;
    TESObjectREFR* out = 0;
    FUN_140023870(handle, out);
    TESObjectREFR* ref = out;
    if (!ref || FUN_140d79810(ref) != 2) {
        value = 1;
    }
    *alive = static_cast<uint8_t>(value);
    if (ref) {
        ref->handleRef.DecRefHandle();
    }
    return 1;
}
}   // namespace f4m_140f13b80

// @f4 0x140f13c40
namespace f4m_140f13c40 {
struct StateObject_140f13c40
{
    virtual void unk00();
    virtual int unk08();
};

int32_t FUN_140f13c40(void* context, StateObject_140f13c40** holder, uint8_t* result)
{
    StateObject_140f13c40* state = *holder;
    if (state != 0)
    {
        if (state->unk08() == 1)
        {
            *result = 0;
            return 1;
        }
    }
    *result = 1;
    return 1;
}
}   // namespace f4m_140f13c40

// @f4 0x140f13c80
namespace f4m_140f13c80 {
struct VirtualObject {
  virtual void U00();
  virtual int Type();
};

int32_t FUN_140f13c80(void *object, uint8_t *output) {
  VirtualObject *nested = *static_cast<VirtualObject **>(object);
  if (nested && nested->Type() == 1) {
    *output = 0;
    return 1;
  }
  *output = 1;
  return 1;
}
}   // namespace f4m_140f13c80

// @f4 0x140f13ce0
namespace f4m_140f13ce0 {
// src: PC_PDB_2019 0x140f13ce0 (declaration types; members are read and written at byte offsets)

void FUN_140d24370(uint8_t*);

uint32_t FUN_140f13ce0(uint64_t a0, uint8_t* a1, uint64_t a2)
{
    uint64_t h20;
    uint64_t v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x178))(t0);
    if (((uint32_t)r2 == 4)) {
        t3 = *(uint64_t*)(a1);
        if ((t3 != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x98) == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) != (uint64_t)0)) {
                    ((void (*)(uint64_t, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30)) + 0x168))(*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30), (uint8_t)0x1);
                }
                *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = (uint64_t)0;
                h20 = t3;
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                FUN_140d24370((uint8_t*)&h20);
                t4 = h20;
                if ((t4 != (uint64_t)0)) {
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
                    }
                }
                *(uint8_t*)((uint8_t*)(uint8_t*)a2) = (uint8_t)0x1;
            }
            v0 = t3;
        } else {
            v0 = (uint64_t)0;
        }
        v1 = (uint8_t*)v0;
    } else {
        v1 = a1;
    }
    return 1;
}
}   // namespace f4m_140f13ce0

// @f4 0x140f13da0
namespace f4m_140f13da0 {
typedef uint64_t (*MemberCallback140f13da0_16)(uint64_t);
typedef uint64_t (*MemberCallback140f13da0_2d)(uint64_t);
uint64_t FUN_1401cac60(uint64_t, uint64_t);

uint32_t FUN_140f13da0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value131);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback140f13da0_16*>(value191 + 0x178))(value131);
    if (!(static_cast<uint32_t>(callResult221) != 5)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value331 + 0x42);
        if (!(value361 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value331);
            const uint64_t callResult451 = (*reinterpret_cast<const MemberCallback140f13da0_2d*>(value421 + 0x160))(value331);
            if (!(callResult451 == 0)) {
                const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
                FUN_1401cac60(value561, callResult451);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f13da0

// @f4 0x140f13f20
namespace f4m_140f13f20 {
// Reference-counted part embedded in a game object; the last release destroys it through slot 1.
struct CountedPart
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

struct ObjectKind
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual int GetKind();
};

struct GameObject
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual bool CheckA();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void Slot8C();
    virtual void Slot8D();
    virtual void Slot8E();
    virtual void Slot8F();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot9A();
    virtual void Slot9B();
    virtual void Slot9C();
    virtual void Slot9D();
    virtual void Slot9E();
    virtual void Slot9F();
    virtual void SlotA0();
    virtual void SlotA1();
    virtual void SlotA2();
    virtual void SlotA3();
    virtual void SlotA4();
    virtual void SlotA5();
    virtual void SlotA6();
    virtual void SlotA7();
    virtual void SlotA8();
    virtual void SlotA9();
    virtual void SlotAA();
    virtual void SlotAB();
    virtual void SlotAC();
    virtual void SlotAD();
    virtual void SlotAE();
    virtual void SlotAF();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual void SlotB3();
    virtual void SlotB4();
    virtual void SlotB5();
    virtual void SlotB6();
    virtual void SlotB7();
    virtual void SlotB8();
    virtual void SlotB9();
    virtual void SlotBA();
    virtual void SlotBB();
    virtual void SlotBC();
    virtual void SlotBD();
    virtual void SlotBE();
    virtual void SlotBF();
    virtual bool CheckB(uint32_t flags);
    virtual void SlotC1();
    virtual void SlotC2();
    virtual void SlotC3();
    virtual void SlotC4();
    virtual void SlotC5();
    virtual void SlotC6();
    virtual void SlotC7();
    virtual void SlotC8();
    virtual void SlotC9();
    virtual void SlotCA();
    virtual void SlotCB();
    virtual void SlotCC();
    virtual void SlotCD();
    virtual void SlotCE();
    virtual void SlotCF();
    virtual void SlotD0();
    virtual void SlotD1();
    virtual void SlotD2();
    virtual void SlotD3();
    virtual void SlotD4();
    virtual void SlotD5();
    virtual void SlotD6();
    virtual void SlotD7();
    virtual void SlotD8();
    virtual void SlotD9();
    virtual void SlotDA();
    virtual void SlotDB();
    virtual void SlotDC();
    virtual void SlotDD();
    virtual void SlotDE();
    virtual void SlotDF();
    virtual void SlotE0();
    virtual void SlotE1();
    virtual void SlotE2();
    virtual void SlotE3();
    virtual void SlotE4();
    virtual void SlotE5();
    virtual void SlotE6();
    virtual void SlotE7();
    virtual void SlotE8();
    virtual void SlotE9();
    virtual void SlotEA();
    virtual void SlotEB();
    virtual void SlotEC();
    virtual void SlotED();
    virtual void SlotEE();
    virtual void SlotEF();
    virtual void SlotF0();
    virtual void SlotF1();
    virtual void SlotF2();
    virtual void SlotF3();
    virtual void SlotF4();
    virtual void SlotF5();
    virtual void SlotF6();
    virtual void SlotF7();
    virtual void SlotF8();
    virtual void SlotF9();
    virtual void SlotFA();
    virtual void SlotFB();
    virtual void SlotFC();
    virtual void SlotFD();
    virtual bool CheckC();
    // offset 0x08 .. 0x20
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    CountedPart part;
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ObjectKind kind;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint32_t flagsA;
    uint32_t unk2D4;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    const uint8_t* const* optionalBytes;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t flagsB;
};

bool HasOptionalByteAt10Offset570(const uint8_t* const* bytes);
void FUN_140023740(void* source, GameObject** out);
bool FUN_140d8a610(GameObject* object);
int FUN_140daa580(GameObject* object, void* key, uint32_t index);
bool FUN_140d72c90(GameObject* object, uint32_t index);
extern void* DAT_145aa4388;

bool FUN_140f13f20(void* source)
{
    GameObject* held = 0;
    FUN_140023740(source, &held);
    GameObject* object = held;
    bool result;
    if (object && object->optionalBytes && !object->CheckB(0) && !object->CheckC() && !FUN_140d8a610(object)
        && object->kind.GetKind() != 7 && FUN_140daa580(object, DAT_145aa4388, 3) > 0
        && !(bool)((object->flagsA >> 26) & 1) && !object->CheckA() && !HasOptionalByteAt10Offset570(object->optionalBytes)
        && !FUN_140d72c90(object, 4) && (bool)((object->flagsB >> 13) & 1))
        result = true;
    else
        result = false;
    if (object)
    {
        CountedPart* part = &object->part;
        if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
            part->Destroy();
    }
    return result;
}
}   // namespace f4m_140f13f20
