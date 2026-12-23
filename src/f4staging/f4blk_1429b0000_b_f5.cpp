// src/f4staging/f4blk_1429b0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429bbdb0
namespace f4m_1429bbdb0 {
class Setting;

class INISettingCollectionView {
public:
    virtual ~INISettingCollectionView();
    virtual void InsertSetting(Setting* setting);  // slot 1
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's current allocation context
extern INISettingCollectionView* DAT_145edb528;  // the INI setting collection
void FUN_140024120();  // creates the INI setting collection once
int FUN_142936bcc(void (*function)());  // the CRT's atexit

extern Setting DAT_1436dbcd0;  // fWorkshopShaderSolidBurstAmount:Workshop
void FUN_142b5fe30();  // its destructor, run at exit

// src: STRING "fWorkshopShaderSolidBurstAmount:Workshop" (the setting's name) and a reasoned name: the dynamic initializer of that
// setting. It adds the setting to the INI setting collection under allocation context 99 and registers its destructor to run
// at exit.
void InitINISetting_fWorkshopShaderSolidBurstAmount_Workshop()
{
    const uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_140024120();
    DAT_145edb528->InsertSetting(&DAT_1436dbcd0);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142b5fe30);
}
}   // namespace f4m_1429bbdb0
