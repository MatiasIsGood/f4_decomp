#include "f4_common.h"

// The engine's memory manager.  src: shared symbol (?Allocate@MemoryManager@@IEAAPEAX_KI_N@Z)
class MemoryManager {
public:
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abZero);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* apManager, int* apiState);

// The engine's allocation front end (inlined into its callers).
// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 (BGSModelMaterialSwap), 64 bytes
class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap() throw();

private:
    uint8_t m_data[0x40];       // +0x00
};

// src: PC_PDB_2019 (DestructibleObjectStage), 48 bytes
class DestructibleObjectStage {
public:
    void CreateReplacementModel();

private:
    uint8_t cModelDamageStage;          // +0x00
    uint8_t cHealthPercentage;          // +0x01
    uint8_t cFlags;                     // +0x02
    uint8_t m_pad003;                   // +0x03
    uint32_t iSelfDamagePerSecond;      // +0x04
    void* pExplosion;                   // +0x08
    void* pDebris;                      // +0x10
    uint32_t iDebrisCount;              // +0x18
    uint8_t m_pad01c[4];                // +0x1c
    BGSModelMaterialSwap* pReplacementModel;    // +0x20
    class BSFixedString {
    public:
        void* pData;
    } cSequenceName;                    // +0x28
};

// src: PC_PDB_2019 0x140139270
//
// Brings up the stage's replacement model once.  The constructor does not
// throw, so `new` needs no exception state and the allocation failure path
// simply leaves the slot null.
void DestructibleObjectStage::CreateReplacementModel()
{
    if (pReplacementModel == NULL)
        pReplacementModel = new BGSModelMaterialSwap();
}
