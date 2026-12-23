// src/f4staging/f4blk_140b30000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b3a570
namespace f4m_140b3a570 {
// src: PC_PDB_2019 0x140b3a570
// Game/Interface/Menus/LevelUpMenu.cpp

extern bool DAT_145a67388;
extern float DAT_145a67380;
extern float DAT_145a67384;
extern float DAT_145b5b6d4;
extern float DAT_142c4b194;
extern const char* DAT_14372fd40;
extern unsigned int DAT_14372fd28;

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apText, const char* apSound, bool aUnk1, bool aUnk2);
}

namespace nsLevelUpMenu
{
void TickLevelUpReminder()
{
    if (!DAT_145a67388)
        return;

    DAT_145a67380 -= DAT_145b5b6d4;
    if (DAT_145a67380 < 0.0f)
        DAT_145a67380 = 0.0f;
    if (DAT_145a67380 == 0.0f)
    {
        SendHUDMessage::ShowHUDMessage(DAT_14372fd40, nullptr, true, true);
        DAT_145a67388 = true;
        float fDuration = (float)DAT_14372fd28 * DAT_142c4b194;
        DAT_145a67380 = fDuration;
        DAT_145a67384 = fDuration;
    }
}
}
}   // namespace f4m_140b3a570
