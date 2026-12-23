// src/f4staging/f4blk_1407c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1407c6370
namespace f4m_1407c6370 {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

class TESObjectCELL : public TESForm
{
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);

    uint64_t unk00[0x58 / 8];
    TESObjectCELL* pInteriorCell;   // 58
};

extern "C" TES* DAT_145aa4288;

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        bool IsCellVisibilityActive(uint32_t auiCellID) const;
    };
}

extern "C" BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

class BSGeometrySegmentData
{
public:
    void EnableAllSegments();
    void EnableSegment(uint32_t auiSegment, uint32_t auiSubSegment, bool abUpdate);
    void DisableSegment(uint32_t auiSegment, uint32_t auiSubSegment, bool abUpdate);
    bool GetSegmentEnabled(uint32_t auiSegment, uint32_t auiSubSegment) const;
    bool GetSegmentEmpty(uint32_t auiSegment, uint32_t auiSubSegment) const;
    void UpdateDrawData();

    uint32_t GetNumSegments() const { return bSingleSegment ? 1 : uiNumSegments; }

    uint64_t unk00[5];
    uint32_t unk28;
    uint32_t uiNumSegments;   // 2c
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    bool bSingleSegment;      // 3d
};

class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual BSGeometry* IsGeometry();   // 68
};

class BSGeometry : public NiAVObject
{
public:
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual BSGeometrySegmentData* GetSegmentData();   // 1d8
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    uint16_t GetSize() const { return m_usESize; }
    T& GetAt(uint32_t auiIndex) { return m_pBase[auiIndex]; }

    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008[(0x120 - 8) / 8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

class BGSTerrainManager;

class BGSTerrainNode
{
public:
    void UpdateWaterVisibility(NiNode* apWaterNode);

private:
    void BuildCellCache(BSScrapArray<TESObjectCELL*>& arCellCache) const;

    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    uint32_t uiNodeState;     // 40
    uint32_t uiNodeNumber;    // 44
    int16_t sBaseCellX;
    int16_t sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6370
void BGSTerrainNode::UpdateWaterVisibility(NiNode* apWaterNode)
{
    const bool& bwater = (uiNodeState >> 14) & 1;
    bool bcullWater = bwater && !DAT_145aa4288->pInteriorCell;
    uint32_t uiChildCount = apWaterNode->m_kChildren.GetSize();
    if (!bcullWater) {
        for (uint32_t i = 0; i < uiChildCount; ++i)
            apWaterNode->m_kChildren.GetAt(i)->IsGeometry()->GetSegmentData()->EnableAllSegments();
    } else {
        BSScrapArray<TESObjectCELL*> cellCache;
        BuildCellCache(cellCache);
        for (uint32_t i = 0; i < uiChildCount; ++i) {
            BSGeometrySegmentData* psegmentData = apWaterNode->m_kChildren.GetAt(i)->IsGeometry()->GetSegmentData();
            uint32_t uiNumSegments = psegmentData->GetNumSegments();
            for (uint32_t j = 0; j < uiNumSegments; ++j) {
                TESObjectCELL* pcell = cellCache[j];
                bool benabled = psegmentData->GetSegmentEnabled(j, 0xff);
                if (!psegmentData->GetSegmentEmpty(j, 0xff) && DAT_145aa4288->IsCellLoaded(pcell, true)
                    && DAT_1458d0aa8->IsCellVisibilityActive(pcell->iFormID)) {
                    if (benabled)
                        psegmentData->DisableSegment(j, 0xff, false);
                } else if (!benabled) {
                    psegmentData->EnableSegment(j, 0xff, false);
                }
            }
            psegmentData->UpdateDrawData();
        }
    }
}
}   // namespace f4m_1407c6370
