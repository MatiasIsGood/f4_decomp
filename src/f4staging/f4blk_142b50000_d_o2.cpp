// src/f4staging/f4blk_142b50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b5d020
namespace f4m_142b5d020 {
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

// src: STRING "sMiscStatMMQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db3f8;

void SettingDestructor_sMiscStatMMQuestsCompleted()
{
    DAT_1436db3f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db3f8);

    FUN_141c91ef0(&DAT_1436db3f8);
}
}   // namespace f4m_142b5d020

// @f4 0x142b5d060
namespace f4m_142b5d060 {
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

// src: STRING "sMiscStatMainQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db398;

void SettingDestructor_sMiscStatMainQuestsCompleted()
{
    DAT_1436db398 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db398);

    FUN_141c91ef0(&DAT_1436db398);
}
}   // namespace f4m_142b5d060

// @f4 0x142b5d0a0
namespace f4m_142b5d0a0 {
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

// src: STRING "sMiscStatMinesDisarmed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db1d0;

void SettingDestructor_sMiscStatMinesDisarmed()
{
    DAT_1436db1d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db1d0);

    FUN_141c91ef0(&DAT_1436db1d0);
}
}   // namespace f4m_142b5d0a0

// @f4 0x142b5d0e0
namespace f4m_142b5d0e0 {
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

// src: STRING "sMiscStatMinigameAtomicCommand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db818;

void SettingDestructor_sMiscStatMinigameAtomicCommand()
{
    DAT_1436db818 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db818);

    FUN_141c91ef0(&DAT_1436db818);
}
}   // namespace f4m_142b5d0e0

// @f4 0x142b5d120
namespace f4m_142b5d120 {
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

// src: STRING "sMiscStatMinigameAutomatron" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db890;

void SettingDestructor_sMiscStatMinigameAutomatron()
{
    DAT_1436db890 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db890);

    FUN_141c91ef0(&DAT_1436db890);
}
}   // namespace f4m_142b5d120

// @f4 0x142b5d160
namespace f4m_142b5d160 {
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

// src: STRING "sMiscStatMinigameGrognak" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db878;

void SettingDestructor_sMiscStatMinigameGrognak()
{
    DAT_1436db878 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db878);

    FUN_141c91ef0(&DAT_1436db878);
}
}   // namespace f4m_142b5d160

// @f4 0x142b5d1a0
namespace f4m_142b5d1a0 {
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

// src: STRING "sMiscStatMinigameJangles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db860;

void SettingDestructor_sMiscStatMinigameJangles()
{
    DAT_1436db860 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db860);

    FUN_141c91ef0(&DAT_1436db860);
}
}   // namespace f4m_142b5d1a0

// @f4 0x142b5d1e0
namespace f4m_142b5d1e0 {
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

// src: STRING "sMiscStatMinigamePipfall" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db848;

void SettingDestructor_sMiscStatMinigamePipfall()
{
    DAT_1436db848 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db848);

    FUN_141c91ef0(&DAT_1436db848);
}
}   // namespace f4m_142b5d1e0

// @f4 0x142b5d220
namespace f4m_142b5d220 {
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

// src: STRING "sMiscStatMinigameRedMenace" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db800;

void SettingDestructor_sMiscStatMinigameRedMenace()
{
    DAT_1436db800 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db800);

    FUN_141c91ef0(&DAT_1436db800);
}
}   // namespace f4m_142b5d220

// @f4 0x142b5d260
namespace f4m_142b5d260 {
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

// src: STRING "sMiscStatMinigameZetaInvaders" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db830;

void SettingDestructor_sMiscStatMinigameZetaInvaders()
{
    DAT_1436db830 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db830);

    FUN_141c91ef0(&DAT_1436db830);
}
}   // namespace f4m_142b5d260

// @f4 0x142b5d2a0
namespace f4m_142b5d2a0 {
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

// src: STRING "sMiscStatMiscObjectivesCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db380;

void SettingDestructor_sMiscStatMiscObjectivesCompleted()
{
    DAT_1436db380 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db380);

    FUN_141c91ef0(&DAT_1436db380);
}
}   // namespace f4m_142b5d2a0

// @f4 0x142b5d2e0
namespace f4m_142b5d2e0 {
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

// src: STRING "sMiscStatMoneyShots" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db578;

void SettingDestructor_sMiscStatMoneyShots()
{
    DAT_1436db578 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db578);

    FUN_141c91ef0(&DAT_1436db578);
}
}   // namespace f4m_142b5d2e0

// @f4 0x142b5d320
namespace f4m_142b5d320 {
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

// src: STRING "sMiscStatMostCapsCarried" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db0c8;

void SettingDestructor_sMiscStatMostCapsCarried()
{
    DAT_1436db0c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db0c8);

    FUN_141c91ef0(&DAT_1436db0c8);
}
}   // namespace f4m_142b5d320

// @f4 0x142b5d360
namespace f4m_142b5d360 {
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

// src: STRING "sMiscStatMurders" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db728;

void SettingDestructor_sMiscStatMurders()
{
    DAT_1436db728 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db728);

    FUN_141c91ef0(&DAT_1436db728);
}
}   // namespace f4m_142b5d360

// @f4 0x142b5d3a0
namespace f4m_142b5d3a0 {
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

// src: STRING "sMiscStatMysteriousStrangerVisits" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db290;

void SettingDestructor_sMiscStatMysteriousStrangerVisits()
{
    DAT_1436db290 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db290);

    FUN_141c91ef0(&DAT_1436db290);
}
}   // namespace f4m_142b5d3a0

// @f4 0x142b5d3e0
namespace f4m_142b5d3e0 {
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

// src: STRING "sMiscStatObjectsBuilt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db680;

void SettingDestructor_sMiscStatObjectsBuilt()
{
    DAT_1436db680 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db680);

    FUN_141c91ef0(&DAT_1436db680);
}
}   // namespace f4m_142b5d3e0

// @f4 0x142b5d420
namespace f4m_142b5d420 {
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

// src: STRING "sMiscStatPantsExploded" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db1e8;

void SettingDestructor_sMiscStatPantsExploded()
{
    DAT_1436db1e8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db1e8);

    FUN_141c91ef0(&DAT_1436db1e8);
}
}   // namespace f4m_142b5d420

// @f4 0x142b5d460
namespace f4m_142b5d460 {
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

// src: STRING "sMiscStatParalyzingPunches" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db260;

void SettingDestructor_sMiscStatParalyzingPunches()
{
    DAT_1436db260 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db260);

    FUN_141c91ef0(&DAT_1436db260);
}
}   // namespace f4m_142b5d460

// @f4 0x142b5d4a0
namespace f4m_142b5d4a0 {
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

// src: STRING "sMiscStatPeople" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db770;

void SettingDestructor_sMiscStatPeople()
{
    DAT_1436db770 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db770);

    FUN_141c91ef0(&DAT_1436db770);
}
}   // namespace f4m_142b5d4a0

// @f4 0x142b5d4e0
namespace f4m_142b5d4e0 {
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

// src: STRING "sMiscStatPeopleKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db440;

void SettingDestructor_sMiscStatPeopleKilled()
{
    DAT_1436db440 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db440);

    FUN_141c91ef0(&DAT_1436db440);
}
}   // namespace f4m_142b5d4e0

// @f4 0x142b5d520
namespace f4m_142b5d520 {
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

// src: STRING "sMiscStatPlantsHarvested" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db608;

void SettingDestructor_sMiscStatPlantsHarvested()
{
    DAT_1436db608 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db608);

    FUN_141c91ef0(&DAT_1436db608);
}
}   // namespace f4m_142b5d520

// @f4 0x142b5d560
namespace f4m_142b5d560 {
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

// src: STRING "sMiscStatPocketsPicked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db6c8;

void SettingDestructor_sMiscStatPocketsPicked()
{
    DAT_1436db6c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db6c8);

    FUN_141c91ef0(&DAT_1436db6c8);
}
}   // namespace f4m_142b5d560

// @f4 0x142b5d5a0
namespace f4m_142b5d5a0 {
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

// src: STRING "sMiscStatPower" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db7a0;

void SettingDestructor_sMiscStatPower()
{
    DAT_1436db7a0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db7a0);

    FUN_141c91ef0(&DAT_1436db7a0);
}
}   // namespace f4m_142b5d5a0

// @f4 0x142b5d5e0
namespace f4m_142b5d5e0 {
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

// src: STRING "sMiscStatQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db368;

void SettingDestructor_sMiscStatQuestsCompleted()
{
    DAT_1436db368 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db368);

    FUN_141c91ef0(&DAT_1436db368);
}
}   // namespace f4m_142b5d5e0

// @f4 0x142b5d620
namespace f4m_142b5d620 {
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

// src: STRING "sMiscStatRRQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db410;

void SettingDestructor_sMiscStatRRQuestsCompleted()
{
    DAT_1436db410 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db410);

    FUN_141c91ef0(&DAT_1436db410);
}
}   // namespace f4m_142b5d620

// @f4 0x142b5d660
namespace f4m_142b5d660 {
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

// src: STRING "sMiscStatRadAwayTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db170;

void SettingDestructor_sMiscStatRadAwayTaken()
{
    DAT_1436db170 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db170);

    FUN_141c91ef0(&DAT_1436db170);
}
}   // namespace f4m_142b5d660

// @f4 0x142b5d6a0
namespace f4m_142b5d6a0 {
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

// src: STRING "sMiscStatRadXTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db158;

void SettingDestructor_sMiscStatRadXTaken()
{
    DAT_1436db158 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db158);

    FUN_141c91ef0(&DAT_1436db158);
}
}   // namespace f4m_142b5d6a0

// @f4 0x142b5d6e0
namespace f4m_142b5d6e0 {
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

// src: STRING "sMiscStatRicochets" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db5c0;

void SettingDestructor_sMiscStatRicochets()
{
    DAT_1436db5c0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db5c0);

    FUN_141c91ef0(&DAT_1436db5c0);
}
}   // namespace f4m_142b5d6e0

// @f4 0x142b5d720
namespace f4m_142b5d720 {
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

// src: STRING "sMiscStatRobotsDisabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db278;

void SettingDestructor_sMiscStatRobotsDisabled()
{
    DAT_1436db278 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db278);

    FUN_141c91ef0(&DAT_1436db278);
}
}   // namespace f4m_142b5d720

// @f4 0x142b5d760
namespace f4m_142b5d760 {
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
extern Setting DAT_1436db488;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5d760()
{
    DAT_1436db488.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db488);
    FUN_141c91ef0(&DAT_1436db488);
}
}   // namespace f4m_142b5d760

// @f4 0x142b5d7a0
namespace f4m_142b5d7a0 {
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

// src: STRING "sMiscStatSandmanKills" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db248;

void SettingDestructor_sMiscStatSandmanKills()
{
    DAT_1436db248 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db248);

    FUN_141c91ef0(&DAT_1436db248);
}
}   // namespace f4m_142b5d7a0

// @f4 0x142b5d7e0
namespace f4m_142b5d7e0 {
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

// src: STRING "sMiscStatSideQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db3b0;

void SettingDestructor_sMiscStatSideQuestsCompleted()
{
    DAT_1436db3b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db3b0);

    FUN_141c91ef0(&DAT_1436db3b0);
}
}   // namespace f4m_142b5d7e0

// @f4 0x142b5d820
namespace f4m_142b5d820 {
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

// src: STRING "sMiscStatSkillBooksRead" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db110;

void SettingDestructor_sMiscStatSkillBooksRead()
{
    DAT_1436db110 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db110);

    FUN_141c91ef0(&DAT_1436db110);
}
}   // namespace f4m_142b5d820

// @f4 0x142b5d860
namespace f4m_142b5d860 {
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

// src: STRING "sMiscStatSneakAttacks" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db500;

void SettingDestructor_sMiscStatSneakAttacks()
{
    DAT_1436db500 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db500);

    FUN_141c91ef0(&DAT_1436db500);
}
}   // namespace f4m_142b5d860

// @f4 0x142b5d8a0
namespace f4m_142b5d8a0 {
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

// src: STRING "sMiscStatSpeechSuccesses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db218;

void SettingDestructor_sMiscStatSpeechSuccesses()
{
    DAT_1436db218 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db218);

    FUN_141c91ef0(&DAT_1436db218);
}
}   // namespace f4m_142b5d8a0

// @f4 0x142b5d8e0
namespace f4m_142b5d8e0 {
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

// src: STRING "sMiscStatStimpaksTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db140;

void SettingDestructor_sMiscStatStimpaksTaken()
{
    DAT_1436db140 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db140);

    FUN_141c91ef0(&DAT_1436db140);
}
}   // namespace f4m_142b5d8e0

// @f4 0x142b5d920
namespace f4m_142b5d920 {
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

// src: STRING "sMiscStatSuppyLinesCreated" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db698;

void SettingDestructor_sMiscStatSuppyLinesCreated()
{
    DAT_1436db698 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db698);

    FUN_141c91ef0(&DAT_1436db698);
}
}   // namespace f4m_142b5d920

// @f4 0x142b5d960
namespace f4m_142b5d960 {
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

// src: STRING "sMiscStatSurvivalLevelUps" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db338;

void SettingDestructor_sMiscStatSurvivalLevelUps()
{
    DAT_1436db338 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db338);

    FUN_141c91ef0(&DAT_1436db338);
}
}   // namespace f4m_142b5d960

// @f4 0x142b5d9a0
namespace f4m_142b5d9a0 {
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

// src: STRING "sMiscStatSynthsKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db4a0;

void SettingDestructor_sMiscStatSynthsKilled()
{
    DAT_1436db4a0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db4a0);

    FUN_141c91ef0(&DAT_1436db4a0);
}
}   // namespace f4m_142b5d9a0

// @f4 0x142b5d9e0
namespace f4m_142b5d9e0 {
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

// src: STRING "sMiscStatTimesAddicted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db1b8;

void SettingDestructor_sMiscStatTimesAddicted()
{
    DAT_1436db1b8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db1b8);

    FUN_141c91ef0(&DAT_1436db1b8);
}
}   // namespace f4m_142b5d9e0

// @f4 0x142b5da20
namespace f4m_142b5da20 {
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

// src: STRING "sMiscStatTrespasses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db740;

void SettingDestructor_sMiscStatTrespasses()
{
    DAT_1436db740 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db740);

    FUN_141c91ef0(&DAT_1436db740);
}
}   // namespace f4m_142b5da20

// @f4 0x142b5da60
namespace f4m_142b5da60 {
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

// src: STRING "sMiscStatTurretsKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db4b8;

void SettingDestructor_sMiscStatTurretsKilled()
{
    DAT_1436db4b8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db4b8);

    FUN_141c91ef0(&DAT_1436db4b8);
}
}   // namespace f4m_142b5da60

// @f4 0x142b5daa0
namespace f4m_142b5daa0 {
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

// src: STRING "sMiscStatWastelandWhispers" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db2d8;

void SettingDestructor_sMiscStatWastelandWhispers()
{
    DAT_1436db2d8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db2d8);

    FUN_141c91ef0(&DAT_1436db2d8);
}
}   // namespace f4m_142b5daa0

// @f4 0x142b5dae0
namespace f4m_142b5dae0 {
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

// src: STRING "sMiscStatWater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db7d0;

void SettingDestructor_sMiscStatWater()
{
    DAT_1436db7d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db7d0);

    FUN_141c91ef0(&DAT_1436db7d0);
}
}   // namespace f4m_142b5dae0

// @f4 0x142b5db20
namespace f4m_142b5db20 {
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

// src: STRING "sMiscStatWeaponsDisarmed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db530;

void SettingDestructor_sMiscStatWeaponsDisarmed()
{
    DAT_1436db530 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db530);

    FUN_141c91ef0(&DAT_1436db530);
}
}   // namespace f4m_142b5db20

// @f4 0x142b5db60
namespace f4m_142b5db60 {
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
extern Setting DAT_1436db5d8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b5db60()
{
    DAT_1436db5d8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db5d8);
    FUN_141c91ef0(&DAT_1436db5d8);
}
}   // namespace f4m_142b5db60

// @f4 0x142b5dba0
namespace f4m_142b5dba0 {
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

// src: STRING "sMiscStatWorkshopsUnlocked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db650;

void SettingDestructor_sMiscStatWorkshopsUnlocked()
{
    DAT_1436db650 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db650);

    FUN_141c91ef0(&DAT_1436db650);
}
}   // namespace f4m_142b5dba0

// @f4 0x142b5dbe0
namespace f4m_142b5dbe0 {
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

// src: STRING "sPlayedFutureRetroHolotape" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436db8a8;

void SettingDestructor_sPlayedFutureRetroHolotape()
{
    DAT_1436db8a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436db8a8);

    FUN_141c91ef0(&DAT_1436db8a8);
}
}   // namespace f4m_142b5dbe0

// @f4 0x142b5dc20
namespace f4m_142b5dc20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df250;
void FUN_141b41e60(void *object);

void FUN_142b5dc20() { FUN_141b41e60(&DAT_1458df250); }
}   // namespace f4m_142b5dc20

// @f4 0x142b5dc30
namespace f4m_142b5dc30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df2d8;
void FUN_141b41e60(void *object);

void FUN_142b5dc30() { FUN_141b41e60(&DAT_1458df2d8); }
}   // namespace f4m_142b5dc30

// @f4 0x142b5dc40
namespace f4m_142b5dc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df370;
void FUN_141b41e60(void *object);

void FUN_142b5dc40() { FUN_141b41e60(&DAT_1458df370); }
}   // namespace f4m_142b5dc40

// @f4 0x142b5dc50
namespace f4m_142b5dc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df3e8;
void FUN_141b41e60(void *object);

void FUN_142b5dc50() { FUN_141b41e60(&DAT_1458df3e8); }
}   // namespace f4m_142b5dc50

// @f4 0x142b5dc60
namespace f4m_142b5dc60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df320;
void FUN_141b41e60(void *object);

void FUN_142b5dc60() { FUN_141b41e60(&DAT_1458df320); }
}   // namespace f4m_142b5dc60

// @f4 0x142b5dc70
namespace f4m_142b5dc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df2a8;
void FUN_141b41e60(void *object);

void FUN_142b5dc70() { FUN_141b41e60(&DAT_1458df2a8); }
}   // namespace f4m_142b5dc70

// @f4 0x142b5dc80
namespace f4m_142b5dc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df220;
void FUN_141b41e60(void *object);

void FUN_142b5dc80() { FUN_141b41e60(&DAT_1458df220); }
}   // namespace f4m_142b5dc80

// @f4 0x142b5dc90
namespace f4m_142b5dc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df270;
void FUN_141b41e60(void *object);

void FUN_142b5dc90() { FUN_141b41e60(&DAT_1458df270); }
}   // namespace f4m_142b5dc90

// @f4 0x142b5dca0
namespace f4m_142b5dca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df420;
void FUN_141b41e60(void *object);

void FUN_142b5dca0() { FUN_141b41e60(&DAT_1458df420); }
}   // namespace f4m_142b5dca0

// @f4 0x142b5dcb0
namespace f4m_142b5dcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df1a0;
void FUN_141b41e60(void *object);

void FUN_142b5dcb0() { FUN_141b41e60(&DAT_1458df1a0); }
}   // namespace f4m_142b5dcb0

// @f4 0x142b5dcc0
namespace f4m_142b5dcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df380;
void FUN_141b41e60(void *object);

void FUN_142b5dcc0() { FUN_141b41e60(&DAT_1458df380); }
}   // namespace f4m_142b5dcc0

// @f4 0x142b5dcd0
namespace f4m_142b5dcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df1e8;
void FUN_141b41e60(void *object);

void FUN_142b5dcd0() { FUN_141b41e60(&DAT_1458df1e8); }
}   // namespace f4m_142b5dcd0

// @f4 0x142b5dce0
namespace f4m_142b5dce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df1b8;
void FUN_141b41e60(void *object);

void FUN_142b5dce0() { FUN_141b41e60(&DAT_1458df1b8); }
}   // namespace f4m_142b5dce0

// @f4 0x142b5dcf0
namespace f4m_142b5dcf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df498;
void FUN_141b427e0(void *object);

void FUN_142b5dcf0() { FUN_141b427e0(&DAT_1458df498); }
}   // namespace f4m_142b5dcf0

// @f4 0x142b5dd00
namespace f4m_142b5dd00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df3d8;
void FUN_141b41e60(void *object);

void FUN_142b5dd00() { FUN_141b41e60(&DAT_1458df3d8); }
}   // namespace f4m_142b5dd00

// @f4 0x142b5dd10
namespace f4m_142b5dd10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df268;
void FUN_141b41e60(void *object);

void FUN_142b5dd10() { FUN_141b41e60(&DAT_1458df268); }
}   // namespace f4m_142b5dd10

// @f4 0x142b5dd20
namespace f4m_142b5dd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df210;
void FUN_141b41e60(void *object);

void FUN_142b5dd20() { FUN_141b41e60(&DAT_1458df210); }
}   // namespace f4m_142b5dd20

// @f4 0x142b5dd30
namespace f4m_142b5dd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df4a0;
void FUN_141b427e0(void *object);

void FUN_142b5dd30() { FUN_141b427e0(&DAT_1458df4a0); }
}   // namespace f4m_142b5dd30

// @f4 0x142b5dd40
namespace f4m_142b5dd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df2e0;
void FUN_141b41e60(void *object);

void FUN_142b5dd40() { FUN_141b41e60(&DAT_1458df2e0); }
}   // namespace f4m_142b5dd40

// @f4 0x142b5dd50
namespace f4m_142b5dd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df2e8;
void FUN_141b41e60(void *object);

void FUN_142b5dd50() { FUN_141b41e60(&DAT_1458df2e8); }
}   // namespace f4m_142b5dd50

// @f4 0x142b5dd60
namespace f4m_142b5dd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df360;
void FUN_141b41e60(void *object);

void FUN_142b5dd60() { FUN_141b41e60(&DAT_1458df360); }
}   // namespace f4m_142b5dd60

// @f4 0x142b5dd70
namespace f4m_142b5dd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df4a8;
void FUN_141b427e0(void *object);

void FUN_142b5dd70() { FUN_141b427e0(&DAT_1458df4a8); }
}   // namespace f4m_142b5dd70

// @f4 0x142b5dd80
namespace f4m_142b5dd80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df310;
void FUN_141b41e60(void *object);

void FUN_142b5dd80() { FUN_141b41e60(&DAT_1458df310); }
}   // namespace f4m_142b5dd80

// @f4 0x142b5dd90
namespace f4m_142b5dd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df2c8;
void FUN_141b41e60(void *object);

void FUN_142b5dd90() { FUN_141b41e60(&DAT_1458df2c8); }
}   // namespace f4m_142b5dd90

// @f4 0x142b5dda0
namespace f4m_142b5dda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df188;
void FUN_141b41e60(void *object);

void FUN_142b5dda0() { FUN_141b41e60(&DAT_1458df188); }
}   // namespace f4m_142b5dda0

// @f4 0x142b5ddb0
namespace f4m_142b5ddb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df280;
void FUN_141b41e60(void *object);

void FUN_142b5ddb0() { FUN_141b41e60(&DAT_1458df280); }
}   // namespace f4m_142b5ddb0

// @f4 0x142b5ddc0
namespace f4m_142b5ddc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df180;
void FUN_141b41e60(void *object);

void FUN_142b5ddc0() { FUN_141b41e60(&DAT_1458df180); }
}   // namespace f4m_142b5ddc0

// @f4 0x142b5ddd0
namespace f4m_142b5ddd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df400;
void FUN_141b41e60(void *object);

void FUN_142b5ddd0() { FUN_141b41e60(&DAT_1458df400); }
}   // namespace f4m_142b5ddd0

// @f4 0x142b5dde0
namespace f4m_142b5dde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df338;
void FUN_141b41e60(void *object);

void FUN_142b5dde0() { FUN_141b41e60(&DAT_1458df338); }
}   // namespace f4m_142b5dde0

// @f4 0x142b5ddf0
namespace f4m_142b5ddf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df430;
void FUN_141b41e60(void *object);

void FUN_142b5ddf0() { FUN_141b41e60(&DAT_1458df430); }
}   // namespace f4m_142b5ddf0

// @f4 0x142b5de00
namespace f4m_142b5de00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df388;
void FUN_141b41e60(void *object);

void FUN_142b5de00() { FUN_141b41e60(&DAT_1458df388); }
}   // namespace f4m_142b5de00

// @f4 0x142b5de10
namespace f4m_142b5de10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df1c8;
void FUN_141b41e60(void *object);

void FUN_142b5de10() { FUN_141b41e60(&DAT_1458df1c8); }
}   // namespace f4m_142b5de10

// @f4 0x142b5de20
namespace f4m_142b5de20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df350;
void FUN_141b41e60(void *object);

void FUN_142b5de20() { FUN_141b41e60(&DAT_1458df350); }
}   // namespace f4m_142b5de20

// @f4 0x142b5de30
namespace f4m_142b5de30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df1f0;
void FUN_141b41e60(void *object);

void FUN_142b5de30() { FUN_141b41e60(&DAT_1458df1f0); }
}   // namespace f4m_142b5de30

// @f4 0x142b5de40
namespace f4m_142b5de40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df408;
void FUN_141b41e60(void *object);

void FUN_142b5de40() { FUN_141b41e60(&DAT_1458df408); }
}   // namespace f4m_142b5de40

// @f4 0x142b5de50
namespace f4m_142b5de50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df488;
void FUN_141b427e0(void *object);

void FUN_142b5de50() { FUN_141b427e0(&DAT_1458df488); }
}   // namespace f4m_142b5de50

// @f4 0x142b5de60
namespace f4m_142b5de60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df330;
void FUN_141b41e60(void *object);

void FUN_142b5de60() { FUN_141b41e60(&DAT_1458df330); }
}   // namespace f4m_142b5de60

// @f4 0x142b5de70
namespace f4m_142b5de70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df348;
void FUN_141b41e60(void *object);

void FUN_142b5de70() { FUN_141b41e60(&DAT_1458df348); }
}   // namespace f4m_142b5de70

// @f4 0x142b5de80
namespace f4m_142b5de80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df440;
void FUN_141b41e60(void *object);

void FUN_142b5de80() { FUN_141b41e60(&DAT_1458df440); }
}   // namespace f4m_142b5de80

// @f4 0x142b5de90
namespace f4m_142b5de90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458df190;
void FUN_141b41e60(void *object);

void FUN_142b5de90() { FUN_141b41e60(&DAT_1458df190); }
}   // namespace f4m_142b5de90

// @f4 0x142b5dea0
namespace f4m_142b5dea0 {
class BSFixedString;
extern BSFixedString DAT_1458df198;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Hours Waiting" identifies the static released by FUN_142b5dea0.
void DestroyHoursWaitingString()
{
    FUN_141b41e60(&DAT_1458df198);
}
}   // namespace f4m_142b5dea0

// @f4 0x142b5deb0
namespace f4m_142b5deb0 {
class BSFixedString;
extern BSFixedString DAT_1458df2b0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Institute Quests Completed" identifies the static released by FUN_142b5deb0.
void DestroyInstituteQuestsCompletedString()
{
    FUN_141b41e60(&DAT_1458df2b0);
}
}   // namespace f4m_142b5deb0

// @f4 0x142b5dec0
namespace f4m_142b5dec0 {
class BSFixedString;
extern BSFixedString DAT_1458df260;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dec0 destroys the static string. The paired initializer constructs the "Intimidations" fixed string.
void DestroyIntimidationsString()
{
    FUN_141b41e60(&DAT_1458df260);
}
}   // namespace f4m_142b5dec0

// @f4 0x142b5ded0
namespace f4m_142b5ded0 {
class BSFixedString;
extern BSFixedString DAT_1458df248;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Investments Made" identifies the static released by FUN_142b5ded0.
void DestroyInvestmentsMadeString()
{
    FUN_141b41e60(&DAT_1458df248);
}
}   // namespace f4m_142b5ded0

// @f4 0x142b5dee0
namespace f4m_142b5dee0 {
class BSFixedString;
extern BSFixedString DAT_1458df3b8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Items Crafted DLC03" identifies the static released by FUN_142b5dee0.
void DestroyItemsCraftedDLC03String()
{
    FUN_141b41e60(&DAT_1458df3b8);
}
}   // namespace f4m_142b5dee0

// @f4 0x142b5def0
namespace f4m_142b5def0 {
class BSFixedString;
extern BSFixedString DAT_1458df398;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Items Scrapped" identifies the static released by FUN_142b5def0.
void DestroyItemsScrappedString()
{
    FUN_141b41e60(&DAT_1458df398);
}
}   // namespace f4m_142b5def0

// @f4 0x142b5df00
namespace f4m_142b5df00 {
class BSFixedString;
extern BSFixedString DAT_1458df3e0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Items Stolen" identifies the static released by FUN_142b5df00.
void DestroyItemsStolenString()
{
    FUN_141b41e60(&DAT_1458df3e0);
}
}   // namespace f4m_142b5df00

// @f4 0x142b5df10
namespace f4m_142b5df10 {
class BSFixedString;
extern BSFixedString DAT_1458df1b0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Junk Collected" identifies the static released by FUN_142b5df10.
void DestroyJunkCollectedString()
{
    FUN_141b41e60(&DAT_1458df1b0);
}
}   // namespace f4m_142b5df10

// @f4 0x142b5df20
namespace f4m_142b5df20 {
class BSFixedString;
extern BSFixedString DAT_1458df308;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Legendary Enemies Killed" identifies the static released by FUN_142b5df20.
void DestroyLegendaryEnemiesKilledString()
{
    FUN_141b41e60(&DAT_1458df308);
}
}   // namespace f4m_142b5df20

// @f4 0x142b5df30
namespace f4m_142b5df30 {
class BSFixedString;
extern BSFixedString DAT_1458df170;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Locations Discovered" identifies the static released by FUN_142b5df30.
void DestroyLocationsDiscoveredString()
{
    FUN_141b41e60(&DAT_1458df170);
}
}   // namespace f4m_142b5df30

// @f4 0x142b5df40
namespace f4m_142b5df40 {
class BSFixedString;
extern BSFixedString DAT_1458df178;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "DLC03 Locations Discovered" identifies the static released by FUN_142b5df40.
void DestroyDLC03LocationsDiscoveredString()
{
    FUN_141b41e60(&DAT_1458df178);
}
}   // namespace f4m_142b5df40

// @f4 0x142b5df50
namespace f4m_142b5df50 {
class BSFixedString;
extern BSFixedString DAT_1458df3c8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Locks Picked" identifies the static released by FUN_142b5df50.
void DestroyLocksPickedString()
{
    FUN_141b41e60(&DAT_1458df3c8);
}
}   // namespace f4m_142b5df50

// @f4 0x142b5df60
namespace f4m_142b5df60 {
void FUN_141b427e0(void* object);
extern char DAT_1458df4b8;

void FUN_142b5df60()
{
    FUN_141b427e0(&DAT_1458df4b8);
}
}   // namespace f4m_142b5df60

// @f4 0x142b5df70
namespace f4m_142b5df70 {
class BSFixedString;
extern BSFixedString DAT_1458df2b8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Minutemen Quests Completed" identifies the static released by FUN_142b5df70.
void DestroyMinutemenQuestsCompletedString()
{
    FUN_141b41e60(&DAT_1458df2b8);
}
}   // namespace f4m_142b5df70

// @f4 0x142b5df80
namespace f4m_142b5df80 {
class BSFixedString;
extern BSFixedString DAT_1458df298;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Main Quests Completed" identifies the static released by FUN_142b5df80.
void DestroyMainQuestsCompletedString()
{
    FUN_141b41e60(&DAT_1458df298);
}
}   // namespace f4m_142b5df80

// @f4 0x142b5df90
namespace f4m_142b5df90 {
class BSFixedString;
extern BSFixedString DAT_1458df200;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "Mines Disarmed" identifies the static released by FUN_142b5df90.
void DestroyMinesDisarmedString()
{
    FUN_141b41e60(&DAT_1458df200);
}
}   // namespace f4m_142b5df90

// @f4 0x142b5dfa0
namespace f4m_142b5dfa0 {
class BSFixedString;
extern BSFixedString DAT_1458df450;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dfa0 destroys the static string. The paired initializer constructs the "HSAtomicCommand" fixed string.
void DestroyHSAtomicCommandString()
{
    FUN_141b41e60(&DAT_1458df450);
}
}   // namespace f4m_142b5dfa0

// @f4 0x142b5dfb0
namespace f4m_142b5dfb0 {
class BSFixedString;
extern BSFixedString DAT_1458df478;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dfb0 destroys the static string. The paired initializer constructs the "HSAutomatron" fixed string.
void DestroyHSAutomatronString()
{
    FUN_141b41e60(&DAT_1458df478);
}
}   // namespace f4m_142b5dfb0

// @f4 0x142b5dfc0
namespace f4m_142b5dfc0 {
class BSFixedString;
extern BSFixedString DAT_1458df470;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dfc0 destroys the static string. The paired initializer constructs the "HSGrognak" fixed string.
void DestroyHSGrognakString()
{
    FUN_141b41e60(&DAT_1458df470);
}
}   // namespace f4m_142b5dfc0

// @f4 0x142b5dfd0
namespace f4m_142b5dfd0 {
class BSFixedString;
extern BSFixedString DAT_1458df468;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dfd0 destroys the static string. The paired initializer constructs the "HSJangles" fixed string.
void DestroyHSJanglesString()
{
    FUN_141b41e60(&DAT_1458df468);
}
}   // namespace f4m_142b5dfd0

// @f4 0x142b5dfe0
namespace f4m_142b5dfe0 {
class BSFixedString;
extern BSFixedString DAT_1458df460;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dfe0 destroys the static string. The paired initializer constructs the "HSPipfall" fixed string.
void DestroyHSPipfallString()
{
    FUN_141b41e60(&DAT_1458df460);
}
}   // namespace f4m_142b5dfe0

// @f4 0x142b5dff0
namespace f4m_142b5dff0 {
class BSFixedString;
extern BSFixedString DAT_1458df448;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142b5dff0 destroys the static string. The paired initializer constructs the "HSRedMenace" fixed string.
void DestroyHSRedMenaceString()
{
    FUN_141b41e60(&DAT_1458df448);
}
}   // namespace f4m_142b5dff0
