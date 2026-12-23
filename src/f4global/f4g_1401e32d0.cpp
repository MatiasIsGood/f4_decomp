#include "f4_common.h"
#include <string.h>

extern char DAT_1438cc980[];       // MemoryManager cbuffer
extern uint32_t DAT_1438cce00;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMemory, bool abAlignmentRequired);
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
};

inline void* operator new[](size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float x, y, z;
};

struct RagDollBone {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

class RagDollData {
public:
    void Copy(RagDollData* apCopy);

    uint8_t iBoneCount;         // 00
    RagDollBone* pBoneArray;    // 08
    NiPoint3 Bip01Rot;          // 10
};

// src: PC_PDB_2019 0x1401e32d0
void RagDollData::Copy(RagDollData* apCopy) {
    if (apCopy) {
        delete[] pBoneArray;
        iBoneCount = apCopy->iBoneCount;
        Bip01Rot = apCopy->Bip01Rot;
        pBoneArray = new RagDollBone[iBoneCount];
        memcpy(pBoneArray, apCopy->pBoneArray, iBoneCount * sizeof(RagDollBone));
    }
}
