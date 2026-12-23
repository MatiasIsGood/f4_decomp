// src/f4staging/f4blk_140130000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "CHUNK_ID.h"
#include "MemoryManager.h"

// @f4 0x140139650
namespace f4m_140139650 {
class TESFile {
public:
    char fileState[0x2b8];
    unsigned m_actualChunkSize;
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void*, unsigned);
    bool GetChunkData(char*);
    bool NextChunk();
};
class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;
    virtual void SetModel(const char*);
    static void LoadModelChildDataChunk(TESModel*, TESFile*);
};
class BGSModelMaterialSwap : public TESModel {
public:
    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap*, TESFile*);
    static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap*, TESFile*);
};
class BGSExplosion;
class BGSDebris;
class DestructibleObjectStage {
public:
    unsigned char cModelDamageStage, cHealthPercentage, cFlags;
    int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequence;
    void CreateReplacementModel();
};
class DamageTypeArray;
class DestructibleObjectData {
public:
    unsigned iHealth;
    unsigned char cNumStages, cFlags;
    DestructibleObjectStage** pStagesArray;
    DamageTypeArray* pDamageTypesA;
};
extern void FUN_140155450(DamageTypeArray*&);
extern void FUN_1401556a0(DamageTypeArray*&, TESFile*);
extern BSFixedString& FUN_141b41e70(BSFixedString*, const char*);
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;
protected:
    void CreateData();
    void RemoveData();
public:
    DestructibleObjectStage** AllocateStages(unsigned char);
    static void LoadChunk(BGSDestructibleObjectForm*, TESFile*);
};

struct DestructibleSaveData {
    unsigned health;
    unsigned char stages, flags;
    DestructibleSaveData() : health(0), stages(0), flags(0) {}
};
struct StageSaveData {
    unsigned char healthPercent, index, modelStage, flags;
    int selfDamage;
    unsigned explosionID, debrisID;
    int debrisCount;
};

enum DestructionChunk {
    DAMC = 'CMAD', DSTD = 'DTSD', DEST = 'TSED', DMDL = 'LDMD',
    DSTA = 'ATSD', DMDC = 'CDMD', DSTF = 'FTSD', DMDS = 'SDMD', DMDT = 'TDMD'
};

// src: PC_PDB_2019 0x140139650
void BGSDestructibleObjectForm::LoadChunk(BGSDestructibleObjectForm* apDestruct, TESFile* apFile) {
    if (!apFile || !apDestruct) return;
    int chunk = apFile->GetTESChunk();
    apDestruct->CreateData();
    DestructibleObjectData* data = apDestruct->pData;
    switch (chunk) {
    case DEST: {
        DestructibleSaveData saveData;
        if (apFile->m_actualChunkSize != sizeof(saveData)) {
            apDestruct->RemoveData();
            break;
        }
        apFile->GetChunkData(&saveData, sizeof(saveData));
        data->iHealth = saveData.health;
        data->cNumStages = saveData.stages;
        data->cFlags = saveData.flags;
        if (data->cNumStages)
            data->pStagesArray = apDestruct->AllocateStages(data->cNumStages);
        FUN_140155450(data->pDamageTypesA);
        break;
    }
    case DAMC:
        FUN_1401556a0(data->pDamageTypesA, apFile);
        break;
    case DSTD: {
        StageSaveData stageSaveData = {};
        apFile->GetChunkData(&stageSaveData, sizeof(stageSaveData));
        unsigned char index = stageSaveData.index;
        if (index >= data->cNumStages) break;
        data->pStagesArray[index]->cModelDamageStage = stageSaveData.modelStage;
        data->pStagesArray[index]->cHealthPercentage = stageSaveData.healthPercent;
        data->pStagesArray[index]->cFlags = stageSaveData.flags;
        data->pStagesArray[index]->iSelfDamagePerSecond = stageSaveData.selfDamage;
        data->pStagesArray[index]->pExplosion = reinterpret_cast<BGSExplosion*>(static_cast<uintptr_t>(stageSaveData.explosionID));
        data->pStagesArray[index]->pDebris = reinterpret_cast<BGSDebris*>(static_cast<uintptr_t>(stageSaveData.debrisID));
        data->pStagesArray[index]->iDebrisCount = stageSaveData.debrisCount;
        while ((chunk = apFile->GetTESChunk()) != 0) {
            switch (chunk) {
            case DMDL: {
                data->pStagesArray[index]->CreateReplacementModel();
                MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
                char* model = static_cast<char*>(buffer.pPtr);
                apFile->GetChunkData(model);
                data->pStagesArray[index]->pReplacementModel->SetModel(model);
                break;
            }
            case DMDT:
                data->pStagesArray[index]->CreateReplacementModel();
                TESModel::LoadModelChildDataChunk(data->pStagesArray[index]->pReplacementModel, apFile);
                break;
            case DMDS:
                data->pStagesArray[index]->CreateReplacementModel();
                BGSModelMaterialSwap::LoadModelMaterialSwapChunk(data->pStagesArray[index]->pReplacementModel, apFile);
                break;
            case DMDC:
                data->pStagesArray[index]->CreateReplacementModel();
                BGSModelMaterialSwap::LoadColorRemappingIndexChunk(data->pStagesArray[index]->pReplacementModel, apFile);
                break;
            case DSTA: {
                char csequence[260];
                apFile->GetChunkData(csequence, sizeof(csequence));
                FUN_141b41e70(&data->pStagesArray[index]->cSequence, csequence);
                break;
            }
            case DSTF:
                return;
            }
            if (!apFile->NextChunk()) break;
        }
        break;
    }
    }
}
}   // namespace f4m_140139650
