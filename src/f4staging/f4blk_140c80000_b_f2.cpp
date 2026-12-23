// src/f4staging/f4blk_140c80000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140c8b680
namespace f4m_140c8b680 {
// addr: 0x140c8b680
// src: PC_PDB_2019 0x140c8b680
// src: public symbol name, PC_PDB_2019 0x140c8b680
// ValueModifierEffect::GetCustomSkillUseMagnitudeMultiplier

class ActiveEffect_140c8b680
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool IsCustomSkillUse();

    // ActiveEffect::GetMagnitude
    float FUN_140c4eb90() const;

    char pad08[0x90];
};

class ValueModifierEffect_140c8b680 : public ActiveEffect_140c8b680
{
public:
    const void* pWhichActorValue;
    float fLastAVDelta;

    float FUN_140c8b680(float afSecondsElapsed);
};

static inline float ClampF(float v, float lo, float hi)
{
    if (v > hi)
        return hi;
    if (v >= lo)
        return v;
    return lo;
}

float ValueModifierEffect_140c8b680::FUN_140c8b680(float afSecondsElapsed)
{
    float result = 0.0f;
    if (fLastAVDelta != 0.0f)
    {
        float magnitude = FUN_140c4eb90();
        if (IsCustomSkillUse())
            magnitude *= afSecondsElapsed;

        if (magnitude != 0.0f)
            result = ClampF(fabsf(fLastAVDelta / magnitude), 0.0f, 1.0f);
        else
            result = 1.0f;
    }
    return result;
}
}   // namespace f4m_140c8b680
