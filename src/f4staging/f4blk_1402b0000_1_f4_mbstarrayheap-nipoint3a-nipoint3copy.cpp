// src/f4staging/f4blk_1402b0000_1_f4_mbstarrayheap-nipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1402b14b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1402b14b0 {
// BGSDismembermentManager::PostprocessCut: builds the limb node of a finished cut. It collects the hit bone and the cut
// shapes under the renderer lock, maps the bones, clones the bone tree below the cut root, creates the limb root node
// when the state has none, runs the per-shape limb pass and the root collision fix, updates the decals of the high
// actors, and hands the cloned root back through the output pointer.
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    static void* operator new(size_t aSize);
    static void operator delete(void* apMem);
    virtual void Vfunc10();
    virtual void Vfunc18();
    virtual void Vfunc20();
    virtual void Vfunc28();
    virtual void Vfunc30();
    virtual void Vfunc38();
    virtual void Vfunc40();
    virtual void Vfunc48();
    virtual void Vfunc50();
    virtual void Vfunc58();
    virtual void Vfunc60();
    virtual void Vfunc68();
    virtual void Vfunc70();
    virtual void Vfunc78();
    virtual void Vfunc80();
    virtual void Vfunc88();
    virtual void Vfunc90();
    virtual void Vfunc98();
    virtual void VfuncA0();
    virtual void VfuncA8();
    virtual void VfuncB0();
    virtual void VfuncB8();
    virtual void VfuncC0();
    virtual void VfuncC8();
    virtual void VfuncD0();
    virtual void VfuncD8();
    virtual void VfuncE0();
    virtual void VfuncE8();
    virtual void VfuncF0();
    virtual void VfuncF8();
    virtual void Vfunc100();
    virtual void Vfunc108();
    virtual void Vfunc110();
    virtual void Vfunc118();
    virtual void Vfunc120();
    virtual void Vfunc128();
    virtual void Vfunc130();
    virtual void Vfunc138();
    virtual void Vfunc140();
    virtual void Vfunc148();
    virtual void Vfunc150();
    virtual void Vfunc158();
    virtual void Vfunc160();
    virtual void Vfunc168();
    virtual void Vfunc170();
    virtual void Vfunc178();
    virtual void Vfunc180();
    virtual void Vfunc188();
    virtual void Vfunc190();
    virtual void Vfunc198();
    virtual void Vfunc1A0();
    virtual void Vfunc1A8();
    virtual void Vfunc1B0();
    virtual void Vfunc1B8();
    virtual void Vfunc1C0();
    virtual void Vfunc1C8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiNumChildren);
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
};

class BSSubIndexTriShape;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCur) : pCur(apCur) {}
    T& operator*() const { return *pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    T* pCur;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();
    void Deallocate();
    void* QBuffer() { return pBuffer; }
protected:
    ~BSTAlignedHeapArrayAllocatorBase();
public:
    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unk0C;
};

template <int ALIGN>
struct BSTAlignedHeapArrayAllocator
{
    class AlignedAllocator : public BSTAlignedHeapArrayAllocatorBase
    {
    };

    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
    public:
        AllocatorFunctor(AlignedAllocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        AlignedAllocator* pAllocator;
    };
};

void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: the base's out-of-line constructor and destructor called by address (the shared header keeps them opt-in)
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        Clear(true);
        FUN_141b10fc0(this);
    }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* pItems = static_cast<T*>(Allocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }

    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTAlignedArray : public BSTArray<T, BSTAlignedHeapArrayAllocator<16>::AlignedAllocator>
{
public:
    explicit BSTAlignedArray(uint32_t auiReserve)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
        InitialReserve(functor, auiReserve, sizeof(T));
    }
};

template <class T, class A>
BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    T* pFirst = 0;
    if (arArray.size)
        pFirst = static_cast<T*>(arArray.QBuffer());
    return BSTArrayIterator<T>(pFirst);
}

template <class T, class A>
BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.QBuffer()) + arArray.size);
}

// Q14: the aligned array's begin as one conditional (the buffer is loaded before the count test)
template <class T>
BSTArrayIterator<T> begin(BSTAlignedArray<T>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.QBuffer()));
}

template <class T>
BSTArrayIterator<T> end(BSTAlignedArray<T>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.QBuffer()) + arArray.size);
}

// Q14: the end pointer set as zero-then-assign
template <class T, class A>
T* QEnd(BSTArray<T, A>& arArray)
{
    T* pLast = 0;
    if (arArray.size)
        pLast = static_cast<T*>(arArray.QBuffer()) + arArray.size;
    return pLast;
}

struct DISMEMBERMENT_CREATION_DATA
{
    __m128 Rotate0;
    __m128 Rotate1;
    __m128 Rotate2;
    __m128 Translate;
    uint64_t unk40;
    NiNode* pRoot;
    NiNode* pLimbNode;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    float fCutOffset;
    uint32_t unk84;
    uint64_t unk88;
    uint32_t unk90;
    uint32_t uiSegment;
    uint32_t unk98;
    uint8_t unk9C;
    uint8_t unk9D;
    uint8_t unk9E;
    bool bUseNodes;
};

namespace BSDismember
{
    struct DismemberCSData;
    struct BoneMapEntry;
}

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class Key, class Index, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        Node* pFirstChild;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint32_t uiCount;
        uint32_t unk6C;
        uint64_t unk70;
        uint64_t unk78;
    };

    BSTBTreePolicy() : uiSize(0), uiOrder(6), pRoot(0), unk18(0)
    {
        Node* pNode = static_cast<Node*>(Allocator::Allocate(NODE_SIZE));
        pNode->uiCount = 0;
        pNode->pFirstChild = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();

    uint32_t uiSize;
    uint32_t uiOrder;
    Node* pRoot;
    uint64_t unk18;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneMap;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int SIZE>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(0), pEntries(0) {}
protected:
    ~BSTScatterTableBase();
public:
    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t unk18;
    void* pEntries;
};

extern const uint32_t DAT_1436d8ca8;
extern const uint32_t DAT_1436d8cac;

template <class Value>
class NiObjectMap : public BSTScatterTableBase<BSTScatterTableTraits<NiObject*, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, Value, BSTScatterTableDefaultKVStorage> >, 256> >
{
public:
    NiObjectMap(const uint32_t* apSentinel) { this->pSentinel = apSentinel; }
};

struct ObjectMapHolder
{
    uint64_t unk00;
};

struct CloneObjectMap : public ObjectMapHolder, public NiObjectMap<NiObject*>
{
    CloneObjectMap() : NiObjectMap<NiObject*>(&DAT_1436d8ca8) {}
};

struct ProcessedMap : public ObjectMapHolder, public NiObjectMap<bool>
{
    ProcessedMap() : NiObjectMap<bool>(&DAT_1436d8cac) {}
};

extern const bool DAT_1438488fc;

namespace BSDismember
{
    struct CloneDimensions
    {
        CloneDimensions() : bFlag(DAT_1438488fc)
        {
            // Q14: the depth assigned in the body, after the flag (store order)
            uiDepth = 1;
            Scale.x = Scale.y = Scale.z = 1.0f;
        }
        CloneObjectMap ClonedObjects;
        ProcessedMap ProcessedObjects;
        uint32_t uiDepth;
        bool bFlag;
        NiPoint3 Scale;
    };

    class FindRootFunctor
    {
    public:
        FindRootFunctor(BoneMap& arMap) : pBoneMap(&arMap), pRoot(0), uiCount(0) {}
        void operator()(NiNode* apNode)
        {
            if (apNode)
                DoFind(apNode);
        }
    private:
        bool DoFind(NiNode* apNode);
    public:
        BoneMap* pBoneMap;
        NiNode* pRoot;
        uint32_t uiCount;
    };

    class CloneBoneFunctor
    {
    public:
        CloneBoneFunctor(BoneMap& arMap, void* apInput, CloneDimensions& arDimensions, NiNode* apRoot)
            : pBoneMap(&arMap), pInput(apInput), pDimensions(&arDimensions), pRoot(apRoot), pHitBone(0), bA(false), bB(false)
        {
        }
        NiNode* CloneRoot();
    private:
        NiNode* DoClone(NiNode* apNode, bool abA, bool abB);
    public:
        BoneMap* pBoneMap;
        void* pInput;
        CloneDimensions* pDimensions;
        NiNode* pRoot;
        NiNode* pHitBone;
        bool bA;
        bool bB;
    };
}

struct LimbEntry
{
    NiPointer<NiAVObject> spObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

struct HighActorEntry;

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    BSTArray<HighActorEntry*> HighActors;
    BSSpinLock ListLock;
};

extern ProcessLists* DAT_1458cee98;

namespace BSGraphics
{
    class Renderer
    {
    };
    extern Renderer gRenderer;
}

// Q14: the renderer's lock pair and the name setter, called by address (the symbol map has no usable names for them)
void FUN_141d0b390(BSGraphics::Renderer* apRenderer);
void FUN_141d0b3b0(BSGraphics::Renderer* apRenderer);
void FUN_141b97810(NiObjectNET* apObject, const BSFixedString& arName);

extern const BSFixedString DAT_1458d5010;

class BGSDismembermentManager
{
public:
    class DismemberState
    {
    public:
        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<BSDismember::DismemberCSData*> PostProcessShapeDataArray;
        BSTArray<NiPointer<BSSubIndexTriShape> > PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };

    void PostprocessCut(NiPointer<NiNode>& aOutput, DismemberState& arInput);
};

// Q14: the root read through the functor's own state pointer
inline NiNode* BSDismember::CloneBoneFunctor::CloneRoot()
{
    return DoClone(static_cast<BGSDismembermentManager::DismemberState*>(pInput)->CreationData.pRoot, false, false);
}

enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};

struct HitBoneFunctor
{
    int* pIntersectedSubSegment;
    BGSDismembermentManager::DismemberState* pInput;
};

struct CollectBonesFunctor
{
    NiPoint3A* pStumpCenter;
    BGSDismembermentManager::DismemberState* pInput;
    NiPoint3A* pLimbCenter;
    BoneMap* pBoneMap;
    BGSDismembermentManager* pManager;
    char* pLimbGeomName;
    BSTAlignedArray<LimbEntry>* pLimbA;
};

struct LimbFunctor
{
    NiPoint3A* pStumpCenter;
    BGSDismembermentManager* pManager;
    NiPoint3A* pLimbCenter;
    BGSDismembermentManager::DismemberState* pInput;
    NiNode** ppHitBone;
    NiPointer<NiNode>* pspRoot;
};

struct DecalFunctor
{
    NiPointer<BSSubIndexTriShape>* pDecal;
    BGSDismembermentManager::DismemberState* pInput;
    int* pIntersectedSubSegment;
};

ForEachResult FUN_1402b4a20(HitBoneFunctor* apFunctor, BSDismember::DismemberCSData* apData);
ForEachResult FUN_1402b4b90(CollectBonesFunctor* apFunctor, BSDismember::DismemberCSData* apData);
ForEachResult FUN_1402b6f20(LimbFunctor* apFunctor, LimbEntry& arEntry);
ForEachResult FUN_1402b7380(DecalFunctor* apFunctor, HighActorEntry*& arEntry);
void FUN_1402b27c0(NiPointer<NiNode>& arspRoot);

// Q14: the spin lock's acquire, inlined as the game's code has it
inline void LockSpin(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread)
    {
        _InterlockedIncrement((long*)&arLock.lockCount);
    }
    else
    {
        uint32_t uiSpins = 0;
        if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0))
        {
            do
            {
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0));
        }
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
}

// src: PC_PDB_2019 0x1402b14b0
void BGSDismembermentManager::PostprocessCut(NiPointer<NiNode>& aOutput, DismemberState& arInput)
{
    BSTAlignedArray<LimbEntry> limbA(32);
    char limbGeomName[] = "Limb";
    NiPoint3A stumpCenter(NiPoint3::ZERO);
    NiPoint3A limbCenter(NiPoint3::ZERO);
    NiPointer<NiNode> spResult;
    int intersectedSubSegment = -1;

    FUN_141d0b390(&BSGraphics::gRenderer);
    {
        HitBoneFunctor phitbone = { &intersectedSubSegment, &arInput };
        BSTArrayIterator<BSDismember::DismemberCSData*> it = begin(arInput.PostProcessShapeDataArray);
        BSTArrayIterator<BSDismember::DismemberCSData*> itEnd = end(arInput.PostProcessShapeDataArray);
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<BSDismember::DismemberCSData*>* pIt = &it;
        for (; *pIt != itEnd; ++*pIt)
        {
            if (FUN_1402b4a20(&phitbone, **pIt) != kForEachContinue)
                break;
        }
    }
    FUN_141d0b3b0(&BSGraphics::gRenderer);

    BoneMap boneMap;
    {
        CollectBonesFunctor cb = { &stumpCenter, &arInput, &limbCenter, &boneMap, this, limbGeomName, &limbA };
        BSTArrayIterator<BSDismember::DismemberCSData*> it = begin(arInput.PostProcessShapeDataArray);
        BSTArrayIterator<BSDismember::DismemberCSData*> itEnd = end(arInput.PostProcessShapeDataArray);
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<BSDismember::DismemberCSData*>* pIt = &it;
        for (; *pIt != itEnd; ++*pIt)
        {
            if (FUN_1402b4b90(&cb, **pIt) != kForEachContinue)
                break;
        }
    }

    BSDismember::CloneDimensions dimensions;
    BSDismember::FindRootFunctor fr(boneMap);
    fr(arInput.CreationData.pRoot);
    BSDismember::CloneBoneFunctor cproc(boneMap, &arInput, dimensions, fr.pRoot);
    NiPointer<NiNode> sprootBoneParent(cproc.CloneRoot());
    NiNode* pHitBone = cproc.pHitBone;

    if (limbA.size && sprootBoneParent && pHitBone)
    {
        if (!arInput.pLimbRoot)
        {
            arInput.pLimbRoot = new NiNode(0);
            FUN_141b97810(arInput.pLimbRoot, DAT_1458d5010);
            arInput.CreationData.pRoot->AttachChild(arInput.pLimbRoot, true);
        }
        LimbFunctor limbFunctor = { &stumpCenter, this, &limbCenter, &arInput, &pHitBone, &sprootBoneParent };
        BSTArrayIterator<LimbEntry> it = begin(limbA);
        BSTArrayIterator<LimbEntry> itEnd = end(limbA);
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<LimbEntry>* pIt = &it;
        for (; *pIt != itEnd; ++*pIt)
        {
            if (FUN_1402b6f20(&limbFunctor, **pIt) != kForEachContinue)
                break;
        }
        FUN_1402b27c0(sprootBoneParent);
    }
    spResult = sprootBoneParent;

    BSTArrayIterator<NiPointer<BSSubIndexTriShape> > decalIt = begin(arInput.PostProcessDecalArray);
    NiPointer<BSSubIndexTriShape>* pDecalEnd = QEnd(arInput.PostProcessDecalArray);
    // Q14: the iterator is reached through its address, which keeps it in its stack slot
    BSTArrayIterator<NiPointer<BSSubIndexTriShape> >* pDecalIt = &decalIt;
    for (; pDecalIt->pCur != pDecalEnd; ++*pDecalIt)
    {
        ProcessLists* pProcessLists = DAT_1458cee98;
        DecalFunctor decalFunctor = { &**pDecalIt, &arInput, &intersectedSubSegment };
        LockSpin(pProcessLists->ListLock);
        for (BSTArrayIterator<HighActorEntry*> entryIt = begin(pProcessLists->HighActors),
             entryEnd = end(pProcessLists->HighActors); entryIt != entryEnd; ++entryIt)
        {
            if (FUN_1402b7380(&decalFunctor, *entryIt) != kForEachContinue)
                break;
        }
        pProcessLists->ListLock.Unlock();
    }

    aOutput = spResult;
}
}   // namespace f4m_1402b14b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
