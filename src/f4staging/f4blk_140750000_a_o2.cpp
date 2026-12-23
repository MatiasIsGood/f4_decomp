// src/f4staging/f4blk_140750000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14075a360
namespace f4m_14075a360 {
extern "C" int FUN_14075e0a0(void* closure, void* item, bool* remove);
class NavMeshObstacleManager {
    char pad0[0x140];
    void** m_data;
    char pad1[8];
    BSTArrayBase m_array;
public:
    void ProcessClosedDoors();
};
// src: PC_PDB_2019 0x14075a360
void NavMeshObstacleManager::ProcessClosedDoors()
{
    unsigned int changed = 0;
    unsigned int removeSlot = 0;
    BSTArrayBase* array = &m_array;
    void* closure = this;
    void** current;
    if (array->size == 0)
        current = 0;
    else
        current = m_data;
    int result = 1;
    for (;;) {
        unsigned int size = array->size;
        changed |= 1;
        void** end = size == 0 ? (void**)0 : m_data + size;
        bool proceed = current != end && result == 1;
        if (changed & 1) changed &= ~1;
        if (!proceed) break;
        *(bool*)&removeSlot = false;
        result = FUN_14075e0a0(&closure, current, (bool*)&removeSlot);
        if (*(bool*)&removeSlot) {
            unsigned int oldSize = array->size;
            unsigned int index = (unsigned int)(current - m_data);
            unsigned int moveCount = 1;
            unsigned int tail = oldSize - index - 1;
            if (tail < moveCount) moveCount = tail;
            array->MoveItems(m_data, index, oldSize - moveCount, moveCount, 8);
            --array->size;
            if (array->size == 0)
                current = 0;
            else
                current = m_data + index;
        } else {
            ++current;
        }
    }
}
}   // namespace f4m_14075a360
