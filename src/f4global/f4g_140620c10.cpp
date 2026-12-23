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

bool FUN_1401547e0(const TESForm* apForm, unsigned int auiFormID);

class TESTopic : public TESForm {
};

class TESTopicInfo : public TESForm {
public:
	TESTopic* pParentTopic;

	bool FUN_140620c10(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

// src: PC_PDB_2019 0x140620c10
bool TESTopicInfo::FUN_140620c10(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
	bool bBelongs = false;
	if (apGroupFORM && apGroupFORM->form == DAT_1436d6810) {
		TESTopic* pTopic = pParentTopic;
		if (pTopic) {
			if (abAllowParentGroups)
				bBelongs = pTopic->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
			if (!bBelongs && apGroupFORM->iFormID == 7 && FUN_1401547e0(pTopic, apGroupFORM->flags))
				bBelongs = true;
		}
	}
	return bBelongs;
}
