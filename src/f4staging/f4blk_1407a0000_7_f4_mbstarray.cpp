// src/f4staging/f4blk_1407a0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x1407a7700
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407a7700 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1407a7700

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class NiNode;

class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;
    virtual void* GetSlot3();
    virtual NiNode* IsNode();
};

class NiNode : public NiObject {};
class BSTriShape : public NiObject {};
class BSDistantObjectInstanceDataBlock : public NiObject {};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();

    uint32_t GetSize() const { return m_uiSize; }
    T& GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

class BSStream {
public:
    uint32_t GetObjectCount() const { return kTopObjects.GetSize(); }
    NiObject* GetObjectAt(uint32_t uiIndex) const { return kTopObjects.GetAt(uiIndex); }

    char pad000[0x358];
    NiTLargeArray<NiPointer<NiObject> > kTopObjects;   // 358
};

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    uint32_t AddBlock(BSTriShape* apShape, BSDistantObjectInstanceDataBlock* apBlock);
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<A> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, A::capacity, sizeof(T));
        }
        T* pSlot = (T*)A::data + uiIndex;
        if (pSlot)
            *pSlot = arItem;
    }
};

extern int DAT_145a077a4;
extern int DAT_145a077a8;

class BGSTerrainNode;

class BGSDistantObjectBlock {
public:
    BGSDistantObjectBlock(BGSTerrainNode* apNode, BSStream& arLoadedStream);

    BGSTerrainNode* pNode;                                       // 00
    NiPointer<NiNode> spNode;                                    // 08
    BSTArray<unsigned int, BSTArrayHeapAllocator> pInstanceGroups;   // 10
    bool bDoneLoading;                                           // 28
    bool bAttached;                                              // 29
    bool bPrepared;                                              // 2A
};

BGSDistantObjectBlock::BGSDistantObjectBlock(BGSTerrainNode* apNode, BSStream& arLoadedStream)
    : pNode(apNode), bDoneLoading(false), bAttached(false), bPrepared(false)
{
    ++DAT_145a077a4;
    MemoryContextScope Context(0x54);
    if (arLoadedStream.GetObjectAt(0)->IsNode())
        spNode = (NiNode*)arLoadedStream.GetObjectAt(0);
    uint32_t uiCount = (arLoadedStream.GetObjectCount() - 1) / 2;
    for (uint32_t i = 1; i <= uiCount; i += 2) {
        NiPointer<BSTriShape> spShape = (BSTriShape*)arLoadedStream.GetObjectAt(i);
        NiPointer<BSDistantObjectInstanceDataBlock> spBlock = (BSDistantObjectInstanceDataBlock*)arLoadedStream.GetObjectAt(i + 1);
        pInstanceGroups.Add(BSDistantObjectInstanceRenderer::QInstance().AddBlock(spShape, spBlock));
        ++DAT_145a077a8;
    }
}
}   // namespace f4m_1407a7700
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
