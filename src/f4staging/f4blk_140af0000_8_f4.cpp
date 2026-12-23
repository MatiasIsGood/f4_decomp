// src/f4staging/f4blk_140af0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140af80e0
namespace f4m_140af80e0 {
extern void FUN_141b10fc0(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void FUN_141b11be0();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->FUN_141b11be0();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void FUN_1401a3530();
    public:
        ~Handle() { FUN_1401a3530(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void FUN_140aa1c90(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x140af80e0
void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        InventoryUserUIInterfaceEntry* item = static_cast<InventoryUserUIInterfaceEntry*>(data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~InventoryUserUIInterfaceEntry();
            size = 0;
        }
    } else {
        FUN_140aa1c90(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(InventoryUserUIInterfaceEntry));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140af80e0
