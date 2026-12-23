// src/f4staging/f4blk_140490000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x140491ef0
namespace f4m_140491ef0 {
extern "C" {
extern uint32_t DAT_1436d6810;
extern uint32_t DAT_1436d6dc8;
extern uint32_t DAT_1436d6f18;
}

unsigned int PackCellBlockCoordinates(int aiX, int aiY);
unsigned int PackCellSubBlockCoordinates(int aiX, int aiY);

struct FileBlock64 {
    uint64_t Q0;
    uint64_t Q1;
    uint64_t Q2;
    uint64_t Q3;
    uint64_t Q4;
    uint64_t Q5;
    uint64_t Q6;
    uint64_t Q7;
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

struct FORM_GROUP {
    uint32_t form;
    uint32_t iGroupSize;
    uint32_t iLabel;
    uint32_t iGroupType;
    uint32_t iVersionControlID1;
    uint32_t iVersionControlID2;
};

struct EXTERIOR_DATA {
    union {
        struct {
            int32_t iCellX;
            int32_t iCellY;
        };
        uint64_t uiCoordKey;
    };
    uint32_t uiLandHideFlags;
};

class TESFile {
public:
    bool FindForm(TESForm* apForm);
    bool NextGroup();
    void TESRewindChunk();
    bool NextForm(bool abSkipGroup);
    bool SetOffset(unsigned int auiOffset);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    bool GetMaster() const;

    FileBlock64 Chunk0;
    FileBlock64 Chunk1;
    FileBlock64 Chunk2;
    FileBlock64 Chunk3;
    FileBlock64 Chunk4;
    FileBlock64 Chunk5;
    FileBlock64 Chunk6;
    FileBlock64 Chunk7;
    FileBlock64 Chunk8;
    FileBlock64 Chunk9;
    uint64_t Field280;
    uint64_t Field288;
    uint64_t Field290;
    uint32_t Field298;
    FORM m_currentform;
};

class TESWorldSpace : public TESForm {
public:
    struct OFFSET_DATA {
        uint32_t* pCellFileOffsets;
        uint64_t Field08;
        uint64_t Field10;
        uint64_t Field18;
        uint32_t uiFileOffset;
    };

    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    int GetIndexForCellCoord(TESFile* apFile, int aiX, int aiY);

protected:
    OFFSET_DATA* GetOffsetData(TESFile* apFile);
};

// src: PC_PDB_2019 0x140491ef0
bool TESWorldSpace::FindCellInFile(TESFile* apFile, int aiX, int aiY) {
    if (apFile != NULL && apFile->GetMaster()) {
        OFFSET_DATA* pOffsetData = GetOffsetData(apFile);
        if (pOffsetData != NULL && pOffsetData->pCellFileOffsets != NULL) {
            int iIndex = GetIndexForCellCoord(apFile, aiX, aiY);
            if (iIndex != -1) {
                uint32_t uiOffset = pOffsetData->pCellFileOffsets[iIndex];
                if (uiOffset != 0) {
                    apFile->SetOffset(uiOffset + pOffsetData->uiFileOffset);
                    return true;
                }
            }
            return false;
        }
    }

    bool bFound = false;
    uint32_t uiBlock = PackCellBlockCoordinates(aiX, aiY);
    uint32_t uiSubBlock = PackCellSubBlockCoordinates(aiX, aiY);

    if (apFile != NULL && apFile->FindForm(this)) {
        apFile->NextForm(true);
        FORM* pForm = &apFile->m_currentform;
        bool bDone = false;
        while (pForm != NULL && !bDone) {
            if (pForm->form == DAT_1436d6810) {
                FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                bool bSkip = true;
                bDone = true;
                switch (pGroup->iGroupType) {
                case 1:
                    bSkip = false;
                case 4:
                    if (uiBlock == pGroup->iLabel) {
                        bSkip = false;
                    }
                case 5:
                    if (uiSubBlock == pGroup->iLabel) {
                        bSkip = false;
                    }
                case 6:
                case 8:
                case 9:
                    bDone = false;
                    if (bSkip) {
                        apFile->NextGroup();
                    } else {
                        apFile->NextForm(true);
                    }
                    break;
                }
            } else if (pForm->form == DAT_1436d6dc8) {
                EXTERIOR_DATA coorddata;
                memset(&coorddata, 0, 12);
                if ((pForm->flags & 0x400) != 0) {
                    coorddata.iCellX = 0x7FFFFFFF;
                } else {
                    bool bGotCoord = false;
                    CHUNK_ID eChunk = apFile->GetTESChunk();
                    while (eChunk != static_cast<CHUNK_ID>(0) && !bGotCoord) {
                        if (eChunk == static_cast<CHUNK_ID>(0x434C4358)) {
                            apFile->GetChunkData(&coorddata, 12);
                            bGotCoord = true;
                        }
                        if (!apFile->NextChunk()) {
                            break;
                        }
                        eChunk = apFile->GetTESChunk();
                    }
                }
                if (coorddata.iCellX == aiX && coorddata.iCellY == aiY) {
                    bFound = true;
                    bDone = true;
                    apFile->TESRewindChunk();
                } else {
                    apFile->NextForm(true);
                }
            } else if (pForm->form == DAT_1436d6f18) {
                apFile->NextForm(true);
            } else {
                bDone = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140491ef0
