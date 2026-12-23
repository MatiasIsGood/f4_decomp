// src/f4staging/f4blk_142b70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b76450
namespace f4m_142b76450 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_14371b688;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b76450()
{
    DAT_14371b688.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_14371b688);
    FUN_141c91ef0(&DAT_14371b688);
}
}   // namespace f4m_142b76450
