// src/f4staging/f4blk_140390000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"

// @f4 0x14039ddc0
namespace f4m_14039ddc0 {
class TESGrass;
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};
class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* block);
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();
};
class TESObjectLAND {
public:
    struct LoadedLandData {
        class NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        signed char pNormals[4][289][3];
        struct SavedShapes : BSTArrayHeapAllocator, BSTArrayBase {} SaveLoadHfDataA;
        class BSTriShape* spGeom[4];
        class BSTriShape* spBorder;
        struct { float x, y; } HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX, iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };
    char formAndCell[0x28];
    unsigned char Data[8];
    class TESObjectCELL* pParentCell;
    class QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
    static void RemoveTextureFromArrays(unsigned char, unsigned short, LoadedLandData*, bool);
    void SetNewDefaultTexture(unsigned char, unsigned short);
    float GetTexturePercent(unsigned char block, unsigned short vertex, unsigned short index) {
        float percent = 0.0f;
        if (block < 4 && vertex < 289 && index < 12 && pLoadedData)
            percent = pLoadedData->pPercentArrays[block][vertex][index] / 255.0f;
        return percent;
    }
    void AdjustTextureArrays();
};

// src: PC_PDB_2019 0x14039ddc0
void TESObjectLAND::AdjustTextureArrays() {
    const unsigned short verticesPerBlock = 17 * 17;
    const unsigned short layersPerBlock = 12;
    const unsigned char numBlocks = 4;
    const float inverseVertexCount = 1.0f / verticesPerBlock;
    const float minimumCoverage = 0.001f;
    const float grassPenalty = 1000.0f;
    const float unusedDefault = -2000.0f;
    if (!pLoadedData) return;
    for (unsigned char block = 0; block < numBlocks; ++block) {
        for (unsigned short tex = 0; tex < layersPerBlock; ++tex) {
            if (pLoadedData->pQuadTextureArray[block][tex]) {
                float total = 0.0f;
                if (block < numBlocks && tex < layersPerBlock && pLoadedData) {
                    for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex)
                        total += GetTexturePercent(block, vertex, tex);
                }
                const float meanCoverage = total * inverseVertexCount;
                if (meanCoverage < minimumCoverage)
                    pLoadedData->pQuadTextureArray[block][tex] = 0;
            }
        }
        unsigned short count = layersPerBlock;
        for (unsigned short tex = 0; tex < count; ++tex) {
            while (!pLoadedData->pQuadTextureArray[block][tex] && tex < count) {
                RemoveTextureFromArrays(block, tex, pLoadedData, true);
                --count;
            }
        }
        MemoryManager* memory = MemoryManager::GetSingleton();
        const size_t textureSlots = count + 1;
        const size_t bytes = textureSlots * sizeof(float);
        float* usage = static_cast<float*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
        memset(usage, 0, bytes);
        for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex) {
            float sum = 0.0f;
            for (unsigned short tex = 0; tex < count; ++tex) {
                float percent = GetTexturePercent(block, vertex, tex);
                usage[tex] += percent;
                sum += percent;
            }
            if (sum < 1.0f) {
                const float defaultPercent = 1.0f - sum;
                usage[count] += defaultPercent;
            }
        }
        const unsigned short noTexture = 0xffff;
        unsigned short best = noTexture;
        TESLandTexture* texture = block < numBlocks && pLoadedData ? pLoadedData->pDefQuadTexture[block] : 0;
        BSSimpleList<TESGrass*>* grass = texture ? texture->GetGrassList() : 0;
        float bestScore = usage[count];
        const float defaultMean = bestScore * inverseVertexCount;
        if (defaultMean < minimumCoverage) bestScore = unusedDefault;
        else {
            bool defaultHasGrass = grass && grass->m_item;
            bestScore -= defaultHasGrass ? grassPenalty : 0.0f;
        }
        for (unsigned short tex = 0; tex < count; ++tex) {
            TESLandTexture* layer = block < numBlocks && tex < layersPerBlock && pLoadedData ? pLoadedData->pQuadTextureArray[block][tex] : 0;
            BSSimpleList<TESGrass*>* layerGrass = layer ? layer->GetGrassList() : 0;
            const bool layerHasGrass = layerGrass && layerGrass->m_item;
            const float penalty = layerHasGrass ? grassPenalty : 0.0f;
            float score = usage[tex] - penalty;
            if (score > bestScore) {
                bestScore = score;
                best = tex;
            }
        }
        if (best != noTexture) SetNewDefaultTexture(block, best);
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(usage);
    }
}
}   // namespace f4m_14039ddc0
