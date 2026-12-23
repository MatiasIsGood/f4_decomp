// src/f4staging/f4blk_140bc0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bcf380
namespace f4m_140bcf380 {
// A case-sensitive shared engine string.  src: modding community (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);

    void* data;
};

// One entry of a string heap: a name ordered by its priority.  src: reasoned name
struct Unknown140bcf380Entry {
    BSFixedStringCS name;
    int32_t priority;
    bool flag;
};

// A binary max-heap of entries, ordered by priority.  src: reasoned name
class Unknown140bcf380Heap {
public:
    void FUN_140bcf380(uint32_t index, uint32_t count);

    Unknown140bcf380Entry* entries;
};

// Moves the entry at index down the heap until neither child has a higher priority.
void Unknown140bcf380Heap::FUN_140bcf380(uint32_t index, uint32_t count)
{
    uint32_t hole = index;
    uint32_t child = index * 2 + 1;
    Unknown140bcf380Entry value(entries[index]);
    while (child < count) {
        if (child + 1 < count && entries[child].priority - entries[child + 1].priority < 0) {
            ++child;
        }
        if (entries[child].priority - value.priority < 0) {
            break;
        }
        entries[hole] = entries[child];
        hole = child;
        child = child * 2 + 1;
    }
    entries[hole] = value;
}
}   // namespace f4m_140bcf380
