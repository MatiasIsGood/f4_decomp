// src/f4staging/f4blk_140cd0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140cde4f0
namespace f4m_140cde4f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_SAVELOAD = 0x58 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

class TESForm;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;

class BGSChangeFlags {
public:
    uint32_t uiFlags;
};

class BGSUnloadedFormBuffer {
public:
    void Save(BGSSaveLoadFile* apFile, uint32_t auiFormID, BGSChangeFlags aFlags);

    void* pBuffer;
};

class BGSFormChanges {
public:
    BGSFormChanges() { ChangeFlags.uiFlags = 0; UnloadedBuffer.pBuffer = 0; }

    BGSChangeFlags ChangeFlags;
    BGSUnloadedFormBuffer UnloadedBuffer;
};

class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual bool FindInFileFast(BGSSaveFormBuffer* apBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    char pad008[0x12];
    uint8_t cFormType;
};

enum ENUM_FORM_ID {};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveFormHeader {
public:
    uint8_t cRefID[3];
    BGSChangeFlags ChangeFlags;
    uint8_t cFormIDType;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();

    void Save(BGSSaveLoadFile* apFile, bool abCompress);
    void SetHeader(uint32_t auiFormID, BGSChangeFlags aFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);

    BGSSaveFormHeader Header;
    char pad023[5];
    TESForm* pForm;
    char pad030[8];
};

class BGSSaveLoadFile {
public:
    uint64_t Write(const void* apData, uint64_t auiSize);
    uint32_t GetFilePosition();

    char pSaveFileName[260];
};

void FUN_140cd9e00(BGSSaveLoadFile* apFile, void* apData, uint32_t auiSize);
void FUN_140cda530(BGSSaveLoadFile* apFile, uint32_t auiPosition);
const char* GetBuildVersion();
void SaveGameStringToFile(BGSSaveLoadFile* apFile, const char* apString);
void SaveGameWarning(const char* apFormat, ...);

class BGSSaveLoadManager {
public:
    void GetFullFileName(const char* apFileName, char* apFullName);
    uint8_t GetMinorVersion();
    void GetVersionInfo(char* apBuffer, uint32_t auiSize);
};

extern BGSSaveLoadManager* DAT_145a735c8;

class BGSSaveLoadGlobalData {
public:
    static uint32_t SaveGlobalDataRange(BGSSaveLoadFile* apFile, uint32_t auiFirst, uint32_t auiLast);
};

enum INITIAL_DATA_TYPE {};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apBuffer, TESForm* apForm, BGSChangeFlags aFlags);
};

class BGSSaveLoadHistory {
public:
    void AddNote(const char* apFormat, ...);
    void Save(BGSSaveLoadFile* apFile);

    char pad000[0x18];
};

class BGSSaveLoadFormIDMap {
public:
    void Save(BGSSaveLoadFile* apFile);

    char pad000[0x68];
};

class Main {
public:
    static bool CheckForExit();
};

struct SaveForm {
    uint32_t uiChangeFlags;
    uint32_t uiFormID;
};

struct GatherSaveFormsFunctor {
    GatherSaveFormsFunctor(uint32_t auiCount) : SaveForms(auiCount) {}

    BSScrapArray<SaveForm> SaveForms;
};

int FUN_140ce0570(const SaveForm& aLeft, const SaveForm& aRight);
uint32_t FUN_140ce08e0(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);
void FUN_140ce09b0(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);

class BGSSaveLoadChangesMap {
public:
    bool GetChanges(uint32_t auiFormID, BGSFormChanges& aChanges);
    void SetChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);
    bool RemoveChanges(uint32_t auiFormID);
    bool RemoveChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);

    uint32_t GetCount() const { return uiCapacity - uiFree; }

    void* pVtable;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
};

void FUN_140ce1200(void* apTable, GatherSaveFormsFunctor& aFunctor);

struct SaveFileInfo {
    uint32_t uiFormIDArrayCountOffset;
    uint32_t uiUnknownTable3Offset;
    uint32_t uiGlobalDataTable1Offset;
    uint32_t uiGlobalDataTable2Offset;
    uint32_t uiChangedFormsOffset;
    uint32_t uiGlobalDataTable3Offset;
    uint32_t uiGlobalDataTable1Count;
    uint32_t uiGlobalDataTable2Count;
    uint32_t uiGlobalDataTable3Count;
    uint32_t uiChangedFormCount;
    uint32_t uiUnused[15];
};

class BGSSaveLoadGame {
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
    void SaveGame(BGSSaveLoadFile* apFile, bool aCompress);

public:
    char pad000[0x30];
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    char pad098[0x220];
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    char pad338[0x18];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

void BGSSaveLoadGame::SaveGame(BGSSaveLoadFile* apFile, bool aCompress)
{
    AutoMemContext context(MEM_CONTEXT_SAVELOAD, false, 0, 0);
    iGlobalFlags |= 4;

    char psaveFileName[260];
    char pversionInfo[260];
    DAT_145a735c8->GetFullFileName(apFile->pSaveFileName, psaveFileName);
    DAT_145a735c8->GetVersionInfo(pversionInfo, 260);
    History.AddNote("***Saving game: %s (%s)", psaveFileName, pversionInfo);

    uint8_t cminorVersion = DAT_145a735c8->GetMinorVersion();
    FUN_140cd9e00(apFile, &cminorVersion, 1);
    SaveGameStringToFile(apFile, GetBuildVersion());
    SavePluginList(apFile);

    uint32_t uiInfoPosition = apFile->GetFilePosition();
    SaveFileInfo formInfo;
    memset(&formInfo, 0, sizeof(formInfo));
    apFile->Write(&formInfo, sizeof(formInfo));

    formInfo.uiGlobalDataTable1Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable1Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 0, 12);
    formInfo.uiGlobalDataTable2Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable2Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 100, 118);
    formInfo.uiChangedFormsOffset = apFile->GetFilePosition();

    BGSSaveFormBuffer saveFormBuffer;
    GatherSaveFormsFunctor saveFormsFunctor(pChangesMap->GetCount());
    FUN_140ce1200(&pChangesMap->uiPad08, saveFormsFunctor);

    BSScrapArray<SaveForm>& forms = saveFormsFunctor.SaveForms;
    if (forms.size > 1) {
        uint32_t uiLast = forms.size - 1;
        if (uiLast != 0) {
            uint32_t uiPivot = FUN_140ce08e0(forms, FUN_140ce0570, 0, uiLast);
            if (uiPivot != 0)
                FUN_140ce09b0(forms, FUN_140ce0570, 0, uiPivot - 1);
            if (uiPivot < forms.size - 1)
                FUN_140ce09b0(forms, FUN_140ce0570, uiPivot + 1, uiLast);
        }
    }

    for (uint32_t i = 0; i < forms.size; ++i) {
        Main::CheckForExit();
        uint32_t uiFormID = forms[i].uiFormID;
        BGSFormChanges changes;
        pChangesMap->GetChanges(uiFormID, changes);
        if (changes.UnloadedBuffer.pBuffer) {
            changes.UnloadedBuffer.Save(apFile, uiFormID, changes.ChangeFlags);
            ++formInfo.uiChangedFormCount;
        } else {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            if (pForm) {
                saveFormBuffer.uiBufferPosition = 0;
                ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
                saveFormBuffer.SetHeader(uiFormID, changes.ChangeFlags, eFormType, DAT_145a735c8->GetMinorVersion());
                saveFormBuffer.pForm = pForm;
                if (!pForm->FindInFileFast(&saveFormBuffer)) {
                    pChangesMap->RemoveChanges(uiFormID);
                } else {
                    uint32_t uiAdded = saveFormBuffer.Header.ChangeFlags.uiFlags & ~changes.ChangeFlags.uiFlags;
                    if (uiAdded) {
                        changes.ChangeFlags.uiFlags |= uiAdded;
                        pChangesMap->SetChangeFlags(uiFormID, changes.ChangeFlags);
                    }
                    BGSChangeFlags removed;
                    removed.uiFlags = changes.ChangeFlags.uiFlags & ~saveFormBuffer.Header.ChangeFlags.uiFlags;
                    if (removed.uiFlags && pChangesMap->RemoveChangeFlags(uiFormID, removed))
                        continue;
                    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, pForm, changes.ChangeFlags);
                    pForm->SaveGame(&saveFormBuffer);
                    saveFormBuffer.Save(apFile, aCompress);
                    ++formInfo.uiChangedFormCount;
                }
            } else {
                SaveGameWarning("Could not find form %08X with change flags %08X during BGSSaveLoadGame::SaveGame()", uiFormID, changes.ChangeFlags.uiFlags);
            }
        }
    }

    formInfo.uiGlobalDataTable3Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable3Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 1000, 1008);
    formInfo.uiFormIDArrayCountOffset = apFile->GetFilePosition();
    FormIDMap.Save(apFile);
    WorldspaceFormIDMap.Save(apFile);
    formInfo.uiUnknownTable3Offset = apFile->GetFilePosition();
    History.AddNote("---Finished saving game: %s", psaveFileName);
    History.Save(apFile);
    FUN_140cda530(apFile, uiInfoPosition);
    apFile->Write(&formInfo, sizeof(formInfo));
    iGlobalFlags &= ~4;
}
}   // namespace f4m_140cde4f0
