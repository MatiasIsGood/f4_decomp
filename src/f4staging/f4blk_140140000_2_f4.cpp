// src/f4staging/f4blk_140140000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401426b0
namespace f4m_1401426b0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSFixedString {
public:
    // BSFixedString::operator<<(char*)  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e70(char* value);
};

// src: RTTI (class key)
class BGSMessageIcon {
public:
    void SetMessageIconTextureName(char* value);

    uint8_t pad00[0x10];
    BSFixedString bSFixedString;
};

// Forwards to the bSFixedString in memory context 98.  src: modding community (Buffout 4 PDB)
void BGSMessageIcon::SetMessageIconTextureName(char* value)
{
    MemoryContextScope context(98);
    bSFixedString.FUN_141b41e70(value);
}
}   // namespace f4m_1401426b0
