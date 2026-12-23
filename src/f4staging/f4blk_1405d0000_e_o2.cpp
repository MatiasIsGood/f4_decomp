// src/f4staging/f4blk_1405d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405de450
namespace f4m_1405de450 {
class TESDataHandler;
class TESFile;
class TESFileArray;
class TESForm;
template <class T> class BSScrapArray;

extern unsigned int FUN_140150ef0(const TESFileArray* self, TESFile* apFile) throw();
extern TESFile* FUN_1401322b0(TESFile* self, unsigned int auiBufferSize) throw();
extern bool FUN_14012ed60(TESFile* self) throw();
extern bool FUN_14012e470(TESFile* self, int accessmode, bool lock) throw();
extern bool FUN_140130a20(TESFile* self, TESForm* apForm) throw();
extern bool FUN_140130f70(TESFile* self, bool abSkipIgnored) throw();
extern bool FUN_140132000(const TESFile* self) throw();
extern bool FUN_140131330(TESFile* self, unsigned int newoffset) throw();
extern bool FUN_1401332a0(unsigned int aiID, TESFile* apFile) throw();
extern bool FUN_140118c50(TESDataHandler* self, TESFile* pFile, bool abNoExistingForms, TESForm* apOldForm, bool abIgnoreMissingLastLoadedCell) throw();
extern TESForm* FUN_140152c90(unsigned int aiSearchID) throw();
extern unsigned int FUN_14041a1f0(BSScrapArray<TESForm*>& arArray, TESForm* const& arValue) throw();

// Record type signatures read at startup.
extern unsigned DAT_1436d6810;
extern unsigned DAT_1436d6f30;
extern unsigned DAT_1436d6f48;
extern unsigned DAT_1436d7038;
extern unsigned DAT_1436d7308;
extern unsigned DAT_1436d73b0;
extern TESDataHandler* DAT_1458cf080;

class TESFileArray {
public:
    unsigned IndexInArray(TESFile* apFile) const throw() { return FUN_140150ef0(this, apFile); }
    TESFile** data;
    unsigned size;
};

class TESFile {
public:
    TESFile* GetThreadSafeFile(unsigned auiBufferSize) throw() { return FUN_1401322b0(this, auiBufferSize); }
    bool IsOpen() throw() { return FUN_14012ed60(this); }
    bool OpenTES(int accessmode, bool lock) throw() { return FUN_14012e470(this, accessmode, lock); }
    bool FindForm(TESForm* apForm) throw() { return FUN_140130a20(this, apForm); }
    bool NextForm(bool abSkipIgnored) throw() { return FUN_140130f70(this, abSkipIgnored); }
    bool GetOptimizedFile() const throw() { return FUN_140132000(this); }
    bool SetOffset(unsigned newoffset) throw() { return FUN_140131330(this, newoffset); }

    char pad000[0x29c];
    unsigned uiFormType;
    char pad2a0[8];
    unsigned uiFormID;
};

class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* pSourceFiles;
    char pad10[0x0a];
    unsigned char formType;
};

class TESQuest : public TESForm {
public:
    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedFormsA);
};

// src: PC_PDB_2019 0x1405de450
void TESQuest::LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedFormsA)
{
    TESFileArray* files = pSourceFiles;
    if (!files)
        return;
    unsigned count = files->size;
    if (files->IndexInArray(apFile) == count)
        return;
    TESFile* file = apFile->GetThreadSafeFile(0x4000);
    if (!file)
        return;
    if (!file->IsOpen() && !file->OpenTES(0, false))
        return;
    if (!file->FindForm(this) || !file->NextForm(true))
        return;
    if (file->GetOptimizedFile() && file->uiFormType == DAT_1436d7038)
        file->SetOffset(file->uiFormID);
    if (file->uiFormType != DAT_1436d6810 || file->uiFormID != 10 || !file->NextForm(true))
        return;
    for (;;) {
        unsigned type = file->uiFormType;
        if (type == DAT_1436d6f48 || type == DAT_1436d6f30 || type == DAT_1436d7308 || type == DAT_1436d73b0) {
            if (FUN_1401332a0(file->uiFormID, file) || file->uiFormType == DAT_1436d6f30) {
                if (FUN_140118c50(DAT_1458cf080, file, false, 0, false)) {
                    TESForm* plastloaded = FUN_140152c90(file->uiFormID);
                    if (plastloaded && plastloaded->formType != 0x4f)
                        FUN_14041a1f0(arLoadedFormsA, plastloaded);
                }
            }
            file->NextForm(true);
        } else if ((type == DAT_1436d6810 && file->uiFormID == 7) || (type != DAT_1436d6810 && type == DAT_1436d7038)) {
            file->NextForm(true);
        } else {
            return;
        }
    }
}
}   // namespace f4m_1405de450
