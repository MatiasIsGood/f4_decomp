// src/f4staging/f4blk_140640000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14064d240
namespace f4m_14064d240 {
// One 0xE4-byte block.  src: reasoned name
struct BlockE4
{
    char pad0[0xE4];
};

// One 0x20-byte block.  src: reasoned name
struct Block20
{
    char pad0[0x20];
};

// The table the 0x48-byte block is reset from.  src: reasoned name
struct Block48
{
    char pad0[0x48];
};

// A four-float value.  src: reasoned name
struct Vector4
{
    float m_fValue[4];
};

// The object being initialised.  src: reasoned name
struct InitObject
{
    char pad0[0x38];
    float m_fField38;        // +0x38
    char pad3C[0xA8 - 0x3C];
    BlockE4 m_srcA8;         // +0xA8
    BlockE4 m_dst18C;        // +0x18C
    Block48 m_block270;      // +0x270
    Vector4 m_v2B8;          // +0x2B8
    void* m_p2C8;            // +0x2C8
    Block20 m_dst2D0;        // +0x2D0
    int m_i2F0;              // +0x2F0
    int m_i2F4;              // +0x2F4
    int m_i2F8;              // +0x2F8
    int m_i2FC;              // +0x2FC
    char pad300[0x328 - 0x300];
    Block20 m_src328;        // +0x328
    int m_i348;              // +0x348
    int m_i34C;              // +0x34C
    int m_i350;              // +0x350
    int m_i354;              // +0x354
    char pad358[0x394 - 0x358];
    unsigned int m_ui394;    // +0x394
};

// The global data handler.  src: reasoned name
extern "C" void* DAT_145aa4288;

// The 16-byte default vector.  src: data in the executable
extern "C" __m128 DAT_146721cb0;

// Returns the player/actor holder from the handler.  src: reasoned name
extern "C" void* FUN_1400f5320(void* aHandler);

// Returns the value behind a holder.  src: reasoned name
extern "C" void* FUN_1403b5260(void* aHolder);

// Resets the 0x48-byte block.  src: reasoned name
extern "C" void FUN_1427d67b0(void* aBlock, bool aReset);

// Initialises the object from its template.
// src: reasoned name
void FUN_14064d240(InitObject* self)
{
    memcpy_s(&self->m_dst18C, sizeof(self->m_dst18C), &self->m_srcA8, sizeof(self->m_srcA8));

    void* value = FUN_1400f5320(DAT_145aa4288);
    if (value != NULL)
        value = FUN_1403b5260(FUN_1400f5320(DAT_145aa4288));
    self->m_p2C8 = value;

    FUN_1427d67b0(&self->m_block270, true);

    self->m_v2B8 = *(const Vector4*)&DAT_146721cb0;

    memcpy_s(&self->m_dst2D0, sizeof(self->m_dst2D0), &self->m_src328, sizeof(self->m_src328));

    self->m_i2F0 = self->m_i348;
    self->m_i2F4 = self->m_i34C;
    self->m_i2F8 = self->m_i350;
    self->m_i2FC = self->m_i354;
    self->m_fField38 = 1.0e-5f;
    self->m_ui394 |= 0x800000;
}
}   // namespace f4m_14064d240

// @f4 0x14064d540
namespace f4m_14064d540 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt394Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[229] |= 0x10;
    } else {
        fields[229] &= ~0x10;
    }
}
}   // namespace f4m_14064d540
