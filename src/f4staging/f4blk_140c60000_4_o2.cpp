// src/f4staging/f4blk_140c60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c64a20
namespace f4m_140c64a20 {
// The target forwards a query to the request handler, supplying the item's
// extra record and a pair of tuning scalars.  A zero source or item ends it.
extern "C" void FUN_140c64a80(void* owner, void* extras, void* item, int flags,
                              float itemValue, float sourceValue,
                              bool useItemValue, bool useSourceValue);

void FUN_140c64a20(void* owner, const void* source, const void* item)
{
    if (!source || !item)
        return;

    const char* sourceBytes = static_cast<const char*>(source);
    const char* itemBytes = static_cast<const char*>(item);
    float sourceValue = *reinterpret_cast<const float*>(sourceBytes + 0x53c);
    float itemValue = *reinterpret_cast<const float*>(itemBytes + 0x218);

    FUN_140c64a80(owner, const_cast<char*>(itemBytes + 0xd0),
                  const_cast<void*>(item), 0, itemValue, sourceValue,
                  true, true);
}
}   // namespace f4m_140c64a20
