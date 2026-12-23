// src/f4staging/f4blk_140690000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <vector>

// @f4 0x140692d30
namespace f4m_140692d30 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_140694cf0(uint8_t *, uint64_t);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FUN_140692d30(uint8_t *self,uint8_t *a1)
{

    *(uint64_t *)self = 0;
    *(uint64_t *)(self + 8) = 0;
    *(uint64_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(a1 + 0x1c);
    MemoryContextScope ctx0(0x4d);
    FUN_140694cf0((uint8_t *)self, (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)));
    if (((*(int64_t *)(self + 8) - *(int64_t *)self & 0xfffffffffffffffcU) != 0) && ((*(int64_t *)(a1 + 8) - *(int64_t *)a1 & 0xfffffffffffffffcU) != 0)) {
        memcpy((void *)(*(int64_t *)self),(const void *)(*(int64_t *)a1), (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)) << 2);
    }
    return self;
}
}   // namespace f4m_140692d30

// @f4 0x140692df0
namespace f4m_140692df0 {
struct GridStorage {
  GridStorage(uint32_t columns, uint32_t rows);
  std::vector<uint32_t> cells;
  uint32_t columns;
  uint32_t rows;
};
extern void FUN_140694cf0(GridStorage *grid, uint64_t count);
// src: reasoned construction of a rectangular grid and its cell storage.
GridStorage::GridStorage(uint32_t columnCount, uint32_t rowCount)
    : columns(columnCount), rows(rowCount) {
  FUN_140694cf0(this, columnCount * rowCount);
}
}   // namespace f4m_140692df0
