// src/f4staging/f4blk_140880000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140881db0
namespace f4m_140881db0 {
extern "C" void* DAT_145a5c770;
extern "C" int FUN_1411def60(void* self, void* obj);
extern "C" void FUN_1411decc0(void* self, void* obj, void* out);
extern "C" float FUN_14249d2e0(void* obj);
extern "C" void FUN_140856300(void* self, void** out, uint32_t flags);
extern "C" void FUN_1411dc520(void* self, uint32_t value);
extern "C" void FUN_14087afd0(void* self);

struct Cls_140881db0 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x60];
    void* unk78;
    uint8_t unk80[0x20];
    uint8_t unk_a0[0x18];
    uint32_t unk_b8;
    uint8_t unk_bc[0xc];
    float unk_c8;
};

extern "C" void FUN_140881db0(Cls_140881db0* self)
{
    if (self->unk_b8 != 9U) {
        int r = FUN_1411def60(DAT_145a5c770, self);
        if (r == 8) {
            FUN_1411decc0(DAT_145a5c770, self, &self->unk78);
            float v = FUN_14249d2e0(self->unk78);
            self->unk_c8 = v;
            if (v < 0.0f) {
                void* tmp = self;
                FUN_140856300(self->unk_a0, &tmp, 0);
            }
            FUN_1411dc520(self, self->unk14);
            self->unk_b8 = 8;
            return;
        }
        if (r != 6) {
            return;
        }
    }
    FUN_14087afd0(self);
}
}   // namespace f4m_140881db0

// @f4 0x140881e60
namespace f4m_140881e60 {
extern "C" int FUN_1411def60(void* self, void* obj);
extern "C" void FUN_1411decc0(void* self, void* obj, void* out);
extern "C" float FUN_14249d2e0(void* obj);
extern "C" void FUN_140856510(void* self, void* out, uint32_t flags);
extern "C" void FUN_1411dc520(void* self, uint32_t a);
extern "C" void FUN_14087b090(void* self);
extern "C" void* DAT_145a5c770;

struct Cls_140881e60 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x28];
    void* unk40;
    uint8_t unk48[0x20];
    uint8_t unk68[0x18];
    uint32_t unk80;
    uint8_t unk84[0xc];
    float unk90;
};

extern "C" void FUN_140881e60(Cls_140881e60* self)
{
    if (self->unk80 != 9U) {
        int r = FUN_1411def60(DAT_145a5c770, self);
        if (r == 8) {
            void* tmp = self;
            FUN_1411decc0(DAT_145a5c770, self, &self->unk40);
            float v = FUN_14249d2e0(self->unk40);
            self->unk90 = v;
            if (v < 0.0f) {
                void* tmp2 = self;
                FUN_140856510(&self->unk68, &tmp2, 0);
            }
            FUN_1411dc520(self, self->unk14);
            self->unk80 = 8;
            return;
        }
        if (r != 6) {
            return;
        }
    }
    FUN_14087b090(self);
}
}   // namespace f4m_140881e60
