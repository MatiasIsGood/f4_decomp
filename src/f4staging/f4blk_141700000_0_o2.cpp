// src/f4staging/f4blk_141700000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141700da0
namespace f4m_141700da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void FUN_1414aea50(void* self, void* ptr);
extern "C" uint32_t DAT_145b02960;

struct FUN_141700da0_Struct {
    uint64_t unk00[15];
    void* unk78;
};

extern "C" void FUN_141700da0(FUN_141700da0_Struct* self)
{
    void* ptr = self->unk78;
    if (ptr != nullptr) {
        void* tls = TlsGetValue(DAT_145b02960);
        FUN_1414aea50(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58), ptr);
        self->unk78 = nullptr;
    }
}
}   // namespace f4m_141700da0

// @f4 0x141700df0
namespace f4m_141700df0 {
extern "C" void FUN_141720910(void* self);
extern "C" void* FUN_141720620(void* self);
extern "C" void FUN_141720920(void* self);

struct Cls_141700df0 {
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d[0x53];
    void* unk70;
    uint8_t unk78[0x3c];
    uint8_t unk_b4;
};

extern "C" void FUN_141700df0(Cls_141700df0* self, void* arg)
{
    if (self->unk_b4 != 0) {
        if (self->unk1c != 0) {
            void** vtbl = *reinterpret_cast<void***>(self->unk70);
            if (!reinterpret_cast<bool(*)(void*)>(vtbl[4])(self->unk70)) {
                FUN_141720910(arg);
                void* r = FUN_141720620(arg);
                void** vtbl2 = *reinterpret_cast<void***>(self->unk70);
                void* out;
                reinterpret_cast<void(*)(void*, void**, void*)>(vtbl2[0x14])(self->unk70, &out, r);
                FUN_141720920(arg);
            }
        }
        self->unk_b4 = 0;
    }
}
}   // namespace f4m_141700df0
