#include "f4_common.h"

// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

    friend void* operator new[](size_t auiSize, MemoryManager& arManager);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* operator new[](size_t auiSize, MemoryManager& arManager)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&arManager), &DAT_1438cce00);
    }
    return arManager.Allocate(auiSize, 0, false);
}

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_XRGD = 0x44475258,
    CHUNK_XRGB = 0x42475258
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown1401e31b0Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown1401e31b0FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown1401e31b0FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown1401e31b0Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// A point.  src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    float x;
    float y;
    float z;
};

// One bone of a stored ragdoll pose.  src: PC_PDB_2019 RagDollBone
struct RagDollBone {
    char iBoneID;
    NiPoint3 BonePos;
    NiPoint3 BoneRot;
};

// A stored ragdoll pose.  src: PC_PDB_2019 RagDollData
class RagDollData {
public:
    bool Load(TESFile* apFile);

    uint8_t iBoneCount;
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;
};

// Reads the bones of the pose and the root rotation.  src: PC_PDB_2019 0x1401e31b0
bool RagDollData::Load(TESFile* apFile)
{
    bool bResult = false;
    if (apFile->GetTESChunk() == CHUNK_XRGD) {
        uint32_t uiSize = apFile->m_actualChunkSize;
        iBoneCount = static_cast<uint8_t>(uiSize / sizeof(RagDollBone));
        if (uiSize % iBoneCount == 0) {
            pBoneArray = new (DAT_1438cc980) RagDollBone[iBoneCount];
            apFile->GetChunkData(pBoneArray, uiSize);
            bResult = true;
        } else {
            iBoneCount = 0;
        }
    }
    if (apFile->GetTESChunk() == CHUNK_XRGB) {
        apFile->GetChunkData(&Bip01Rot, sizeof(NiPoint3));
        return true;
    }
    return bResult;
}
