// src/f4staging/f4blk_141ae0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aef040
namespace f4m_141aef040 {
extern const float DAT_142c89518;

class BSGameSound
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void NotifyChanged();

    uint8_t pad08[0x9c];
    float fCurrentVolume;
    uint8_t padA8[0x10];
    uint16_t usDistanceAttenuation;

    uint16_t Calc2DAttenuation() const;
    void Set2DAttenuation();
};

// src: PC_PDB_2019 0x141aef040
void BSGameSound::Set2DAttenuation()
{
    usDistanceAttenuation = Calc2DAttenuation();
    float volume = fCurrentVolume;
    float limit = 1.0f;
    if (volume <= limit)
    {
        limit = DAT_142c89518;
        if (volume >= limit)
            limit = volume;
    }
    fCurrentVolume = limit;
    NotifyChanged();
}
}   // namespace f4m_141aef040

// @f4 0x141aef530
namespace f4m_141aef530 {
extern const float DAT_142c48d60;
extern const float DAT_142c89518;

class BSGameSound
{
public:
    void SetVolume(float afNewVolume);
};

// src: PC_PDB_2019 0x141aef530
void BSGameSound::SetVolume(float afNewVolume)
{
    float volume = DAT_142c48d60;
    if (afNewVolume <= volume)
    {
        volume = DAT_142c89518;
        if (afNewVolume >= volume)
            volume = afNewVolume;
    }
    *(float*)((uint8_t*)this + 0xa4) = volume;
    void** vtable = *(void***)this;
    ((void (__fastcall *)(BSGameSound*, float))vtable[0xb8 / 8])(this, afNewVolume);
}
}   // namespace f4m_141aef530
