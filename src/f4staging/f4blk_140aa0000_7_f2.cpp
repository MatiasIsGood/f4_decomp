// src/f4staging/f4blk_140aa0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x140aa76e0
namespace f4m_140aa76e0 {
extern "C" const char DAT_142c4bb83[];

class FixedLengthMemoryManagementPol
{
};

template <class T, int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}

    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
    bool operator!=(const char* apString) const
    {
        const char* own = c_str();
        if (apString) {
            if (_stricmp(own, apString) == 0)
                return false;
        } else if (!pString) {
            return false;
        }
        return true;
    }

    int  SPrintF(const char* apFormat, ...);
    bool Set(const char* apString, uint64_t auiMaxLen = 0);

    T        cBuffer[N];     // +0x00
    T*       pString;        // +0x10
    uint32_t uiLength;       // +0x18
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

class BSGFxDisplayObject
{
public:
    bool SetText(const char* apText);

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
};

class HUDComponentBase
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
};

class HUDRadiationMeter : public HUDComponentBase
{
public:
    void OnDamagedByRadiation(float aRadsMagnitude);

    BSGFxShaderFXTarget  RadsNumber_tf;     // +0xf8
    BSGFxShaderFXTarget  RADS_tf;           // +0x1a8
    BSGFxShaderFXTarget  RadsIcon_mc;       // +0x258
    BSStaticStringT<16>  CurrentRadsText;   // +0x308
};

inline float Clamp(float aValue, float aMin, float aMax)
{
    if (aValue > aMax)
        return aMax;
    if (aValue < aMin)
        return aMin;
    return aValue;
}

// src: PC_PDB_2019 0x140aa76e0
void HUDRadiationMeter::OnDamagedByRadiation(float aRadsMagnitude)
{
    BSStringT<char, 16, FixedLengthMemoryManagementPol> nextRadsText;
    float sign = aRadsMagnitude > 0.0f ? 1.0f : -1.0f;
    float magnitude = Clamp(fabsf(aRadsMagnitude), 0.0f, 9999.0f);
    if (magnitude >= 1.0f)
        nextRadsText.SPrintF("%+.0f", floorf(magnitude * sign));
    else
        nextRadsText.SPrintF("<%.0f", sign);

    if (CurrentRadsText != nextRadsText.c_str()) {
        CurrentRadsText.Set(nextRadsText.c_str());
        RadsNumber_tf.SetText(CurrentRadsText.c_str());
    }
}
}   // namespace f4m_140aa76e0
