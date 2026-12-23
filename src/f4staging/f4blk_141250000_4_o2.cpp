// src/f4staging/f4blk_141250000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141254710
namespace f4m_141254710 {
extern "C" void* DAT_145aa4388;

struct Cls_141254710_a {
    uint8_t unk00[0x28];
    void* ptr28;
};

struct Cls_141254710_b {
    uint8_t unk00[0x1a0];
};

struct Cls_141254710_c {
    float f00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

extern "C" bool FUN_141254710(Cls_141254710_a* self, Cls_141254710_b* obj);

bool FUN_141254710(Cls_141254710_a* self, Cls_141254710_b* obj)
{
    void* v = reinterpret_cast<Cls_141254710_a*>(obj)->ptr28;
    if (v != nullptr) {
        void* p = DAT_145aa4388;
        void* r = reinterpret_cast<void* (*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(
                *reinterpret_cast<void**>(p)) + 0x460))(p);
        if (obj != static_cast<Cls_141254710_b*>(r)) {
            FUN_141254710(self, reinterpret_cast<Cls_141254710_b*>(v));
        }
        Cls_141254710_c local;
        local.f00 = 0.0f;
        local.unk08 = nullptr;
        local.unk10 = nullptr;
        local.unk18 = 0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void (*)(Cls_141254710_b*, Cls_141254710_c*)>(
            vtbl[0x1a0 / 8])(obj, &local);
    }
    return true;
}
}   // namespace f4m_141254710
