// src/f4staging/f4blk_141bc0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc1750
namespace f4m_141bc1750 {
extern volatile long DAT_145c08e70; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    uint32_t m_uiRefCount;
};

// The member destroyed by NiDefaultAVObjectPalette's destructor.  src: reasoned
struct NiDefaultAVObjectPaletteMember {
    void* data;
};

// destructor of the member
void FUN_141bc14f0(NiDefaultAVObjectPaletteMember* member);

// src: RTTI (NiDefaultAVObjectPalette)
class NiDefaultAVObjectPalette : public NiRefObject {
public:
    virtual ~NiDefaultAVObjectPalette();
    uint8_t unk10[0x8];
    NiDefaultAVObjectPaletteMember member;
};

// src: RTTI (NiDefaultAVObjectPalette vtable, then NiRefObject's)
NiDefaultAVObjectPalette::~NiDefaultAVObjectPalette()
{
    FUN_141bc14f0(&member);
}
}   // namespace f4m_141bc1750
