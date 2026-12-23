// src/f4staging/f4blk_140c00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c0e500
namespace f4m_140c0e500 {
// src: PC_PDB_2019 0x140c0e500 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_145a69348[];
extern uint8_t DAT_145a69358[];
int8_t FUN_14008a700(uint8_t*);
uint8_t* FUN_140c17030(uint8_t*, uint8_t*);
uint8_t* FUN_140c170c0(uint8_t*, uint8_t*);

void FUN_140c0e500(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* r0;
    uint64_t t1;
    int8_t r2;
    uint8_t* r3;
    uint64_t t4;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if (((uint64_t)a2 != (uint64_t)0)) {
            r0 = FUN_140c170c0(a2, DAT_145a69348);
            if ((*(uint32_t*)(r0 + 0x18) != (*(uint32_t*)(a1 + 0x20) + *(uint32_t*)(r0 + 0x18)))) {
                *(uint32_t*)(r0 + 0x18) = (*(uint32_t*)(a1 + 0x20) + *(uint32_t*)(r0 + 0x18));
                ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(r0) + 0x28))(r0);
            }
            t1 = *(uint64_t*)(a1 + 0x18);
            r2 = FUN_14008a700((uint8_t*)t1);
            if (((int8_t)r2 >= (int8_t)0x0)) {
                r3 = FUN_140c17030(a2, DAT_145a69358);
                if ((*(uint32_t*)(r3 + 0x18) != (uint32_t)(int32_t)(int8_t)(uint8_t)r2)) {
                    t4 = *(uint64_t*)(r3);
                    *(uint32_t*)(r3 + 0x18) = (uint32_t)(int32_t)(int8_t)(uint8_t)r2;
                    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(r3);
                    return;
                } else {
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
}   // namespace f4m_140c0e500
