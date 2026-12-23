#include "f4_common.h"
#include "TESForm.h"

struct FORM {
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned short sFormVersion;
    unsigned short sVCVersion;
};

extern unsigned int DAT_1436d6810;

bool FUN_1401547e0(const TESForm* form, unsigned int aiFormID);

class TESObjectCELL : public TESForm {
public:
    bool FUN_1401547e0(unsigned int aiFormID) const;  // src: PC_PDB_2019 name TESForm::FormIDMatchesWithoutIndex
};

class NavMesh : public TESForm {
public:
    TESObjectCELL* FUN_14073dab0();  // src: PC_PDB_2019 name NavMesh::GetSaveParentCell
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

// src: PC_PDB_2019 0x140749df0
bool NavMesh::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810) {
        TESObjectCELL* cell = FUN_14073dab0();
        unsigned int groupType = apGroupFORM->iFormID;
        if (groupType == 6 || groupType - 8 <= 1) {
            if (groupType != 6 || abAllowParentGroups) {
                if (cell->FUN_1401547e0(apGroupFORM->flags))
                    result = apGroupFORM->iFormID != 8;
            }
        } else if (abAllowParentGroups) {
            result = cell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
        }
    }
    return result;
}
