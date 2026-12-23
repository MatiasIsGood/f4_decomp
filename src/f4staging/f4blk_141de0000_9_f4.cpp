// src/f4staging/f4blk_141de0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141de9110
namespace f4m_141de9110 {
// src: PC_PDB_2019 0x141de9110 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkMemoryResourceHandle {
class ExternalLink
{
public:
    ExternalLink(hkFinishLoadedObjectFlag);

    hkStringPtr m_memberName;   // 00
    hkStringPtr m_externalId;   // 08
};
}


hkMemoryResourceHandle::ExternalLink::ExternalLink(hkFinishLoadedObjectFlag f)
    : m_memberName(f), m_externalId(f)
{
}
}   // namespace f4m_141de9110
