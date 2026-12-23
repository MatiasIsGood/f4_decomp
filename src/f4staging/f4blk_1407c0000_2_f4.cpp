// src/f4staging/f4blk_1407c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1407c2390
namespace f4m_1407c2390 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSTerrainNode: its fade flags at 0x40)
class BGSTerrainNode
{
public:
    void UpdateFade();

    // Whether any fade (in, out or a pending one) still runs.
    bool IsFading() const { return (uiFlags & 0x38000) != 0; }

    char cData00[0x40];
    unsigned int uiFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSTerrainManager: the fading nodes at 0xe8)
class BGSTerrainManager
{
public:
    void UpdateNodeFade();

    char cData00[0xe8];
    BSTArray<BGSTerrainNode*> FadingNodes;   // 0xe8
};

// Advances the fade of every fading node and drops the nodes whose fade has ended.
// src: PC_PDB_2019 0x1407c2390
void BGSTerrainManager::UpdateNodeFade()
{
    FadingNodes.ConditionalRemove([](BGSTerrainNode* apNode, bool& rbRemove) -> BSContainer::ForEachResult
    {
        apNode->UpdateFade();
        rbRemove = !apNode->IsFading();
        return BSContainer::Continue;
    }, true);
}
}   // namespace f4m_1407c2390

// @f4 0x1407c2490
namespace f4m_1407c2490 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};


class NiTexture;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer(T *pObject) throw() : m_pObject(pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    bool operator!=(const NiPointer &ptr) const { return m_pObject != ptr.m_pObject; }
};

template <class T> class NiTNewInterface {};

template <class T, class TAlloc> class NiTArray {
public:
    virtual ~NiTArray();
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void Compact() throw();
    void UpdateSize() {
        while (m_usSize > 0) {
            if (m_pBase[m_usSize - 1] != T(0))
                break;
            m_usSize--;
        }
    }
};

class NiNode {
public:
    char pad0[0x120];
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;

    void DetachAllChildren() throw();
    void CompactChildArray() {
        m_kChildren.Compact();
        m_kChildren.UpdateSize();
    }
};

class BGSTerrainNode {
public:
    enum CONTENT_TYPE {};
    void UnloadDataRecurse(CONTENT_TYPE aeDataToUnload) throw();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abShutdown) throw();
};

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData() throw();
};

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer &QInstance() throw();
    void SetTextures(NiTexture *apDiffuse, NiTexture *apNormal, NiTexture *apSpecular) throw();
};

struct ElementArray;
void ReleaseAll(ElementArray *apArray) throw();
extern ElementArray *DAT_145a54490;

template <unsigned int SIZE> struct LODBlock {
    char data[SIZE];
};
template <class TBlock> struct LODBlockCache {
    virtual void Unk00() throw();
    virtual void Reset() throw();
    char pad08[0xf8];
    TBlock aBlocks[128];
    char kBlockPool[8];
};
typedef LODBlock<0x26c> LODBlockA;
typedef LODBlock<0x28c> LODBlockB;
typedef LODBlock<0x44c> LODBlockC;
extern LODBlockCache<LODBlockA> *DAT_145a40070;
extern LODBlockCache<LODBlockB> *DAT_145a077c8;
extern LODBlockCache<LODBlockC> *DAT_145a1cc18;
extern void FUN_1407c42d0(void *self, LODBlockA **appBlock) throw();
extern void FUN_1407c43c0(void *self, LODBlockB **appBlock) throw();
extern void FUN_1407c41e0(void *self, LODBlockC **appBlock) throw();
extern NiNode *DAT_145a544b8;

class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace *pWorld;
    BGSTerrainNode *pRootNode;
    char pad18[0x3d - 0x18];
    bool bHasLOD;
    char pad3e[0x60 - 0x3e];
    bool bStaticDataLoaded;

    void UnloadAll(bool abUnloadStaticData, bool abShutdown);
};

// src: PC_PDB_2019 0x1407c2490
void BGSTerrainManager::UnloadAll(bool abUnloadStaticData, bool abShutdown) {
    MemoryContext context(0x51);
    if (!bHasLOD)
        return;
    BGSTerrainNode::CONTENT_TYPE eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x7f;
    if (!abShutdown)
        eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x6f;
    if (pRootNode)
        pRootNode->UnloadDataRecurse(eDataToUnload);
    ReleaseAll(DAT_145a54490);
    DAT_145a40070->Reset();
    DAT_145a077c8->Reset();
    DAT_145a1cc18->Reset();
    {
        LODBlockA *pBlock = DAT_145a40070->aBlocks;
        LODBlockA *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            FUN_1407c42d0(pEnd, &pBlock);
    }
    {
        LODBlockB *pBlock = DAT_145a077c8->aBlocks;
        LODBlockB *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            FUN_1407c43c0(pEnd, &pBlock);
    }
    {
        LODBlockC *pBlock = DAT_145a1cc18->aBlocks;
        LODBlockC *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            FUN_1407c41e0(pEnd, &pBlock);
    }
    if (abUnloadStaticData) {
        BGSTerrainChunk::DeallocateStaticData(false);
        BGSDistantTreeBlock::DeallocateStaticData();
        bStaticDataLoaded = false;
    }
    if (DAT_145a544b8) {
        DAT_145a544b8->DetachAllChildren();
        DAT_145a544b8->CompactChildArray();
    }
    if (abShutdown)
        BSDistantObjectInstanceRenderer::QInstance().SetTextures(0, 0, 0);
}
}   // namespace f4m_1407c2490
