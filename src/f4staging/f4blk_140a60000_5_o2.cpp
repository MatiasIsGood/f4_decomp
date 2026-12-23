// src/f4staging/f4blk_140a60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140a658d0
namespace f4m_140a658d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Vec4 {
    __m128 m;
};

extern "C" {
    void* __fastcall FUN_140a74ce0(void* p);
    void __fastcall FUN_140a64380(void* p, __m128* v);
}

struct Obj {
    uint8_t unk0[0x1d0];
    uint8_t m_1d0[0x38];
    BSSpinLock m_208;

    uint32_t target(const float* v);
};

uint32_t Obj::target(const float* v) {
    LockGuard guard(&m_208);
    __m128 tmp = _mm_loadu_ps(v);
    void* p = FUN_140a74ce0(m_1d0);
    if (p) {
        FUN_140a64380(p, &tmp);
    }
    return 0;
}
}   // namespace f4m_140a658d0

// @f4 0x140a65970
namespace f4m_140a65970 {
extern "C" void FUN_140a4f390(void* self, void* arg);

struct Cls_140a65970 {
    uint8_t unk00[0x28];
    uint8_t field28[0x20];
    uint8_t field48[0x20];
    uint8_t field68[0x20];
};

extern "C" uint32_t FUN_140a65970(Cls_140a65970* self, void** arg)
{
    void* value = *arg;
    FUN_140a4f390(self->field28, value);
    value = *arg;
    FUN_140a4f390(self->field68, value);
    value = *arg;
    FUN_140a4f390(reinterpret_cast<uint8_t*>(self) + 8, value);
    value = *arg;
    FUN_140a4f390(self->field48, value);
    return 0;
}
}   // namespace f4m_140a65970

// @f4 0x140a659d0
namespace f4m_140a659d0 {
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_141b41e60(void* self);
extern "C" bool FUN_140ae29d0(void* self);
extern "C" bool FUN_140ae29a0(void* self);
extern "C" bool FUN_140ae2a00(void* self);
extern "C" void FUN_140a65a80(void* self);
extern "C" void FUN_140a65b90(void* self);
extern "C" void FUN_140a66380(void* self);
extern "C" uint64_t DAT_145b5b6d8;

struct Cls_140a659d0 {
    uint8_t unk00[0x98];
    uint8_t* unk98;
};

struct Sub_140a659d0 {
    uint8_t unk00[0x30];
    uint8_t unk30[0x18];
    uint64_t unk48;
    uint8_t unk50;
};

extern "C" void FUN_140a659d0(Cls_140a659d0* self)
{
    uint8_t buf[8];
    FUN_141b41d70(buf, self->unk98 + 0x30);
    Sub_140a659d0* sub = reinterpret_cast<Sub_140a659d0*>(self->unk98);
    bool bl;
    if (sub->unk50 != 0 && DAT_145b5b6d8 >= sub->unk48) {
        bl = true;
    } else {
        bl = false;
    }
    if (FUN_140ae29d0(buf)) {
        if (bl) {
            FUN_140a65a80(self);
        }
    } else if (FUN_140ae29a0(buf)) {
        if (bl) {
            FUN_140a65b90(self);
        }
    } else if (FUN_140ae2a00(buf)) {
        if (bl) {
            FUN_140a66380(self);
        }
    }
    FUN_141b41e60(buf);
}
}   // namespace f4m_140a659d0

// @f4 0x140a65a80
namespace f4m_140a65a80 {
namespace nsHUDTypes {
struct ObjectiveData;
}
class HUDObjectiveDisplayEvent;

template <class T>
struct BSTValueEventSource {
    void* slot000;
    void* slot008;
    void* slot010;
    void* slot018;
    void* slot020;
    void* slot028;
    void* slot030;
    void* slot038;
    void* slot040;
    void* slot048;
    void* slot050;
    void* slot058;
    void* slot060;
    void* slot068;
    void* slot070;
    void* slot078;
    void* slot080;
    void* slot088;
    void SetValue(nsHUDTypes::ObjectiveData& value);
};

struct ObjectiveHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    nsHUDTypes::ObjectiveData* data;
    void* unk020;
    uint32_t state;
    uint32_t unk02C;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* list;
};

struct LockGuard {
    BSSpinLock* lock;
    LockGuard(BSSpinLock* l) : lock(l) { lock->Lock(0); }
    void Release() { if (lock) lock->Unlock(); }
};

void FUN_140a74720(void* slot, int a, int b);
bool FUN_140ae29d0(void* p);
void FUN_140a74660(void* slot, int a, int b);
void FUN_140a664d0(void* self, uint32_t a, uint32_t b);
extern uint32_t DAT_14376be98;
extern uint32_t DAT_14376beb0;

struct ObjectiveDisplay_FUN_140a65a80 {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    ObjectiveHolder* holder;
    void* unkA0;
    uint32_t count;
    uint32_t unkAC;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    BSTValueEventSource<HUDObjectiveDisplayEvent> events;
    uint8_t flagA;
    uint8_t flagB;
    uint16_t unk16A;
    BSSpinLock lock;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19C;
    uint32_t unk1A0;
    uint32_t unk1A4;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint8_t dirty;
};

void FUN_140a65a80(ObjectiveDisplay_FUN_140a65a80* self)
{
    if (self->holder->state != 0) {
        LockGuard guard(&self->lock);
        bool pending = false;
        if (self->flagB != 0)
            pending = self->flagA == 1;
        guard.Release();
        if (pending) {
            self->events.SetValue(*self->holder->data);
            FUN_140a74720(&self->holder->data, 0, 1);
            self->dirty = 0;
        }
    }
    if (self->holder->state == 0) {
        if (self->count > 1 && FUN_140ae29d0(&self->holder->list)) {
            FUN_140a74660(&self->holder, 0, 1);
            return;
        }
        FUN_140a664d0(self, DAT_14376be98, DAT_14376beb0);
    }
}
}   // namespace f4m_140a65a80

// @f4 0x140a65b90
namespace f4m_140a65b90 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140a65ea0(uint64_t);
uint64_t FUN_140a660f0(uint64_t);
uint64_t FUN_140a65c20(uint64_t);

extern uint64_t DAT_145a60bc8;
extern uint64_t DAT_145a60bd0;
extern uint64_t DAT_145a60bd8;

uint64_t FUN_140a65b90(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    FUN_141b41d70(reinterpret_cast<uintptr_t>(&outputValue1), (value1 + 0x30));
    const uint64_t value3 = outputValue1;
    const uint64_t value4 = DAT_145a60bc8;
    if (!(value3 != value4)) {
        const uint64_t callResult2 = FUN_140a65c20(arg1);
        const uint64_t callResult3 = FUN_141b41e60(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value5 = DAT_145a60bd0;
    if (!(value3 != value5)) {
        const uint64_t callResult2 = FUN_140a660f0(arg1);
        const uint64_t callResult3 = FUN_141b41e60(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t value6 = DAT_145a60bd8;
    if (!(value3 != value6)) {
        const uint64_t callResult2 = FUN_140a65ea0(arg1);
        const uint64_t callResult3 = FUN_141b41e60(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult3;
    }
    const uint64_t callResult2 = FUN_141b41e60(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140a65b90
