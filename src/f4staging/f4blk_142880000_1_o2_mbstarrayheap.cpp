// src/f4staging/f4blk_142880000_1_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142881b10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_142881b10 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSRenderPass;

// Frame counter used by the command-buffer pass cache.
extern unsigned int DAT_146541f88;
// Last warning frame for a full command buffer (pdb data name).
extern unsigned int DAT_146732c30;

// BSTArray_inst.h supplies the layout only. The inline insertion uses the allocator
// functor and element stride from the kept AddUninitialized body.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// Scatter-table layout also appears in the BSShaderAccumulator renderer declaration.
template <class Container, class Access> struct BSTSmallIndexScatterTableTraits { typedef Container ContainerType; };

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint32_t* puiUnknown08; // meaning unknown
    uint32_t uiUnknown10;  // meaning unknown
    uint32_t uiUnknown14;  // meaning unknown
    uint32_t uiUnknown18;  // meaning unknown
    uint32_t uiUnknown1C;  // meaning unknown

    void Insert(unsigned int auiIndex, const typename Traits::ContainerType& arArray);
};
// src: PC_PDB_2019 0x142881b10 (BSBatchRenderer and PassGroup layouts)
class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        BSRenderPass* pPassHead;            // 00
        unsigned int uiPassEnum;            // 08
        unsigned short usNextPassGroup;     // 0c
        unsigned short usCommandBufferPasses;  // 0e
    };

    struct GeometryGroup;

    // Command slots followed by the write cursor and frame stamp.
    struct CommandBufferPassesData
    {
        char* apUnknown00[8192];          // meaning unknown; buffer of command pointers used below
        char** ppUnknown10000;            // meaning unknown
        uint64_t uiUnknown10008;          // meaning unknown
        unsigned int uiUnknown10010;      // meaning unknown
    };

    struct CommandBufferPassesDataEntry
    {
        CommandBufferPassesData* pUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;          // meaning unknown
    };

    struct RenderPassMapAccess;
    struct CommandBufferPassesMapAccess;

    virtual ~BSBatchRenderer();

private:
    CommandBufferPassesData* AllocateCommandBufferPassesData(unsigned int auiIndex);
    void UpdateCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum, char* apCommandBuffer,
                                   PassGroup* apPassGroup);

public:
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<
        BSTArray<PassGroup, BSTArrayHeapAllocator>, RenderPassMapAccess> > RenderPassMap[13];
    unsigned int kActivePassIndexListA[13][2];  // PDB active-pass index lists
    unsigned int uiCurrentFirstPass;
    unsigned int uiCurrentLastPass;
    bool bAutoClearPasses;
    GeometryGroup* pGeometryGroupsA[23];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
    BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator> CommandBufferPassesA;  // 428
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<
        BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, CommandBufferPassesMapAccess> > CommandBufferPasses;
};

// src: PC_PDB_2019 0x142881b10
void BSBatchRenderer::UpdateCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum,
                                               char* apCommandBuffer, PassGroup* apPassGroup)
{
    CommandBufferPassesData* pData = 0;

    if (auiGroup == 0xffffffff && apPassGroup && apPassGroup->usCommandBufferPasses != 0xffff)
    {
        unsigned short usIndex = apPassGroup->usCommandBufferPasses;
        pData = CommandBufferPassesA[usIndex].pUnknown00;
        if (!pData)
            pData = AllocateCommandBufferPassesData(usIndex);
        else
        {
            if (pData->uiUnknown10010 != DAT_146541f88)
            {
                pData->ppUnknown10000 = pData->apUnknown00;
                pData->uiUnknown10010 = DAT_146541f88;
            }
        }
    }
    else
    {
        auto& rMap = CommandBufferPasses;  // Q14: preserves index register at insertion
        unsigned int uiSlot = (auiPassEnum + auiGroup) & CommandBufferPasses.uiUnknown14;
        unsigned int uiEntry = CommandBufferPasses.puiUnknown08[uiSlot];
        unsigned __int64 uiKey = (static_cast<unsigned __int64>(auiGroup) << 32) | auiPassEnum;
        unsigned int uiIndex = 0;

        if ((uiEntry & 0xffff0000) != 0xffff0000)
        {
            uiIndex = uiEntry >> 16;
            if (CommandBufferPassesA[uiIndex].uiUnknown08 == uiKey)
                pData = CommandBufferPassesA[uiIndex].pUnknown00;
            while (!pData && (uiEntry & 0xffff) != 0xffff)
            {
                uiEntry = CommandBufferPasses.puiUnknown08[uiEntry & 0xffff];
                uiIndex = uiEntry >> 16;
                if (CommandBufferPassesA[uiIndex].uiUnknown08 == uiKey)
                {
                    pData = CommandBufferPassesA[uiIndex].pUnknown00;
                    if (!pData)
                        pData = AllocateCommandBufferPassesData(uiIndex);
                }
            }
        }

        if (pData)
        {
            if (pData->uiUnknown10010 != DAT_146541f88)
            {
                pData->ppUnknown10000 = pData->apUnknown00;
                pData->uiUnknown10010 = DAT_146541f88;
            }
        }
        else
        {
            uiIndex = CommandBufferPassesA.AddUninitialized();
            if (uiIndex != 0xffffffff)
            {
                const CommandBufferPassesDataEntry kEmptyEntry = { 0, 0 };
                new (&CommandBufferPassesA[uiIndex]) CommandBufferPassesDataEntry(kEmptyEntry);
            }
            pData = AllocateCommandBufferPassesData(uiIndex);
            CommandBufferPassesA[uiIndex].uiUnknown08 = uiKey;
            rMap.Insert(uiIndex, CommandBufferPassesA);
        }

        if (auiGroup == 0xffffffff && apPassGroup)
            apPassGroup->usCommandBufferPasses = static_cast<unsigned short>(uiIndex);
    }

    if (pData->ppUnknown10000 != &pData->apUnknown00[8192])
    {
        *pData->ppUnknown10000 = apCommandBuffer;
        ++pData->ppUnknown10000;
    }
    else
    {
        unsigned int uiLastWarningFrame = DAT_146732c30;
        if (DAT_146541f88 != uiLastWarningFrame)
            uiLastWarningFrame = DAT_146541f88;
        DAT_146732c30 = uiLastWarningFrame;
    }
}
}   // namespace f4m_142881b10
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
