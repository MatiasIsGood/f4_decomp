#include "f4_common.h"

// src: PC_PDB_2019 0x140d57280
// Game/misc/SeenData.cpp

class BGSLoadFormBuffer;

struct SEEN_DATA
{
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
};

class SeenData
{
public:
    SeenData() : Data() {}

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;

    SEEN_DATA Data; // +0x08
};

class IntSeenData : public SeenData
{
public:
    IntSeenData(char acSectionX, char acSectionY)
        : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0) {}

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    char cSectionX;            // +0x28
    char cSectionY;            // +0x29
    IntSeenData* pNextSection; // +0x30
};

extern "C"
{
    void FUN_140d06e20(BGSLoadFormBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElemSize);
    unsigned int FUN_140d06dc0(BGSLoadFormBuffer* apBuffer);
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void* FUN_141b0efd0(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

void IntSeenData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = FUN_140d06dc0(apLoadGameBuffer);
    IntSeenData* pData = this;

    for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
    {
        FUN_140d06e20(apLoadGameBuffer, &pData->cSectionX, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &pData->cSectionY, 1, 1);
        FUN_140d06e20(apLoadGameBuffer, &pData->Data, 0x20, 4);

        if (uiIndex < uiCount - 1)
            pData->pNextSection = new IntSeenData(0, 0);

        pData = pData->pNextSection;
    }
}
