// src/f4staging/f4blk_142a70000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdint.h>
#include <new>

// @f4 0x142a7a0a0
namespace f4m_142a7a0a0 {
// src: PC_PDB_2019 0x142a7a0a0: fExplosiveIndicatorEvalRange. One definition, two functions: its dynamic initializer 0x142a7a0a0 and its atexit
// destructor 0x142bc8b50.
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
}   // namespace f4m_142a7a0a0

// @f4 0x142a7a3e0
namespace f4m_142a7a3e0 {
// src: PC_PDB_2019 0x142a7a3e0: uFatigueWarningDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a7a3e0 and its atexit
// destructor 0x142bc8cd0.
SettingT<INISettingCollection> uFatigueWarningDisplayDurationMS("uFatigueWarningDisplayDurationMS:Interface", 1000u);
}   // namespace f4m_142a7a3e0

// @f4 0x142a7acb0
namespace f4m_142a7acb0 {
// src: PC_PDB_2019 0x142a7acb0: bShowHUDMessages. One definition, two functions: its dynamic initializer 0x142a7acb0 and its atexit
// destructor 0x142bc96a0.
SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);
}   // namespace f4m_142a7acb0

// @f4 0x142a7aeb0
namespace f4m_142a7aeb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the checker
// binds only placeholders. The function-local statics it uses are written out as the compiler generates them (guard
// bit, construction, registration), for the same reason.
// FUN_142a7aeb0: fills a static array of seven names, each a copy of the static name its accessor builds on first use,
// and registers the array's destructor to run at exit. BSFixedString's constructors are bound by name.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const void* data;
};

int FUN_142936bcc(void (*function)());   // atexit

extern const char DAT_142d16da4[];       // the first name's text

extern uint32_t DAT_145a621d8;           // guard bits and objects of the static names
extern BSFixedString DAT_145a621d0;
extern uint32_t DAT_145a621c8;
extern BSFixedString DAT_145a621c0;
extern uint32_t DAT_145a62248;
extern BSFixedString DAT_145a62240;
extern uint32_t DAT_145a62398;
extern BSFixedString DAT_145a62390;
extern uint32_t DAT_145a622a8;
extern BSFixedString DAT_145a622a0;
extern uint32_t DAT_145a62348;
extern BSFixedString DAT_145a62340;
extern uint32_t DAT_145a62218;
extern BSFixedString DAT_145a62210;

void FUN_142bc9770();   // the static names' destructors, run at exit
void FUN_142bc9760();
void FUN_142bc97e0();
void FUN_142bc99c0();
void FUN_142bc9860();
void FUN_142bc9970();
void FUN_142bc97b0();

static inline const BSFixedString& StaticName(uint32_t& guard, BSFixedString& name, const char* text, void (*destroy)())
{
    if ((guard & 1) == 0)
    {
        guard |= 1;
        new (&name) BSFixedString(text);
        FUN_142936bcc(destroy);
    }
    return name;
}

extern BSFixedString DAT_145a62638[7];   // the array of names
void FUN_142bc9a10();                     // its destructor, run at exit

void FUN_142a7aeb0()
{
    new (&DAT_145a62638[0]) BSFixedString(StaticName(DAT_145a621d8, DAT_145a621d0, DAT_142d16da4, FUN_142bc9770));
    new (&DAT_145a62638[1]) BSFixedString(StaticName(DAT_145a621c8, DAT_145a621c0, "ActivateTypeMode", FUN_142bc9760));
    new (&DAT_145a62638[2]) BSFixedString(StaticName(DAT_145a62248, DAT_145a62240, "DialogueMode", FUN_142bc97e0));
    new (&DAT_145a62638[3]) BSFixedString(StaticName(DAT_145a62398, DAT_145a62390, "VATS", FUN_142bc99c0));
    new (&DAT_145a62638[4]) BSFixedString(StaticName(DAT_145a622a8, DAT_145a622a0, "IronSights", FUN_142bc9860));
    new (&DAT_145a62638[5]) BSFixedString(StaticName(DAT_145a62348, DAT_145a62340, "ScopeMenu", FUN_142bc9970));
    new (&DAT_145a62638[6]) BSFixedString(StaticName(DAT_145a62218, DAT_145a62210, "CharGen_WalkingToVault", FUN_142bc97b0));
    FUN_142936bcc(FUN_142bc9a10);
}
}   // namespace f4m_142a7aeb0
