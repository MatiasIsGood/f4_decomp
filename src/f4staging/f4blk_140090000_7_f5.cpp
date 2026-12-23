// src/f4staging/f4blk_140090000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1400979b0
namespace f4m_1400979b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const float DAT_142c48d60;

class BSExtraData
{
public:
    BSExtraData(uint8_t aucType)
        : pNext(nullptr)
        , usFlags(0)
        , ucType(aucType)
    {
    }

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class ExtraHeadTrackingWeight : public BSExtraData
{
public:
    ExtraHeadTrackingWeight()
        : BSExtraData(0x94)
        , fWeight(1.0f)
    {
    }

    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    virtual ~ExtraHeadTrackingWeight();

    float fWeight;
};

class ExtraDataList;
extern "C" BSExtraData* FUN_1400436a0(ExtraDataList* apList, uint8_t aucType);

class ExtraDataList
{
public:
    bool RemoveExtra(uint8_t aucType);
    BSExtraData* AddExtra(BSExtraData* apExtra);

    void SetHeadTrackingWeight(float afWeight);
};

struct MemoryManagerAutoContext
{
    MemoryManagerAutoContext(uint32_t auiContext)
        : uiPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryManagerAutoContext()
    {
        DAT_146a8c9c0 = uiPrevContext;
    }

    uint32_t uiPrevContext;
};

// Sets or removes the head tracking weight extra data entry on this list.
// src: PC_PDB_2019 0x1400979b0
void ExtraDataList::SetHeadTrackingWeight(float afWeight)
{
    MemoryManagerAutoContext autoContext(0x5e);

    if (afWeight == DAT_142c48d60)
    {
        RemoveExtra(0x94);
    }
    else
    {
        ExtraHeadTrackingWeight* pExtra = static_cast<ExtraHeadTrackingWeight*>(FUN_1400436a0(this, 0x94));
        if (!pExtra)
        {
            pExtra = new ExtraHeadTrackingWeight();
            AddExtra(pExtra);
        }
        pExtra->fWeight = afWeight;
    }
}
}   // namespace f4m_1400979b0
