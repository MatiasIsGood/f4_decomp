// src/f4staging/f4blk_141b20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141b24310
namespace f4m_141b24310 {
// BSTArrayBase::InitialReserve (not declared in BSTArray.h yet).
bool FUN_141b10d50(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount,
                   uint32_t auiItemSize);

class BSFixedString {
public:
    BSFixedString();

    const char* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PC_PDB_2019 0x141b24310
template <>
bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    size = 0;
    const bool bReserved = FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(&this->size),
                                         BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                                         aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize,
                                         sizeof(BSFixedString));
    if (bReserved && aiInitialSize) {
        BSFixedString* pItems = static_cast<BSFixedString*>(data);
        for (unsigned int i = 0; i < aiInitialSize; ++i) {
            new (&pItems[i]) BSFixedString();
        }
        size = aiInitialSize;
    }
    return bReserved;
}
}   // namespace f4m_141b24310
