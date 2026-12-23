// src/f4staging/f4blk_140110000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401186f0
namespace f4m_1401186f0 {
extern "C" void FUN_14012e8b0(void* self, uint8_t flag);
extern "C" void FUN_140132430(void* self);

struct Node_1401186f0 {
    Node_1401186f0* unk00;
    Node_1401186f0* unk08;
};

extern "C" void FUN_1401186f0(void* self, uint8_t flag)
{
    Node_1401186f0* node = reinterpret_cast<Node_1401186f0*>(reinterpret_cast<uint8_t*>(self) + 0xFB0);
    if (node != nullptr) {
        do {
            Node_1401186f0* cur = node->unk00;
            if (cur == nullptr) {
                break;
            }
            FUN_14012e8b0(cur, flag);
            if (flag != 0) {
                FUN_140132430(cur);
            }
            node = node->unk08;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1401186f0

// @f4 0x140118750
namespace f4m_140118750 {
// Record header of a file being read.  src: CommonLibF4
struct FORM {
    unsigned int form;              // 00
    unsigned int length;            // 04
    unsigned int flags;             // 08
    unsigned int iFormID;           // 0C
    unsigned int versionControl;    // 10
    unsigned short formVersion;     // 14
    unsigned short vcVersion;       // 16
};

struct TESFile {
    char pad_0000[0x29C];
    FORM m_currentform;             // 29C  src: CommonLibF4
    char pad_02B4[0x0C];
    unsigned int m_fileoffset;      // 2C0  src: CommonLibF4
};

struct TESWorldSpace;

struct TESObjectCELL {
    char pad_00[0x40];
    unsigned short sCellFlags;      // 40  src: PDB 1.10.155
};

struct TESForm;

struct TESDataHandler {
    char pad_0000[0x1012];
    unsigned __int8 ucGameSettingsLoadState;  // 1012  src: PDB 1.10.155

    unsigned __int8 ConstructObjectList(TESFile* pFile, bool abNoExistingForms);  // src: PDB 1.10.155
};

struct BSReadWriteLock {
    unsigned int uiWriterThread;
};

// The base-form-component vtable, modelled up to the slot that returns the editor ID.
class TESFormVtbl60 {
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
    virtual void slot52() {}
    virtual void slot53() {}
    virtual void slot54() {}
    virtual void slot55() {}
    virtual void slot56() {}
    virtual void slot57() {}
    virtual const char* GetFormEditorID() { return ""; }  // 1D0, slot 3A  src: CommonLibF4
};

struct TESForm : TESFormVtbl60 {
    char pad_08[0x12];
    unsigned __int8 cFormType;      // 1A  src: PDB 1.10.155
};

// Globals.  src: PDB 1.10.155
extern TESObjectCELL* DAT_1458d3070;             // pLastLoadedCell
extern TESWorldSpace* DAT_1458d3078;             // pLastLoadedWorld
extern unsigned int DAT_1436d6f60;               // formEnumString[80].iFormString
extern unsigned int DAT_1458d305c;               // iFormsLoaded
extern void* DAT_1458d36d0;                      // TESForm::pAllFormsByEditorID
extern BSReadWriteLock DAT_1458d4138;            // TESForm::AllFormsEditorIDMapLock

// Callees.  src: PDB 1.10.155
extern bool FUN_14012e470(TESFile* pFile, int aeAccessMode, bool abLock);
extern void FUN_14011dd10(TESFile* pFile);
extern bool FUN_140132100(TESFile* pFile);
extern void FUN_1401b3db0(TESFile* pFile);
extern int FUN_1401312a0(TESFile* pFile);
extern bool FUN_140119d70(TESDataHandler* pHandler, TESFile* pFile, FORM* pCurrentForm);
extern bool FUN_140130b90(TESFile* pFile);
extern void FUN_140132f40(TESFile* pFile, unsigned int auiOffset, unsigned int auiLength);
extern void FUN_140492370(TESWorldSpace* pWorld, TESFile* pFile, unsigned int auiOffset);
extern void FUN_1403bb970(TESObjectCELL* pCell, TESFile* pFile, unsigned int auiOffset);
extern bool FUN_140118c50(TESDataHandler* pHandler, TESFile* pFile, bool abNoExistingForms, TESObjectCELL* apOldForm, bool abIgnoreMissingLastLoadedCell);
extern TESForm* FUN_140152c90(unsigned int auiFormID);
extern void FUN_14012c7c0(void* pMap, const char* apEditorID, TESForm* pForm);
extern void FUN_141b109b0(BSReadWriteLock* pLock);
extern void FUN_141b10c00(BSReadWriteLock* pLock);
extern bool FUN_140130f70(TESFile* pFile, bool abSkipIgnored);
extern void FUN_14012e8b0(TESFile* pFile, bool abForceClose);

// TESDataHandler::ConstructObjectList  src: PDB 1.10.155
unsigned __int8 TESDataHandler::ConstructObjectList(TESFile* pFile, bool abNoExistingForms)
{
    unsigned __int8 ucOk;        // 1 when every record was handled  src: PDB 1.10.155
    bool abAdvanceForm;          // skip this record's payload and step on  src: PDB 1.10.155
    bool abReadForm;             // false ends the loop  src: PDB 1.10.155
    unsigned int iFormID;        // current record's form ID  src: PDB 1.10.155
    TESForm* pForm;              // created form, looked up by ID  src: PDB 1.10.155
    TESForm* pCreated;           // same pointer, kept for the map insert  src: reasoned
    int cFormType;               // the created form's type  src: PDB 1.10.155
    const char* pEditorID;       // the created form's editor ID  src: PDB 1.10.155
    const char* pKey;            // editor ID used as the map key  src: reasoned

    FUN_14012e470(pFile, 0, false);
    FUN_14011dd10(pFile);
    ucOk = 1;
    DAT_1458d3070 = nullptr;
    DAT_1458d3078 = nullptr;
    if ( FUN_140132100(pFile) )
        FUN_1401b3db0(pFile);
    this->ucGameSettingsLoadState = 0;
    do
    {
        abAdvanceForm = 1;
        abReadForm = true;
        if ( FUN_1401312a0(pFile) == 2 )
        {
            FORM* pCurrentForm = &pFile->m_currentform;
            if ( pCurrentForm->iFormID == 0 && pCurrentForm->flags == DAT_1436d6f60 )
            {
                DAT_1458d3070 = nullptr;
                DAT_1458d3078 = nullptr;
            }
            if ( !FUN_140119d70(this, pFile, pCurrentForm) )
            {
                abAdvanceForm = 0;
                if ( !FUN_140130b90(pFile) )
                    abReadForm = false;
            }
        }
        else if ( FUN_1401312a0(pFile) == 0x59 )
        {
            iFormID = pFile->m_currentform.iFormID;
            if ( iFormID == -1 )
            {
                abAdvanceForm = 0;
                abReadForm = false;
            }
            else if ( iFormID == -2 )
            {
                FUN_140132f40(pFile, pFile->m_fileoffset + 24, pFile->m_currentform.length);
                abAdvanceForm = 0;
                abReadForm = false;
            }
            else if ( DAT_1458d3078 != nullptr )
            {
                FUN_140492370(DAT_1458d3078, pFile, iFormID - pFile->m_fileoffset + 24);
            }
            else if ( DAT_1458d3070 != nullptr && (DAT_1458d3070->sCellFlags & 1) != 0 )
            {
                FUN_1403bb970(DAT_1458d3070, pFile, iFormID);
            }
        }
        else if ( !FUN_140118c50(this, pFile, abNoExistingForms, nullptr, false) )
        {
            ucOk = 0;
        }
        else
        {
            pForm = FUN_140152c90(pFile->m_currentform.iFormID);
            pCreated = pForm;
            if ( pForm != nullptr )
            {
                cFormType = pForm->cFormType;
                if ( cFormType != 45 && (unsigned int)(cFormType - 64) > 9 )
                {
                    pEditorID = pForm->GetFormEditorID();
                    pKey = pEditorID;
                    if ( pEditorID != nullptr && *pEditorID != 0 )
                    {
                        FUN_141b109b0(&DAT_1458d4138);
                        FUN_14012c7c0(DAT_1458d36d0, pKey, pCreated);
                        FUN_141b10c00(&DAT_1458d4138);
                    }
                }
            }
        }
        ++DAT_1458d305c;
        if ( abAdvanceForm != 0 )
            abReadForm = FUN_140130f70(pFile, true);
    }
    while ( abReadForm );
    FUN_14012e8b0(pFile, false);
    return ucOk;
}
}   // namespace f4m_140118750
