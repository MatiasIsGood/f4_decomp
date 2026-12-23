// src/f4staging/f4blk_140e90000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140e9ea70
namespace f4m_140e9ea70 {
// addr: 0x140e9ea70
// src: PC_PDB_2019 0x140e9ea70
// src: public symbol name, PC_PDB_2019 0x140e9ea70

struct TESImageSpaceModifier_140e9ea70;

// ImageSpaceModifierInstanceForm
struct ImageSpaceModifierInstanceForm_140e9ea70
{
    char pad00[0x10];
    float strength;
};

// Trigger
ImageSpaceModifierInstanceForm_140e9ea70* FUN_140396840(TESImageSpaceModifier_140e9ea70* aModifier, float aValue, void* aTarget);

// Stop
void FUN_140396c50(TESImageSpaceModifier_140e9ea70* aModifier);

// FormatTextBuffer
int FUN_1400431d0(char* aBuffer, unsigned __int64 aBufferSize, const char* aFormat, ...);

// Look up image space modifier by editor id
TESImageSpaceModifier_140e9ea70* FUN_140152eb0(char* aEditorID);

// PlayerCharacter
struct PlayerCharacter_140e9ea70
{
    char pad00[0x780];
    BSTArrayHeapAllocator modifierStorage;
    BSTArrayBase modifierCount;
    BSTArrayHeapAllocator instanceStorage;
    BSTArrayBase instanceCount;
};

// PlayerCharacter::UpdateISM
void FUN_140e9ea70(PlayerCharacter_140e9ea70* pThis, unsigned short aIndex, float afValue)
{
    if (aIndex >= pThis->modifierCount.size)
        return;

    if (((TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data)[aIndex] == 0 && afValue != 0.0f) {
        char buffer[0x20];
        FUN_1400431d0(buffer, 0x20, "Animation_%02u", aIndex);
        TESImageSpaceModifier_140e9ea70** slot = (TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data;
        slot[aIndex] = FUN_140152eb0(buffer);
    }

    ImageSpaceModifierInstanceForm_140e9ea70** instances = (ImageSpaceModifierInstanceForm_140e9ea70**)pThis->instanceStorage.data;
    ImageSpaceModifierInstanceForm_140e9ea70* instance = instances[aIndex];
    if (instance == 0) {
        TESImageSpaceModifier_140e9ea70** modifiers = (TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data;
        if (((void**)pThis->modifierStorage.data)[aIndex] == instance || afValue == 0.0f)
            return;
        instances[aIndex] = FUN_140396840(modifiers[aIndex], afValue, 0);
    } else {
        instance->strength = afValue;
        if (afValue == 0.0f) {
            FUN_140396c50(((TESImageSpaceModifier_140e9ea70**)pThis->modifierStorage.data)[aIndex]);
            ((ImageSpaceModifierInstanceForm_140e9ea70**)pThis->instanceStorage.data)[aIndex] = 0;
        }
    }
}
}   // namespace f4m_140e9ea70
