#include "TESForm.h"
#include "MemoryManager.h"
#include <new>

class TESWorldSpace;
class TESObjectCELL;
class BGSLocation;
class IOManager;

enum MEM_CONTEXT {
    MEM_CONTEXT_WORLD = 0x67
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern TESWorldSpace* DAT_1458d3078;
extern IOManager* DAT_145fff088;

void FUN_140152150(TESForm* apForm);
void FUN_140152250(TESForm* apForm);
void FUN_140152bc0(TESForm* apForm);
TESFile* FUN_140153690(TESForm* apForm, int aiIndex);
}

struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT eNewContext) {
        m_eOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = eNewContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

struct Block64 {
    uint64_t Q0;
    uint64_t Q1;
    uint64_t Q2;
    uint64_t Q3;
    uint64_t Q4;
    uint64_t Q5;
    uint64_t Q6;
    uint64_t Q7;
};

struct Block512 {
    Block64 B0;
    Block64 B1;
    Block64 B2;
    Block64 B3;
    Block64 B4;
    Block64 B5;
    Block64 B6;
    Block64 B7;
};

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iForm;
    uint32_t iVersionControlID1;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

class TESFileArray {
public:
    TESFile** pData;
    uint32_t uiSize;
};

class TESFile {
public:
    bool GetMaster() const;
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);

    Block512 Chunk0;
    Block64 Chunk1;
    Block64 Chunk2;
    uint64_t Field280;
    uint64_t Field288;
    uint64_t Field290;
    uint32_t Field298;
    FORM m_currentform;
};

class TESDataHandler {
public:
    static bool LoadForm(TESForm* apForm, TESFile* apFile);
};

class BGSLocation {
public:
    void LoadLocation();
};

class IOManager {
public:
    void Pause();
    void Resume();

    Block512 S0;
    Block512 S1;
    Block512 S2;
    Block512 S3;
    Block512 S4;
    Block512 S5;
    Block512 S6;
    Block512 S7;
    Block512 S8;
    Block512 S9;
    uint64_t Field1400;
    uint64_t Field1408;
    uint64_t Field1410;
    uint64_t Field1418;
    uint32_t uiIOThreadID;
};

class BGSLargeRefData {
public:
    void PromoteLargeRefsForCell(TESObjectCELL* apCell);
};

class TESObjectCELL : public TESForm {
public:
    TESObjectCELL();

    BGSLocation* GetLocation();
    void CreateCellData();
    void SetDataCoord(int aiX, int aiY);
    void SetInterior(bool abInterior);
    void HandleExpiredReferences();
    void ClearPreCalcedData();
    bool LoadTempDataFromFile(TESFile* apFile);
    bool GetHasTempData();
    void SetHasTempData(bool abHasTempData);

    void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    uint64_t CellField20;
    uint64_t CellField28;
    uint64_t CellField30;
    uint64_t CellField38;
    uint8_t cCellFlags;
    uint8_t CellPad41;
    uint16_t CellPad42;
    uint32_t CellField44;
    Block64 CellChunk1;
    Block64 CellChunk2;
    TESWorldSpace* pWorldSpace;
    uint64_t CellFieldD0;
    uint64_t CellFieldD8;
    uint64_t CellFieldE0;
    uint32_t CellFieldE8;
    uint16_t CellFieldEC;
    uint16_t sLoadedCount;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* LoadCell(int aiInX, int aiInY);
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    bool AddCell(TESObjectCELL* apCell);
    void AssignPersistentRefsToCell(TESObjectCELL* apCell);
    TESObjectCELL* GetSkyCell();

    uint64_t WSField20;
    uint64_t WSField28;
    uint64_t WSField30;
    uint64_t WSField38;
    Block64 WSChunk1;
    Block64 WSChunk2;
    Block64 WSChunk3;
    Block64 WSChunk4;
    Block64 WSChunk5;
    Block64 WSChunk6;
    Block64 WSChunk7;
    Block64 WSChunk8;
    uint64_t WSField240;
    uint64_t WSField248;
    uint64_t WSField250;
    BGSLargeRefData LargeRefData;
};

// src: PC_PDB_2019 0x140492560
TESObjectCELL* TESWorldSpace::LoadCell(int aiInX, int aiInY) {
    AutoMemContext oMemContext(MEM_CONTEXT_WORLD);

    int32_t iX = static_cast<int16_t>(aiInX);
    uint32_t uiKey = (static_cast<uint32_t>(iX) << 16) | static_cast<uint16_t>(aiInY);
    TESObjectCELL* pCell = GetCellFromKey(uiKey);
    DAT_1458d3078 = this;

    if (pCell != NULL && pCell->GetHasTempData()) {
        return pCell;
    }

    bool bClearPreCalc;
    if (pCell != NULL &&
        FUN_140153690(pCell, -1) != NULL &&
        !FUN_140153690(pCell, -1)->GetMaster() &&
        pCell->sLoadedCount == 0) {
        bClearPreCalc = true;
    } else {
        bClearPreCalc = false;
    }

    bool bPausedIO;
    IOManager* pIOManager = DAT_145fff088;
    if (GetCurrentThreadId() != pIOManager->uiIOThreadID) {
        pIOManager->Pause();
        bPausedIO = true;
    } else {
        bPausedIO = false;
    }

    uint32_t uiFileCount = (SourceFiles.pArray != NULL) ? SourceFiles.pArray->uiSize : 0;
    for (uint32_t i = 0; i < uiFileCount; ++i) {
        TESFile* pFile = FUN_140153690(this, static_cast<int>(i))->GetThreadSafeFile(0x4000);
        if (pFile != NULL) {
            if (FindCellInFile(pFile, iX, static_cast<int16_t>(aiInY))) {
                if (pCell == NULL) {
                    pCell = new TESObjectCELL();
                    pCell->SetInterior(false);
                    pCell->CreateCellData();
                    pCell->SetDataCoord(iX, static_cast<int16_t>(aiInY));
                    AddCell(pCell);
                    TESDataHandler::LoadForm(pCell, pFile);
                } else if ((pFile->m_currentform.flags & 0x4000) == 0) {
                    FUN_140152250(pCell);
                    pCell->ClearData();
                    FUN_140152150(pCell);
                    pCell->InitializeData();
                    TESDataHandler::LoadForm(pCell, pFile);
                }
                pCell->LoadTempDataFromFile(pFile);
            }
        }
    }

    if (pCell != NULL) {
        pCell->SetHasTempData(true);
        FUN_140152bc0(pCell);
        AssignPersistentRefsToCell(pCell);
        pCell->HandleExpiredReferences();
    }

    if (bPausedIO) {
        DAT_145fff088->Resume();
    }

    if (pCell != NULL) {
        if (bClearPreCalc) {
            pCell->ClearPreCalcedData();
        }
        BGSLocation* pLoc = pCell->GetLocation();
        if (pLoc != NULL) {
            pLoc->LoadLocation();
        }
        TESObjectCELL* pSkyCell = GetSkyCell();
        if (pSkyCell != NULL) {
            TESWorldSpace* pSkyWorld = ((pSkyCell->cCellFlags & 1) != 0) ? NULL : pSkyCell->pWorldSpace;
            if (pSkyWorld == this) {
                LargeRefData.PromoteLargeRefsForCell(pCell);
            }
        }
    }

    return pCell;
}
