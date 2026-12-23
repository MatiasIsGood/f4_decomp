// src/f4staging/f4blk_140a40000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a4e680
namespace f4m_140a4e680 {
// src: reasoned name unknown; kept as the placeholder.
// A HUD meter's percent update: recompute it and, when it changed (or when forced), push it to the movie clip
// and show the widget for its display time.

struct DisplayObject140a4e680
{
    void FUN_1420f1280(const char* member, float value);
};

class Meter140a4e680
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual float CalculatePercent();

    void FUN_140a22d00(uint32_t displayTime);
    void FUN_140a4e680(bool force);

    uint8_t unk008[0x1b0 - 0x08];
    DisplayObject140a4e680 clip;
    uint8_t unk1b1[0x320 - 0x1b1];
    float oldPercent;
    uint32_t displayTime;
};

void Meter140a4e680::FUN_140a4e680(bool force)
{
    float percent = CalculatePercent();
    if (percent != oldPercent || force)
    {
        oldPercent = percent;
        clip.FUN_1420f1280("Percent", percent / 100.0f);
        FUN_140a22d00(displayTime);
    }
}
}   // namespace f4m_140a4e680
