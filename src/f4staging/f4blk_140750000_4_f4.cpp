// src/f4staging/f4blk_140750000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>

// @f4 0x140754de0
namespace f4m_140754de0 {
class BSPathingDoor;
class BSPathingCell;
class BSNavmesh;
class BSCompressedNavmeshBounds;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
struct BSTSmartPointer {
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BSNavmeshInfo {
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetAltered(bool abAltered);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiKey, unsigned int auiSeed);
}

struct NavmeshInfoEntry {
    unsigned int uiKey;
    unsigned int uiPad04;
    NavMeshInfo* pValue;
    NavmeshInfoEntry* pNext;
};

class NavMeshInfoMap {
public:
    uint64_t ullBase[19];
    uint32_t uiUnk98;
    uint32_t uiUnk9C;
    uint32_t uiUnkA0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    NavmeshInfoEntry* pTerminator;
    uint64_t ullUnkB8;
    NavmeshInfoEntry* pTable;
    uint64_t ullUnkC8[6];
    BSReadWriteLock kLock;

    unsigned int CalcHash(unsigned int auiKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }

    NavmeshInfoEntry* FindEntryInChain(NavmeshInfoEntry* apEntry, unsigned int auiKey) const {
        NavmeshInfoEntry* pFound = 0;
        if (apEntry != 0 && apEntry->pNext != 0) {
            do {
                if (apEntry->uiKey == auiKey) {
                    pFound = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry != 0 && apEntry != pTerminator);
        }
        return pFound;
    }

    bool GetAt(unsigned int auiKey, NavMeshInfo*& arpValue) const {
        unsigned int uiHash = CalcHash(auiKey);
        if (pTable != 0) {
            NavmeshInfoEntry* pEntry = FindEntryInChain(&pTable[uiHash & (uiSize - 1)], auiKey);
            if (pEntry != 0) {
                arpValue = pEntry->pValue;
                return true;
            }
        }
        return false;
    }
};

class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* DAT_145aa4288;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BSNavmeshInfoMap {
public:
    struct IVisitor {
        virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo& arInfo) = 0;
    };
};

namespace {

struct ClearPrecomputedPathFlag : BSNavmeshInfoMap::IVisitor {
    virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo& arInfo);
};

// src: PC_PDB_2019 0x140754de0
BSContainer::ForEachResult ClearPrecomputedPathFlag::Visit(const BSNavmeshInfo& arInfo) {
    unsigned int uiKey = arInfo.NavMeshID;
    NavMeshInfo* pInfo = 0;
    NavMeshInfoMap* pMap = DAT_145aa4288->GetNavMeshInfoMap();
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kGuard(pMap->kLock);
        pMap->GetAt(uiKey, pInfo);
    }
    if ((pInfo->uiFlags & 0x40) != 0) {
        pInfo->uiFlags &= ~0x40;
        pInfo->SetAltered(true);
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140754de0

// @f4 0x140754fc0
namespace f4m_140754fc0 {
class ScrapHeap;
class TESObjectREFR;
class BGSKeyword;
class BSPathingCell;
class NavMeshInfoMap;

// A singleton made on first use.  src: PC_PDB_2019 BSTSingletonImplicit, f4decomp_symbols.json (QInstance)
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// The forms the game uses by default.  src: PC_PDB_2019 BGSDefaultObjectManager
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    static TESForm* GetDefaultObject(uint32_t auiIndex) { return QInstance().pObjectArray[auiIndex]; }

    TESForm* pObjectArray[394];
    bool pObjectInitArray[394];
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase, f4decomp_symbols.json
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena, f4decomp_symbols.json (destructor)
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    // src: PC_PDB_2019 BSTObjectArena<...>::Page
    struct Page {
        T cBuffer[PageSize];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        const T& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            T* pEnd = pPage->cBuffer + PageSize;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        T* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    const_iterator end() const
    {
        T* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + PageSize) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140754fc0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140754fc0Functor& functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown140754fc0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* Data() const { return static_cast<T*>(pBuffer); }
    T* begin() const
    {
        T* first = nullptr;
        if (size) {
            first = Data();
        }
        return first;
    }

    int32_t GetItemIndex(const T& arItem) const
    {
        int32_t iIndex = -1;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && iIndex == -1; ++i) {
            if (Data()[i] == arItem) {
                iIndex = i;
            }
        }
        return iIndex;
    }

    void Add(const T& arItem)
    {
        Unknown140754fc0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = Data() + index;
            if (slot) {
                new (slot) T(arItem);
            }
        }
    }
};

// A navmesh's connection info.  src: PC_PDB_2019 BSNavmeshInfo
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAllocator;
    BSTArrayBase AdjacentDynamicMeshesA;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;
    float fPreferredPercent;
    void* pNavMesh;
    void* pBounds;
    BSPathingCell* spCell;
    uint16_t usPreferredStartIndex;
    uint8_t uiFlags;
};

// src: PC_PDB_2019 NavMeshInfo, f4decomp_symbols.json (SetAltered)
class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetAltered(bool abAltered);
};

// src: f4decomp_symbols.json (NavMeshInfoMap methods)
class NavMeshInfoMap {
public:
    void ClearAllPrecomputedPathFlags();
    bool GetNavmeshInfo(uint32_t auiNavMeshID, NavMeshInfo*& arpInfo);
};

// src: f4decomp_symbols.json (TES::GetNavMeshInfoMap)
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

// A point on the navmeshes.  src: PC_PDB_2019 BSPathingLocation, f4decomp_symbols.json (methods)
class BSPathingLocation {
public:
    ~BSPathingLocation();

    bool ResolveNavMeshInfoOnly();
    const BSNavmeshInfo* GetBestNavMeshInfo() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: f4decomp_symbols.json (Pathing::MakePathingLocation)
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

extern TES* DAT_145aa4288;
extern Pathing* DAT_1458cd038;

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace {
// Collects the references that carry the road marker keyword.  src: PC_PDB_2019 (FindRoadMarkersFunctor)
struct FindRoadMarkersFunctor {
    explicit FindRoadMarkersFunctor(BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arRoadMarkers) : rRoadMarkers(arRoadMarkers), pKeyword(nullptr) {}

    BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& rRoadMarkers;
    BGSKeyword* pKeyword;
};
}

// Runs a reference functor on each reference of a cell.  src: PC_PDB_2019 ForEachReferenceFunc
template <class F>
struct ForEachReferenceFunc {
    explicit ForEachReferenceFunc(const F& arFunc) : rFunc(arFunc) {}

    const F& rFunc;
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // TESObjectCELL::ForEachReference<FindRoadMarkersFunctor>.  src: PC_PDB_2019
    BSContainer::ForEachResult FUN_140755ca0(const FindRoadMarkersFunctor& arFunctor);
};

// src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace : public TESForm {
public:
    // TESWorldSpace::ForEachCell<const ForEachReferenceFunc<FindRoadMarkersFunctor> >.  src: PC_PDB_2019
    BSContainer::ForEachResult FUN_140755830(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);
};

// A BSTArray<TESForm*> of the data handler.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140754fc0FormArray {
    template <class T>
    T** begin() const
    {
        T** first = nullptr;
        if (base.size) {
            first = static_cast<T**>(allocator.data);
        }
        return first;
    }
    template <class T>
    T** end() const
    {
        T** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T**>(allocator.data) + base.size;
        }
        return last;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A primitive array.  src: PC_PDB_2019 (NiTPrimitiveArray, 24 bytes)
struct Unknown140754fc0PrimitiveArray {
    void* vtable;
    void* pBase;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint16_t usESize;
    uint16_t usGrowBy;
};

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource<BGSHotloadCompletedEvent>)
struct Unknown140754fc0EventSource {
    BSSpinLock lock;
    Unknown140754fc0FormArray sinks;
    Unknown140754fc0FormArray pendingRegisters;
    Unknown140754fc0FormArray pendingUnregisters;
    int8_t notifying;
};

// The singleton base.  src: PC_PDB_2019 (BSTSingletonSDM<TESDataHandler,BSTSingletonSDMOpStaticBuffer>)
struct Unknown140754fc0Singleton {
};

// The game's data: forms and plugin files.  src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler {
public:
    Unknown140754fc0EventSource hotloadEvents;
    Unknown140754fc0Singleton singleton;
    void* pObjectList;
    Unknown140754fc0FormArray pFormArrayA[159];
    void* pRegionList;
    Unknown140754fc0PrimitiveArray arrayInteriorCells;
};

extern TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 BSPrecomputedNavmeshInfoPathMap, f4decomp_symbols.json (PrecomputePaths)
class BSPrecomputedNavmeshInfoPathMap {
public:
    void PrecomputePaths(const BSScrapArray<const BSNavmeshInfo*>& arInfos);

    Unknown140754fc0FormArray AllPaths;
    void* InfoToIndexMap;
};

// src: PC_PDB_2019 PrecomputedNavmeshInfoPathMap
class PrecomputedNavmeshInfoPathMap : public BSPrecomputedNavmeshInfoPathMap {
public:
    void PrecomputePathsFromRoadMarkers();
};

// Finds every road marker reference, marks the navmeshes they stand on and precomputes the paths between them.
// src: PC_PDB_2019 0x140754fc0
void PrecomputedNavmeshInfoPathMap::PrecomputePathsFromRoadMarkers()
{
    DAT_145aa4288->GetNavMeshInfoMap()->ClearAllPrecomputedPathFlags();
    BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> roadMarkers;
    FindRoadMarkersFunctor findRoadMarkers(roadMarkers);
    TESForm* pForm = BGSDefaultObjectManager::QInstance().GetDefaultObject(272);
    findRoadMarkers.pKeyword = (pForm && pForm->cFormType == 0x24) ? reinterpret_cast<BGSKeyword*>(pForm) : nullptr;
    {
        TESDataHandler* pDataHandler = DAT_1458cf080;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        uint32_t uiCount = pDataHandler->arrayInteriorCells.usSize;
        ForEachReferenceFunc<FindRoadMarkersFunctor> func(findRoadMarkers);
        for (uint32_t i = 0; i < uiCount && eResult == BSContainer::Continue; ++i) {
            TESObjectCELL* pCell = static_cast<TESObjectCELL**>(pDataHandler->arrayInteriorCells.pBase)[i];
            if (pCell) {
                eResult = pCell->FUN_140755ca0(findRoadMarkers);
            }
        }
        if (eResult == BSContainer::Continue) {
            Unknown140754fc0FormArray& worldSpaces = DAT_1458cf080->pFormArrayA[74];
            for (TESWorldSpace** it = worldSpaces.begin<TESWorldSpace>(), **last = worldSpaces.end<TESWorldSpace>(); it != last; ++it) {
                if (*it && (*it)->FUN_140755830(func, nullptr) == BSContainer::Stop) {
                    break;
                }
            }
        }
    }
    BSScrapArray<const BSNavmeshInfo*> markerInfos(roadMarkers.Size);
    for (BSTObjectArena<const TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>::const_iterator it = roadMarkers.begin(), last = roadMarkers.end(); it != last; ++it) {
        BSPathingLocation markerLoc = DAT_1458cd038->MakePathingLocation(*it);
        if (markerLoc.ResolveNavMeshInfoOnly()) {
            const BSNavmeshInfo* pInfo = markerLoc.GetBestNavMeshInfo();
            if (pInfo && markerInfos.GetItemIndex(pInfo) == -1) {
                markerInfos.Add(pInfo);
                uint32_t uiNavMeshID = pInfo->NavMeshID;
                NavMeshInfo* pactualInfo = nullptr;
                DAT_145aa4288->GetNavMeshInfoMap()->GetNavmeshInfo(uiNavMeshID, pactualInfo);
                if (!(pactualInfo->uiFlags & 0x40)) {
                    pactualInfo->uiFlags |= 0x40;
                    pactualInfo->SetAltered(true);
                }
            }
        }
    }
    PrecomputePaths(markerInfos);
}
}   // namespace f4m_140754fc0
