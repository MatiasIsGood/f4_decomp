// src/f4staging/f4blk_142450000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245b130
namespace f4m_14245b130 {
extern "C" void* FUN_1424794d0(uint32_t type, void* a, void* b);
extern "C" void* FUN_142936d38(void* dst, int value, size_t size);

extern "C" void* FUN_14245b130(uint8_t* self)
{
    if (self == nullptr) {
        return nullptr;
    }
    void* r8 = *reinterpret_cast<void**>(self + 0x430);
    void* rdx = *reinterpret_cast<void**>(self + 0x438);
    void* result = FUN_1424794d0(2, rdx, r8);
    if (result != nullptr) {
        FUN_142936d38(result, 0, 0x138);
    }
    return result;
}
}   // namespace f4m_14245b130

// @f4 0x14245b190
namespace f4m_14245b190 {
uint64_t FUN_142459170(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142479570(uint64_t, uint64_t, uint64_t);

void FUN_14245b190(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg2);
            if (!(value311 == 0)) {
                FUN_142459170(arg1, value311, arg3, arg4);
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x430);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x440);
                FUN_142479570(value311, value541, value471);
                *reinterpret_cast<uint64_t*>(arg2) = 0;
            }
        }
    }
}
}   // namespace f4m_14245b190
