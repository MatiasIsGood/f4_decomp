// src/f4staging/f4blk_141d60000_9_f4_mbstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x141d69ba0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141d69ba0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class NiObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    iterator begin() {
        T* p = 0;
        if (size)
            p = static_cast<T*>(Allocator::data);
        return p;
    }
    iterator end() {
        if (!size)
            return 0;
        return static_cast<T*>(Allocator::data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    uint32_t Add(const T& arItem) {
        uint32_t uiIdx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
            BSScrapArrayAllocator::QAllocSize(),
            sizeof(T));
        if (uiIdx != 0xFFFFFFFFu) {
            T* pSlot = static_cast<T*>(BSScrapArrayAllocator::QBuffer()) + uiIdx;
            if (pSlot)
                new (pSlot) T(arItem);
        }
        return uiIdx;
    }
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
public:
    BSTScatterTableBase(const uint32_t* apSentinel)
        : uiSize(0)
        , uiFreeCount(0)
        , uiLastFree(0)
        , pSentinel(apSentinel)
        , pTable(0) {}

protected:
    ~BSTScatterTableBase();

public:
    uint32_t uiHeader;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    const uint32_t* pSentinel;
    uint64_t uiAllocState;
    void* pTable;
};

extern const uint32_t DAT_1436d8ca8;
extern const uint32_t DAT_1436d8cac;
extern uint32_t DAT_145c08ea0;
extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern uint8_t DAT_1438488fc;

typedef BSTScatterTableTraits<
    NiObject*,
    NiObject*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
    256> NiCloneMapTraits;

typedef BSTScatterTableTraits<
    NiObject*,
    bool,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
    256> NiProcessMapTraits;

class NiCloneMap : public BSTScatterTableBase<NiCloneMapTraits> {
public:
    NiCloneMap() : BSTScatterTableBase<NiCloneMapTraits>(&DAT_1436d8ca8) {}
};

class NiProcessMap : public BSTScatterTableBase<NiProcessMapTraits> {
public:
    NiProcessMap() : BSTScatterTableBase<NiProcessMapTraits>(&DAT_1436d8cac) {}
};

class NiCloningProcess {
public:
    NiCloningProcess()
        : kCloneMap()
        , kProcessMap()
        , uiCopyType(DAT_145c08ea0)
        , cAppendChar(DAT_1438488fc)
        , kAppendPos(DAT_1438487d0, DAT_1438487d4, DAT_1438487d8) {}

    uint64_t uiCloneMapPrefix;
    NiCloneMap kCloneMap;
    uint64_t uiProcessMapPrefix;
    NiProcessMap kProcessMap;
    uint32_t uiCopyType;
    uint8_t cAppendChar;
    NiPoint3 kAppendPos;
};

class BSGeometry;
class NiNode;

namespace BSSkin {
    class Instance : public NiObject {
    public:
        Instance* MakeClone(NiCloningProcess& arCloning);

        BSTArray<void*> aBones;
        uint64_t aSkinState[4];
        NiNode* pRootBone;
    };
}

class NiAVObject : public NiObject {
public:
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual BSGeometry* IsGeometry(); // slot 10 (+0x50)

    uint64_t aAVState[34];
};

class BSGeometry : public NiAVObject {
public:
    void SetSkinInstance(BSSkin::Instance* apInstance);

    uint64_t aGeomState[4];
    NiPointer<BSSkin::Instance> spSkinInstance;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail); // slot 58 (+0x1d0)

    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

struct BoneRemapFunctor {
    NiNode** ppRootNode;
    BSSkin::Instance** ppSkin;
    uint32_t* pBoneIndex;
    const void* pBoneMap;
};

BSContainer::ForEachResult FUN_141d68690(BoneRemapFunctor* apFunctor, void* apBone);

struct SkinAttachVisitor {
    BSContainer::ForEachResult operator()(NiAVObject* pChild) const {
        BSGeometry* pGeom = pChild->IsGeometry();
        BSSkin::Instance* pSkin = pGeom ? pGeom->spSkinInstance.m_pObject : 0;
        if (pSkin) {
            NiCloningProcess kClone;
            pSkin = pSkin->MakeClone(kClone);
            pGeom->SetSkinInstance(pSkin);

            uint32_t uiBoneIdx = 0;
            BoneRemapFunctor kBoneFunc = { ppRootNode, &pSkin, &uiBoneIdx, &pBoneMap };
            for (void* pBone : pSkin->aBones) {
                if (FUN_141d68690(&kBoneFunc, pBone) != BSContainer::kContinue)
                    break;
            }

            pOutGeometries->Add(pGeom);
            pSkin->pRootBone = *ppRootNode;
            (*ppRootNode)->AttachChild(pGeom, true);
        }
        return BSContainer::kContinue;
    }

    NiNode** ppRootNode;
    void* pBoneMap;
    BSScrapArray<BSGeometry*>* pOutGeometries;
};

// src: PC_PDB_2019 0x141d69ba0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<SkinAttachVisitor>(const SkinAttachVisitor& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.m_usSize) {
        NiAVObject* pChild = m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}
}   // namespace f4m_141d69ba0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
