// src/f4staging/f4blk_140370000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140374f70
namespace f4m_140374f70 {
// src: PC_PDB_2019 0x140374f70

extern SettingT<GameSettingCollection> fLargeRefMinSize;

class NiPoint3
{
public:
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

enum FORM_TYPE
{
    FORM_TYPE_STAT = 0x24
};

class TESForm
{
public:
    char padding_0[0x1a];
    unsigned char eFormType;
};

class TESBoundObject : public TESForm
{
public:
    float GetBoundSize() const;
};

class BGSPrimitive
{
public:
    char padding_0[0xc];
    NiPoint3 kRadii;
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};

struct OBJ_REFR
{
    char padding_0[0x20];
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    float GetScale() const;

    char padding_0[0xc0];
    OBJ_REFR data;
    char padding_e8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
};

class BGSLargeRefData
{
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
};

bool BGSLargeRefData::IsLargeRef(TESObjectREFR* apRef)
{
    bool bLargeRef = false;
    if (apRef && apRef->data.pObjectReference && apRef->data.pObjectReference->eFormType == FORM_TYPE_STAT)
    {
        float fSize;
        BGSPrimitive* pPrimitive = apRef->spExtraList->GetPrimitive();
        if (pPrimitive)
            fSize = pPrimitive->kRadii.Length();
        else
            fSize = apRef->data.pObjectReference->GetBoundSize() * apRef->GetScale();

        if (fSize > fLargeRefMinSize.uValue.f)
            bLargeRef = true;
    }
    return bLargeRef;
}
}   // namespace f4m_140374f70
