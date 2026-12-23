// src/f4staging/f4blk_141ce0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSReadWriteLock.h"

// @f4 0x141cedb60
namespace f4m_141cedb60 {
void FUN_141b109b0(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void FUN_141b10c00(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }

    BSReadWriteLock* pLock;
};

namespace BSResource {
struct ID
{
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BSTextureArray {

class MasterTexture
{
public:
    struct PhysicalEntry
    {
        PhysicalEntry* pLeft;
        PhysicalEntry* pRight;
        uint32_t uiPinCount;
        uint32_t uiVirtualIndex;
        volatile uint32_t uiReadComplete;
    };

    struct VirtualToPhysicalEntry
    {
        BSResource::ID ID;
        uint32_t uiRefCount;
        PhysicalEntry* pEntry;
        uint32_t uiPriority;
        uint32_t uiLastPrefetchFrame;
    };

    virtual void ReleaseVirtualIndexes(const uint32_t* apIndexArray, uint32_t auiCount);

private:
    void RecycleVirtual(uint32_t auiVirtualIndex);
    void DeallocateEntry(PhysicalEntry* apEntry);

    uint8_t pad008[0x128 - 0x8];
    VirtualToPhysicalEntry* pVirtualToPhysicalA;   // 0x128: VirtualToPhysicalA's buffer
    uint8_t pad130[0x180 - 0x130];
    PhysicalEntry* pLRU;                           // 0x180
    MasterTexture* pNext;                          // 0x188
    BSReadWriteLock Lock;                          // 0x190
};

// src: PC_PDB_2019 0x141cedb60
void MasterTexture::ReleaseVirtualIndexes(const uint32_t* apIndexArray, uint32_t auiCount)
{
    BSAutoWriteLock kLock(&Lock);
    for (uint32_t i = 0; i < auiCount; ++i)
    {
        const uint32_t uiIndex = apIndexArray[i];
        if (uiIndex == 0xffffffff)
            continue;

        PhysicalEntry* pEntry = pVirtualToPhysicalA[uiIndex].pEntry;
        const uint32_t uiRefCount = --pVirtualToPhysicalA[uiIndex].uiRefCount;
        if (pEntry)
        {
            if (pEntry->uiPinCount == 0)
            {
                PhysicalEntry* pRight = pEntry->pRight;
                if (pRight)
                {
                    if (pRight == pEntry)
                    {
                        pLRU = 0;
                    }
                    else
                    {
                        if (pLRU == pEntry)
                            pLRU = pRight;
                        pRight->pLeft = pEntry->pLeft;
                        pEntry->pLeft->pRight = pRight;
                    }
                    pEntry->pRight = 0;
                    pEntry->pLeft = 0;
                }

                if (pEntry->uiReadComplete && uiRefCount == 0)
                {
                    RecycleVirtual(uiIndex);
                    DeallocateEntry(pEntry);
                }
                else if (pLRU)
                {
                    pEntry->pRight = pLRU;
                    pEntry->pLeft = pLRU->pLeft;
                    pLRU->pLeft->pRight = pEntry;
                    pLRU->pLeft = pEntry;
                    pLRU = pEntry;
                }
                else
                {
                    pEntry->pRight = pEntry;
                    pEntry->pLeft = pEntry;
                    pLRU = pEntry;
                }
            }
        }
        else if (pVirtualToPhysicalA[uiIndex].uiRefCount == 0)
        {
            pVirtualToPhysicalA[uiIndex].uiPriority = 0x7fffffff;
            RecycleVirtual(uiIndex);
        }
    }
}

}
}   // namespace f4m_141cedb60
