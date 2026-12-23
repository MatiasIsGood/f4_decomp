// src/f4staging/f4blk_142700000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142705370
namespace f4m_142705370 {
uint64_t FUN_1427062f0();
uint64_t FUN_142706700(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142ca034c[];

uint64_t FUN_142705370(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = FUN_1427062f0();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value261 == 0) {
        return callResult211;
    } else {
        uint64_t loopValue1 = value261;
        for (;;) {
            const uint64_t callResult691 = FUN_142706700(arg1, loopValue1, reinterpret_cast<uintptr_t>(DAT_142ca034c), arg2, 1);
            const uint64_t value741 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value741;
            if (loopValue1 != 0) {
                continue;
            } else {
                return callResult691;
            }
        }
    }
}
}   // namespace f4m_142705370

// @f4 0x142705c00
namespace f4m_142705c00 {
namespace BSScript
{
    struct Variable
    {
        uint64_t uiType;
        uint64_t uiValue;
    };

    struct MemoryPage
    {
        bool IsInRange(const void* apPtr) const
        {
            const uint8_t* pPtr = static_cast<const uint8_t*>(apPtr);
            return pPtr >= cData && pPtr < cData + uiPageSize;
        }

        unsigned int uiPageSize;
        uint8_t cData[4];
    };

    template <class T, uint32_t N>
    struct BSTSmallArrayAllocator
    {
        const T* QBuffer() const
        {
            return bLocal ? aLocal : pHeap;
        }

        uint32_t uiCapacity : 31;
        uint32_t bLocal : 1;
        uint32_t uiPad04;
        union
        {
            T aLocal[N];
            T* pHeap;
        };
    };

    template <class T, uint32_t N>
    class SmallPageArray : public BSTSmallArrayAllocator<T, N>, public BSTArrayBase
    {
    public:
        const T& operator[](unsigned int auiIndex) const
        {
            return this->QBuffer()[auiIndex];
        }
    };

    class StackFrame
    {
    public:
        uint64_t pParent;
        StackFrame* pPreviousFrame;
        uint64_t pOwningFunction;
        uint64_t pOwningObjectType;
        unsigned int uiIP;
        unsigned int uiPad24;
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
        uint8_t cPad3D;
        uint16_t usPad3E;
    };

    class Stack
    {
    public:
        struct MemoryPageData
        {
            MemoryPage* pPage;
            unsigned int uiAvailableMemoryInBytes;
            unsigned int uiPad0C;
        };

    private:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kPages.size && !bFound)
            {
                bFound = kPages[uiPage].pPage->IsInRange(apFrame);
                if (!bFound)
                {
                    ++uiPage;
                }
            }
            return uiPage;
        }

        void CalculateVariablePosition(const StackFrame* apFrame, unsigned int auiIndex, unsigned int& aruiPageIndex, unsigned int& aruiByteOffset) const;

        uint64_t uiRefCount;
        uint64_t pPolicy;
        uint64_t pProfilePolicy;
        SmallPageArray<MemoryPageData, 3> kPages;
    };
}

// src: PC_PDB_2019 0x142705c00
void BSScript::Stack::CalculateVariablePosition(
    const BSScript::StackFrame* apFrame,
    unsigned int auiIndex,
    unsigned int& aruiPageIndex,
    unsigned int& aruiByteOffset) const
{
    if (aruiPageIndex >= kPages.size || !kPages[aruiPageIndex].pPage->IsInRange(apFrame))
    {
        aruiPageIndex = GetPageForFrame(apFrame);
    }

    aruiByteOffset = static_cast<unsigned int>(
        reinterpret_cast<const uint8_t*>(apFrame + 1) - kPages[aruiPageIndex].pPage->cData) +
        auiIndex * static_cast<unsigned int>(sizeof(Variable));

    while (static_cast<uint64_t>(aruiByteOffset) + sizeof(Variable) > kPages[aruiPageIndex].pPage->uiPageSize)
    {
        unsigned int uiPageSize = kPages[aruiPageIndex].pPage->uiPageSize;
        aruiByteOffset += kPages[aruiPageIndex].uiAvailableMemoryInBytes - uiPageSize;
        ++aruiPageIndex;
    }
}
}   // namespace f4m_142705c00
