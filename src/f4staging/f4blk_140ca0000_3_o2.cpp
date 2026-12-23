// src/f4staging/f4blk_140ca0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140ca3080
namespace f4m_140ca3080 {
struct Object_140ca3080
{
    void FUN_140ca3080();

    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Sets the field at 0x28 to 0xc0000000.
void Object_140ca3080::FUN_140ca3080()
{
    value = 0xc0000000;
}
}   // namespace f4m_140ca3080

// @f4 0x140ca30c0
namespace f4m_140ca30c0 {
struct Self140ca30c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; int f028;
    float value;
};

// src: reasoned - field accessor at offset 0x2c
void FUN_140ca30c0(Self140ca30c0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140ca30c0

// @f4 0x140ca30d0
namespace f4m_140ca30d0 {
struct Object;

struct Object
{
	char pad00[0x2c];
	float f2c;
};

extern float DAT_145b5b6d0;

void FUN_140ca30d0(Object* apThis)
{
	float v0 = apThis->f2c - DAT_145b5b6d0;
	apThis->f2c = v0;
}
}   // namespace f4m_140ca30d0

// @f4 0x140ca30f0
namespace f4m_140ca30f0 {
// Does nothing (an empty override or callback).
void FUN_140ca30f0()
{
}
}   // namespace f4m_140ca30f0

// @f4 0x140ca3100
namespace f4m_140ca3100 {
// Does nothing (an empty override or callback).
void FUN_140ca3100()
{
}
}   // namespace f4m_140ca3100

// @f4 0x140ca3110
namespace f4m_140ca3110 {
extern "C" void FUN_14000ab60(void* self, void** out);

struct Cls_140ca3110 {
    uint8_t unk00[0x14];
};

struct RefCounted_140ca3110 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* FUN_140ca3110(Cls_140ca3110* self)
{
    void* result = nullptr;
    FUN_14000ab60(&self->unk00[0x14], &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_140ca3110* rc = reinterpret_cast<RefCounted_140ca3110*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return result;
}
}   // namespace f4m_140ca3110

// @f4 0x140ca3e90
namespace f4m_140ca3e90 {
char* FUN_140411410(char*, uint64_t*);
extern uint32_t DAT_1438cce04;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ca3e90(char* arg0, char* arg1)
{
    uint64_t out1;
    if (arg1 != 0) {
        char* result2 = FUN_140411410(arg1, &out1);
        uint32_t value3 = *reinterpret_cast<uint32_t*>(result2);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value3;
        return;
    }
    uint32_t value1 = DAT_1438cce04;
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value1;
}
}   // namespace f4m_140ca3e90

// @f4 0x140ca3ed0
namespace f4m_140ca3ed0 {
extern "C" void FUN_14000ab60(void* self, void** out);

struct Cls_140ca3ed0 {
    uint8_t unk00[0x14];
};

struct RefCounted_140ca3ed0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140ca3ed0(Cls_140ca3ed0* self, void** out)
{
    void* result = nullptr;
    FUN_14000ab60(&self->unk00[0x14], &result);
    void* rax = result;
    void* rbx = nullptr;
    if (rax != nullptr) {
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x41) {
            rbx = rax;
        }
    }
    *out = rbx;
    bool ok = (rbx != nullptr);
    if (rax != nullptr) {
        RefCounted_140ca3ed0* rc = reinterpret_cast<RefCounted_140ca3ed0*>(reinterpret_cast<uint8_t*>(rax) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return ok;
}
}   // namespace f4m_140ca3ed0
