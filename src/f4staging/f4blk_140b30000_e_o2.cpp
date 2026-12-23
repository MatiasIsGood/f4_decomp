// src/f4staging/f4blk_140b30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b3e2c0
namespace f4m_140b3e2c0 {
struct StateRequest_140b3e2c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t mode;
};

extern void* DAT_145a5f668;

bool FUN_141b2bf70(void* object);

bool FUN_140b3e2c0(void* unused, StateRequest_140b3e2c0* request)
{
    if ((request->mode & 0xfffffffb) != 0)
    {
        if (request->mode == 1)
        {
            if (FUN_141b2bf70(DAT_145a5f668))
                return false;
        }
        else
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140b3e2c0

// @f4 0x140b3ef50
namespace f4m_140b3ef50 {
extern void* DAT_145ac64f0;

void FUN_140d5e870(void*);

int FUN_140b3ef50()
{
    FUN_140d5e870(DAT_145ac64f0);
    return 0;
}
}   // namespace f4m_140b3ef50

// @f4 0x140b3ef70
namespace f4m_140b3ef70 {
// Registers the character editing menu's script callbacks by name, each with its own index.

struct CharacterMenu_140b3ef70;

void FUN_142110390(CharacterMenu_140b3ef70* menu, const char* name, uint32_t index);

void FUN_140b3ef70(CharacterMenu_140b3ef70* menu)
{
    FUN_142110390(menu, "ConfirmAndCloseMenu", 0);
    FUN_142110390(menu, "ChangeSex", 1);
    FUN_142110390(menu, "ChangeCharacterPreset", 2);
    FUN_142110390(menu, "HighlightBoneRegion", 3);
    FUN_142110390(menu, "ClearBoneRegionTint", 4);
    FUN_142110390(menu, "ChangeBoneRegionAxis", 5);
    FUN_142110390(menu, "ChangeBoneRegionMorphSlider", 6);
    FUN_142110390(menu, "ChangePreset", 7);
    FUN_142110390(menu, "ChangePresetIntensity", 8);
    FUN_142110390(menu, "GetLastCharacterPreset", 9);
    FUN_142110390(menu, "StartBodyEdit", 10);
    FUN_142110390(menu, "EndBodyEdit", 11);
    FUN_142110390(menu, "SetSculptMode", 12);
    FUN_142110390(menu, "SetFeatureMode", 13);
    FUN_142110390(menu, "SetBumpersRepeat", 14);
    FUN_142110390(menu, "ChangeBeard", 15);
    FUN_142110390(menu, "ChangeHairStyle", 16);
    FUN_142110390(menu, "ChangeHairColor", 17);
    FUN_142110390(menu, "ChangeColor", 18);
    FUN_142110390(menu, "GetStepperMax", 19);
    FUN_142110390(menu, "GetStepperCurrent", 20);
    FUN_142110390(menu, "NotifyForWittyBanter", 21);
    FUN_142110390(menu, "SetHairHighlight", 22);
    FUN_142110390(menu, "CreateUndoPoint", 23);
    FUN_142110390(menu, "UndoLastAction", 24);
    FUN_142110390(menu, "CreateSavePoint", 25);
    FUN_142110390(menu, "LoadLastSave", 26);
    FUN_142110390(menu, "GetDetailIntensity", 27);
    FUN_142110390(menu, "SetDetailIntensity", 28);
    FUN_142110390(menu, "GetDetailColorCount", 29);
    FUN_142110390(menu, "GetDetailColor", 30);
    FUN_142110390(menu, "SetDetailColor", 31);
    FUN_142110390(menu, "ClearDetails", 32);
    FUN_142110390(menu, "ClearTemporaryDetail", 33);
    FUN_142110390(menu, "GetHasDetailsApplied", 34);
    FUN_142110390(menu, "GetFeatureData", 35);
    FUN_142110390(menu, "GetExtraGroupName", 36);
    FUN_142110390(menu, "ClearPickData", 37);
    FUN_142110390(menu, "WeightPointChange", 38);
}
}   // namespace f4m_140b3ef70
