#include "f4_common.h"

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};

void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The game's global array operators, inlined.  src: symbol map (??_U, ??_V)
inline void* operator new[](size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    uint8_t Add(IPackageData* apData, uint8_t aiUID);

protected:
    uint8_t GetNextUID();

public:
    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7320
uint8_t BGSPackageDataList::Add(IPackageData* apData, uint8_t aiUID)
{
    uint8_t uiUID = aiUID;
    if (uiUID == 0xff) uiUID = GetNextUID();
    if (uiUID < 0xff) {
        IPackageData** pNewData = new IPackageData*[uiDataSize + 1];
        uint8_t* pNewUIDs = new uint8_t[uiDataSize + 1];
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            pNewData[i] = pDataA[i];
            pNewUIDs[i] = pUIDsA[i];
        }
        pNewData[uiDataSize] = apData;
        pNewUIDs[uiDataSize] = uiUID;
        ++uiDataSize;
        delete[] pDataA;
        delete[] pUIDsA;
        pDataA = pNewData;
        pUIDsA = pNewUIDs;
    }
    return uiUID;
}
