#include "f4_common.h"

struct BSStringPoolEntry;  // src: PDB 1.10.155
struct BGSExplosion;       // src: PDB 1.10.155
struct BGSDebris;          // src: PDB 1.10.155
struct BGSModelMaterialSwap; // src: PDB 1.10.155
struct BGSDestructibleObjectForm; // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];  // MemoryManager cbuffer
extern unsigned DAT_1438cce00;         // MemoryManager init fence

void FUN_141b0f450(void* buffer, unsigned* fence);                    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* buffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate  // src: PDB 1.10.155

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

// BSFixedString is one pointer wide.  // src: PDB 1.10.155
struct BSFixedString
{
    BSStringPoolEntry* pData;
};

void FUN_141b41ca0(BSFixedString* self);  // BSFixedString::BSFixedString  // src: PDB 1.10.155

// DestructibleObjectStage layout.  // src: PDB 1.10.155
struct DestructibleObjectStage
{
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// BGSDestructibleObjectForm::AllocateStages  // src: PDB 1.10.155
DestructibleObjectStage** FUN_140139e60(BGSDestructibleObjectForm* this_ptr, unsigned __int8 acStagesCount)
{
    if (acStagesCount == 0)
        return nullptr;

    DestructibleObjectStage** stages = new DestructibleObjectStage*[acStagesCount];

    for (unsigned int i = 0; i < acStagesCount; ++i)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        DestructibleObjectStage* stage = (DestructibleObjectStage*)FUN_141b0efd0(
            DAT_1438cc980, sizeof(DestructibleObjectStage), 0, false);
        if (stage != nullptr)
        {
            stage->cModelDamageStage = 0;
            stage->cHealthPercentage = 0;
            stage->cFlags = 0;
            stage->iSelfDamagePerSecond = 0;
            stage->pExplosion = nullptr;
            stage->pDebris = nullptr;
            stage->iDebrisCount = 0;
            stage->pReplacementModel = nullptr;
            FUN_141b41ca0(&stage->cSequenceName);
        }
        else
        {
            stage = nullptr;
        }
        stages[i] = stage;
    }

    return stages;
}
