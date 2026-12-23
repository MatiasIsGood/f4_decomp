// src/f4staging/f4blk_1401e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401ea820
namespace f4m_1401ea820 {
class NiAVObject;
class NiCamera;
class BSCullingProcess;
class BSShaderAccumulator;
class VatsEffectTarget;

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern "C" {
extern uint8_t DAT_1436dba00;
extern BSFixedString DAT_145c08f00;
extern BSFixedString DAT_145c08ef8;
extern BSShaderAccumulator* DAT_1458df5b8;

void FUN_1401e9ed0(NiCamera* apCamera, VatsEffectTarget& arTarget, BSCullingProcess& arCulling);
}

struct BSTScatterTableDefaultKVStorage {};

template <class KeyT>
struct BSTScatterTableDefaultHashPolicy {};

template <class KeyT, class ValueT, class StorageT>
struct BSTScatterTableEntry {};

template <class EntryT>
struct BSTScatterTableHeapAllocator {};

template <class KeyT, class ValueT, class StorageT, class HashPolicyT, class AllocatorT, uint32_t MinSize>
struct BSTScatterTableTraits {};

template <class TraitsT>
class BSTScatterTableBase {
public:
    BSTScatterTableBase()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pSentinel(&DAT_1436dba00)
        , pEntries(NULL) {}

protected:
    ~BSTScatterTableBase();

public:
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocPad;
    void* pEntries;
};

template <class KeyT, class ValueT>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            KeyT,
            ValueT,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<KeyT>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<KeyT, ValueT, BSTScatterTableDefaultKVStorage> >,
            8> > Base;
};

template <class KeyT, class ValueT, template <class, class> class TableT>
class BSTHashMap : public TableT<KeyT, ValueT>::Base {
public:
    ~BSTHashMap() {}
};

struct SegmentBoneMapHolder {
    uint64_t uiMapHeader;
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> Table;
};

class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData() {}
    BSGeometrySegmentFlagData(const BSGeometrySegmentFlagData& arOther) {
        *this = arOther;
    }

    BSGeometrySegmentFlagData& operator=(const BSGeometrySegmentFlagData& arOther);
    void SetAllSegmentBoneNames(const BSFixedString& arName);
    void SetSegmentBoneName(unsigned int auiKey, const BSFixedString& arName);

    SegmentBoneMapHolder SegmentMap;
    BSFixedString sDefaultBoneName;
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kFlag34 = 0x34,
        kFlag3B = 0x3B,
        kFlag40 = 0x40
    };

    static bool SetFlagRecurse(
        NiAVObject* apObject,
        EShaderPropertyFlag aeFlag,
        bool abEnable,
        bool abUnknown,
        EShaderPropertyFlag aeMaskFlag);
};

class NiAVObject {};

class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
};

class BSShaderUtil {
public:
    static void RenderScene(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, bool abClear);
};

class VatsSegmentRenderFunctor;

class VatsEffectControl {
private:
    friend class VatsSegmentRenderFunctor;
    static unsigned int EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arObject);
    static unsigned int RestoreOriginalSegments(VatsEffectTarget& arTarget);
};

template <class T, uint32_t N>
class BSTSmallArray {
public:
    T& operator[](uint32_t auiIndex) {
        T* pBase = (uiAllocSize & 0x80000000u) != 0 ? aLocal : pHeap;
        return pBase[auiIndex];
    }

    uint32_t uiAllocSize;
    uint32_t uiAllocPad;
    union {
        T* pHeap;
        T aLocal[N];
    };
    uint32_t uiSize;
    uint32_t uiSizePad;
};

class VatsEffectTarget {
public:
    void ResetSegmentVisibility() {
        SegData.SetAllSegmentBoneNames(DAT_145c08f00);
        bUseSegmentVisibility = false;
    }

    void EnableSegment(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) {
        if (!bUseSegmentVisibility) {
            SegData.SetAllSegmentBoneNames(DAT_145c08f00);
        }
        SegData.SetSegmentBoneName(
            ((static_cast<uint32_t>(static_cast<uint8_t>(auiSegmentIndex)) << 8) |
             static_cast<uint8_t>(auiSubSegmentIndex)) << 8,
            DAT_145c08ef8);
        bUseSegmentVisibility = true;
    }

    uint64_t uiTargetField00;
    BSTSmallArray<NiAVObject*, 4> Nodes;
    BSGeometrySegmentFlagData SegData;
    uint64_t uiTargetField70;
    uint64_t uiTargetField78;
    uint64_t uiTargetField80;
    uint64_t uiTargetField88;
    uint64_t uiTargetField90;
    uint64_t uiTargetField98;
    bool bUseSegmentVisibility;
};

class VatsSegmentRenderFunctor {
public:
    void operator()(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    VatsEffectTarget* pTarget;
    NiCamera** ppCamera;
    BSCullingProcess* pCullingProcess;
};

// src: PC_PDB_2019 0x1401ea820
void VatsSegmentRenderFunctor::operator()(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const {
    BSGeometrySegmentFlagData prevVisData(pTarget->SegData);
    bool bPrevUse = pTarget->bUseSegmentVisibility;

    pTarget->ResetSegmentVisibility();
    pTarget->EnableSegment(auiSegmentIndex, auiSubSegmentIndex);

    VatsEffectTarget* pTgt = pTarget;
    uint32_t uiEnabledCount = 0;
    for (uint32_t i = 0; i < pTgt->Nodes.uiSize; ++i) {
        NiAVObject*& rpObj = pTgt->Nodes[i];
        if (rpObj != NULL) {
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag34,
                true,
                false,
                BSShaderProperty::kFlag40);
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag3B,
                !pTgt->bUseSegmentVisibility,
                false,
                BSShaderProperty::kFlag40);
            static_cast<BSGeometry*>(rpObj)->UpdateShaderProperty();
            uiEnabledCount += VatsEffectControl::EnableVatsSegments(*pTgt, *rpObj);
        }
    }

    if (uiEnabledCount != 0) {
        FUN_1401e9ed0(*ppCamera, *pTarget, *pCullingProcess);
        BSShaderUtil::RenderScene(*ppCamera, DAT_1458df5b8, true);
    }

    VatsEffectTarget* pTgt2 = pTarget;
    for (uint32_t i = 0; i < pTgt2->Nodes.uiSize; ++i) {
        NiAVObject*& rpObj = pTgt2->Nodes[i];
        if (rpObj != NULL) {
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag34,
                false,
                false,
                BSShaderProperty::kFlag40);
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag3B,
                false,
                false,
                BSShaderProperty::kFlag40);
            static_cast<BSGeometry*>(rpObj)->UpdateShaderProperty();
            VatsEffectControl::RestoreOriginalSegments(*pTgt2);
        }
    }

    pTarget->SegData = prevVisData;
    pTarget->bUseSegmentVisibility = bPrevUse;
}
}   // namespace f4m_1401ea820
