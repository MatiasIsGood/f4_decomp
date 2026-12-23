// src/f4staging/f4blk_1400f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1400f6fc0
namespace f4m_1400f6fc0 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock)
    {
        arLock.LockForWrite();
    }

    static void Unlock(T& arLock)
    {
        arLock.UnlockWrite();
    }
};

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aucType);

    void* pHead;
    void* pTail;
    uint8_t* pPresenceBitfield;
};

class ExtraDataList
{
public:
    uint64_t uiRefCount;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;

    void RemoveExtra(unsigned char aucType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
        kExtraData.RemoveExtra(aucType);
    }
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x48];
    ExtraDataList* spExtraList;
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

class TransitionCellArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        TESObjectCELL** pCurrent;

        explicit iterator(TESObjectCELL** apPtr) : pCurrent(apPtr) {}
        TESObjectCELL*& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
    };

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<TESObjectCELL**>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<TESObjectCELL**>(data) + size);
    }

    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern TransitionCellArray DAT_1458d08f0;
extern TESDataHandler* DAT_1458cf080;

class TES
{
public:
    void ClearTransitionCells();
};

// src: PC_PDB_2019 0x1400f6fc0
void TES::ClearTransitionCells()
{
    for (TESObjectCELL* pCell : DAT_1458d08f0)
    {
        pCell->spExtraList->RemoveExtra(0x7f);
        DAT_1458cf080->UnloadCell(pCell);
    }
    DAT_1458d08f0.Clear();
}
}   // namespace f4m_1400f6fc0
