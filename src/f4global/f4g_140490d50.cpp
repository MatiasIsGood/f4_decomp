#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <string.h>

class TESFile;
class TESObjectCELL;
class TESClimate;
class TESWaterForm;
class BGSLightingTemplate;
class BGSMusicType;
class BGSEncounterZone;
class BGSLocation;
class BGSTerrainManager;
class TESWorldSpace;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern bool DAT_1436eb258;

struct MemoryContext {
    unsigned int uiPrevious;
    MemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

class TESFile {
public:
    char fileState[0x2b4];
    int m_currentchunkID;                  // +0x2b4
    unsigned int m_actualChunkSize;        // +0x2b8
    unsigned int filePad2bc;
    unsigned int uiFileOffset;             // +0x2c0
};

namespace BGSMod {
namespace Template {
class Items;
}
}

class TESFullName {
public:
    virtual ~TESFullName();
    void *strFullName;
};

class TESTexture {
public:
    virtual ~TESTexture();
    void *TextureName;
};

class BGSLargeRefData {
public:
    char largeRefData[0x60];
};

struct NiPoint2 {
    float x;
    float y;
};

extern int FUN_1401312a0(TESFile *self);
extern bool FUN_140131f50(TESFile const *self);
extern void FUN_140154520(TESForm *self, TESFile *apFile);
extern void FUN_140153d70(TESForm *self, bool abInit);
extern int FUN_1401316e0(TESFile *self);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void FUN_140154230(TESForm const *self, TESFile *apFile);
extern void FUN_140159870(TESFullName *apFullName, TESFile *apFile);
extern void FUN_140374670(BGSLargeRefData *self, TESFile *apFile);
extern void FUN_1400b6840(TESTexture *self, char const *apTextureName);
extern void FUN_140169570(TESTexture *apTexture, TESFile *apFile);
extern void FUN_1401544d0(TESForm *self, TESFile *apFile);
extern void FUN_140051400(BGSMod::Template::Items *self, TESFile *apFile);
extern bool FUN_140131730(TESFile *self);
extern bool FUN_140154210(TESForm const *self);
extern void FUN_140374cc0(BGSLargeRefData *self);
extern void FUN_14049b0d0(void *apTable);
extern void FUN_14049a9d0(void *apTable, unsigned int auiSize);

struct WorldCellMap {
    unsigned long long mapPad;
    struct Table {
        unsigned int tablePad;
        unsigned int uiSize;               // map +0x0c
        unsigned int uiFree;               // map +0x10
        char tableRest[0x1c];
    } table;
    WorldCellMap(unsigned int auiSize) { FUN_14049a9d0(&table, auiSize); }
    ~WorldCellMap() { FUN_14049b0d0(&table); }
};

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    struct OFFSET_DATA {
        unsigned int *pCellFileOffsets;    // +0x00
        unsigned int *pCellSizes;          // +0x08
        NiPoint2 MinimumCoords;            // +0x10
        NiPoint2 MaximumCoords;            // +0x18
        unsigned int uiFileOffset;         // +0x20
    };

    virtual bool Load(TESFile *apFile);

    WorldCellMap CellMap;                  // +0x040
    TESObjectCELL *pPersistentCell;        // +0x070
    BGSTerrainManager *pTerrainManager;    // +0x078
    TESClimate *pClimate;                  // +0x080
    unsigned char cFlags;                  // +0x088
    unsigned short sParentUseFlags;        // +0x08a
    unsigned char cWorldFlags;             // +0x08c
    short FixedCenter[2];                  // +0x08e
    char worldData098[0xf0];
    TESWorldSpace *pParentWorld;           // +0x188
    BGSLightingTemplate *pLightingTemplate;// +0x190
    TESWaterForm *pWorldWater;             // +0x198
    TESWaterForm *pLODWater;               // +0x1a0
    float fLODWaterHeight;                 // +0x1a8
    char WorldMapData[0x10];               // +0x1ac
    char WorldMapOffsetData[0x10];         // +0x1bc
    BGSMusicType *pMusicType;              // +0x1d0
    NiPoint2 MinimumCoords;                // +0x1d8
    NiPoint2 MaximumCoords;                // +0x1e0
    char worldData1e8[0x30];
    float fDefaultLandHeight;              // +0x218
    float fDefaultWaterHeight;             // +0x21c
    float fDistantLODMult;                 // +0x220
    BGSEncounterZone *pEncounterZone;      // +0x228
    BGSLocation *pLocation;                // +0x230
    TESTexture CanopyShadowTexture;        // +0x238
    TESTexture WaterEnvMap;                // +0x248
    BGSLargeRefData LargeRefData;          // +0x258
    float fNorthRotation;                  // +0x2b8
    char LvlDataCellStartX;                // +0x2bc
    char LvlDataCellStartY;                // +0x2bd
    unsigned char LvlDataCellWidthX;       // +0x2be
    unsigned char LvlDataCellWidthY;       // +0x2bf
    unsigned char *pLvlDataCellA;          // +0x2c0
    unsigned char *pMaxHeightData;         // +0x2c8

protected:
    OFFSET_DATA *CreateOffsetData(TESFile *apFile);
};

// src: PC_PDB_2019 0x140490d50
bool TESWorldSpace::Load(TESFile *apFile)
{
    MemoryContext kContext(0x68);
    if (static_cast<unsigned char>(FUN_1401312a0(apFile)) != 0x4a)
        return false;
    if (FUN_140131f50(apFile))
        CreateOffsetData(apFile)->uiFileOffset = apFile->uiFileOffset;
    FUN_140154520(this, apFile);
    FUN_140153d70(this, false);
    int iChunk = FUN_1401316e0(apFile);
    while (iChunk) {
        switch (iChunk) {
        case 0x334d414e: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pLODWater = reinterpret_cast<TESWaterForm *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x324d414e: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pWorldWater = reinterpret_cast<TESWaterForm *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x304d414e: {
            NiPoint2 tmpCoords;
            FUN_1401317f0(apFile, &tmpCoords, 8);
            MinimumCoords.x = MinimumCoords.x < tmpCoords.x ? MinimumCoords.x : tmpCoords.x;
            MinimumCoords.y = MinimumCoords.y < tmpCoords.y ? MinimumCoords.y : tmpCoords.y;
            if (FUN_140131f50(apFile))
                CreateOffsetData(apFile)->MinimumCoords = tmpCoords;
            break;
        }
        case 0x344d414e: {
            float tempfloat = 0.0f;
            FUN_1401317f0(apFile, &tempfloat, 4);
            fLODWaterHeight = tempfloat;
            break;
        }
        case 0x41544144:
            if (apFile->m_actualChunkSize == 4) {
                unsigned int uitempint = 0;
                FUN_1401317f0(apFile, &uitempint, 4);
                cFlags = static_cast<unsigned char>(uitempint);
            } else {
                FUN_1401317f0(apFile, &cFlags, 1);
            }
            break;
        case 0x414d414e:
            FUN_1401317f0(apFile, &fDistantLODMult, 4);
            break;
        case 0x394d414e: {
            NiPoint2 tmpCoords;
            FUN_1401317f0(apFile, &tmpCoords, 8);
            MaximumCoords.x = MaximumCoords.x > tmpCoords.x ? MaximumCoords.x : tmpCoords.x;
            MaximumCoords.y = MaximumCoords.y > tmpCoords.y ? MaximumCoords.y : tmpCoords.y;
            if (FUN_140131f50(apFile))
                CreateOffsetData(apFile)->MaximumCoords = tmpCoords;
            break;
        }
        case 0x44414d56:
            FUN_140154230(this, apFile);
            break;
        case 0x444e424f:
            LoadObjectBound(apFile);
            break;
        case 0x44494445: {
            MemoryContext kEditorContext(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char *pEditorID = static_cast<char *>(buffer.pPtr);
            FUN_1401317f0(apFile, pEditorID, apFile->m_actualChunkSize);
            SetFormEditorID(pEditorID);
            break;
        }
        case 0x4c4c5546:
            FUN_140159870(this, apFile);
            break;
        case 0x4d414e44: {
            float defdata[2];
            FUN_1401317f0(apFile, defdata, 8);
            fDefaultLandHeight = defdata[0];
            fDefaultWaterHeight = defdata[1];
            break;
        }
        case 0x4d414e43: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pClimate = reinterpret_cast<TESClimate *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4d414e4d:
            FUN_1401317f0(apFile, WorldMapData, 0x10);
            break;
        case 0x4d414e52:
            FUN_140374670(&LargeRefData, apFile);
            break;
        case 0x4d414e57: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pParentWorld = reinterpret_cast<TESWorldSpace *>(static_cast<uintptr_t>(uitempint));
            if (!pParentWorld)
                sParentUseFlags = 0;
            sParentUseFlags = 0xffff;
            break;
        }
        case 0x4d414e50:
            FUN_1401317f0(apFile, &sParentUseFlags, 2);
            break;
        case 0x4d414e4f:
            FUN_1401317f0(apFile, WorldMapOffsetData, 0x10);
            break;
        case 0x4d414e5a: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pMusicType = reinterpret_cast<BGSMusicType *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4d414e4e: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                char *pName = static_cast<char *>(buffer.pPtr);
                FUN_1401317f0(apFile, pName, uiSize);
                FUN_1400b6840(&CanopyShadowTexture, pName);
            }
            break;
        }
        case 0x4d445441:
            if (apFile->m_actualChunkSize == 4) {
                unsigned int uitempint = 0;
                FUN_1401317f0(apFile, &uitempint, 4);
                cWorldFlags = static_cast<unsigned char>(uitempint);
            } else {
                FUN_1401317f0(apFile, &cWorldFlags, 1);
            }
            break;
        case 0x4e4f4349:
            FUN_140169570(this, apFile);
            break;
        case 0x4e434c58: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pLocation = reinterpret_cast<BGSLocation *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4d455758: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                char *pName = static_cast<char *>(buffer.pPtr);
                FUN_1401317f0(apFile, pName, uiSize);
                FUN_1400b6840(&WaterEnvMap, pName);
            }
            break;
        }
        case 0x4e525450:
            LoadPreviewTransform(apFile);
            break;
        case 0x50435453:
            FUN_1401544d0(this, apFile);
            break;
        case 0x4e5a4558: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pEncounterZone = reinterpret_cast<BGSEncounterZone *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x504d544c: {
            unsigned int uitempint = 0;
            FUN_1401317f0(apFile, &uitempint, 4);
            pLightingTemplate = reinterpret_cast<BGSLightingTemplate *>(static_cast<uintptr_t>(uitempint));
            break;
        }
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            BGSMod::Template::Items *pTemplate = GetObjectTemplate();
            if (pTemplate)
                FUN_140051400(pTemplate, apFile);
            break;
        }
        case 0x5444484d: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            pMaxHeightData = new unsigned char[uiSize];
            FUN_1401317f0(apFile, pMaxHeightData, uiSize);
            break;
        }
        case 0x52544357:
            FUN_1401317f0(apFile, FixedCenter, 4);
            break;
        case 0x5453464f: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                unsigned int uiCount = uiSize / 4;
                OFFSET_DATA *pData = CreateOffsetData(apFile);
                if (pData->pCellFileOffsets)
                    delete[] pData->pCellFileOffsets;
                pData->pCellFileOffsets = new unsigned int[uiCount];
                FUN_1401317f0(apFile, pData->pCellFileOffsets, uiCount * 4);
            }
            break;
        }
        case 0x5a534c43: {
            unsigned int uiSize = apFile->m_actualChunkSize;
            if (uiSize) {
                unsigned int uiCount = uiSize / 4;
                OFFSET_DATA *pData = CreateOffsetData(apFile);
                if (pData->pCellSizes)
                    delete[] pData->pCellSizes;
                pData->pCellSizes = new unsigned int[uiCount];
                FUN_1401317f0(apFile, pData->pCellSizes, uiCount * 4);
            }
            break;
        }
        case 0x56454c57: {
            unsigned char ptemp[4];
            FUN_1401317f0(apFile, ptemp, 4);
            LvlDataCellStartX = ptemp[0];
            LvlDataCellStartY = ptemp[1];
            LvlDataCellWidthX = ptemp[2];
            LvlDataCellWidthY = ptemp[3];
            unsigned int uiSize = LvlDataCellWidthY * LvlDataCellWidthX;
            pLvlDataCellA = static_cast<unsigned char *>(MemoryManager::Instance().Allocate(uiSize, 0, false));
            if (FUN_140131730(apFile) && FUN_1401316e0(apFile) == 0x56454c57) {
                if (apFile->m_actualChunkSize != uiSize)
                    memset(pLvlDataCellA, 0, uiSize);
                FUN_1401317f0(apFile, pLvlDataCellA, uiSize);
            } else {
                memset(pLvlDataCellA, 0, uiSize);
            }
            break;
        }
        }
        if (!FUN_140131730(apFile))
            break;
        iChunk = FUN_1401316e0(apFile);
    }
    if (CellMap.table.uiSize - CellMap.table.uiFree == 0 && !(cFlags & 1)) {
        CellMap.~WorldCellMap();
        new (&CellMap) WorldCellMap(FUN_140154210(this) ? 0x2000 : 0x400);
    }
    if (DAT_1436eb258)
        FUN_140374cc0(&LargeRefData);
    return true;
}
