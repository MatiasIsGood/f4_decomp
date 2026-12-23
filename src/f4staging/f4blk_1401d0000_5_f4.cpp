// src/f4staging/f4blk_1401d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401d50d0
namespace f4m_1401d50d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class Setting;

void FUN_1400240b0();

class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void AddSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

class Setting {
public:
    virtual ~Setting();

    union {
        bool b;
        uint32_t u;
        float f;
    } value;
    const char* name;
};

struct ContextScope_1401d50d0 {
    ContextScope_1401d50d0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope_1401d50d0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

template <class T>
class SettingT : public Setting {
public:
    SettingT(const char* settingName, bool initial);
    virtual ~SettingT();
};

// src: RTTI vtable SettingT<GameSettingCollection>; bool setting constructor that registers itself
template <>
SettingT<GameSettingCollection>::SettingT(const char* settingName, bool initial)
{
    name = settingName;
    value.u = 0;
    value.b = initial;
    ContextScope_1401d50d0 context(0x63);
    FUN_1400240b0();
    DAT_1458e1030->AddSetting(this);
}
}   // namespace f4m_1401d50d0
