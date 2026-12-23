// src/f4staging/f4blk_140240000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140240100
namespace f4m_140240100 {
class TESObjectREFR;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class K>
class BSTScrapSet {
public:
    struct Node;

    // Wraps the caller's functor for the tree walk (BSTScrapSet<K>::SetForEachConstShimFunctor).
    template <class F>
    struct SetForEachConstShimFunctor {
        explicit SetForEachConstShimFunctor(const F& arFunctor) : pFunctor(&arFunctor) {}
        const F* pFunctor;
    };

    void* pArena;
    void* pReserved08;
    Node* pRoot;   // 0x10
};

namespace PowerUtils {
    class PowerGrid;

    // Stand-in for the lambda CachePoweredItems passes (<lambda_e509066ef066526dcf38cf9270139435>, captures this).
    struct CachePoweredItemsLambda {
        PowerGrid* pThis;
    };
}

// BSTBTreePolicy<...>::IterateNode<SetForEachConstShimFunctor<lambda>>
void FUN_140229980(BSTScrapSet<TESObjectREFR*>::Node* apNode,
                   BSTScrapSet<TESObjectREFR*>::SetForEachConstShimFunctor<PowerUtils::CachePoweredItemsLambda>& arShim);

namespace PowerUtils {
    class PowerGrid {
    public:
        void CachePoweredItems(const BSTScrapSet<TESObjectREFR*>& arPoweredSet);

        char pad00[0x50];
        BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;   // 0x50
        float fCapacity;
        float fLoad;
    };
}

// src: PC_PDB_2019 0x140240100
void PowerUtils::PowerGrid::CachePoweredItems(const BSTScrapSet<TESObjectREFR*>& arPoweredSet)
{
    CurrentlyPoweredA.clear();
    CachePoweredItemsLambda lambda = { this };
    BSTScrapSet<TESObjectREFR*>::SetForEachConstShimFunctor<CachePoweredItemsLambda> shim(lambda);
    if (arPoweredSet.pRoot)
        FUN_140229980(arPoweredSet.pRoot, shim);
}
}   // namespace f4m_140240100

// @f4 0x1402401c0
namespace f4m_1402401c0 {
namespace PowerUtils {
    struct GridConnection {
        unsigned int uiConnection;
        unsigned int uiConnector;
    };

    struct TraverseConnectionsOptions {
        unsigned int IgnoreNode;
        bool WiredOnly;
        bool InputsOnly;

        // src: PC_PDB_2019 0x1402401c0
        bool CheckConnection(unsigned int aRoot, const GridConnection& arConnection) const;
    };
}

struct TESObjectREFR;

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRRefObject {
    char pad[0x20];
    NiRefObject handleRefObject;
    char pad2[0xD0];
    void* spExtraList;
};

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct PowerLinkLambda { // src: PDB 1.10.155
    const unsigned int* ahRefrA;
    const unsigned int* ahRefrB;
    unsigned int* arLinkTypeA;
    unsigned int* arLinkTypeB;
    bool* connected;
};

extern "C" {
    TESObjectREFR* FUN_140152c90(unsigned int aFormID);
    bool FUN_1401fc320(const TESObjectREFR* apRefr);
    unsigned int* FUN_140411410(TESObjectREFR* apRefr, unsigned int* apHandleOut);
    void FUN_14000ab60(const unsigned int* apHandle, NiPointerTESObjectREFR* apOut);
    void FUN_1402276a0(void* apExtraList, PowerLinkLambda* apFunc);
}

// src: PC_PDB_2019 0x1402401c0
bool PowerUtils::TraverseConnectionsOptions::CheckConnection(unsigned int aRoot, const GridConnection& arConnection) const
{
    bool bResult = false;

    if (this->InputsOnly && arConnection.uiConnector != 0)
    {
        TESObjectREFR* formRoot = FUN_140152c90(aRoot);
        TESObjectREFR* formConn = FUN_140152c90(arConnection.uiConnection);
        if (formRoot != nullptr && formConn != nullptr)
        {
            unsigned int linkTypeA = 0;
            unsigned int linkTypeB = 0;
            unsigned int handleStorageB;
            unsigned int handleStorageA;
            const unsigned int* handleB = FUN_140411410(formConn, &handleStorageB);
            const unsigned int* handleA = FUN_140411410(formRoot, &handleStorageA);
            bool connected = false;

            NiPointerTESObjectREFR spSmartPointerOut;
            spSmartPointerOut.m_pObject = nullptr;
            FUN_14000ab60(handleA, &spSmartPointerOut);

            TESObjectREFR* refrOut = spSmartPointerOut.m_pObject;
            if (refrOut != nullptr)
            {
                TESObjectREFRRefObject* refrObj = (TESObjectREFRRefObject*)refrOut;
                PowerLinkLambda arFunc;
                arFunc.ahRefrA = handleA;
                arFunc.ahRefrB = handleB;
                arFunc.arLinkTypeA = &linkTypeA;
                arFunc.arLinkTypeB = &linkTypeB;
                arFunc.connected = &connected;

                FUN_1402276a0(refrObj->spExtraList, &arFunc);

                NiRefObject* refObject = &refrObj->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
                    refObject->DeleteThis();
            }

            bResult = (linkTypeA == 1);
        }
        goto done;
    }

    if (this->WiredOnly)
    {
        bResult = (arConnection.uiConnector != 0);
        if (!bResult)
        {
            const TESObjectREFR* formRoot = FUN_140152c90(aRoot);
            if (formRoot != nullptr && FUN_1401fc320(formRoot))
            {
                const TESObjectREFR* formConn = FUN_140152c90(arConnection.uiConnection);
                bResult = (formConn != nullptr && FUN_1401fc320(formConn));
            }
        }
        goto done;
    }

    bResult = true;

done:
    return bResult;
}
}   // namespace f4m_1402401c0

// @f4 0x1402404b0
namespace f4m_1402404b0 {
// FUN_1402404b0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1402404b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_1402404b0 {
    void FUN_1402404b0(bool a_freeMemory);

    SmallArrayAllocator_1402404b0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1402404b0::FUN_1402404b0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1402404b0

// @f4 0x1402404f0
namespace f4m_1402404f0 {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_MatchingConnectPointPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402404f0

// @f4 0x140240520
namespace f4m_140240520 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240520

// @f4 0x140240550
namespace f4m_140240550 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240550

// @f4 0x140240580
namespace f4m_140240580 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240580

// @f4 0x1402405b0
namespace f4m_1402405b0 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402405b0

// @f4 0x1402405e0
namespace f4m_1402405e0 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402405e0

// @f4 0x140240610
namespace f4m_140240610 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240610

// @f4 0x140240640
namespace f4m_140240640 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240640

// @f4 0x140240670
namespace f4m_140240670 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPickRefUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240670

// @f4 0x1402406a0
namespace f4m_1402406a0 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402406a0

// @f4 0x1402406d0
namespace f4m_1402406d0 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402406d0

// @f4 0x140240700
namespace f4m_140240700 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240700

// @f4 0x140240730
namespace f4m_140240730 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240730

// @f4 0x140240760
namespace f4m_140240760 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140240760(bool enable);
};

void NiCamera::FUN_140240760(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140240760

// @f4 0x140240790
namespace f4m_140240790 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140240790(bool enable);
};

void NiCamera::FUN_140240790(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140240790

// @f4 0x1402407c0
namespace f4m_1402407c0 {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_WorkshopMenuNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402407c0

// @f4 0x1402407f0
namespace f4m_1402407f0 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkNPCollisionObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402407f0

// @f4 0x140240820
namespace f4m_140240820 {
struct HknpShape;  // hknpShape

// BSTArray<hknpShape*, BSTArrayHeapAllocator>
struct HknpShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HknpShapePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240820

// @f4 0x140240850
namespace f4m_140240850 {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTuple3TESObjectREFRFloatUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240850

// @f4 0x140240880
namespace f4m_140240880 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140240880(bool enable);
};

void NiCamera::FUN_140240880(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140240880

// @f4 0x1402408b0
namespace f4m_1402408b0 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESBoundObjectUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402408b0

// @f4 0x1402408e0
namespace f4m_1402408e0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402408e0(bool enable);
};

void NiCamera::FUN_1402408e0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402408e0

// @f4 0x140240910
namespace f4m_140240910 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140240910(bool enable);
};

void NiCamera::FUN_140240910(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140240910

// @f4 0x140240940
namespace f4m_140240940 {
struct PowerUtils_GridSaveLoadData;  // PowerUtils::GridSaveLoadData

// BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>
struct PowerUtils_GridSaveLoadDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PowerUtils_GridSaveLoadDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240940

// @f4 0x140240970
namespace f4m_140240970 {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_MovingStackedItemArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140240970

// @f4 0x1402409a0
namespace f4m_1402409a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402409a0(bool enable);
};

void NiCamera::FUN_1402409a0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402409a0

// @f4 0x1402409d0
namespace f4m_1402409d0 {
struct FUN_1402409d0_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct FUN_1402409d0_Object {
    uint8_t base[0x20];
    FUN_1402409d0_Counter counter;
};

struct FUN_1402409d0_Array {
    uint8_t header[8];
    FUN_1402409d0_Object** data;
    uint8_t reserved[8];
    uint32_t size;
};

void FUN_141b114b0(FUN_1402409d0_Array* array);

// Releases every held object, optionally frees the storage, and resets the size.
void FUN_1402409d0(FUN_1402409d0_Array* array, bool release)
{
    FUN_1402409d0_Object** item = array->data;
    if (item) {
        uint32_t count = array->size;
        if (count) {
            uint64_t remaining = count;
            do {
                FUN_1402409d0_Object* object = *item;
                if (object) {
                    FUN_1402409d0_Counter* counter = &object->counter;
                    if ((_InterlockedDecrement((long*)&counter->refCount) & 0x3ff) == 0) {
                        counter->Destroy();
                    }
                }
                ++item;
                --remaining;
            } while (remaining);
        }
        if (release) {
            FUN_141b114b0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_1402409d0

// @f4 0x140240a60
namespace f4m_140240a60 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct Entry_140240a60 {
    volatile long references;       // 0x00
    unsigned char pad04[4];
    BSFixedString first;            // 0x08
    BSFixedString second;           // 0x10
};

struct EntryArray_140240a60 : BSTArrayHeapAllocator {
    BSTArrayBase base;              // 0x10 (size)
};

void FUN_140240a60(EntryArray_140240a60* self, bool freeMemory)
{
    Entry_140240a60** data = (Entry_140240a60**)self->data;
    if (data)
    {
        uint32_t count = self->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry_140240a60* entry = data[i];
            if (entry && _InterlockedDecrement(&entry->references) == 0)
            {
                entry->second.~BSFixedString();
                entry->first.~BSFixedString();
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(entry, false);
            }
        }
        if (freeMemory)
            self->Deallocate();
        self->base.size = 0;
    }
}
}   // namespace f4m_140240a60

// @f4 0x140240b20
namespace f4m_140240b20 {
struct ScratchHeap;
struct TreePage
{
    void* pageMetadata[4];
    TreePage* nextFree;
};

struct ClearPageVisitor {};
struct PageTree;

void FUN_14018d460(PageTree* tree, TreePage** root, ClearPageVisitor* visitor, bool releaseStorage);
void FUN_141b138c0(PageTree* tree, TreePage* page);

struct PageTree
{
    ScratchHeap* heap;
    uint32_t size;
    uint32_t capacity;
    TreePage* root;
    TreePage* freePages;

    void FUN_140240b20(bool releaseStorage);
};

void PageTree::FUN_140240b20(bool releaseStorage)
{
    ClearPageVisitor visitor;
    FUN_14018d460(this, &root, &visitor, releaseStorage);

    if (releaseStorage)
    {
        TreePage* page = freePages;
        while (page)
        {
            TreePage* released = page;
            page = page->nextFree;
            FUN_141b138c0(this, released);
        }
    }
    size = 0;
}
}   // namespace f4m_140240b20

// @f4 0x140240bc0
namespace f4m_140240bc0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140240bc0(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140240bc0

// @f4 0x140240d10
namespace f4m_140240d10 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140240d10(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140240d10

// @f4 0x140240e60
namespace f4m_140240e60 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[12];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void FUN_140240e60(bool freePages);
};

void BSTObjectArena::FUN_140240e60(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                FUN_141b138c0(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_140240e60

// @f4 0x140240fb0
namespace f4m_140240fb0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_140240fb0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140240fb0
