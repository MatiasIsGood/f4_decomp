#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class GridCellArray;
class TESObjectCELL;
class GridCellArray {
public:
    void ClearItemForCell(::TESObjectCELL * apCell);
};

// src: PC_PDB_2019 0x1401d37c0
void GridCellArray::ClearItemForCell(::TESObjectCELL * apCell)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCell;
    uint32_t v1;
    int64_t *v2;
    uint32_t v3;
    uint32_t v4;

    v4 = 0;
    v1 = *(uint32_t *)(self + 0x10);
    if (v1 != 0) {
        do {
            v3 = 0;
            if (v1 != 0) {
                do {
                    if ((v4 < v1) && (v3 < v1)) {
                        v2 = (int64_t *)(*(int64_t *)(self + 0x18) + (uint64_t)(v3 + v1 * v4) * 8);
                    }
                    else {
                        v2 = (int64_t *)0x0;
                    }
                    if ((uint8_t *)*v2 == a1) {
                        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x30)))(self,v4,v3);
                    }
                    v1 = *(uint32_t *)(self + 0x10);
                    v3 = v3 + 1;
                } while (v3 < v1);
            }
            v1 = *(uint32_t *)(self + 0x10);
            v4 = v4 + 1;
        } while (v4 < v1);
    }
    return;
}
