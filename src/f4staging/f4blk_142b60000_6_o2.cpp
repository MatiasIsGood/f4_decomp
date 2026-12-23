// src/f4staging/f4blk_142b60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b66010
namespace f4m_142b66010 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5cb8;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    DAT_1436e5cb8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5cb8);

    FUN_141c91ef0(&DAT_1436e5cb8);
}
}   // namespace f4m_142b66010

// @f4 0x142b66050
namespace f4m_142b66050 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5ce8;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    DAT_1436e5ce8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5ce8);

    FUN_141c91ef0(&DAT_1436e5ce8);
}
}   // namespace f4m_142b66050

// @f4 0x142b66090
namespace f4m_142b66090 {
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

// src: STRING "fPropModScaleWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6240;

void SettingDestructor_fPropModScaleWeapfAttackActionPointCost()
{
    DAT_1436e6240 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6240);

    FUN_141c91ef0(&DAT_1436e6240);
}
}   // namespace f4m_142b66090

// @f4 0x142b660d0
namespace f4m_142b660d0 {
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

// src: STRING "fPropModScaleWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e58c8;

void SettingDestructor_fPropModScaleWeapfAttackDelaySec()
{
    DAT_1436e58c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e58c8);

    FUN_141c91ef0(&DAT_1436e58c8);
}
}   // namespace f4m_142b660d0

// @f4 0x142b66110
namespace f4m_142b66110 {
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

// src: STRING "fPropModScaleWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6210;

void SettingDestructor_fPropModScaleWeapfAttackSeconds()
{
    DAT_1436e6210 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6210);

    FUN_141c91ef0(&DAT_1436e6210);
}
}   // namespace f4m_142b66110

// @f4 0x142b66150
namespace f4m_142b66150 {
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

// src: STRING "fPropModScaleWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6300;

void SettingDestructor_fPropModScaleWeapfColorRemappingIndex()
{
    DAT_1436e6300 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6300);

    FUN_141c91ef0(&DAT_1436e6300);
}
}   // namespace f4m_142b66150

// @f4 0x142b66190
namespace f4m_142b66190 {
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

// src: STRING "fPropModScaleWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5988;

void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus()
{
    DAT_1436e5988 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5988);

    FUN_141c91ef0(&DAT_1436e5988);
}
}   // namespace f4m_142b66190

// @f4 0x142b661d0
namespace f4m_142b661d0 {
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

// src: STRING "fPropModScaleWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a48;

void SettingDestructor_fPropModScaleWeapfCriticalDamageMult()
{
    DAT_1436e5a48 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a48);

    FUN_141c91ef0(&DAT_1436e5a48);
}
}   // namespace f4m_142b661d0

// @f4 0x142b66210
namespace f4m_142b66210 {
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
extern Setting DAT_1436e58f8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b66210()
{
    DAT_1436e58f8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e58f8);
    FUN_141c91ef0(&DAT_1436e58f8);
}
}   // namespace f4m_142b66210

// @f4 0x142b66250
namespace f4m_142b66250 {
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

// src: STRING "fPropModScaleWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e38;

void SettingDestructor_fPropModScaleWeapfFOVMult()
{
    DAT_1436e5e38 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e38);

    FUN_141c91ef0(&DAT_1436e5e38);
}
}   // namespace f4m_142b66250

// @f4 0x142b66290
namespace f4m_142b66290 {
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

// src: STRING "fPropModScaleWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e68;

void SettingDestructor_fPropModScaleWeapfFireSeconds()
{
    DAT_1436e5e68 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e68);

    FUN_141c91ef0(&DAT_1436e5e68);
}
}   // namespace f4m_142b66290

// @f4 0x142b662d0
namespace f4m_142b662d0 {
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

// src: STRING "fPropModScaleWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6270;

void SettingDestructor_fPropModScaleWeapfFullPowerSeconds()
{
    DAT_1436e6270 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6270);

    FUN_141c91ef0(&DAT_1436e6270);
}
}   // namespace f4m_142b662d0

// @f4 0x142b66310
namespace f4m_142b66310 {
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

// src: STRING "fPropModScaleWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5898;

void SettingDestructor_fPropModScaleWeapfMaxRange()
{
    DAT_1436e5898 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5898);

    FUN_141c91ef0(&DAT_1436e5898);
}
}   // namespace f4m_142b66310

// @f4 0x142b66350
namespace f4m_142b66350 {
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

// src: STRING "fPropModScaleWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e62a0;

void SettingDestructor_fPropModScaleWeapfMinPowerPerShot()
{
    DAT_1436e62a0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e62a0);

    FUN_141c91ef0(&DAT_1436e62a0);
}
}   // namespace f4m_142b66350

// @f4 0x142b66390
namespace f4m_142b66390 {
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

// src: STRING "fPropModScaleWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5868;

void SettingDestructor_fPropModScaleWeapfMinRange()
{
    DAT_1436e5868 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5868);

    FUN_141c91ef0(&DAT_1436e5868);
}
}   // namespace f4m_142b66390

// @f4 0x142b663d0
namespace f4m_142b663d0 {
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

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5928;

void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult()
{
    DAT_1436e5928 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5928);

    FUN_141c91ef0(&DAT_1436e5928);
}
}   // namespace f4m_142b663d0

// @f4 0x142b66410
namespace f4m_142b66410 {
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

// src: STRING "fPropModScaleWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5838;

void SettingDestructor_fPropModScaleWeapfReach()
{
    DAT_1436e5838 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5838);

    FUN_141c91ef0(&DAT_1436e5838);
}
}   // namespace f4m_142b66410

// @f4 0x142b66450
namespace f4m_142b66450 {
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

// src: STRING "fPropModScaleWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5808;

void SettingDestructor_fPropModScaleWeapfReloadSpeed()
{
    DAT_1436e5808 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5808);

    FUN_141c91ef0(&DAT_1436e5808);
}
}   // namespace f4m_142b66450

// @f4 0x142b66490
namespace f4m_142b66490 {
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
extern Setting DAT_1436e5958;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b66490()
{
    DAT_1436e5958.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5958);
    FUN_141c91ef0(&DAT_1436e5958);
}
}   // namespace f4m_142b66490

// @f4 0x142b664d0
namespace f4m_142b664d0 {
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

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e98;

void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds()
{
    DAT_1436e5e98 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e98);

    FUN_141c91ef0(&DAT_1436e5e98);
}
}   // namespace f4m_142b664d0

// @f4 0x142b66510
namespace f4m_142b66510 {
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

// src: STRING "fPropModScaleWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e61b0;

void SettingDestructor_fPropModScaleWeapfSoundLevelMult()
{
    DAT_1436e61b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e61b0);

    FUN_141c91ef0(&DAT_1436e61b0);
}
}   // namespace f4m_142b66510

// @f4 0x142b66550
namespace f4m_142b66550 {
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

// src: STRING "fPropModScaleWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e57d8;

void SettingDestructor_fPropModScaleWeapfSpeed()
{
    DAT_1436e57d8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e57d8);

    FUN_141c91ef0(&DAT_1436e57d8);
}
}   // namespace f4m_142b66550

// @f4 0x142b66590
namespace f4m_142b66590 {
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

// src: STRING "fPropModScaleWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5b08;

void SettingDestructor_fPropModScaleWeapfWeight()
{
    DAT_1436e5b08 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b08);

    FUN_141c91ef0(&DAT_1436e5b08);
}
}   // namespace f4m_142b66590

// @f4 0x142b665d0
namespace f4m_142b665d0 {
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

// src: STRING "fPropModScaleWeappAmmo" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e60a8;

void SettingDestructor_fPropModScaleWeappAmmo()
{
    DAT_1436e60a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e60a8);

    FUN_141c91ef0(&DAT_1436e60a8);
}
}   // namespace f4m_142b665d0

// @f4 0x142b66610
namespace f4m_142b66610 {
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

// src: STRING "fPropModScaleWeappAttackFailSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5f88;

void SettingDestructor_fPropModScaleWeappAttackFailSound()
{
    DAT_1436e5f88 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5f88);

    FUN_141c91ef0(&DAT_1436e5f88);
}
}   // namespace f4m_142b66610

// @f4 0x142b66650
namespace f4m_142b66650 {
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

// src: STRING "fPropModScaleWeappAttackLoop" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5f58;

void SettingDestructor_fPropModScaleWeappAttackLoop()
{
    DAT_1436e5f58 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5f58);

    FUN_141c91ef0(&DAT_1436e5f58);
}
}   // namespace f4m_142b66650

// @f4 0x142b66690
namespace f4m_142b66690 {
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

// src: STRING "fPropModScaleWeappAttackSound2D" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5f28;

void SettingDestructor_fPropModScaleWeappAttackSound2D()
{
    DAT_1436e5f28 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5f28);

    FUN_141c91ef0(&DAT_1436e5f28);
}
}   // namespace f4m_142b66690

// @f4 0x142b666d0
namespace f4m_142b666d0 {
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

// src: STRING "fPropModScaleWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5ef8;

void SettingDestructor_fPropModScaleWeappAttackSound()
{
    DAT_1436e5ef8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5ef8);

    FUN_141c91ef0(&DAT_1436e5ef8);
}
}   // namespace f4m_142b666d0

// @f4 0x142b66710
namespace f4m_142b66710 {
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

// src: STRING "fPropModScaleWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6138;

void SettingDestructor_fPropModScaleWeappEffect()
{
    DAT_1436e6138 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6138);

    FUN_141c91ef0(&DAT_1436e6138);
}
}   // namespace f4m_142b66710

// @f4 0x142b66750
namespace f4m_142b66750 {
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

// src: STRING "fPropModScaleWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6108;

void SettingDestructor_fPropModScaleWeappEquipSlot()
{
    DAT_1436e6108 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6108);

    FUN_141c91ef0(&DAT_1436e6108);
}
}   // namespace f4m_142b66750

// @f4 0x142b66790
namespace f4m_142b66790 {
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

// src: STRING "fPropModScaleWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5fe8;

void SettingDestructor_fPropModScaleWeappEquipSound()
{
    DAT_1436e5fe8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5fe8);

    FUN_141c91ef0(&DAT_1436e5fe8);
}
}   // namespace f4m_142b66790

// @f4 0x142b667d0
namespace f4m_142b667d0 {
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

// src: STRING "fPropModScaleWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6048;

void SettingDestructor_fPropModScaleWeappFastEquipSound()
{
    DAT_1436e6048 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6048);

    FUN_141c91ef0(&DAT_1436e6048);
}
}   // namespace f4m_142b667d0

// @f4 0x142b66810
namespace f4m_142b66810 {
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

// src: STRING "fPropModScaleWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5fb8;

void SettingDestructor_fPropModScaleWeappIdleSound()
{
    DAT_1436e5fb8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5fb8);

    FUN_141c91ef0(&DAT_1436e5fb8);
}
}   // namespace f4m_142b66810

// @f4 0x142b66850
namespace f4m_142b66850 {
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

// src: STRING "fPropModScaleWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6078;

void SettingDestructor_fPropModScaleWeappImpactDataSet()
{
    DAT_1436e6078 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6078);

    FUN_141c91ef0(&DAT_1436e6078);
}
}   // namespace f4m_142b66850

// @f4 0x142b66890
namespace f4m_142b66890 {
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
extern Setting DAT_1436e60d8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b66890()
{
    DAT_1436e60d8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e60d8);
    FUN_141c91ef0(&DAT_1436e60d8);
}
}   // namespace f4m_142b66890

// @f4 0x142b668d0
namespace f4m_142b668d0 {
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

// src: STRING "fPropModScaleWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6018;

void SettingDestructor_fPropModScaleWeappUnEquipSound()
{
    DAT_1436e6018 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6018);

    FUN_141c91ef0(&DAT_1436e6018);
}
}   // namespace f4m_142b668d0

// @f4 0x142b66910
namespace f4m_142b66910 {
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

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5bf8;

void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    DAT_1436e5bf8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5bf8);

    FUN_141c91ef0(&DAT_1436e5bf8);
}
}   // namespace f4m_142b66910

// @f4 0x142b66950
namespace f4m_142b66950 {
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

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d48;

void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    DAT_1436e5d48 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d48);

    FUN_141c91ef0(&DAT_1436e5d48);
}
}   // namespace f4m_142b66950

// @f4 0x142b66990
namespace f4m_142b66990 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void FUN_141c91ef0(Setting* setting);
void FUN_1400240b0();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* DAT_1458e1030;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

extern SettingT<GameSettingCollection> DAT_1436e5ad8;

// At-exit destructor of a game setting.
void FUN_142b66990()
{
    DAT_1436e5ad8.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b66990

// @f4 0x142b669d0
namespace f4m_142b669d0 {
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

// src: STRING "fPropModScaleWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a18;

void SettingDestructor_fPropModScaleWeapusAmmoCapacity()
{
    DAT_1436e5a18 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a18);

    FUN_141c91ef0(&DAT_1436e5a18);
}
}   // namespace f4m_142b669d0

// @f4 0x142b66a10
namespace f4m_142b66a10 {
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

// src: STRING "fPropModScaleWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5aa8;

void SettingDestructor_fPropModScaleWeapusAttackDamage()
{
    DAT_1436e5aa8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5aa8);

    FUN_141c91ef0(&DAT_1436e5aa8);
}
}   // namespace f4m_142b66a10

// @f4 0x142b66a50
namespace f4m_142b66a50 {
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

// src: STRING "fPropModScaleWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e59e8;

void SettingDestructor_fPropModScaleWeapusRank()
{
    DAT_1436e59e8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e59e8);

    FUN_141c91ef0(&DAT_1436e59e8);
}
}   // namespace f4m_142b66a50

// @f4 0x142b66b50
namespace f4m_142b66b50 {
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

// src: STRING "fStaggerDaggerAR" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6458;

void SettingDestructor_fStaggerDaggerAR()
{
    DAT_1436e6458 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6458);

    FUN_141c91ef0(&DAT_1436e6458);
}
}   // namespace f4m_142b66b50

// @f4 0x142b66b90
namespace f4m_142b66b90 {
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

// src: STRING "sPropModNameWeapEnchantment" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6180;

void SettingDestructor_sPropModNameWeapEnchantment()
{
    DAT_1436e6180 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6180);

    FUN_141c91ef0(&DAT_1436e6180);
}
}   // namespace f4m_142b66b90

// @f4 0x142b66bd0
namespace f4m_142b66bd0 {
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

// src: STRING "sPropModNameWeapcAccuracyBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e61c8;

void SettingDestructor_sPropModNameWeapcAccuracyBonus()
{
    DAT_1436e61c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e61c8);

    FUN_141c91ef0(&DAT_1436e61c8);
}
}   // namespace f4m_142b66bd0

// @f4 0x142b66c10
namespace f4m_142b66c10 {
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
extern Setting DAT_1436e5eb0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b66c10()
{
    DAT_1436e5eb0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5eb0);
    FUN_141c91ef0(&DAT_1436e5eb0);
}
}   // namespace f4m_142b66c10

// @f4 0x142b66c50
namespace f4m_142b66c50 {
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

// src: STRING "sPropModNameWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e59a0;

void SettingDestructor_sPropModNameWeapeHitBehavior()
{
    DAT_1436e59a0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e59a0);

    FUN_141c91ef0(&DAT_1436e59a0);
}
}   // namespace f4m_142b66c50

// @f4 0x142b66c90
namespace f4m_142b66c90 {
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

// src: STRING "sPropModNameWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6150;

void SettingDestructor_sPropModNameWeapeSoundLevel()
{
    DAT_1436e6150 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6150);

    FUN_141c91ef0(&DAT_1436e6150);
}
}   // namespace f4m_142b66c90

// @f4 0x142b66cd0
namespace f4m_142b66cd0 {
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

// src: STRING "sPropModNameWeapeStaggerValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e62b8;

void SettingDestructor_sPropModNameWeapeStaggerValue()
{
    DAT_1436e62b8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e62b8);

    FUN_141c91ef0(&DAT_1436e62b8);
}
}   // namespace f4m_142b66cd0

// @f4 0x142b66d10
namespace f4m_142b66d10 {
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

// src: STRING "sPropModNameWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a60;

void SettingDestructor_sPropModNameWeapeType()
{
    DAT_1436e5a60 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a60);

    FUN_141c91ef0(&DAT_1436e5a60);
}
}   // namespace f4m_142b66d10

// @f4 0x142b66d50
namespace f4m_142b66d50 {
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

// src: STRING "sPropModNameWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5df0;

void SettingDestructor_sPropModNameWeapfAimModelBaseStability()
{
    DAT_1436e5df0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5df0);

    FUN_141c91ef0(&DAT_1436e5df0);
}
}   // namespace f4m_142b66d50

// @f4 0x142b66d90
namespace f4m_142b66d90 {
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

// src: STRING "sPropModNameWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5bb0;

void SettingDestructor_sPropModNameWeapfAimModelConeDecreasePerSec()
{
    DAT_1436e5bb0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5bb0);

    FUN_141c91ef0(&DAT_1436e5bb0);
}
}   // namespace f4m_142b66d90

// @f4 0x142b66dd0
namespace f4m_142b66dd0 {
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

// src: STRING "sPropModNameWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5b80;

void SettingDestructor_sPropModNameWeapfAimModelConeIncreasePerShot()
{
    DAT_1436e5b80 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b80);

    FUN_141c91ef0(&DAT_1436e5b80);
}
}   // namespace f4m_142b66dd0

// @f4 0x142b66e10
namespace f4m_142b66e10 {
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

// src: STRING "sPropModNameWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5dc0;

void SettingDestructor_sPropModNameWeapfAimModelConeIronSightsMultiplier()
{
    DAT_1436e5dc0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5dc0);

    FUN_141c91ef0(&DAT_1436e5dc0);
}
}   // namespace f4m_142b66e10

// @f4 0x142b66e50
namespace f4m_142b66e50 {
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

// src: STRING "sPropModNameWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5c10;

void SettingDestructor_sPropModNameWeapfAimModelConeSneakMultiplier()
{
    DAT_1436e5c10 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5c10);

    FUN_141c91ef0(&DAT_1436e5c10);
}
}   // namespace f4m_142b66e50

// @f4 0x142b66e90
namespace f4m_142b66e90 {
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

// src: STRING "sPropModNameWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5b50;

void SettingDestructor_sPropModNameWeapfAimModelMaxConeDegrees()
{
    DAT_1436e5b50 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b50);

    FUN_141c91ef0(&DAT_1436e5b50);
}
}   // namespace f4m_142b66e90

// @f4 0x142b66ed0
namespace f4m_142b66ed0 {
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

// src: STRING "sPropModNameWeapfAimModelMinConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5b20;

void SettingDestructor_sPropModNameWeapfAimModelMinConeDegrees()
{
    DAT_1436e5b20 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b20);

    FUN_141c91ef0(&DAT_1436e5b20);
}
}   // namespace f4m_142b66ed0

// @f4 0x142b66f10
namespace f4m_142b66f10 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d60;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcDeg()
{
    DAT_1436e5d60 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d60);

    FUN_141c91ef0(&DAT_1436e5d60);
}
}   // namespace f4m_142b66f10

// @f4 0x142b66f50
namespace f4m_142b66f50 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d90;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcRotateDeg()
{
    DAT_1436e5d90 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d90);

    FUN_141c91ef0(&DAT_1436e5d90);
}
}   // namespace f4m_142b66f50

// @f4 0x142b66f90
namespace f4m_142b66f90 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5c70;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSightsMult()
{
    DAT_1436e5c70 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5c70);

    FUN_141c91ef0(&DAT_1436e5c70);
}
}   // namespace f4m_142b66f90

// @f4 0x142b66fd0
namespace f4m_142b66fd0 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5c40;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSpringForce()
{
    DAT_1436e5c40 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5c40);

    FUN_141c91ef0(&DAT_1436e5c40);
}
}   // namespace f4m_142b66fd0
