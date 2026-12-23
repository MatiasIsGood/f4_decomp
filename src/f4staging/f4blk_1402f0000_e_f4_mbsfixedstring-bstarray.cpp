// src/f4staging/f4blk_1402f0000_e_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x1402fe090
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402fe090 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1402fe090 (function name, parameters, locals and the layouts of BGSStaticCollection and BSFadeNode)

class NiNode;
class BSGeometry;
class bhkNPCollisionObject;
enum COL_LAYER { COL_LAYER_UNIDENTIFIED = 0 };

namespace BSContainer
{
    enum ForEachResult
    {
        FOREACH_STOP = 0,
        FOREACH_CONTINUE = 1
    };
}

namespace SettingHandlerMap
{
    void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap;

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0x10, true); }
    static void operator delete(void* pvMem);

    virtual void unknown010();   // slot 2 (+0x10)
    virtual void unknown018();   // slot 3 (+0x18)
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
};

class NiExtraData;
class NiExtraDataContainer;
struct CreateBSXFlags;

class NiObjectNET : public NiObject
{
public:
    NiExtraData* FUN_140301190(const BSFixedString& arKey, const CreateBSXFlags& arFunc);   // GetOrCreateExtraData

    BSFixedString m_kName;   // 0x10
    NiObject* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;   // 0x20
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    // Q14: one flag bit read through a shift
    bool GetFlagBit(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }
    void SetFlags(uint64_t uiFlags) { m_uFlags |= uiFlags; }

    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiObject* m_spCollisionObject;   // 0x100
    uint64_t m_uFlags;   // 0x108
    uint64_t uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiChildArraySize);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)

    void* m_kChildrenVtbl;   // 0x120
    NiPointer<NiAVObject>* m_pBase;   // 0x128
    unsigned short m_usMaxSize;   // 0x130
    unsigned short m_usSize;   // 0x132
    unsigned short m_usESize;   // 0x134
    unsigned short m_usGrowBy;   // 0x136
    unsigned int DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

class BSFadeNode : public NiNode
{
public:
    uint64_t kLightData[5];   // 0x140 BSShaderPropertyLightData
    void* kGeomArrayData;   // 0x168
    uint32_t kGeomArrayCapacity;   // 0x170
    uint32_t kGeomArrayPad174;   // 0x174
    uint32_t kGeomArraySize;   // 0x178
    uint32_t kGeomArrayPad17c;   // 0x17c
    void* MergedGeomBoundsData;   // 0x180
    uint32_t MergedGeomBoundsCapacity;   // 0x188
    uint32_t MergedGeomBoundsPad18c;   // 0x18c
    uint32_t MergedGeomBoundsSize;   // 0x190
    uint32_t MergedGeomBoundsPad194;   // 0x194
    float fNearDistSqr;   // 0x198
    float fFarDistSqr;   // 0x19c
    float fCurrentFade;   // 0x1a0
    float fCurrentDecalFade;   // 0x1a4
    float fBoundRadius;   // 0x1a8
    float fTimeSinceUpdate;   // 0x1ac
    int iFrameCounter;   // 0x1b0
    float fPreviousMaxA;   // 0x1b4
    float fCurrentShaderLODLevel;   // 0x1b8
    float fPreviousShaderLODLevel;   // 0x1bc
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            // Q14: the element count is tested, then counted down as a 64-bit value in a do-while
            uint32_t uiSize = size;
            if (uiSize)
            {
                uint64_t uiCount = uiSize;
                do
                {
                    pItems->~T();
                    ++pItems;
                } while (--uiCount);
            }
            this->Deallocate();
            size = 0;
        }
    }

    template <class U>
    unsigned int Add(U aItem);
};

class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
};

// The extra data the root's flags live in.
class BSXFlags : public NiExtraData
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    BSXFlags();   // 0x141cade40

    uint32_t m_iValue;   // 0x18
};

// The closure of the creating lambda: it captures nothing
struct CreateBSXFlags
{
    CreateBSXFlags() {}   // Q14: an empty constructor, so the temporary is not zero-filled
    NiExtraData* operator()() const { return new BSXFlags; }
};
extern BSFixedString DAT_145fff0f8;

// Holds a BSReadWriteLock for writing while in scope
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

private:
    BSReadWriteLock* pLock;
};

class NiExtraDataContainer : public BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
{
    friend class NiObjectNET;

public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    ~NiExtraDataContainer() { BSAutoWriteLock kGuard(kLock); }

protected:
    NiExtraDataContainer(unsigned int auiSize);
    int FindIndex(const BSFixedString& arKey) const;
    NiExtraData* FUN_1403010d0(const BSFixedString& arKey, const CreateBSXFlags& arFunc);   // GetOrCreate

private:
    void CheckLargeSize() const;

    BSReadWriteLock kLock;   // 0x18
};

// NiExtraDataContainer::GetOrCreate, instantiated in this file for the creating lambda
NiExtraData* NiExtraDataContainer::FUN_1403010d0(const BSFixedString& arKey, const CreateBSXFlags& arFunc)
{
    BSAutoWriteLock kGuard(kLock);
    NiExtraData* pData;
    int iIndex = FindIndex(arKey);
    if (iIndex >= 0)
    {
        pData = static_cast<NiPointer<NiExtraData>*>(data)[static_cast<unsigned int>(iIndex)];
    }
    else
    {
        pData = arFunc();
        if (pData)
        {
            Add(pData);
            CheckLargeSize();
        }
    }
    return pData;
}

// Files the thread's allocations under another memory context while in scope
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiOld; }

private:
    uint32_t uiOld;
};

// NiObjectNET::GetOrCreateExtraData, instantiated in this file for the creating lambda
NiExtraData* NiObjectNET::FUN_140301190(const BSFixedString& arKey, const CreateBSXFlags& arFunc)
{
    MemoryContextScope kContext(60);
    if (!pExtra)
    {
        NiExtraDataContainer* pContainer = new NiExtraDataContainer(1);
        if (_InterlockedCompareExchange64(reinterpret_cast<__int64*>(&pExtra), reinterpret_cast<__int64>(pContainer), 0) != 0)
            delete pContainer;
    }
    return pExtra->FUN_1403010d0(arKey, arFunc);
}
void FUN_141b97820(NiObjectNET* apObject, const BSFixedString& arName);   // NiObjectNET::SetName

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void Deallocate(void* apPage) const;
};

template <class T, class Allocator, unsigned int PAGE_COUNT>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PAGE_COUNT];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        T& operator*() const { return *pPos; }
        bool operator!=(const const_iterator& arRhs) const { return pPos != arRhs.pPos; }
        const_iterator& operator++()
        {
            ++pPos;
            if (reinterpret_cast<char*>(pPos) >= pPage->cBuffer + sizeof(pPage->cBuffer))
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<T*>(pPage);
            }
            return *this;
        }

    private:
        T* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    bool empty() const { return uiSize == 0; }

    const_iterator end() const
    {
        T* pPos = pEnd;
        if (pTail && reinterpret_cast<char*>(pEnd) >= pTail->cBuffer + sizeof(pTail->cBuffer) && pTail->pNext)
            pPos = reinterpret_cast<T*>(pTail->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const { return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOREACH_CONTINUE;
        Page* pPage = pHead;
        T* pPos = pBegin;
        T* pPageEnd = reinterpret_cast<T*>(pPage->cBuffer + sizeof(pPage->cBuffer));
        for (unsigned int uiCount = uiSize; uiCount-- && eResult == BSContainer::FOREACH_CONTINUE; )
        {
            eResult = arFunctor(*pPos);
            ++pPos;
            if (pPos >= pPageEnd)
            {
                pPage = pPage->pNext;
                if (pPage)
                {
                    pPos = reinterpret_cast<T*>(pPage);
                    pPageEnd = reinterpret_cast<T*>(pPage->cBuffer + sizeof(pPage->cBuffer));
                }
            }
        }
        return eResult;
    }

    void pop_front()
    {
        pBegin->~T();
        ++pBegin;
        if (reinterpret_cast<char*>(pBegin) >= pHead->cBuffer + sizeof(pHead->cBuffer))
            FreeHeadPage();
        --uiSize;
    }

    void FreeUsedPages()
    {
        while (pHead)
            FreeHeadPage();
        pTail = 0;
        pEnd = 0;
        ppNext = &pHead;
        pBegin = 0;
    }

    void FreeSparePages()
    {
        while (pFree)
        {
            Page* pNext = pFree->pNext;
            this->Deallocate(pFree);
            pFree = pNext;
        }
    }

private:
    void FreeHeadPage()
    {
        Page* pNext = pHead->pNext;
        if (pHead == pTail)
        {
            pEnd = 0;
            pBegin = 0;
            ppNext = &pHead;
            pTail = 0;
        }
        else
        {
            pBegin = reinterpret_cast<T*>(pNext);
        }
        this->Deallocate(pHead);
        pHead = pNext;
    }

    Page* pHead;    // 08
    Page** ppNext;  // 10
    Page* pTail;    // 18
    Page* pFree;    // 20
    T* pEnd;        // 28
    T* pBegin;      // 30
    unsigned int uiSize;  // 38
};

class BSMeshCombiner
{
public:
    struct DescEntry
    {
        ~DescEntry();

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
    };

    BSMeshCombiner() : bCombined(false) {}

    NiNode* DoCombine(const char* apName);

    BSTArray<DescEntry, BSTArrayHeapAllocator> kDescA;   // 0x00
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kObjectA;   // 0x18
    bool bCombined;   // 0x30
};

class hknpMaterial
{
public:
    hknpMaterial();

    hkStringPtr m_name;   // 0x00
    uint32_t m_isExclusive;   // 0x08
    int32_t m_flags;   // 0x0c
    uint8_t m_triggerType;   // 0x10
    uint8_t m_triggerManifoldTolerance;   // 0x11
    hkHalf m_dynamicFriction;   // 0x12
    hkHalf m_staticFriction;   // 0x14
    hkHalf m_restitution;   // 0x16
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd)
        {
            while (good() && !pEntry->pNext)
                ++pEntry;
        }
        bool good() const { return pEntry < pEnd; }

        explicit const_iterator(Entry* apEnd) : pEntry(apEnd), pEnd(apEnd) {}

        Entry* operator->() const { return pEntry; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const_iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

    private:
        Entry* pEntry;
        Entry* pEnd;
    };

    uint32_t size() const { return uiSize - uiFree; }

    const_iterator begin() const
    {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pTable)
        {
            pFirst = pTable;
            pLast = pTable + uiSize;
        }
        return const_iterator(pFirst, pLast);
    }
    const_iterator end() const
    {
        if (pTable)
            return const_iterator(pTable + uiSize);
        return const_iterator(0);
    }

    static bool ShouldSkip(Entry* p, Entry* end) { return p < end && !p->pNext; }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        Entry* pEntry = 0;
        Entry* pLast = 0;
        if (pTable)
        {
            pEntry = pTable;
            pLast = pTable + uiSize;
            while (ShouldSkip(pEntry, pLast)) ++pEntry;
        }
        Entry* pStop = pTable ? pTable + uiSize : 0;
        BSContainer::ForEachResult eResult = BSContainer::FOREACH_CONTINUE;
        while (pEntry != pStop && eResult == BSContainer::FOREACH_CONTINUE)
        {
            eResult = static_cast<BSContainer::ForEachResult>(arFunctor(pEntry->key, pEntry->value));
            do
                ++pEntry;
            while (pEntry < pLast && !pEntry->pNext);
        }
        return eResult;
    }

    uint64_t unk00;   // 0x00
    uint32_t unk08;   // 0x08
    uint32_t uiSize;   // 0x0c
    uint32_t uiFree;   // 0x10
    uint32_t uiLastFree;   // 0x14
    Entry* pSentinel;   // 0x18
    uint64_t unk20;   // 0x20
    Entry* pTable;   // 0x28
};

class BGSStaticCollection;

// Q14: the closure of the gathering lambda, under the name the game's code calls it by
class lambda_f59c794cfdc9024edeac6cb1065b3371;

class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    struct REF_COL_DATA;

    class RootFacade : public BSFadeNode
    {
    public:
        RootFacade(unsigned int auiChildCount);

        uint64_t unk1c0;
        uint64_t unk1c8;
    };

protected:
    BSFadeNode* Build3D(bool abLOD, bool abMergeShapes) const;

    typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*, BSTDefaultScatterTable> MapType;
    MapType* pDataMap;   // 0xa8
};

class lambda_f59c794cfdc9024edeac6cb1065b3371
{
public:
    // Q14: the captures taken by a constructor, as the compiler's closure does
    lambda_f59c794cfdc9024edeac6cb1065b3371(const bool* apabLOD, const BGSStaticCollection* apThis,
        BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* apstaticObjMergeListA,
        const bool* apabMergeShapes, BSMeshCombiner* apshapemerger, BSFadeNode** approot,
        BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>* apspattachA,
        BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>* aphavoklist,
        BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>* apcollisionLayersA)
        : pabLOD(apabLOD), pThis(apThis), pstaticObjMergeListA(apstaticObjMergeListA), pabMergeShapes(apabMergeShapes),
          pshapemerger(apshapemerger), pproot(approot), pspattachA(apspattachA), phavoklist(aphavoklist),
          pcollisionLayersA(apcollisionLayersA)
    {
    }

    int operator()(TESBoundObject* apObject, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList) const;

    const bool* pabLOD;
    const BGSStaticCollection* pThis;
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* pstaticObjMergeListA;
    const bool* pabMergeShapes;
    BSMeshCombiner* pshapemerger;
    BSFadeNode** pproot;
    BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>* pspattachA;
    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>* phavoklist;
    BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>* pcollisionLayersA;
};

// Q14: the closure of the collision lambda; its call operator is called through its address name
struct CollisionLayerClosure;
int FUN_1402ff190(const CollisionLayerClosure* apClosure, COL_LAYER aeLayer);
struct CollisionLayerClosure
{
    BSContainer::ForEachResult operator()(COL_LAYER aeLayer) const
    {
        return static_cast<BSContainer::ForEachResult>(FUN_1402ff190(this, aeLayer));
    }

    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>* phavoklist;
    BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>* pspattachA;
    hknpMaterial* pdefaultPhysicsStaticMaterial;
};

BSFadeNode* BGSStaticCollection::Build3D(bool abLOD, bool abMergeShapes) const
{
    bool bOldRename = bRenamePropertiesOnMaterialSwap.uValue.b;
    bRenamePropertiesOnMaterialSwap.uValue.b = true;
    SettingHandlerMap::SettingUpdated(bRenamePropertiesOnMaterialSwap);

    BSFadeNode* proot = 0;
    if (pDataMap)
    {
        BSMeshCombiner shapemerger;
        proot = new RootFacade(pDataMap->size());
        FUN_141b97820(proot, BSFixedString(GetFormEditorID()));
        static_cast<BSXFlags*>(proot->FUN_140301190(DAT_145fff0f8, CreateBSXFlags()))->m_iValue |= 2;

        BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32> spattachA;
        NiTransform identtrans;
        identtrans.m_fScale = 1.0f;   // Q14: the unit scale the transform's constructor sets
        identtrans.MakeIdentity();
        BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> havoklist;
        BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32> collisionLayersA;
        BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> staticObjMergeListA;

        pDataMap->ForEach(lambda_f59c794cfdc9024edeac6cb1065b3371(&abLOD, this, &staticObjMergeListA, &abMergeShapes,
                                                                  &shapemerger, &proot, &spattachA, &havoklist,
                                                                  &collisionLayersA));

        if (!havoklist.empty())
        {
            hknpMaterial defaultPhysicsStaticMaterial;
            defaultPhysicsStaticMaterial.m_restitution.setReal<true>(0.4f);
            CollisionLayerClosure attach = { &havoklist, &spattachA, &defaultPhysicsStaticMaterial };
            collisionLayersA.ForEach(attach);
        }

        // Q14: the merge list emptied front to back, then its used and spare pages released
        while (!staticObjMergeListA.empty())
            staticObjMergeListA.pop_front();
        staticObjMergeListA.FreeUsedPages();
        staticObjMergeListA.FreeSparePages();

        if (abMergeShapes)
        {
            NiPointer<NiNode> spmerged = shapemerger.DoCombine(GetFormEditorID());
            proot->AttachChild(spmerged, true);
            if (spmerged->GetFlagBit(12))
                proot->SetFlags(0x1000);
        }

        if (!spattachA.empty())
        {
            NiPointer<NiNode> spnode = new NiNode(0);
            // Q14: the end iterator taken once, after the begin iterator
            for (BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::const_iterator it = spattachA.begin(),
                 itEnd = spattachA.end(); it != itEnd; ++it)
                spnode->AttachChild(*it, true);
            proot->AttachChild(spnode, true);
        }
    }

    bRenamePropertiesOnMaterialSwap.uValue.b = bOldRename;
    SettingHandlerMap::SettingUpdated(bRenamePropertiesOnMaterialSwap);
    return proot;
}
}   // namespace f4m_1402fe090
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
