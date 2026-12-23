// src/f4staging/f4blk_1400d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400db700
namespace f4m_1400db700 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamePair {
    BSFixedString first;
    BSFixedString second;
};

struct NamePairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400db700(uint32_t index, uint32_t count);
};

// Destroys count entries starting at index and closes the gap.
void NamePairArray::FUN_1400db700(uint32_t index, uint32_t count)
{
    if (count == size) {
        NamePair* items = static_cast<NamePair*>(data);
        if (items) {
            uint32_t total = size;
            for (uint32_t i = 0; i < total; ++i) {
                items->~NamePair();
                ++items;
            }
            size = 0;
        }
    } else {
        NamePair* item = static_cast<NamePair*>(data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            item->~NamePair();
            ++item;
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NamePair));
        size -= count;
    }
}
}   // namespace f4m_1400db700
