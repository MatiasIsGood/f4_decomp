// src/f4staging/f4blk_140d50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d555c0
namespace f4m_140d555c0 {
class MemoryManager;
uint8_t FUN_140d555c0(uint64_t a1,char *a2,uint64_t *a3);
class MemoryManager {
    friend uint8_t FUN_140d555c0(uint64_t a1,char *a2,uint64_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142d3d9f0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141b46f50(uint8_t *, char *, uint32_t, uint32_t, bool, uint64_t, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t FUN_140d555c0(uint64_t a1,char *a2,uint64_t *a3)
{
    uint64_t *v2;
    bool v4;

    v4 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(9);
    if (v4) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false))));
    if (v2 != (uint64_t *)0x0) {
        *v2 = (uint64_t)(&DAT_142d3d9f0);
        FUN_141b46f50((uint8_t *)(v2 + 1),a2,1,2,false,0,false);
    }
    else {
        v2 = (uint64_t *)0x0;
    }
    *a3 = (uint64_t)(v2);
    return v2 != (uint64_t *)0x0;
}
}   // namespace f4m_140d555c0

// @f4 0x140d558e0
namespace f4m_140d558e0 {
// An interned string.  src: f4decomp_symbols.json (BSFixedString constructor and destructor)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// BGSLoadGameBuffer::LoadStringA(BSFixedStringCS&).  src: PC_PDB_2019 0x140d06d40
void FUN_140d06d40(BGSLoadGameBuffer* apLoadGameBuffer, BSFixedString& arFixedString);

// PlayerCharacter::OnLoadGameCompleted().  src: PC_PDB_2019 0x140eb07f0
class PlayerCharacter;
void FUN_140eb07f0(PlayerCharacter* apPlayer);

// The player.  src: PC_PDB_2019 0x140eb07f0 (this of OnLoadGameCompleted)
extern PlayerCharacter* DAT_145aa4388;

// The miscellaneous statistics shown in the Pip-Boy.  src: PC_PDB_2019 MiscStatManager
namespace MiscStatManager {
    bool QueryStat(const BSFixedString& arStatID, int& arValue);
    int SetVal(const BSFixedString& arStatID, int aiValue);
    void LoadGame(BGSLoadGameBuffer& arLoadGameBuffer);
}

// Reads the saved statistics and sets each one that still exists, then tells the player the load is done.
// src: PC_PDB_2019 0x140d558e0
void MiscStatManager::LoadGame(BGSLoadGameBuffer& arLoadGameBuffer)
{
    uint32_t numStats = 0;
    arLoadGameBuffer.LoadDataEndian(&numStats, sizeof(numStats), sizeof(numStats));
    BSFixedString arStatID;
    int ivalue = 0;
    for (uint32_t i = 0; i < numStats; ++i) {
        FUN_140d06d40(&arLoadGameBuffer, arStatID);
        char ctype = 0;
        arLoadGameBuffer.LoadDataEndian(&ctype, sizeof(ctype), sizeof(ctype));
        arLoadGameBuffer.LoadDataEndian(&ivalue, sizeof(ivalue), sizeof(ivalue));
        int iunused;
        if (QueryStat(arStatID, iunused)) {
            SetVal(arStatID, ivalue);
        }
    }
    FUN_140eb07f0(DAT_145aa4388);
}
}   // namespace f4m_140d558e0
