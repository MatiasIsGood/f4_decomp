// src/f4staging/f4blk_1406f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406faf80
namespace f4m_1406faf80 {
// addr: 0x1406faf80
// src: PC_PDB_2019 0x1406faf80
// src: public symbol name, PC_PDB_2019 0x1406faf80

struct TESForm_1406faf80
{
    void** vtbl;
    uint8_t pad08[0x12];
    uint8_t cFormType;
};

struct BGSKeywordForm_1406faf80
{
    void** vtbl;
};

struct TESObjectREFR_1406faf80
{
    uint8_t pad00[0x50];
    BGSKeywordForm_1406faf80 keywordForm;
    uint8_t pad58[0x88];
    TESForm_1406faf80* pBaseObject;
};

struct ListVisitor_1406faf80
{
    bool* pbResult;
    TESObjectREFR_1406faf80* pRef;
};

extern "C" void FUN_1406fbe20(TESForm_1406faf80* apList, ListVisitor_1406faf80* apVisitor);

// IsTargetRefAllowed
bool FUN_1406faf80(TESObjectREFR_1406faf80* apRef, TESForm_1406faf80* apAllowedTargetDefinition, bool abRecurseIntoLists)
{
    bool bresult = false;
    if (apAllowedTargetDefinition) {
        if (((bool (*)(TESForm_1406faf80*))apAllowedTargetDefinition->vtbl[0x170 / 8])(apAllowedTargetDefinition)) {
            bresult = apRef->pBaseObject == apAllowedTargetDefinition;
            return bresult;
        }
        uint8_t formType = apAllowedTargetDefinition->cFormType;
        if (formType == 4) {
            return ((bool (*)(BGSKeywordForm_1406faf80*, TESForm_1406faf80*, void*))apRef->keywordForm.vtbl[1])(&apRef->keywordForm, apAllowedTargetDefinition, 0);
        }
        if (abRecurseIntoLists && formType == 0x5E) {
            ListVisitor_1406faf80 visitor;
            visitor.pbResult = &bresult;
            visitor.pRef = apRef;
            FUN_1406fbe20(apAllowedTargetDefinition, &visitor);
        }
        return bresult;
    }
    return false;
}
}   // namespace f4m_1406faf80
