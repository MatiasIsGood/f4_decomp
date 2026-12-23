// src: PC_PDB_2019 0x1426e4710
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorCode_None = 0
};
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// src: PC_PDB_2019 (class name)
class ScrapHeap {
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
    void Deallocate(void* apMemory);
};

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode ReadData(T& aData) const
    {
        T kTemp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kTemp);
        if (eResult == BSStorageDefs::kErrorCode_None) {
            aData = kTemp;
        }
        return eResult;
    }

    uint32_t uiRefCount;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

// The function-static empty string, its guard word, the "" literal and the atexit destructor thunk.
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
void FUN_142b57d10();

namespace BSScript {
class ObjectBindPolicy {
public:
    static bool ReadString(const BSStorage& akStorage, BSFixedString& arsStr);
};

// src: PC_PDB_2019 0x1426e4710
bool ObjectBindPolicy::ReadString(const BSStorage& akStorage, BSFixedString& arsStr)
{
    unsigned short usLength = 0;
    bool bResult = akStorage.ReadData(usLength) == BSStorageDefs::kErrorCode_None;
    if (bResult && usLength) {
        MemoryContextScope kScope(0x16);
        char* pBuffer = (char*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(usLength + 1, 8);
        bResult = akStorage.Read(usLength, pBuffer) == BSStorageDefs::kErrorCode_None;
        pBuffer[usLength] = 0;
        arsStr = pBuffer;
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
    } else {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        arsStr = DAT_1458d4170;
    }
    return bResult;
}
}
