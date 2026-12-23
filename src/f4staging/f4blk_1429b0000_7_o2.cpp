// src/f4staging/f4blk_1429b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1429b7050
namespace f4m_1429b7050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db5c0[];
void FUN_1400240b0();
void FUN_142b5d6e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatRicochets; registers the game setting and its exit handler.
int RegisterSMiscStatRicochets() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db5c0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d6e0);
}
}   // namespace f4m_1429b7050

// @f4 0x1429b70b0
namespace f4m_1429b70b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db278[];
void FUN_1400240b0();
void FUN_142b5d720();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatRobotsDisabled; registers the game setting and its exit handler.
int RegisterSMiscStatRobotsDisabled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db278);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d720);
}
}   // namespace f4m_1429b70b0

// @f4 0x1429b7110
namespace f4m_1429b7110 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db488[];
void FUN_1400240b0();
void FUN_142b5d760();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatRobotsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatRobotsKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db488);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d760);
}
}   // namespace f4m_1429b7110

// @f4 0x1429b7170
namespace f4m_1429b7170 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db248[];
void FUN_1400240b0();
void FUN_142b5d7a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSandmanKills; registers the game setting and its exit handler.
int RegisterSMiscStatSandmanKills() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db248);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d7a0);
}
}   // namespace f4m_1429b7170

// @f4 0x1429b71d0
namespace f4m_1429b71d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db3b0[];
void FUN_1400240b0();
void FUN_142b5d7e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSideQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatSideQuestsCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db3b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d7e0);
}
}   // namespace f4m_1429b71d0

// @f4 0x1429b7230
namespace f4m_1429b7230 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db110[];
void FUN_1400240b0();
void FUN_142b5d820();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSkillBooksRead; registers the game setting and its exit handler.
int RegisterSMiscStatSkillBooksRead() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db110);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d820);
}
}   // namespace f4m_1429b7230

// @f4 0x1429b7290
namespace f4m_1429b7290 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db500[];
void FUN_1400240b0();
void FUN_142b5d860();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSneakAttacks; registers the game setting and its exit handler.
int RegisterSMiscStatSneakAttacks() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db500);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d860);
}
}   // namespace f4m_1429b7290

// @f4 0x1429b72f0
namespace f4m_1429b72f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db218[];
void FUN_1400240b0();
void FUN_142b5d8a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSpeechSuccesses; registers the game setting and its exit handler.
int RegisterSMiscStatSpeechSuccesses() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db218);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d8a0);
}
}   // namespace f4m_1429b72f0

// @f4 0x1429b7350
namespace f4m_1429b7350 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db140[];
void FUN_1400240b0();
void FUN_142b5d8e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatStimpaksTaken; registers the game setting and its exit handler.
int RegisterSMiscStatStimpaksTaken() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db140);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d8e0);
}
}   // namespace f4m_1429b7350

// @f4 0x1429b73b0
namespace f4m_1429b73b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db698[];
void FUN_1400240b0();
void FUN_142b5d920();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSuppyLinesCreated; registers the game setting and its exit handler.
int RegisterSMiscStatSuppyLinesCreated() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db698);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d920);
}
}   // namespace f4m_1429b73b0

// @f4 0x1429b7410
namespace f4m_1429b7410 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db338[];
void FUN_1400240b0();
void FUN_142b5d960();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSurvivalLevelUps; registers the game setting and its exit handler.
int RegisterSMiscStatSurvivalLevelUps() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db338);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d960);
}
}   // namespace f4m_1429b7410

// @f4 0x1429b7470
namespace f4m_1429b7470 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db4a0[];
void FUN_1400240b0();
void FUN_142b5d9a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatSynthsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatSynthsKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db4a0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d9a0);
}
}   // namespace f4m_1429b7470

// @f4 0x1429b74d0
namespace f4m_1429b74d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db1b8[];
void FUN_1400240b0();
void FUN_142b5d9e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatTimesAddicted; registers the game setting and its exit handler.
int RegisterSMiscStatTimesAddicted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db1b8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d9e0);
}
}   // namespace f4m_1429b74d0

// @f4 0x1429b7530
namespace f4m_1429b7530 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db740[];
void FUN_1400240b0();
void FUN_142b5da20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatTrespasses; registers the game setting and its exit handler.
int RegisterSMiscStatTrespasses() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db740);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5da20);
}
}   // namespace f4m_1429b7530

// @f4 0x1429b7590
namespace f4m_1429b7590 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db4b8[];
void FUN_1400240b0();
void FUN_142b5da60();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatTurretsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatTurretsKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db4b8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5da60);
}
}   // namespace f4m_1429b7590

// @f4 0x1429b75f0
namespace f4m_1429b75f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db2d8[];
void FUN_1400240b0();
void FUN_142b5daa0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatWastelandWhispers; registers the game setting and its exit handler.
int RegisterSMiscStatWastelandWhispers() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db2d8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5daa0);
}
}   // namespace f4m_1429b75f0

// @f4 0x1429b7650
namespace f4m_1429b7650 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db7d0[];
void FUN_1400240b0();
void FUN_142b5dae0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatWater; registers the game setting and its exit handler.
int RegisterSMiscStatWater() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db7d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5dae0);
}
}   // namespace f4m_1429b7650

// @f4 0x1429b76b0
namespace f4m_1429b76b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db530[];
void FUN_1400240b0();
void FUN_142b5db20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatWeaponsDisarmed; registers the game setting and its exit handler.
int RegisterSMiscStatWeaponsDisarmed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db530);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5db20);
}
}   // namespace f4m_1429b76b0

// @f4 0x1429b7710
namespace f4m_1429b7710 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db5d8[];
void FUN_1400240b0();
void FUN_142b5db60();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatWeaponsImproved; registers the game setting and its exit handler.
int RegisterSMiscStatWeaponsImproved() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db5d8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5db60);
}
}   // namespace f4m_1429b7710

// @f4 0x1429b7770
namespace f4m_1429b7770 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db650[];
void FUN_1400240b0();
void FUN_142b5dba0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatWorkshopsUnlocked; registers the game setting and its exit handler.
int RegisterSMiscStatWorkshopsUnlocked() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db650);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5dba0);
}
}   // namespace f4m_1429b7770

// @f4 0x1429b77d0
namespace f4m_1429b77d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db8a8[];
void FUN_1400240b0();
void FUN_142b5dbe0();
int FUN_142936bcc(void (*callback)());

// src: string sPlayedFutureRetroHolotape; registers the game setting and its exit handler.
int RegisterSPlayedFutureRetroHolotape() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db8a8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5dbe0);
}
}   // namespace f4m_1429b77d0

// @f4 0x1429b7830
namespace f4m_1429b7830 {
class BSFixedString;

extern BSFixedString DAT_1458df250;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7830()
{
    FUN_141b41d40(&DAT_1458df250, "Animals Friended");
    FUN_142936bcc(FUN_142b5dc20);
}
}   // namespace f4m_1429b7830

// @f4 0x1429b7860
namespace f4m_1429b7860 {
class BSFixedString;

extern BSFixedString DAT_1458df2d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7860()
{
    FUN_141b41d40(&DAT_1458df2d8, "Animals Killed");
    FUN_142936bcc(FUN_142b5dc30);
}
}   // namespace f4m_1429b7860

// @f4 0x1429b7890
namespace f4m_1429b7890 {
class BSFixedString;

extern BSFixedString DAT_1458df370;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7890()
{
    FUN_141b41d40(&DAT_1458df370, "Armor Improved");
    FUN_142936bcc(FUN_142b5dc40);
}
}   // namespace f4m_1429b7890

// @f4 0x1429b78c0
namespace f4m_1429b78c0 {
class BSFixedString;

extern BSFixedString DAT_1458df3e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b78c0()
{
    FUN_141b41d40(&DAT_1458df3e8, "Assaults");
    FUN_142936bcc(FUN_142b5dc50);
}
}   // namespace f4m_1429b78c0

// @f4 0x1429b78f0
namespace f4m_1429b78f0 {
class BSFixedString;

extern BSFixedString DAT_1458df320;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b78f0()
{
    FUN_141b41d40(&DAT_1458df320, "Backstabs");
    FUN_142936bcc(FUN_142b5dc60);
}
}   // namespace f4m_1429b78f0

// @f4 0x1429b7920
namespace f4m_1429b7920 {
class BSFixedString;

extern BSFixedString DAT_1458df2a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7920()
{
    FUN_141b41d40(&DAT_1458df2a8, "Brotherhood of Steel Quests Completed");
    FUN_142936bcc(FUN_142b5dc70);
}
}   // namespace f4m_1429b7920

// @f4 0x1429b7950
namespace f4m_1429b7950 {
class BSFixedString;

extern BSFixedString DAT_1458df220;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dc80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7950()
{
    FUN_141b41d40(&DAT_1458df220, "Bobbleheads Collected");
    FUN_142936bcc(FUN_142b5dc80);
}
}   // namespace f4m_1429b7950

// @f4 0x1429b7980
namespace f4m_1429b7980 {
// Mangled ctor ??0BSFixedString@@QEAA@PEBD@Z binds from this exact name/signature.
struct BSFixedString {
    BSFixedString(const char* s) throw();
};

extern BSFixedString DAT_1458df270;
extern char DAT_142b5dc90;
extern void FUN_142936bcc(void*);

void FUN_1429b7980()
{
    new (&DAT_1458df270) BSFixedString("Bright Ideas");
    FUN_142936bcc(&DAT_142b5dc90);
}
}   // namespace f4m_1429b7980

// @f4 0x1429b79b0
namespace f4m_1429b79b0 {
class BSFixedString;

extern BSFixedString DAT_1458df420;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dca0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b79b0()
{
    FUN_141b41d40(&DAT_1458df420, "Buildings");
    FUN_142936bcc(FUN_142b5dca0);
}
}   // namespace f4m_1429b79b0

// @f4 0x1429b79e0
namespace f4m_1429b79e0 {
class BSFixedString;

extern BSFixedString DAT_1458df1a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dcb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b79e0()
{
    FUN_141b41d40(&DAT_1458df1a0, "Caps Found");
    FUN_142936bcc(FUN_142b5dcb0);
}
}   // namespace f4m_1429b79e0

// @f4 0x1429b7a10
namespace f4m_1429b7a10 {
class BSFixedString;

extern BSFixedString DAT_1458df380;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dcc0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7a10()
{
    FUN_141b41d40(&DAT_1458df380, "Chems Crafted");
    FUN_142936bcc(FUN_142b5dcc0);
}
}   // namespace f4m_1429b7a10

// @f4 0x1429b7a40
namespace f4m_1429b7a40 {
class BSFixedString;

extern BSFixedString DAT_1458df1e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dcd0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7a40()
{
    FUN_141b41d40(&DAT_1458df1e8, "Chems Taken");
    FUN_142936bcc(FUN_142b5dcd0);
}
}   // namespace f4m_1429b7a40

// @f4 0x1429b7a70
namespace f4m_1429b7a70 {
class BSFixedString;

extern BSFixedString DAT_1458df1b8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dce0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7a70()
{
    FUN_141b41d40(&DAT_1458df1b8, "Chests Looted");
    FUN_142936bcc(FUN_142b5dce0);
}
}   // namespace f4m_1429b7a70

// @f4 0x1429b7aa0
namespace f4m_1429b7aa0 {
class BSFixedString;

extern BSFixedString DAT_1458df498;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142b5dcf0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7aa0()
{
    FUN_141b42740(&DAT_1458df498, "$Combat");
    FUN_142936bcc(FUN_142b5dcf0);
}
}   // namespace f4m_1429b7aa0

// @f4 0x1429b7ad0
namespace f4m_1429b7ad0 {
class BSFixedString;

extern BSFixedString DAT_1458df3d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7ad0()
{
    FUN_141b41d40(&DAT_1458df3d8, "Computers Hacked");
    FUN_142936bcc(FUN_142b5dd00);
}
}   // namespace f4m_1429b7ad0

// @f4 0x1429b7b00
namespace f4m_1429b7b00 {
class BSFixedString;

extern BSFixedString DAT_1458df268;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7b00()
{
    FUN_141b41d40(&DAT_1458df268, "Cores Ejected");
    FUN_142936bcc(FUN_142b5dd10);
}
}   // namespace f4m_1429b7b00

// @f4 0x1429b7b30
namespace f4m_1429b7b30 {
class BSFixedString;

extern BSFixedString DAT_1458df210;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7b30()
{
    FUN_141b41d40(&DAT_1458df210, "Corpses Eaten");
    FUN_142936bcc(FUN_142b5dd20);
}
}   // namespace f4m_1429b7b30

// @f4 0x1429b7b60
namespace f4m_1429b7b60 {
class BSFixedString;

extern BSFixedString DAT_1458df4a0;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142b5dd30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7b60()
{
    FUN_141b42740(&DAT_1458df4a0, "$Crafting");
    FUN_142936bcc(FUN_142b5dd30);
}
}   // namespace f4m_1429b7b60

// @f4 0x1429b7b90
namespace f4m_1429b7b90 {
class BSFixedString;

extern BSFixedString DAT_1458df2e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7b90()
{
    FUN_141b41d40(&DAT_1458df2e0, "Creatures Killed");
    FUN_142936bcc(FUN_142b5dd40);
}
}   // namespace f4m_1429b7b90

// @f4 0x1429b7bc0
namespace f4m_1429b7bc0 {
class BSFixedString;

extern BSFixedString DAT_1458df2e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7bc0()
{
    FUN_141b41d40(&DAT_1458df2e8, "Creatures Killed DLC03");
    FUN_142936bcc(FUN_142b5dd50);
}
}   // namespace f4m_1429b7bc0

// @f4 0x1429b7bf0
namespace f4m_1429b7bf0 {
class BSFixedString;

extern BSFixedString DAT_1458df360;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7bf0()
{
    FUN_141b41d40(&DAT_1458df360, "Nuka World Creatures Killed");
    FUN_142936bcc(FUN_142b5dd60);
}
}   // namespace f4m_1429b7bf0

// @f4 0x1429b7c20
namespace f4m_1429b7c20 {
class BSFixedString;

extern BSFixedString DAT_1458df4a8;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142b5dd70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7c20()
{
    FUN_141b42740(&DAT_1458df4a8, "$Crime");
    FUN_142936bcc(FUN_142b5dd70);
}
}   // namespace f4m_1429b7c20

// @f4 0x1429b7c50
namespace f4m_1429b7c50 {
class BSFixedString;

extern BSFixedString DAT_1458df310;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7c50()
{
    FUN_141b41d40(&DAT_1458df310, "Critical Strikes");
    FUN_142936bcc(FUN_142b5dd80);
}
}   // namespace f4m_1429b7c50

// @f4 0x1429b7c80
namespace f4m_1429b7c80 {
class BSFixedString;

extern BSFixedString DAT_1458df2c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dd90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7c80()
{
    FUN_141b41d40(&DAT_1458df2c8, "DLC01 Quests Completed");
    FUN_142936bcc(FUN_142b5dd90);
}
}   // namespace f4m_1429b7c80

// @f4 0x1429b7cb0
namespace f4m_1429b7cb0 {
class BSFixedString;

extern BSFixedString DAT_1458df188;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dda0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7cb0()
{
    FUN_141b41d40(&DAT_1458df188, "Days Passed");
    FUN_142936bcc(FUN_142b5dda0);
}
}   // namespace f4m_1429b7cb0

// @f4 0x1429b7ce0
namespace f4m_1429b7ce0 {
class BSFixedString;

extern BSFixedString DAT_1458df280;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5ddb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7ce0()
{
    FUN_141b41d40(&DAT_1458df280, "Days Survived");
    FUN_142936bcc(FUN_142b5ddb0);
}
}   // namespace f4m_1429b7ce0

// @f4 0x1429b7d10
namespace f4m_1429b7d10 {
class BSFixedString;

extern BSFixedString DAT_1458df180;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5ddc0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7d10()
{
    FUN_141b41d40(&DAT_1458df180, "Dungeons Cleared");
    FUN_142936bcc(FUN_142b5ddc0);
}
}   // namespace f4m_1429b7d10

// @f4 0x1429b7d40
namespace f4m_1429b7d40 {
// src: symbol map — BSFixedString::BSFixedString(char const *) at 0x141b41d40.
extern "C" void FUN_141b41d40(void* self, const char* text);

// src: symbol map — atexit registration wrapper at 0x142936bcc.
extern "C" bool FUN_142936bcc(const void* callback);

// src: data addresses named by the claim's placeholders.
extern char DAT_1458df400[];
extern char DAT_142b5ddd0[];

// src: reasoned name — dynamic initializer for the "Fatman Deaths" fixed string;
// it constructs the global name and hands its destructor to the atexit wrapper.
void InitFatmanDeathsName()
{
    FUN_141b41d40(DAT_1458df400, "Fatman Deaths");
    FUN_142936bcc(DAT_142b5ddd0);
}
}   // namespace f4m_1429b7d40

// @f4 0x1429b7d70
namespace f4m_1429b7d70 {
class BSFixedString;

extern BSFixedString DAT_1458df338;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5dde0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7d70()
{
    FUN_141b41d40(&DAT_1458df338, "Fits of Rage");
    FUN_142936bcc(FUN_142b5dde0);
}
}   // namespace f4m_1429b7d70

// @f4 0x1429b7da0
namespace f4m_1429b7da0 {
class BSFixedString;

extern BSFixedString DAT_1458df430;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5ddf0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7da0()
{
    FUN_141b41d40(&DAT_1458df430, "Food");
    FUN_142936bcc(FUN_142b5ddf0);
}
}   // namespace f4m_1429b7da0

// @f4 0x1429b7dd0
namespace f4m_1429b7dd0 {
class BSFixedString;

extern BSFixedString DAT_1458df388;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7dd0()
{
    FUN_141b41d40(&DAT_1458df388, "Food Cooked");
    FUN_142936bcc(FUN_142b5de00);
}
}   // namespace f4m_1429b7dd0

// @f4 0x1429b7e00
namespace f4m_1429b7e00 {
class BSFixedString;

extern BSFixedString DAT_1458df1c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7e00()
{
    FUN_141b41d40(&DAT_1458df1c8, "Food Eaten");
    FUN_142936bcc(FUN_142b5de10);
}
}   // namespace f4m_1429b7e00

// @f4 0x1429b7e30
namespace f4m_1429b7e30 {
class BSFixedString;

extern BSFixedString DAT_1458df350;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7e30()
{
    FUN_141b41d40(&DAT_1458df350, "Four Leaf Clovers");
    FUN_142936bcc(FUN_142b5de20);
}
}   // namespace f4m_1429b7e30

// @f4 0x1429b7e60
namespace f4m_1429b7e60 {
class BSFixedString;

extern BSFixedString DAT_1458df1f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7e60()
{
    FUN_141b41d40(&DAT_1458df1f0, "Fusion Cores Consumed");
    FUN_142936bcc(FUN_142b5de30);
}
}   // namespace f4m_1429b7e60

// @f4 0x1429b7e90
namespace f4m_1429b7e90 {
class BSFixedString;

extern BSFixedString DAT_1458df408;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7e90()
{
    FUN_141b41d40(&DAT_1458df408, "Game Difficulty");
    FUN_142936bcc(FUN_142b5de40);
}
}   // namespace f4m_1429b7e90

// @f4 0x1429b7ec0
namespace f4m_1429b7ec0 {
class BSFixedString;

extern BSFixedString DAT_1458df488;
extern void FUN_141b42740(BSFixedString* value, const char* text);
extern void FUN_142b5de50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7ec0()
{
    FUN_141b42740(&DAT_1458df488, "$General");
    FUN_142936bcc(FUN_142b5de50);
}
}   // namespace f4m_1429b7ec0

// @f4 0x1429b7ef0
namespace f4m_1429b7ef0 {
class BSFixedString;

extern BSFixedString DAT_1458df330;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7ef0()
{
    FUN_141b41d40(&DAT_1458df330, "Grand Slams");
    FUN_142936bcc(FUN_142b5de60);
}
}   // namespace f4m_1429b7ef0

// @f4 0x1429b7f20
namespace f4m_1429b7f20 {
class BSFixedString;

extern BSFixedString DAT_1458df348;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7f20()
{
    FUN_141b41d40(&DAT_1458df348, "Grim Reaper Sprints");
    FUN_142936bcc(FUN_142b5de70);
}
}   // namespace f4m_1429b7f20

// @f4 0x1429b7f50
namespace f4m_1429b7f50 {
extern unsigned char DAT_1458df440[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b5de80();

void FUN_1429b7f50()
{
    FUN_141b41d40(DAT_1458df440, "Happiness");
    FUN_142936bcc(FUN_142b5de80);
}
}   // namespace f4m_1429b7f50

// @f4 0x1429b7f80
namespace f4m_1429b7f80 {
class BSFixedString;

extern BSFixedString DAT_1458df190;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b5de90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7f80()
{
    FUN_141b41d40(&DAT_1458df190, "Hours Slept");
    FUN_142936bcc(FUN_142b5de90);
}
}   // namespace f4m_1429b7f80

// @f4 0x1429b7fb0
namespace f4m_1429b7fb0 {
class BSFixedString;
extern BSFixedString DAT_1458df198;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142b5dea0();
int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7fb0()
{
    FUN_141b41d40(&DAT_1458df198, "Hours Waiting");
    FUN_142936bcc(FUN_142b5dea0);
}
}   // namespace f4m_1429b7fb0

// @f4 0x1429b7fe0
namespace f4m_1429b7fe0 {
class BSFixedString;
extern BSFixedString DAT_1458df2b0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142b5deb0();
int FUN_142936bcc(void (*cleanup)());

void FUN_1429b7fe0()
{
    FUN_141b41d40(&DAT_1458df2b0, "Institute Quests Completed");
    FUN_142936bcc(FUN_142b5deb0);
}
}   // namespace f4m_1429b7fe0
