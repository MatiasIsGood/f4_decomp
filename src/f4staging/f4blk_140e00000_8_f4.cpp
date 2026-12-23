// src/f4staging/f4blk_140e00000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e081c0
namespace f4m_140e081c0 {
// <lambda_1460b8ccd97678ce942612c6fb71eeca>::operator()
// src: PC_PDB_2019 0x140e081c0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    char pad08[0x10];
    float fValue; // +0x18 (ExtraHealth::fHealth)
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    char pad[0x18];
};

class ExtraDataList
{
public:
    virtual ~ExtraDataList();
    BaseExtraList kExtraData; // +0x08
    BSReadWriteLock kLock;    // +0x20
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();
        char pad08[0x10];
        ExtraDataList* pExtra; // +0x18
        unsigned int uiCount;  // +0x20
        unsigned short usFlags; // +0x24
    };
};

struct Lambda_140e081c0
{
    float* pfBestHealth;
    unsigned int* puiBestIndex;
    unsigned int* puiIndex;
    unsigned int* puiEquippedIndex;
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack* apStack) const;
};

BSContainer::ForEachResult Lambda_140e081c0::operator()(BGSInventoryItem::Stack* apStack) const
{
    ExtraDataList* pExtra = apStack->pExtra;
    BSExtraData* pHealth;
    {
        BSAutoReadLock lock(&pExtra->kLock);
        pHealth = pExtra->kExtraData.GetExtraData(0x25);
    }
    float fHealth = pHealth ? pHealth->fValue : 1.0f;
    if (fHealth > *pfBestHealth)
    {
        *pfBestHealth = fHealth;
        *puiBestIndex = *puiIndex;
    }
    if (apStack->usFlags & 7)
        *puiEquippedIndex = *puiIndex;
    ++*puiIndex;
    return BSContainer::kContinue;
}
}   // namespace f4m_140e081c0
