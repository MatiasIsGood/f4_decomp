// src/f4staging/f4blk_1403b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403b42e0
namespace f4m_1403b42e0 {
extern __declspec(thread) bool DAT_146a8d539; // thread flag at TLS offset 0x1539: the world is already locked

class NiAVObject;

class NiNode : public NiRefObject
{
public:
    virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09();
    virtual void vf0a(); virtual void vf0b(); virtual void vf0c(); virtual void vf0d();
    virtual void vf0e(); virtual void vf0f(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d();
    virtual void vf1e(); virtual void vf1f(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf2a(); virtual void vf2b(); virtual void vf2c(); virtual void vf2d();
    virtual void vf2e(); virtual void vf2f(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf3a(); virtual void vf3b(); virtual void vf3c();
    virtual void DetachChild(NiAVObject* apChild); // slot 61 (+0x1e8)
};

class NiAVObject : public NiRefObject
{
public:
    uint8_t aObjectPad[0x18];   // +0x10..0x27
    NiNode* pParent;            // +0x28
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        if (this != &arOther)
            pEntry = arOther.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        return (size == 0) ? 0 : static_cast<T*>(data);
    }

    BSTArrayIterator<T> end()
    {
        return (size == 0) ? 0 : static_cast<T*>(data) + size;
    }

    void Clear()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

class hknpBSWorld;

extern void FUN_141d6d890(hknpBSWorld* apWorld);
extern void FUN_141d6d8b0(hknpBSWorld* apWorld);
extern void FUN_141d6d8f0(hknpBSWorld* apWorld);

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abImmediate);

    uint8_t aPad00[0x60];
    hknpBSWorld* pWorld; // +0x60
};

struct hknpBSWorldScopedLock
{
    enum LockMode
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    hknpBSWorldScopedLock(bhkWorld* apBhkWorld, LockMode aeMode)
        : eMode(aeMode)
    {
        if (!DAT_146a8d539)
        {
            if (apBhkWorld)
            {
                pWorld = apBhkWorld->pWorld;
                if (pWorld)
                    FUN_141d6d890(pWorld);
                return;
            }
        }
        else
        {
            eMode = kNone;
        }
        pWorld = 0;
    }

    ~hknpBSWorldScopedLock()
    {
        if (pWorld)
        {
            if (eMode == kRead)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    LockMode eMode;
};

extern bhkWorld** DAT_1458d0a90;

class ExtraDataList
{
public:
    bhkWorld* GetbhkWorld() const;
};

class BSPortalGraph
{
public:
    void DetachAlwaysRenderChild(NiAVObject* apObject);
};

class TESWorldSpace
{
public:
    BSPortalGraph* GetPortalGraph();
};

class BGSCombinedCellGeometryDB_Data
{
public:
    virtual ~BGSCombinedCellGeometryDB_Data();
    uint8_t aPad08[0x28];
    uint32_t uiRefCount; // +0x30
};

namespace BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class TraitsT>
    class EntryDB;

    template <class TraitsT, class DBT>
    class EntryDBTraits
    {
    public:
        struct CArgs {};
    };

    template <class DataT, class ArgsT>
    class Entry;

    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);

        uint64_t aQueueData[3]; // 0x18 bytes
    };
}

typedef BSResource::Entry<
    BGSCombinedCellGeometryDB::Data*,
    BSResource::EntryDBTraits<
        BGSCombinedCellGeometryDB::DBTraits,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>
    CombinedGeoEntry;

struct CombinedGeoQueueTable
{
    BSResource::EntryQueue<CombinedGeoEntry> aQueues[0x80];
    uint32_t uiCurQueue; // +0xc00 (+0x1580 in DB)
};

struct CombinedGeoEntryDB
{
    uint8_t aPad00[0x980];
    CombinedGeoQueueTable Queues;
};

extern CombinedGeoEntryDB* DAT_1458e3f80;

struct LOADED_CELL_DATA
{
    uint8_t aPad00[0xc0];
    BSTArray<NiPointer<NiAVObject> > CombinedObjects;   // +0xc0 (size 0x18: 0xc0..0xd8)
    uint8_t aPadD8[0xb0];                               // +0xd8..0x188
    CombinedGeoEntry* pCombinedGeoEntry;                // +0x188
    BGSCombinedCellGeometryDB_Data* pCombinedGeoData;   // +0x190
    uint8_t aPad198[0x20];                              // +0x198..0x1b8
    BSPortalGraph* pPortalGraph;                        // +0x1b8
    uint8_t aPad1C0[0x28];                              // +0x1c0..0x1e8
    NiAVObject* pCombinedCollisionNode;                 // +0x1e8
    uint8_t aPad1F0[0x20];                              // +0x1f0..0x210
    uint32_t uiCombinedState;                           // +0x210
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t pName; // +0x08 (total 0x10)
};

class TESObjectCELL;

struct EmptyFunctor {};

extern void FUN_1403d2330(NiAVObject* apObject, const EmptyFunctor& arFunctor);
extern void FUN_1403d2190(NiAVObject* apObject, const EmptyFunctor& arFunctor);
extern void FUN_1403cf570(TESObjectCELL* apCell, const EmptyFunctor& arFunctor);

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void UnregisterCombinedObjectVisibility();
    void DetachCombinedObjectArt();

    BSSpinLock GrassCreateLock;             // +0x30
    BSSpinLock GrassTaskLock;               // +0x38
    uint16_t sCellFlags;                    // +0x40
    uint16_t sCellGameFlags;                // +0x42
    uint8_t cCellState;                     // +0x44
    bool bAutoWaterLoaded;                  // +0x45
    bool bCellDetached;                     // +0x46
    uint8_t cPad47;                         // +0x47
    ExtraDataList* spExtraList;              // +0x48
    uint8_t aPad50[0x78];                   // +0x50..0xc8
    TESWorldSpace* pWorldSpace;             // +0xc8
    LOADED_CELL_DATA* pLoadedData;          // +0xd0
};

// src: PC_PDB_2019 0x1403b42e0
void TESObjectCELL::DetachCombinedObjectArt()
{
    if (!pLoadedData)
        return;

    UnregisterCombinedObjectVisibility();

    bhkWorld* pBhkWorld;
    if (sCellFlags & 1)
        pBhkWorld = spExtraList->GetbhkWorld();
    else
        pBhkWorld = *DAT_1458d0a90;

    BSPortalGraph* pPortalGraph;
    if (pLoadedData && pLoadedData->pPortalGraph)
        pPortalGraph = pLoadedData->pPortalGraph;
    else if (!(sCellFlags & 1) && pWorldSpace)
        pPortalGraph = pWorldSpace->GetPortalGraph();
    else
        pPortalGraph = 0;

    hknpBSWorldScopedLock worldLock(pBhkWorld, hknpBSWorldScopedLock::kWrite);

    BSTArray<NiPointer<NiAVObject> >& rObjects = pLoadedData->CombinedObjects;
    BSTArrayIterator<NiPointer<NiAVObject> > iter(0);
    BSTArrayIterator<NiPointer<NiAVObject> > iterEnd(0);
    for (iter = rObjects.begin(), iterEnd = rObjects.end(); iter != iterEnd; ++iter)
    {
        NiPointer<NiAVObject> spObj(*iter);
        if (spObj.m_pObject)
        {
            if (spObj.m_pObject->pParent)
                spObj.m_pObject->pParent->DetachChild(spObj.m_pObject);
            else if (pPortalGraph)
                pPortalGraph->DetachAlwaysRenderChild(spObj.m_pObject);

            if (pBhkWorld)
            {
                bhkWorld::RemoveObjects(spObj.m_pObject, true, false);
                FUN_1403d2330(spObj.m_pObject, EmptyFunctor());
            }
        }
    }

    pLoadedData->CombinedObjects.Clear();

    if (pBhkWorld)
    {
        NiAVObject* pCollNode = pLoadedData->pCombinedCollisionNode;
        if (pCollNode)
        {
            bhkWorld::RemoveObjects(pCollNode, true, false);
            FUN_1403d2190(pLoadedData->pCombinedCollisionNode, EmptyFunctor());
        }
    }

    BGSCombinedCellGeometryDB_Data* pGeoData = pLoadedData->pCombinedGeoData;
    if (pGeoData)
    {
        pLoadedData->pCombinedGeoData = 0;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&pGeoData->uiRefCount)) == 0)
            delete pGeoData;
    }

    CombinedGeoEntry* pEntry = pLoadedData->pCombinedGeoEntry;
    if (pEntry)
    {
        pLoadedData->pCombinedGeoEntry = 0;
        CombinedGeoEntryDB* pDB = DAT_1458e3f80;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pEntry)))
        {
            const uint32_t& rPrev = pDB->Queues.uiCurQueue + 127;
            pDB->Queues.aQueues[rPrev & 127].Push(pEntry);
        }
    }

    pLoadedData->uiCombinedState = 0;
    FUN_1403cf570(this, EmptyFunctor());
}
}   // namespace f4m_1403b42e0

// @f4 0x1403b4c90
namespace f4m_1403b4c90 {
// addr: 0x1403b4c90
// src: reasoned from region list ownership and TLS state save/restore

class TESRegionList1403b4c90 {
public:
    virtual ~TESRegionList1403b4c90();
};

class ExtraDataList1403b4c90;

struct RegionOwner1403b4c90 {
    char pad00[0x40];
    unsigned char flags;
    char pad41[7];
    ExtraDataList1403b4c90* extra;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" TESRegionList1403b4c90* FUN_1400952f0(ExtraDataList1403b4c90* list);
extern "C" void FUN_1400951e0(ExtraDataList1403b4c90* list, TESRegionList1403b4c90* region);
extern "C" void FUN_1402925f0(TESRegionList1403b4c90* region);

struct ScopeState1403b4c90 { unsigned int saved; ScopeState1403b4c90() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = 0x62; }
    ~ScopeState1403b4c90() { DAT_146a8c9c0 = saved; } };

void FUN_1403b4c90(RegionOwner1403b4c90* self, TESRegionList1403b4c90* list)
{
    ScopeState1403b4c90 guard;
    if (!(self->flags & 1)) {
        TESRegionList1403b4c90* cur = FUN_1400952f0(self->extra);
        if (cur != list) {
            if (cur) {
                FUN_1402925f0(cur);
                delete cur;
            }
            FUN_1400951e0(self->extra, list);
        }
    }
}
}   // namespace f4m_1403b4c90
