// src/f4staging/f4blk_142b60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142b67010
namespace f4m_142b67010 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d00;

void SettingDestructor_sPropModNameWeapfAimModelRecoilHipMult()
{
    DAT_1436e5d00 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d00);

    FUN_141c91ef0(&DAT_1436e5d00);
}
}   // namespace f4m_142b67010

// @f4 0x142b67050
namespace f4m_142b67050 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5ca0;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMaxDegPerShot()
{
    DAT_1436e5ca0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5ca0);

    FUN_141c91ef0(&DAT_1436e5ca0);
}
}   // namespace f4m_142b67050

// @f4 0x142b67090
namespace f4m_142b67090 {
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

// src: STRING "sPropModNameWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5cd0;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMinDegPerShot()
{
    DAT_1436e5cd0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5cd0);

    FUN_141c91ef0(&DAT_1436e5cd0);
}
}   // namespace f4m_142b67090

// @f4 0x142b670d0
namespace f4m_142b670d0 {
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

// src: STRING "sPropModNameWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6228;

void SettingDestructor_sPropModNameWeapfAttackActionPointCost()
{
    DAT_1436e6228 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6228);

    FUN_141c91ef0(&DAT_1436e6228);
}
}   // namespace f4m_142b670d0

// @f4 0x142b67110
namespace f4m_142b67110 {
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

// src: STRING "sPropModNameWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e58b0;

void SettingDestructor_sPropModNameWeapfAttackDelaySec()
{
    DAT_1436e58b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e58b0);

    FUN_141c91ef0(&DAT_1436e58b0);
}
}   // namespace f4m_142b67110

// @f4 0x142b67150
namespace f4m_142b67150 {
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

// src: STRING "sPropModNameWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e61f8;

void SettingDestructor_sPropModNameWeapfAttackSeconds()
{
    DAT_1436e61f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e61f8);

    FUN_141c91ef0(&DAT_1436e61f8);
}
}   // namespace f4m_142b67150

// @f4 0x142b67190
namespace f4m_142b67190 {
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

// src: STRING "sPropModNameWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e62e8;

void SettingDestructor_sPropModNameWeapfColorRemappingIndex()
{
    DAT_1436e62e8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e62e8);

    FUN_141c91ef0(&DAT_1436e62e8);
}
}   // namespace f4m_142b67190

// @f4 0x142b671d0
namespace f4m_142b671d0 {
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

// src: STRING "sPropModNameWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5970;

void SettingDestructor_sPropModNameWeapfCriticalChargeBonus()
{
    DAT_1436e5970 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5970);

    FUN_141c91ef0(&DAT_1436e5970);
}
}   // namespace f4m_142b671d0

// @f4 0x142b67210
namespace f4m_142b67210 {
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

// src: STRING "sPropModNameWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a30;

void SettingDestructor_sPropModNameWeapfCriticalDamageMult()
{
    DAT_1436e5a30 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a30);

    FUN_141c91ef0(&DAT_1436e5a30);
}
}   // namespace f4m_142b67210

// @f4 0x142b67250
namespace f4m_142b67250 {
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
extern Setting DAT_1436e58e0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b67250()
{
    DAT_1436e58e0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e58e0);
    FUN_141c91ef0(&DAT_1436e58e0);
}
}   // namespace f4m_142b67250

// @f4 0x142b67290
namespace f4m_142b67290 {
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

// src: STRING "sPropModNameWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e20;

void SettingDestructor_sPropModNameWeapfFOVMult()
{
    DAT_1436e5e20 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e20);

    FUN_141c91ef0(&DAT_1436e5e20);
}
}   // namespace f4m_142b67290

// @f4 0x142b672d0
namespace f4m_142b672d0 {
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

// src: STRING "sPropModNameWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e50;

void SettingDestructor_sPropModNameWeapfFireSeconds()
{
    DAT_1436e5e50 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e50);

    FUN_141c91ef0(&DAT_1436e5e50);
}
}   // namespace f4m_142b672d0

// @f4 0x142b67310
namespace f4m_142b67310 {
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

// src: STRING "sPropModNameWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6258;

void SettingDestructor_sPropModNameWeapfFullPowerSeconds()
{
    DAT_1436e6258 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6258);

    FUN_141c91ef0(&DAT_1436e6258);
}
}   // namespace f4m_142b67310

// @f4 0x142b67350
namespace f4m_142b67350 {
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

// src: STRING "sPropModNameWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5880;

void SettingDestructor_sPropModNameWeapfMaxRange()
{
    DAT_1436e5880 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5880);

    FUN_141c91ef0(&DAT_1436e5880);
}
}   // namespace f4m_142b67350

// @f4 0x142b67390
namespace f4m_142b67390 {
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

// src: STRING "sPropModNameWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6288;

void SettingDestructor_sPropModNameWeapfMinPowerPerShot()
{
    DAT_1436e6288 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6288);

    FUN_141c91ef0(&DAT_1436e6288);
}
}   // namespace f4m_142b67390

// @f4 0x142b673d0
namespace f4m_142b673d0 {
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

// src: STRING "sPropModNameWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5850;

void SettingDestructor_sPropModNameWeapfMinRange()
{
    DAT_1436e5850 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5850);

    FUN_141c91ef0(&DAT_1436e5850);
}
}   // namespace f4m_142b673d0

// @f4 0x142b67410
namespace f4m_142b67410 {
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

// src: STRING "sPropModNameWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5910;

void SettingDestructor_sPropModNameWeapfOutOfRangeDamageMult()
{
    DAT_1436e5910 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5910);

    FUN_141c91ef0(&DAT_1436e5910);
}
}   // namespace f4m_142b67410

// @f4 0x142b67450
namespace f4m_142b67450 {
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

// src: STRING "sPropModNameWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5820;

void SettingDestructor_sPropModNameWeapfReach()
{
    DAT_1436e5820 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5820);

    FUN_141c91ef0(&DAT_1436e5820);
}
}   // namespace f4m_142b67450

// @f4 0x142b67490
namespace f4m_142b67490 {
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

// src: STRING "sPropModNameWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e57f0;

void SettingDestructor_sPropModNameWeapfReloadSpeed()
{
    DAT_1436e57f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e57f0);

    FUN_141c91ef0(&DAT_1436e57f0);
}
}   // namespace f4m_142b67490

// @f4 0x142b674d0
namespace f4m_142b674d0 {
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

// src: STRING "sPropModNameWeapfSecondaryDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5940;

void SettingDestructor_sPropModNameWeapfSecondaryDamage()
{
    DAT_1436e5940 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5940);

    FUN_141c91ef0(&DAT_1436e5940);
}
}   // namespace f4m_142b674d0

// @f4 0x142b67510
namespace f4m_142b67510 {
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

// src: STRING "sPropModNameWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e80;

void SettingDestructor_sPropModNameWeapfSightedTransitionSeconds()
{
    DAT_1436e5e80 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e80);

    FUN_141c91ef0(&DAT_1436e5e80);
}
}   // namespace f4m_142b67510

// @f4 0x142b67550
namespace f4m_142b67550 {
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

// src: STRING "sPropModNameWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6198;

void SettingDestructor_sPropModNameWeapfSoundLevelMult()
{
    DAT_1436e6198 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6198);

    FUN_141c91ef0(&DAT_1436e6198);
}
}   // namespace f4m_142b67550

// @f4 0x142b67590
namespace f4m_142b67590 {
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

// src: STRING "sPropModNameWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e57c0;

void SettingDestructor_sPropModNameWeapfSpeed()
{
    DAT_1436e57c0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e57c0);

    FUN_141c91ef0(&DAT_1436e57c0);
}
}   // namespace f4m_142b67590

// @f4 0x142b675d0
namespace f4m_142b675d0 {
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

// src: STRING "sPropModNameWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5af0;

void SettingDestructor_sPropModNameWeapfWeight()
{
    DAT_1436e5af0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5af0);

    FUN_141c91ef0(&DAT_1436e5af0);
}
}   // namespace f4m_142b675d0

// @f4 0x142b67610
namespace f4m_142b67610 {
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
extern Setting DAT_1436e6090;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b67610()
{
    DAT_1436e6090.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6090);
    FUN_141c91ef0(&DAT_1436e6090);
}
}   // namespace f4m_142b67610

// @f4 0x142b67650
namespace f4m_142b67650 {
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
extern Setting DAT_1436e5f70;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b67650()
{
    DAT_1436e5f70.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5f70);
    FUN_141c91ef0(&DAT_1436e5f70);
}
}   // namespace f4m_142b67650

// @f4 0x142b67690
namespace f4m_142b67690 {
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
extern Setting DAT_1436e5f40;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b67690()
{
    DAT_1436e5f40.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5f40);
    FUN_141c91ef0(&DAT_1436e5f40);
}
}   // namespace f4m_142b67690

// @f4 0x142b676d0
namespace f4m_142b676d0 {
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
extern Setting DAT_1436e5f10;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b676d0()
{
    DAT_1436e5f10.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5f10);
    FUN_141c91ef0(&DAT_1436e5f10);
}
}   // namespace f4m_142b676d0

// @f4 0x142b67710
namespace f4m_142b67710 {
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

// src: STRING "sPropModNameWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5ee0;

void SettingDestructor_sPropModNameWeappAttackSound()
{
    DAT_1436e5ee0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5ee0);

    FUN_141c91ef0(&DAT_1436e5ee0);
}
}   // namespace f4m_142b67710

// @f4 0x142b67750
namespace f4m_142b67750 {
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

// src: STRING "sPropModNameWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6120;

void SettingDestructor_sPropModNameWeappEffect()
{
    DAT_1436e6120 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6120);

    FUN_141c91ef0(&DAT_1436e6120);
}
}   // namespace f4m_142b67750

// @f4 0x142b67790
namespace f4m_142b67790 {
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

// src: STRING "sPropModNameWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e60f0;

void SettingDestructor_sPropModNameWeappEquipSlot()
{
    DAT_1436e60f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e60f0);

    FUN_141c91ef0(&DAT_1436e60f0);
}
}   // namespace f4m_142b67790

// @f4 0x142b677d0
namespace f4m_142b677d0 {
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

// src: STRING "sPropModNameWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5fd0;

void SettingDestructor_sPropModNameWeappEquipSound()
{
    DAT_1436e5fd0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5fd0);

    FUN_141c91ef0(&DAT_1436e5fd0);
}
}   // namespace f4m_142b677d0

// @f4 0x142b67810
namespace f4m_142b67810 {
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

// src: STRING "sPropModNameWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6030;

void SettingDestructor_sPropModNameWeappFastEquipSound()
{
    DAT_1436e6030 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6030);

    FUN_141c91ef0(&DAT_1436e6030);
}
}   // namespace f4m_142b67810

// @f4 0x142b67850
namespace f4m_142b67850 {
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

// src: STRING "sPropModNameWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5fa0;

void SettingDestructor_sPropModNameWeappIdleSound()
{
    DAT_1436e5fa0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5fa0);

    FUN_141c91ef0(&DAT_1436e5fa0);
}
}   // namespace f4m_142b67850

// @f4 0x142b67890
namespace f4m_142b67890 {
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

// src: STRING "sPropModNameWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6060;

void SettingDestructor_sPropModNameWeappImpactDataSet()
{
    DAT_1436e6060 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6060);

    FUN_141c91ef0(&DAT_1436e6060);
}
}   // namespace f4m_142b67890

// @f4 0x142b678d0
namespace f4m_142b678d0 {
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

// src: STRING "sPropModNameWeappNPCAddAmmoList" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e60c0;

void SettingDestructor_sPropModNameWeappNPCAddAmmoList()
{
    DAT_1436e60c0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e60c0);

    FUN_141c91ef0(&DAT_1436e60c0);
}
}   // namespace f4m_142b678d0

// @f4 0x142b67910
namespace f4m_142b67910 {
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

// src: STRING "sPropModNameWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6000;

void SettingDestructor_sPropModNameWeappUnEquipSound()
{
    DAT_1436e6000 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6000);

    FUN_141c91ef0(&DAT_1436e6000);
}
}   // namespace f4m_142b67910

// @f4 0x142b67950
namespace f4m_142b67950 {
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

// src: STRING "sPropModNameWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5be0;

void SettingDestructor_sPropModNameWeapuAimModelConeDecreaseDelayMs()
{
    DAT_1436e5be0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5be0);

    FUN_141c91ef0(&DAT_1436e5be0);
}
}   // namespace f4m_142b67950

// @f4 0x142b67990
namespace f4m_142b67990 {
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

// src: STRING "sPropModNameWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d30;

void SettingDestructor_sPropModNameWeapuAimModelRecoilShotsForRunaway()
{
    DAT_1436e5d30 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d30);

    FUN_141c91ef0(&DAT_1436e5d30);
}
}   // namespace f4m_142b67990

// @f4 0x142b679d0
namespace f4m_142b679d0 {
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

// src: STRING "sPropModNameWeapuiValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5ac0;

void SettingDestructor_sPropModNameWeapuiValue()
{
    DAT_1436e5ac0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5ac0);

    FUN_141c91ef0(&DAT_1436e5ac0);
}
}   // namespace f4m_142b679d0

// @f4 0x142b67a10
namespace f4m_142b67a10 {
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

// src: STRING "sPropModNameWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a00;

void SettingDestructor_sPropModNameWeapusAmmoCapacity()
{
    DAT_1436e5a00 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a00);

    FUN_141c91ef0(&DAT_1436e5a00);
}
}   // namespace f4m_142b67a10

// @f4 0x142b67a50
namespace f4m_142b67a50 {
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

// src: STRING "sPropModNameWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a90;

void SettingDestructor_sPropModNameWeapusAttackDamage()
{
    DAT_1436e5a90 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a90);

    FUN_141c91ef0(&DAT_1436e5a90);
}
}   // namespace f4m_142b67a50

// @f4 0x142b67a90
namespace f4m_142b67a90 {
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

// src: STRING "sPropModNameWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e59d0;

void SettingDestructor_sPropModNameWeapusRank()
{
    DAT_1436e59d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e59d0);

    FUN_141c91ef0(&DAT_1436e59d0);
}
}   // namespace f4m_142b67a90

// @f4 0x142b67b00
namespace f4m_142b67b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3f18;
void FUN_141b41e60(void *object);

void FUN_142b67b00() { FUN_141b41e60(&DAT_1458e3f18); }
}   // namespace f4m_142b67b00

// @f4 0x142b67b10
namespace f4m_142b67b10 {
extern "C" void FUN_141b41e60(void* self);
extern "C" uint8_t DAT_1458e3e88;

extern "C" void FUN_142b67b10()
{
    uint8_t* p = &DAT_1458e3e88;
    int32_t count = 0xC;
    do {
        p -= 8;
        FUN_141b41e60(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142b67b10

// @f4 0x142b67b50
namespace f4m_142b67b50 {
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

// src: STRING "iSoulLevelValueCommon" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e7948;

void SettingDestructor_iSoulLevelValueCommon()
{
    DAT_1436e7948 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e7948);

    FUN_141c91ef0(&DAT_1436e7948);
}
}   // namespace f4m_142b67b50

// @f4 0x142b67b90
namespace f4m_142b67b90 {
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

// src: STRING "iSoulLevelValueGrand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e79a8;

void SettingDestructor_iSoulLevelValueGrand()
{
    DAT_1436e79a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e79a8);

    FUN_141c91ef0(&DAT_1436e79a8);
}
}   // namespace f4m_142b67b90

// @f4 0x142b67bd0
namespace f4m_142b67bd0 {
struct GameSetting
{
    const void* dispatch;
};

struct GameSettingCollection;

struct CollectionDispatch
{
    void (*destroy)(GameSettingCollection* collection, uint32_t flags);
    void (*add)(GameSettingCollection* collection, GameSetting* setting);
    void (*remove)(GameSettingCollection* collection, GameSetting* setting);
};

struct GameSettingCollection
{
    const CollectionDispatch* dispatch;
};

extern const void* DAT_142c4a918[];
extern GameSetting DAT_1436e7978;
extern GameSettingCollection* DAT_1458e1030;

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142b67bd0()
{
    DAT_1436e7978.dispatch = DAT_142c4a918;
    FUN_1400240b0();
    GameSettingCollection* collection = DAT_1458e1030;
    collection->dispatch->remove(collection, &DAT_1436e7978);
    return FUN_141c91ef0(&DAT_1436e7978);
}
}   // namespace f4m_142b67bd0

// @f4 0x142b67c10
namespace f4m_142b67c10 {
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

// src: STRING "iSoulLevelValueLesser" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e7918;

void SettingDestructor_iSoulLevelValueLesser()
{
    DAT_1436e7918 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e7918);

    FUN_141c91ef0(&DAT_1436e7918);
}
}   // namespace f4m_142b67c10

// @f4 0x142b67c50
namespace f4m_142b67c50 {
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
extern Setting DAT_1436e78e8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b67c50()
{
    DAT_1436e78e8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e78e8);
    FUN_141c91ef0(&DAT_1436e78e8);
}
}   // namespace f4m_142b67c50

// @f4 0x142b67c90
namespace f4m_142b67c90 {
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

// src: STRING "sSoulLevelNameCommon" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e7930;

void SettingDestructor_sSoulLevelNameCommon()
{
    DAT_1436e7930 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e7930);

    FUN_141c91ef0(&DAT_1436e7930);
}
}   // namespace f4m_142b67c90

// @f4 0x142b67cd0
namespace f4m_142b67cd0 {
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

// src: STRING "sSoulLevelNameGrand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e7990;

void SettingDestructor_sSoulLevelNameGrand()
{
    DAT_1436e7990 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e7990);

    FUN_141c91ef0(&DAT_1436e7990);
}
}   // namespace f4m_142b67cd0

// @f4 0x142b67d10
namespace f4m_142b67d10 {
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

// src: STRING "sSoulLevelNameGreater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e7960;

void SettingDestructor_sSoulLevelNameGreater()
{
    DAT_1436e7960 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e7960);

    FUN_141c91ef0(&DAT_1436e7960);
}
}   // namespace f4m_142b67d10

// @f4 0x142b67d50
namespace f4m_142b67d50 {
class GameSettingCollection;

// Private stand-ins (Q5 debt until shared headers land).
template <class Owner>
class SettingT {
public:
    virtual ~SettingT();
    virtual void set(const Owner* setting);
};

class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void remove(const void* setting);
    virtual void add(const void* setting);
};

extern SettingT<GameSettingCollection> DAT_1436e7900;   // the setting object storage
extern GameSettingCollection* DAT_1458e1030;            // owning collection

void FUN_1400240b0();
void FUN_141c91ef0(void* setting);

// Builds the setting in place, runs the pre-add hook, registers it with the
// game's settings collection, then hands it to the shared disposer.
void FUN_142b67d50()
{
    new (&DAT_1436e7900) SettingT<GameSettingCollection>();

    FUN_1400240b0();

    DAT_1458e1030->add(&DAT_1436e7900);

    FUN_141c91ef0(&DAT_1436e7900);
}
}   // namespace f4m_142b67d50

// @f4 0x142b67d90
namespace f4m_142b67d90 {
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

// src: STRING "sSoulLevelNamePetty" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e78d0;

void SettingDestructor_sSoulLevelNamePetty()
{
    DAT_1436e78d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e78d0);

    FUN_141c91ef0(&DAT_1436e78d0);
}
}   // namespace f4m_142b67d90

// @f4 0x142b67e70
namespace f4m_142b67e70 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bWarnFinishedCombinationNoCell:General".
extern SettingT<INISettingCollection> DAT_1436e7a90;

// Exit-time destructor of the INI setting "bWarnFinishedCombinationNoCell:General".  src: STRING "bWarnFinishedCombinationNoCell:General" (the setting's key)
void DestroyINISetting_bWarnFinishedCombinationNoCell_General()
{
    DAT_1436e7a90.~SettingT();
}
}   // namespace f4m_142b67e70

// @f4 0x142b67eb0
namespace f4m_142b67eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3f48;
void FUN_1403659e0(void *object);

void FUN_142b67eb0() { FUN_1403659e0(&DAT_1458e3f48); }
}   // namespace f4m_142b67eb0

// @f4 0x142b67ec0
namespace f4m_142b67ec0 {
struct Object_142b67ec0
{
    virtual ~Object_142b67ec0();
    volatile long refs;
};
extern Object_142b67ec0* DAT_1458e3f38;

void FUN_142b67ec0()
{
    Object_142b67ec0* object = DAT_1458e3f38;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace f4m_142b67ec0

// @f4 0x142b67ee0
namespace f4m_142b67ee0 {
// FUN_142b67ee0: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void FUN_142b67ee0()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142b67ee0

// @f4 0x142b67f40
namespace f4m_142b67f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b67f40()
{
}
}   // namespace f4m_142b67f40

// @f4 0x142b67f50
namespace f4m_142b67f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b67f50()
{
}
}   // namespace f4m_142b67f50

// @f4 0x142b67f60
namespace f4m_142b67f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b67f60()
{
}
}   // namespace f4m_142b67f60

// @f4 0x142b67f70
namespace f4m_142b67f70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b67f70()
{
}
}   // namespace f4m_142b67f70

// @f4 0x142b67f80
namespace f4m_142b67f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b67f80()
{
}
}   // namespace f4m_142b67f80
