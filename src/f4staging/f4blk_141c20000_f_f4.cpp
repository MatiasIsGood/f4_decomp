// src/f4staging/f4blk_141c20000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c2fea0
namespace f4m_141c2fea0 {
extern volatile long DAT_145c08e70; // NiRefObject's count of live objects
// NiPosData's key delete functions, indexed by key type
typedef void (*NiKeyDeleteFunction)(void* keys) throw();
extern NiKeyDeleteFunction DAT_145c0b390[];

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    uint32_t m_uiRefCount;
};

// src: RTTI (NiPosData): animation keys of one key type
class NiPosData : public NiRefObject {
public:
    virtual ~NiPosData();

    uint32_t m_uiNumKeys;
    void* m_pKeys;
    int32_t m_eType;
};

// src: RTTI (NiPosData vtable, then NiRefObject's)
NiPosData::~NiPosData()
{
    if (m_pKeys)
        DAT_145c0b390[m_eType](m_pKeys);
}
}   // namespace f4m_141c2fea0
