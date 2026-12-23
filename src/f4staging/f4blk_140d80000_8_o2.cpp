// src/f4staging/f4blk_140d80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <atomic>

// @f4 0x140d88810
namespace f4m_140d88810 {
struct Obj { char m_pad[1]; };
Obj* FUN_140d88810(Obj* self) { return (Obj*)((char*)self + 0x428); }
}   // namespace f4m_140d88810

// @f4 0x140d88820
namespace f4m_140d88820 {
struct ControlState;

struct ControlStatePointer
{
    ControlState* state;
};

struct Controller
{
    std::aligned_storage<0x428, 8>::type controllerData;
    ControlStatePointer activeState;
};

void FUN_1401be5b0(ControlState* state);
void FUN_140d243a0(ControlStatePointer* state);
ControlStatePointer* FUN_1400acad0(ControlStatePointer* target, const ControlStatePointer* source);

ControlStatePointer* FUN_140d88820(Controller* controller, const ControlStatePointer* replacement)
{
    ControlStatePointer& active = controller->activeState;
    ControlState* previous = active.state;
    if (previous && previous != replacement->state)
    {
        FUN_1401be5b0(previous);
        FUN_140d243a0(&active);
    }
    return FUN_1400acad0(&active, replacement);
}
}   // namespace f4m_140d88820

// @f4 0x140d88870
namespace f4m_140d88870 {
void FUN_14040bd40(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d88870(char* arg0)
{
    FUN_14040bd40(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0xE0));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x1B8));
    *reinterpret_cast<char**>((arg0 + 0x418)) = value3;
}
}   // namespace f4m_140d88870

// @f4 0x140d888a0
namespace f4m_140d888a0 {
// FUN_140d888a0: returns the pointer at +0x240 of the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_140d888a0 {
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
    void*    value;  // 240
};

struct Object_140d888a0 {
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
    Inner_140d888a0* inner;  // E0

    void* FUN_140d888a0();
};

void* Object_140d888a0::FUN_140d888a0()
{
    return inner->value;
}
}   // namespace f4m_140d888a0

// @f4 0x140d889d0
namespace f4m_140d889d0 {
extern "C" void* FUN_140095f60(const void* extraDataList);

struct Actor_140d889d0 {
    uint8_t unk000[0x100];
    void* extraDataList;
    uint8_t unk108[0x418 - 0x108];
    void* unk418;
};

extern "C" uint8_t FUN_140d889d0(Actor_140d889d0* self)
{
    void* extra = FUN_140095f60(self->extraDataList);
    if (extra != nullptr) {
        return *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(extra) + 0x18);
    }
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self->unk418) + 0x1A0);
    uint8_t bit = static_cast<uint8_t>(flags >> 0x15);
    bit = static_cast<uint8_t>(bit & 1);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return bit;
}
}   // namespace f4m_140d889d0

// @f4 0x140d88a40
namespace f4m_140d88a40 {
void FUN_140d88a50(void*, void*, int);

void FUN_140d88a40(void* apArg1, void* apArg2)
{
    FUN_140d88a50(apArg1, apArg2, 0);
}
}   // namespace f4m_140d88a40
