// src/f4staging/f4blk_140760000_c_f4_mbsintrusiverefcounted-bstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x14076cc70
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14076cc70 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiVal, unsigned int auiSize);
}

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { apPtr->IncRefCount(); }
    static void Release(T* apPtr) { apPtr->DecRefCount(); }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr) {
            RefCount<T>::Release(pPtr);
        }
    }
    BSTSmartPointer& operator=(T* apPtr) {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr) {
                RefCount<T>::Acquire(apPtr);
            }
            pPtr = apPtr;
            if (pOld) {
                RefCount<T>::Release(pOld);
            }
        }
        return *this;
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr) {
        if (pPtr) {
            RefCount<T>::Acquire(pPtr);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer) {
        if (pPtr != arPointer.pPtr) {
            BSTSmartPointer kCopy(arPointer);
            T* pOld = pPtr;
            pPtr = kCopy.pPtr;
            kCopy.pPtr = pOld;
        }
        return *this;
    }

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct PathingCellInfo {
    PathingCellInfo() : WorldSpaceID(0), iCellKey(0) {}

    unsigned int WorldSpaceID;
    int iCellKey;

    bool operator==(const PathingCellInfo& arOther) const {
        return WorldSpaceID == arOther.WorldSpaceID && iCellKey == arOther.iCellKey;
    }
};

// src: PC_PDB_2019 0x1400030d0
void* AllocateDefaultAlignedBytes(size_t size);

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() {
        if (DecRef() == 0) {
            delete this;
        }
    }
};

class PathingCell : public BSPathingCell {
public:
    // Q14: the allocator returns null on failure and the constructor is skipped.
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    PathingCell(const PathingCellInfo& arInfo);

    PathingCellInfo Info;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, *reinterpret_cast<const uint64_t*>(&arKey), 0);
        return crc;
    }
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
    BSTScatterTableEntry(const Key& arKey, const Value& arValue, BSTScatterTableEntry* apNext) : pNext(apNext) {
        this->key = arKey;
        this->value = arValue;
    }
    BSTScatterTableEntry* pNext;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(mapped_type&) const {}
    };
    struct AlwaysMatchFunctor {};

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arVal, Functor& arFunctor)
    {
        if (!apEntries) {
            return false;
        }
        entry_type* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pEntry->pNext) {
            new (pEntry) entry_type(arKey, arVal, pSentinel);
            --uiFree;
            return true;
        }
        for (entry_type* pIter = pEntry; pIter != pSentinel; pIter = pIter->pNext) {
            if (pIter->key == arKey) {
                arFunctor(pIter->value);
                pIter->value = arVal;
                return true;
            }
        }
        entry_type* pFree = GetNewEntry(apEntries);
        if (!pFree) {
            return false;
        }
        entry_type* pHome = &apEntries[Traits::hash_policy::Hash(pEntry->key) & (uiCapacity - 1)];
        if (pHome == pEntry) {
            new (pFree) entry_type(arKey, arVal, pEntry->pNext);
            pEntry->pNext = pFree;
        } else {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pEntry) {
                pPrev = pPrev->pNext;
            }
            memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
            pPrev->pNext = pFree;
            new (pEntry) entry_type(arKey, arVal, pSentinel);
        }
        return true;
    }

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, Functor& arFunctor);

    uint32_t uiReserved;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiFreeIndex;
    entry_type* pSentinel;
    uint64_t uiAllocatorReserved;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::key_type key_type;
    typedef typename Kernel::mapped_type mapped_type;

    // Q14: the map wrapper hashes the key and passes the hash in.
    __forceinline void SetAt(unsigned int auiHash, const key_type& arKey, const mapped_type& arVal) {
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->pEntries, auiHash, arKey, arVal, functor)) {
            Rehash();
        }
    }
    bool RemoveAt(const key_type& arKey) {
        unsigned int uiHash = Traits::hash_policy::Hash(arKey);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->pEntries, uiHash, arKey, functor);
    }
private:
    void Rehash();
};

struct BSTScatterTableHeader {
    uint64_t uiReserved;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableHeader, public BSTScatterTableBase<
    BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
public:
    __forceinline void SetAt(const Key& arKey, const Value& arVal) {
        Table<Key, Value>::SetAt(BSTScatterTableDefaultHashPolicy<Key>::Hash(arKey), arKey, arVal);
    }
};

class TESWorldSpace : public TESForm {};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class TESObjectREFR;
class BGSWaterAutoWater;

class TESObjectCELL : public TESForm, public TESFullName {
public:
    void GetDataXandY(int& arX, int& arY) const;

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterAutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTHashMap<uint64_t, BSTSmartPointer<BGSWaterAutoWater, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

struct CellAttachDetachEvent {
    enum EVENT_TYPE {
        kAttach = 1,
        kDetach = 2
    };
    TESObjectCELL& rCell;
    EVENT_TYPE eType;
};

class BSNavmesh;
class MovementArbitrationVectorAdd;
class MovementArbitrationAverageFloat;
class MovementArbitrationMaxWeightPoint;
class MovementArbitrationMaxWeightParameters;
class MovementMessageBlocked;
class IMovementPlayIdleResult;
class BSPathingSolution;

struct FindTriangleForLocationFilterCheckDeltaZ {
    virtual ~FindTriangleForLocationFilterCheckDeltaZ();
    float fMaxDeltaZ;
};

class BSPathing {
public:
    virtual ~BSPathing();

    FindTriangleForLocationFilterCheckDeltaZ DefaultTriangleFilter;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ExpiredNavmeshArray;
    BSReadWriteLock ExpiredNavmeshLock;
};

class BSPathingCellManager {
public:
    virtual ~BSPathingCellManager();
};

class MovementManager {
public:
    BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount> spVectorAdd;
    BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount> spFloatAverage;
    BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount> spVectorMaxWeight;
    BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount> spParametersMaxWeight;
    BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount> spMovementBlockedMessage;
    BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> spNullPlayIdleResult;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spEmptySolution;
};

void FUN_140775880(void* apArray, unsigned int auiIndex, unsigned int auiCount);

namespace {
    struct FindCellByInfoFunctor {
        bool operator()(const BSTTuple<uint64_t, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> >& arItem, const PathingCellInfo& arInfo) const {
            return arItem.second.pPtr->Info == arInfo;
        }
    };
}

// The game keeps an out-of-line copy of this template (0x14076e210) and inlines it here.
template <class T, class Functor, class Allocator, class Key>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Key& arKey, unsigned int auiStart, const Functor& arFunctor)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    for (unsigned int i = auiStart; i < arArray.size && uiIndex == static_cast<unsigned int>(-1); ++i) {
        if (arFunctor(static_cast<const T*>(arArray.QBuffer())[i], arKey)) {
            uiIndex = i;
        }
    }
    return uiIndex;
}

template <class T> class BSTEventSource;

// Q14: the shared sink declares only its destructor; the event slot is declared here.
struct CellEventSink : BSTEventSink<CellAttachDetachEvent> {
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent&, BSTEventSource<CellAttachDetachEvent>*) = 0;
};

typedef BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPtr;
typedef BSTTuple<uint64_t, PathingCellPtr> RecentCell;

class Pathing :
    public BSPathing,
    public BSPathingCellManager,
    public CellEventSink,
    public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>,
    public MovementManager
{
public:
    BSSpinLock CellCacheLock;
    BSTHashMap<PathingCellInfo, PathingCellPtr, BSTDefaultScatterTable> LoadedCells;
    BSTArray<RecentCell, BSTArrayHeapAllocator> RecentCells;

private:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*) override;
};

static_assert(sizeof(Pathing) == 216, "Pathing");
static_assert(offsetof(Pathing, CellCacheLock) == 136, "CellCacheLock");
static_assert(offsetof(Pathing, LoadedCells) == 144, "LoadedCells");
static_assert(offsetof(Pathing, RecentCells) == 192, "RecentCells");
static_assert(sizeof(TESObjectCELL) >= 208 && offsetof(TESObjectCELL, pWorldSpace) == 200, "pWorldSpace");
static_assert(offsetof(TESObjectCELL, sCellFlags) == 64, "sCellFlags");
static_assert(offsetof(PathingCell, Info) == 16 && sizeof(PathingCell) == 24, "PathingCell");
// src: PC_PDB_2019 0x14076cc70
BSEventNotifyControl Pathing::ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*)
{
    BSAutoLock<BSSpinLock> lock(CellCacheLock);
    if ((static_cast<uint8_t>(arEvent.rCell.iFormFlags >> 13) & 1) || (arEvent.eType != CellAttachDetachEvent::kAttach && arEvent.eType != CellAttachDetachEvent::kDetach)) {
        return kContinue;
    }

    PathingCellInfo cellInfo;
    if (!(arEvent.rCell.sCellFlags & 1) && arEvent.rCell.pWorldSpace) {
        cellInfo.WorldSpaceID = arEvent.rCell.pWorldSpace->iFormID;
        int icellx, icelly;
        arEvent.rCell.GetDataXandY(icellx, icelly);
        cellInfo.iCellKey = (static_cast<int16_t>(icellx) << 16) | static_cast<uint16_t>(icelly);
    } else {
        cellInfo.WorldSpaceID = 0;
        cellInfo.iCellKey = static_cast<int32_t>(arEvent.rCell.iFormID);
    }

    if (arEvent.eType == CellAttachDetachEvent::kAttach) {
        PathingCellPtr spcell;
        unsigned int uiIndex = Find(RecentCells, cellInfo, 0, FindCellByInfoFunctor());
        if (uiIndex != static_cast<unsigned int>(-1)) {
            spcell = static_cast<RecentCell*>(RecentCells.QBuffer())[uiIndex].second;
            FUN_140775880(&RecentCells, uiIndex, 1);
        } else {
            spcell = new PathingCell(cellInfo);
        }

        LoadedCells.SetAt(cellInfo, spcell);
    } else {
        LoadedCells.RemoveAt(cellInfo);
    }

    return kContinue;
}
}   // namespace f4m_14076cc70
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
