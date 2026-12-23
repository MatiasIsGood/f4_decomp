// src/f4staging/f4blk_140200000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140201150
namespace f4m_140201150 {
struct Setting;
struct ConditionQuery
{
    virtual ~ConditionQuery();
    virtual bool Test(const Setting* setting, bool defaultValue);
};
struct FloatQuery
{
    virtual ~FloatQuery();
    virtual float GetValue(const Setting* setting);
};
struct SettingProvider
{
    uint8_t providerState[0x50];
    ConditionQuery condition;
    FloatQuery value;
};

extern Setting* DAT_1458df800;
extern Setting* DAT_1458df838;

bool FUN_140201150(SettingProvider* provider)
{
    bool matched = provider->condition.Test(DAT_1458df800, false);
    if (!matched && DAT_1458df838)
    {
        if (provider->value.GetValue(DAT_1458df838) != 0.0f)
            return true;
        return false;
    }
    return matched;
}
}   // namespace f4m_140201150

// @f4 0x1402011b0
namespace f4m_1402011b0 {
extern void* DAT_1458df8e0;

struct Stage0Probe {
    virtual void Slot0();
    virtual float Slot1(void* a);
};

struct Stage1Probe {
    virtual void Slot0();
    virtual bool Slot1(void* a, void* b);
};

struct Stage0Owner {
    char pad_000[0x400];
    void* field_400;
};

Stage0Owner* FUN_14006b1f0();

class Stage0Host {
public:
    char pad_000[0x50];
    Stage1Probe probe_50;
    Stage0Probe probe_58;

    bool FUN_1402011b0();
};

bool Stage0Host::FUN_1402011b0()
{
    Stage0Owner* owner = FUN_14006b1f0();
    float v = probe_58.Slot1(owner->field_400);
    if (v != 0.0f || probe_50.Slot1(DAT_1458df8e0, nullptr)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1402011b0
