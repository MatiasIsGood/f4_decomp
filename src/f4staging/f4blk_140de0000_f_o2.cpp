// src/f4staging/f4blk_140de0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140def000
namespace f4m_140def000 {
extern "C" void FUN_140f63260(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140def000(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f63260(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140def000

// @f4 0x140def050
namespace f4m_140def050 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f62b40(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140def050(Object* object, uint8_t flag)
{
    float result;
    FUN_140f62b40(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140def050

// @f4 0x140def0a0
namespace f4m_140def0a0 {
struct Val { float v; };
struct Smoother_140def0a0
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x20];         // 0x20
    void* source;           // 0x40
};

void FUN_140f63620(void* sub, void* state, uint8_t flag, void* source, float* result);

void FUN_140def0a0(Smoother_140def0a0* self, uint8_t flag)
{
    Val r;
    FUN_140f63620(self->sub, self->state, flag, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace f4m_140def0a0

// @f4 0x140def0f0
namespace f4m_140def0f0 {
extern "C" void FUN_140f63180(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140def0f0(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f63180(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140def0f0

// @f4 0x140def140
namespace f4m_140def140 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void FUN_140f63390(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void FUN_140def140(Object* object, uint8_t flag)
{
    uint8_t result;
    FUN_140f63390(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace f4m_140def140

// @f4 0x140def180
namespace f4m_140def180 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void FUN_140f63350(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void FUN_140def180(Object* object, uint8_t flag)
{
    uint8_t result;
    FUN_140f63350(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace f4m_140def180

// @f4 0x140def1c0
namespace f4m_140def1c0 {
class TESObjectARMO;

struct ArmorList : BSScrapArrayAllocator, BSTArrayBase {
};

namespace ActorUtils {

// Visitor over an actor's worn armor.  src: RTTI (class name)
struct ArmorRatingVisitor {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ArmorList armors;

    void FUN_140def1c0(TESObjectARMO* armor);
};

// Appends the visited armor to the collected list.
void ArmorRatingVisitor::FUN_140def1c0(TESObjectARMO* armor)
{
    ArmorList& list = armors;
    uint32_t currentCapacity = list.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list);
    uint32_t index = list.AddUninitialized(functor, currentCapacity, sizeof(TESObjectARMO*));
    if (index != 0xFFFFFFFF)
        new (static_cast<TESObjectARMO**>(list.data) + index) TESObjectARMO*(armor);
}

}
}   // namespace f4m_140def1c0

// @f4 0x140def2e0
namespace f4m_140def2e0 {
struct Ret {
    char m_pad_0x0[0x30];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140def2e0() { return *(void**)((char*)FUN_14006b1f0() + 0x30); }
}   // namespace f4m_140def2e0

// @f4 0x140def4f0
namespace f4m_140def4f0 {
struct Ret {
    char m_pad_0x0[0x50];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140def4f0() { return *(void**)((char*)FUN_14006b1f0() + 0x50); }
}   // namespace f4m_140def4f0

// @f4 0x140def510
namespace f4m_140def510 {
struct Ret {
    char m_pad_0x0[0x60];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140def510() { return *(void**)((char*)FUN_14006b1f0() + 0x60); }
}   // namespace f4m_140def510

// @f4 0x140def720
namespace f4m_140def720 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotB0() {
    return FUN_14006b1f0()[22];
}
}   // namespace f4m_140def720

// @f4 0x140defc90
namespace f4m_140defc90 {
uint32_t FUN_1416a60d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140defc90(char* arg0)
{
    uint32_t result1 = FUN_1416a60d0((arg0 + 0x2A0));
    bool value2 = result1 == 5;
    return value2;
}
}   // namespace f4m_140defc90

// @f4 0x140defdb0
namespace f4m_140defdb0 {
// Copies the current global value into the caller's output slot and returns that slot.
extern int DAT_1438cce04;

int* FUN_140defdb0(void* self, int* out) {
    *out = DAT_1438cce04;
    return out;
}
}   // namespace f4m_140defdb0

// @f4 0x140defdc0
namespace f4m_140defdc0 {
// FUN_140defdc0: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140defdc0 {
    Handle_140defdc0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140defdc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_140defdc0 FUN_140defdc0();
};

Handle_140defdc0 Object_140defdc0::FUN_140defdc0()
{
    return Handle_140defdc0(handle);
}
}   // namespace f4m_140defdc0

// @f4 0x140defdd0
namespace f4m_140defdd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

void* FUN_140defdd0(UnkObject* self) {
    return &self->unk1C;
}
}   // namespace f4m_140defdd0

// @f4 0x140defde0
namespace f4m_140defde0 {
extern char DAT_1458d50c8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140defde0() const;
};

const void* BGSProcedureRangeExecState::FUN_140defde0() const
{
    return &DAT_1458d50c8;
}
}   // namespace f4m_140defde0

// @f4 0x140defdf0
namespace f4m_140defdf0 {
struct Object_140defdf0
{
    uint32_t FUN_140defdf0() const;

    uint32_t unkBits : 15; // 0x00
    uint32_t flag : 1;    // bit 15
};

// Returns flag bit 15.
uint32_t Object_140defdf0::FUN_140defdf0() const
{
    return flag;
}
}   // namespace f4m_140defdf0

// @f4 0x140defe00
namespace f4m_140defe00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140defe00(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140defe00

// @f4 0x140defe10
namespace f4m_140defe10 {
extern char DAT_1458d5218;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140defe10() const;
};

const void* BGSProcedureRangeExecState::FUN_140defe10() const
{
    return &DAT_1458d5218;
}
}   // namespace f4m_140defe10

// @f4 0x140defe20
namespace f4m_140defe20 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot160() {
    return FUN_14006b1f0()[44];
}
}   // namespace f4m_140defe20
