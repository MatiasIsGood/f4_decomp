// src/f4staging/f4blk_142b40000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4fcc0
namespace f4m_142b4fcc0 {
// src: PC_PDB_2019 0x142b4fcc0: fDirShadowDistance. One definition, two functions: its dynamic initializer 0x142b4fcc0 and its atexit
// destructor 0x142c0b8b0.
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);
}   // namespace f4m_142b4fcc0

// @f4 0x142b4fd30
namespace f4m_142b4fd30 {
// src: PC_PDB_2019 0x142b4fd30: fShadowBiasScale. One definition, two functions: its dynamic initializer 0x142b4fd30 and its atexit
// destructor 0x142c0b8f0.
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);
}   // namespace f4m_142b4fd30

// @f4 0x142b4fda0
namespace f4m_142b4fda0 {
// src: f4decomp symbol map: DestroyINIPrefSetting_fShadowDistance_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void FUN_14010a0a0();
int FUN_142936bcc(void (*destructor)());
void DestroyINIPrefSetting_fShadowDistance_Display();

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern SettingCollection* DAT_145b5be58;
extern Setting DAT_1438cb420;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope()
    {
        DAT_146a8c9c0 = saved;
    }

private:
    unsigned int saved;
};

void FUN_142b4fda0()
{
    {
        MemoryContextScope scope(0x63);
        FUN_14010a0a0();
        DAT_145b5be58->Add(&DAT_1438cb420);
    }
    FUN_142936bcc(DestroyINIPrefSetting_fShadowDistance_Display);
}
}   // namespace f4m_142b4fda0

// @f4 0x142b4fe10
namespace f4m_142b4fe10 {
// src: PC_PDB_2019 0x142b4fe10: fSunShadowUpdateTime. One definition, two functions: its dynamic initializer 0x142b4fe10 and its atexit
// destructor 0x142c0b970.
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
}   // namespace f4m_142b4fe10

// @f4 0x142b4fe80
namespace f4m_142b4fe80 {
// src: f4decomp symbol map: DestroyINISetting_fSunUpdateThreshold_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void FUN_140024120();
int FUN_142936bcc(void (*destructor)());
void DestroyINISetting_fSunUpdateThreshold_Display();

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern SettingCollection* DAT_145edb528;
extern Setting DAT_1438cb450;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope()
    {
        DAT_146a8c9c0 = saved;
    }

private:
    unsigned int saved;
};

void FUN_142b4fe80()
{
    {
        MemoryContextScope scope(0x63);
        FUN_140024120();
        DAT_145edb528->Add(&DAT_1438cb450);
    }
    FUN_142936bcc(DestroyINISetting_fSunUpdateThreshold_Display);
}
}   // namespace f4m_142b4fe80

// @f4 0x142b4ffd0
namespace f4m_142b4ffd0 {
// src: PC_PDB_2019 0x142b4ffd0: fRenderDepthMaxDepth. One definition, two functions: its dynamic initializer 0x142b4ffd0 and its atexit
// destructor 0x142c0ba30.
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);
}   // namespace f4m_142b4ffd0
