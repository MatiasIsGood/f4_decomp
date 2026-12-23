// src/f4staging/f4blk_142460000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142467290
namespace f4m_142467290 {
void FUN_142467290(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x100);
    *reinterpret_cast<uint32_t*>(arg2 + 0x7c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint8_t*>(arg2 + 0x84) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    *reinterpret_cast<uint32_t*>(arg2 + 0x80) = static_cast<uint32_t>(arg4);
    return;
}
}   // namespace f4m_142467290

// @f4 0x142467830
namespace f4m_142467830 {
void FUN_142467830(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x80);
    *reinterpret_cast<uint32_t*>(arg2 + 0x88) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint8_t*>(arg2 + 0x90) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    *reinterpret_cast<uint32_t*>(arg2 + 0x8c) = static_cast<uint32_t>(arg4);
    return;
}
}   // namespace f4m_142467830

// @f4 0x142467920
namespace f4m_142467920 {
// name: libpng: caller is png_handle_sBIT (sBIT strings); valid |= PNG_INFO_sBIT

// src: reasoned name (copies a 5-byte value into a target's fields and sets a flag; null-guarded)
void png_set_sBIT(void* owner, void* target, const void* value)
{
    if (owner && target) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(target) + 0x58) = *reinterpret_cast<const uint32_t*>(value);
        *reinterpret_cast<uint8_t*>(static_cast<char*>(target) + 0x5c) = *reinterpret_cast<const uint8_t*>(static_cast<const char*>(value) + 4);
        *reinterpret_cast<uint32_t*>(static_cast<char*>(target) + 8) |= 2;
    }
}
}   // namespace f4m_142467920

// @f4 0x142467940
namespace f4m_142467940 {
void FUN_142467940(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x800);
    *reinterpret_cast<uint8_t*>(arg2 + 0x38) = static_cast<uint8_t>(arg3);
    return;
}
}   // namespace f4m_142467940

// @f4 0x142467960
namespace f4m_142467960 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x28];
	unsigned int u34;
	unsigned char u38;
};

void FUN_142466af0(unsigned __int64, Arg1*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void FUN_142467960(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	apArg1->u8 = apArg1->u8 | 0x801;
	apArg1->u38 = (unsigned char)auiArg2;
	apArg1->u34 = 0xb18f;
	FUN_142466af0(auiArg0, apArg1, 0x7a26, 0x8084, 0xfa00, 0x80e8, 0x7530, 0xea60, 0x3a98, 0x1770);
	}
	}
}
}   // namespace f4m_142467960

// @f4 0x142467df0
namespace f4m_142467df0 {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142467df0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14302a008[];
void FUN_14245f8e0(uint8_t*, uint8_t*);

void FUN_142467df0(uint8_t* a0, uint8_t* a1, uint8_t* a2, Tag)
{
    uint64_t t0;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if (((uint64_t)a1 != (uint64_t)0)) {
            if (((*(uint32_t*)(a0 + 0x154) & 0x200) == 0)) {
                if (((uint8_t)*(uint8_t*)(a2 + 0x2) != (uint8_t)0x0)) {
                    if (((uint8_t)*(uint8_t*)(a2 + 0x2) <= (uint8_t)0xc)) {
                        if (((uint8_t)*(uint8_t*)(a2 + 0x3) != (uint8_t)0x0)) {
                            if (((uint8_t)*(uint8_t*)(a2 + 0x3) <= (uint8_t)0x1f)) {
                                if ((*(uint8_t*)(a2 + 0x4) <= (uint8_t)0x17)) {
                                    if ((*(uint8_t*)(a2 + 0x5) <= (uint8_t)0x3b)) {
                                        if ((*(uint8_t*)(a2 + 0x6) <= (uint8_t)0x3c)) {
                                            t0 = *(uint64_t*)(a2);
                                            *(uint32_t*)(a1 + 0x8) = (*(uint32_t*)(a1 + 0x8) | 0x200);
                                            *(uint64_t*)(a1 + 0x50) = t0;
                                            return;
                                        } else {
                                            FUN_14245f8e0(a0, DAT_14302a008);
                                            return;
                                        }
                                    } else {
                                        FUN_14245f8e0(a0, DAT_14302a008);
                                        return;
                                    }
                                } else {
                                    FUN_14245f8e0(a0, DAT_14302a008);
                                    return;
                                }
                            } else {
                                FUN_14245f8e0(a0, DAT_14302a008);
                                return;
                            }
                        } else {
                            FUN_14245f8e0(a0, DAT_14302a008);
                            return;
                        }
                    } else {
                        FUN_14245f8e0(a0, DAT_14302a008);
                        return;
                    }
                } else {
                    FUN_14245f8e0(a0, DAT_14302a008);
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_142467df0
