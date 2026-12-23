// src/f4staging/f4blk_140160000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14016a290
namespace f4m_14016a290 {
extern "C" {
extern const float DAT_142c4b1f0;
extern unsigned __int64 DAT_145aa4388;

char FUN_140666520(__int64);  // MenuGameSettings::IsStimpak
char FUN_140666540(__int64);  // MenuGameSettings::IsRepairKit
int  FUN_140eb06b0(__int64);  // PlayerCharacter::GetDifficultyLevel
}

struct TBO_InstanceData  // src: PDB 1.10.155
{
    const void* vtable;
};

struct TESForm  // src: PDB 1.10.155
{
    void* vtable;                    // 0x00 BaseFormComponent
    float sourceWeight;              // 0x08 SourceFiles.pArray
    unsigned int sourcePad;          // 0x0c
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a
};

struct FloatField
{
    float value;
};

class TESWeightForm
{
public:
    // src: PC_PDB_2019 0x14016a290
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apData);
};

float TESWeightForm::GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apData) // src: PC_PDB_2019 0x14016a290
{
    typedef float (*GetWeightProc)(const TBO_InstanceData*);

    float weight = DAT_142c4b1f0;
    if (apData != nullptr)
    {
        weight = ((GetWeightProc)((const void**)apData->vtable)[13])(apData);
        if (weight != DAT_142c4b1f0)
            goto done;
    }
    else
    {
        weight = DAT_142c4b1f0;
    }

    if (apForm == nullptr)
        goto done;

    const TESForm* sub = nullptr;

    switch (apForm->cFormType)
    {
    case 0x32:
        weight = ((const FloatField*)((const char*)apForm + 0x70))->value;
        break;
    case 0x21:
        sub = (const TESForm*)((const char*)apForm + 0x120);
        break;
    case 0x30:
        if (FUN_140eb06b0(DAT_145aa4388) != 6 &&
            (FUN_140666520((__int64)apForm) || FUN_140666540((__int64)apForm)))
        {
            weight = 0.0f;
            break;
        }
        sub = (const TESForm*)((const char*)apForm + 0x138);
        break;
    case 0x2B:
        weight = ((const FloatField*)((const char*)apForm + 0x284))->value;
        break;
    case 0x1D:
        weight = ((const FloatField*)((const char*)apForm + 0x290))->value;
        break;
    case 0x1A:
        sub = (const TESForm*)((const char*)apForm + 0x198);
        break;
    case 0x1E:
    case 0x23:
    case 0x2F:
    case 0x36:
        sub = (const TESForm*)((const char*)apForm + 0xd8);
        break;
    case 0x1F:
    case 0x22:
        sub = (const TESForm*)((const char*)apForm + 0xd0);
        break;
    case 0x2C:
        if (FUN_140eb06b0(DAT_145aa4388) != 6)
        {
            weight = 0.0f;
            break;
        }
        sub = (const TESForm*)((const char*)apForm + 0x150);
        break;
    }
    if (sub != nullptr)
        weight = sub->sourceWeight;
done:
    return weight;
}
}   // namespace f4m_14016a290
