// src/f4staging/f4blk_141500000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141505530
namespace f4m_141505530 {
extern void* DAT_145b070a8;
extern void* DAT_145b070b0;
extern void* DAT_145b070b8;

class hkDefaultBuiltinTypeRegistry : public hkReferencedObject {
public:
    hkDefaultBuiltinTypeRegistry() { init(); }
    virtual ~hkDefaultBuiltinTypeRegistry();

    void init();
};

// src: PC_PDB_2019 0x141505530
hkDefaultBuiltinTypeRegistry* FUN_141505530()
{
    if (DAT_145b070a8 && DAT_145b070b0 && DAT_145b070b8)
        return new hkDefaultBuiltinTypeRegistry();
    return 0;
}
}   // namespace f4m_141505530
