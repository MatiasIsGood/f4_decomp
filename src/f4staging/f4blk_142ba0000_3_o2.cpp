// src/f4staging/f4blk_142ba0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ba35f0
namespace f4m_142ba35f0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "fPowerArmorLowBatterySoundThreshold" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14372c658;

void SettingDestructor_fPowerArmorLowBatterySoundThreshold()
{
    DAT_14372c658 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_14372c658);

    FUN_141c91ef0(&DAT_14372c658);
}
}   // namespace f4m_142ba35f0

// @f4 0x142ba3630
namespace f4m_142ba3630 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "fPowerArmorNPCArmorDamageMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14372a858;

void SettingDestructor_fPowerArmorNPCArmorDamageMultiplier()
{
    DAT_14372a858 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_14372a858);

    FUN_141c91ef0(&DAT_14372a858);
}
}   // namespace f4m_142ba3630

// @f4 0x142ba3670
namespace f4m_142ba3670 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "fPowerArmorPCArmorDamageMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14372a870;

void SettingDestructor_fPowerArmorPCArmorDamageMultiplier()
{
    DAT_14372a870 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_14372a870);

    FUN_141c91ef0(&DAT_14372a870);
}
}   // namespace f4m_142ba3670
