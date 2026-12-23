// src/f4staging/f4blk_140730000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140731cf0
namespace f4m_140731cf0 {
extern uint8_t DAT_1461e0900[];
extern uint32_t FUN_141d14e40(uint64_t, uint64_t);

uint8_t FUN_140731cf0(int64_t argument1)
{
  char value1;

  if (*(int64_t *)(argument1 + 0x30) != 0) {
    value1 = FUN_141d14e40((uint64_t)(DAT_1461e0900), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x30)));
    if (value1 != '\0') {
      value1 = FUN_141d14e40((uint64_t)(DAT_1461e0900), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x38)));
      if (value1 != '\0') {
        value1 = FUN_141d14e40((uint64_t)(DAT_1461e0900), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x40)));
        if (value1 != '\0') {
          return 1;
        }
      }
    }
  }
  return 0;
}
}   // namespace f4m_140731cf0

// @f4 0x140731f90
namespace f4m_140731f90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_140731f90(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_140731f90

// @f4 0x140731fa0
namespace f4m_140731fa0 {
struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xc];
	unsigned int u20;
	char pad24[0xa6];
	unsigned char uca;
};


void FUN_140731fa0(Object* apThis)
{
	apThis->u20 = 0;
	apThis->u10 = 0x3f800000;
	apThis->uca = 1;
}
}   // namespace f4m_140731fa0
