// src/f4staging/f4blk_142b50000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b50140
namespace f4m_142b50140 {
// src: f4decomp symbol map: DestroyINISetting_fHUDQuadsOffset_Display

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
void DestroyINISetting_fHUDQuadsOffset_Display();

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern SettingCollection* DAT_145edb528;
extern Setting DAT_1438cbb30;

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

void FUN_142b50140()
{
    {
        MemoryContextScope scope(0x63);
        FUN_140024120();
        DAT_145edb528->Add(&DAT_1438cbb30);
    }
    FUN_142936bcc(DestroyINISetting_fHUDQuadsOffset_Display);
}
}   // namespace f4m_142b50140

// @f4 0x142b501c0
namespace f4m_142b501c0 {
// src: PC_PDB_2019 0x142b501c0: focusShadowMapDoubleEveryXUnit. One definition, two functions: its dynamic initializer 0x142b501c0 and its atexit
// destructor 0x142c0bb80.
SettingT<INIPrefSettingCollection> focusShadowMapDoubleEveryXUnit("focusShadowMapDoubleEveryXUnit:Display", 450.0f);
}   // namespace f4m_142b501c0

// @f4 0x142b50240
namespace f4m_142b50240 {
// src: PC_PDB_2019 0x142b50240: flocalShadowMapHalveEveryXUnit. One definition, two functions: its dynamic initializer 0x142b50240 and its atexit
// destructor 0x142c0bbd0.
SettingT<INIPrefSettingCollection> flocalShadowMapHalveEveryXUnit("flocalShadowMapHalveEveryXUnit:Display", 750.0f);
}   // namespace f4m_142b50240
