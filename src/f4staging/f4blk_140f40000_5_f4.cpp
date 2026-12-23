// src/f4staging/f4blk_140f40000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f45760
namespace f4m_140f45760 {
// src: PC_PDB_2019 (BSReadWriteLock::LockForWrite, UnlockWrite)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (PlayerInputHandler, HeldStateHandler)
class PlayerInputHandler
{
public:
    virtual ~PlayerInputHandler();
};

class HeldStateHandler : public PlayerInputHandler
{
};

extern BSReadWriteLock DAT_145ad4278;   // guards the handler list
extern BSReadWriteLock DAT_145ad4280;   // guards the held-state handler list

// src: PC_PDB_2019 (PlayerControls layout)
class PlayerControls
{
private:
    void UnregisterHandler(PlayerInputHandler* apHandler);

public:
    char cControlsData[0x90];
    BSTArray<PlayerInputHandler*> HandlersA;               // 0x90
    BSTArray<HeldStateHandler*> HeldStateHandlersA;        // 0xa8
};

// Removes an input handler from the handler lists it is in.
// src: PC_PDB_2019 0x140f45760
void PlayerControls::UnregisterHandler(PlayerInputHandler* apHandler)
{
    const uint32_t uiIndex = HandlersA.GetItemIndex(apHandler);
    const uint32_t uiHeldIndex = HeldStateHandlersA.GetItemIndex(apHandler);
    if (uiIndex != (uint32_t)-1)
    {
        BSAutoWriteLock kLock(&DAT_145ad4278);
        HandlersA.RemoveFast(uiIndex);
    }
    if (uiHeldIndex != (uint32_t)-1)
    {
        BSAutoWriteLock kLock(&DAT_145ad4280);
        HeldStateHandlersA.RemoveFast(uiHeldIndex);
    }
}
}   // namespace f4m_140f45760
