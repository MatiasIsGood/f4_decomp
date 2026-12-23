// src/f4staging/f4blk_1406d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406deb00
namespace f4m_1406deb00 {
extern "C" void FUN_1406deb50(void* self);

extern "C" void FUN_1406deb00(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t old = p[0x6D];
    if (old != value && old != 0) {
        FUN_1406deb50(self);
        *reinterpret_cast<uint32_t*>(p + 0x64) = 0x7F7FFFFF;
        p[0x6D] = value;
        return;
    }
    p[0x6D] = value;
}
}   // namespace f4m_1406deb00

// @f4 0x1406deb50
namespace f4m_1406deb50 {
extern "C" void FUN_14000da30(void* self, uint32_t flag);
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* self, void* other);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1406deb50 {
    volatile long refCount;
};

struct RefCounted8_1406deb50 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1406deb50 {
    uint8_t unk00[0x28];
    uint8_t* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint8_t unk48[0xc];
    uint32_t unk54;
};

extern "C" void FUN_1406deb50(Cls_1406deb50* self)
{
    void* p30 = self->unk30;
    if (p30 != nullptr) {
        self->unk30 = nullptr;
        RefCounted_1406deb50* rc = static_cast<RefCounted_1406deb50*>(p30);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14000da30(p30, 1);
        }
    }

    void* p38 = self->unk38;
    if (p38 != nullptr) {
        self->unk38 = nullptr;
        RefCounted8_1406deb50* rc = static_cast<RefCounted8_1406deb50*>(p38);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p38);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p38, 1);
        }
    }

    void* p40 = self->unk40;
    if (p40 != nullptr) {
        self->unk40 = nullptr;
        RefCounted_1406deb50* rc = static_cast<RefCounted_1406deb50*>(p40);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14249c4f0(p40);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p40, false);
        }
    }

    uint8_t* p28 = self->unk28;
    self->unk54 = 0xff7fffffU;
    if (p28 != nullptr) {
        *reinterpret_cast<uint32_t*>(p28 + 0x90) = 0;
        uint8_t* p28b = self->unk28;
        *(p28b + 0x13a) = 0;
    }
}
}   // namespace f4m_1406deb50

// @f4 0x1406defc0
namespace f4m_1406defc0 {
extern "C" bool FUN_140837590(void* self);
extern "C" void FUN_140837540(void* self, int a, float b, int c, uint8_t d);
extern "C" bool FUN_140837680(void* self, void* a, void* b, int c);
extern "C" void* DAT_1459d6fd0;
extern "C" int DAT_14373dd50;
extern "C" float DAT_14373dd68;

struct Cls_1406defc0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x18];
};

struct RefCounted_1406defc0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1406defc0(Cls_1406defc0* self, void* a, void* b)
{
    if (b == DAT_1459d6fd0) {
        if (FUN_140837590(&self->unk30[0x18])) {
            FUN_140837540(&self->unk30[0x18], DAT_14373dd50, DAT_14373dd68, 0x96, 0);
            if (FUN_140837680(&self->unk30[0x18], a, b, 0)) {
                void* ptr = self->unk28;
                if (ptr != nullptr) {
                    self->unk28 = nullptr;
                    RefCounted_1406defc0* rc = static_cast<RefCounted_1406defc0*>(ptr);
                    if (_InterlockedDecrement(&rc->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(rc);
                        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1406defc0
