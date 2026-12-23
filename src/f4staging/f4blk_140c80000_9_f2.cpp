// src/f4staging/f4blk_140c80000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c89a80
namespace f4m_140c89a80 {
extern float DAT_14372d9d0;
extern float DAT_14372d9e8;
extern float DAT_14372d868;
extern float DAT_14372d880;
extern float DAT_14372d898;

struct State_140c89a80
{
    char pad00[0x98];
    float value;        // 0x98
    float level;        // 0x9c
    char padA0[4];
    uint32_t state;     // 0xa4
    bool active;        // 0xa8

    void FUN_140c89a80(float dt);
};

void State_140c89a80::FUN_140c89a80(float dt)
{
    switch (state) {
    case 0:
        if (value < DAT_14372d868)
            value = DAT_14372d868;
        value = DAT_14372d880 * dt + value;
        if (value > DAT_14372d898)
            value = DAT_14372d898;
        break;
    case 1: {
        value = 0.0f;
        if (level < DAT_14372d9d0) {
            level = DAT_14372d9e8 * dt + level;
            if (!active)
                active = level > 0.0f;
        }
        break;
    }
    }
}
}   // namespace f4m_140c89a80

// @f4 0x140c89b30
namespace f4m_140c89b30 {
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_145aa4388;
extern "C" int DAT_143787b78;
extern "C" int FUN_140c8a250();
extern "C" int FUN_14007bb40(void* fn);

struct Cls_140c89b30 {
    uint8_t unk00[0x40];
    float unk40;
};

extern "C" bool FUN_140c89b30(Cls_140c89b30* self, uint32_t a2, uint32_t a3, int* out)
{
    if (self == nullptr) {
        return false;
    }
    if (self->unk40 != 0.0f) {
        return true;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rax = reinterpret_cast<void*(*)(Cls_140c89b30*)>(vtbl[0xd])(self);
    if (rax == nullptr) {
        return false;
    }
    if (rax == DAT_1459d6fd0) {
        void* p = DAT_145aa4388;
        if (*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p) + 0xb48) == 0) {
            return true;
        }
    }
    int eax = DAT_143787b78;
    if (eax == -1) {
        eax = FUN_14007bb40(reinterpret_cast<void*>(&FUN_140c8a250));
        DAT_143787b78 = eax;
    }
    *out = eax;
    return false;
}
}   // namespace f4m_140c89b30
