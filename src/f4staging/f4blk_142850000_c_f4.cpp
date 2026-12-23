// src/f4staging/f4blk_142850000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14285c4d0
namespace f4m_14285c4d0 {
void FUN_1428201b0(void* a_passes);   // BSShaderUtil::ClearRenderPasses

struct Node_14285c4d0 {
    Node_14285c4d0* next;
    uint64_t unk08;
    void* object;             // +0x10
};

class BSLight {
public:
    void ClearRenderPasses();

    uint8_t unk00[0xe0];
    BSSpinLock lock;          // +0xe0
    Node_14285c4d0* head;     // +0xe8
};

// src: PC_PDB_2019 0x14285c4d0
// Clears the render passes of every node in the light's list under the lock, then forgets the list.
void BSLight::ClearRenderPasses()
{
    Node_14285c4d0* node = head;
    BSAutoLock<BSSpinLock> guard(lock);
    while (node) {
        void*& object = node->object;
        node = node->next;
        if (object) {
            FUN_1428201b0(object);
        }
    }
    head = 0;
}
}   // namespace f4m_14285c4d0
