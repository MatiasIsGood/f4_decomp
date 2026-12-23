// src/f4staging/f4blk_1406a0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1406a31d0
namespace f4m_1406a31d0 {
class TESBoundObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e();
    virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d();
    virtual bool IsHeadingMarker() const;
};

struct OBJ_REFR {
    NiPoint3 Angle;
    float unk0C;
    NiPoint3 Location;
    float unk1C;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR {
public:
    bool IsFurniture() const;

    uint8_t unk00[0xc0];
    OBJ_REFR data;
};

namespace TESObjectREFR_Util {
bool ExistInSameSpace(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB, bool abCheckWorld);
}

namespace BGSAIWorldLocationUtils {
bool IsRefAtLocationRef(TESObjectREFR& arTestRef, TESObjectREFR& arLocRef, float afRadius);
}

template <class T>
inline T NiAbs(T a) { return a < 0 ? -a : a; }

extern TESBoundObject* DAT_1459d6f18;
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;

// src: PC_PDB_2019 0x1406a31d0
bool BGSAIWorldLocationUtils::IsRefAtLocationRef(TESObjectREFR& arTestRef, TESObjectREFR& arLocRef, float afRadius)
{
    bool bResult = false;
    if (TESObjectREFR_Util::ExistInSameSpace(&arTestRef, &arLocRef, true)) {
        float fMaxHeight = fAIMinLocationHeight.uValue.f;
        if (afRadius > fMaxHeight)
            fMaxHeight = afRadius;
        TESBoundObject* pObj = arLocRef.data.pObjectReference;
        if (pObj->IsHeadingMarker() || pObj == DAT_1459d6f18) {
            if (afRadius <= fAIMarkerDestinationRadius.uValue.f)
                afRadius = fAIMarkerDestinationRadius.uValue.f;
        } else if (arLocRef.IsFurniture()) {
            if (afRadius <= fAIFurnitureDestinationRadius.uValue.f)
                afRadius = fAIFurnitureDestinationRadius.uValue.f;
        } else {
            if (afRadius <= fAIDistanceRadiusMinLocation.uValue.f)
                afRadius = fAIDistanceRadiusMinLocation.uValue.f;
        }
        if (NiAbs(arTestRef.data.Location.z - arLocRef.data.Location.z) <= fMaxHeight) {
            float dx = arTestRef.data.Location.x - arLocRef.data.Location.x;
            float dy = arTestRef.data.Location.y - arLocRef.data.Location.y;
            bResult = dx * dx + dy * dy <= afRadius * afRadius;
        }
    }
    return bResult;
}
}   // namespace f4m_1406a31d0

// @f4 0x1406a32f0
namespace f4m_1406a32f0 {
// src: PC_PDB_2019 0x1406a32f0

class TESBoundObject;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESWorldSpace;
class NavMeshArray;
class LOADED_CELL_DATA;
class LOADED_REF_DATA;
class BGSInventoryList;
class BGSLightingTemplate;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
class ExtraDataList;
struct EXTERIOR_DATA;
struct INTERIOR_DATA;

namespace ActorValueEvents { class ActorValueChangedEvent; }
namespace BGSInventoryListEvent { class Event; }
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder() {} };
class IKeywordFormBase { public: virtual ~IKeywordFormBase() {} };
class ActorValueOwner { public: virtual ~ActorValueOwner() {} };

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESWorldSpace* GetWorldspace();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry { K key; V value; BSTScatterTableEntry* next; };
template <class Entry> struct BSTScatterTableHeapAllocator { uint64_t m_allocState; };
template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits { typedef K key_type; typedef V mapped_type; typedef BSTScatterTableEntry<K, V, Storage> entry_type; };
template <class Traits> class BSTScatterTableBase {
public:
    uint32_t m_size, m_capacity, m_freeCount, m_freeIdx;
    typename Traits::entry_type* m_sentinel;
    uint64_t m_allocator;
    typename Traits::entry_type* m_entries;
};
template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<BSTScatterTableTraits<K, void*, BSTScatterTableDefaultKVStorage, HashPolicy, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >, 8> > {};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

extern SettingT<GameSettingCollection> fAIMinLocationHeight;

namespace BGSAIWorldLocationUtils {
    bool IsRefAtLocationPoint(
        TESObjectREFR& arTestRef,
        const NiPoint3& arLocPoint,
        TESObjectCELL* apLocCell,
        TESWorldSpace* apLocWorldSpace,
        float afRadius);
}

bool BGSAIWorldLocationUtils::IsRefAtLocationPoint(
    TESObjectREFR& arTestRef,
    const NiPoint3& arLocPoint,
    TESObjectCELL* apLocCell,
    TESWorldSpace* apLocWorldSpace,
    float afRadius)
{
    bool bResult = false;
    TESObjectCELL* pRefCell = arTestRef.pParentCell;
    if (apLocCell && !apLocCell->IsInteriorCell()) {
        apLocCell = 0;
    }
    if (pRefCell && !pRefCell->IsInteriorCell()) {
        pRefCell = 0;
    }
    bool bSame = false;
    if (pRefCell || apLocCell) {
        bSame = (pRefCell == apLocCell);
    } else if (apLocWorldSpace) {
        bSame = (arTestRef.GetWorldspace() == apLocWorldSpace);
    }
    if (bSame) {
        float fHeight = afRadius;
        float fRadiusSq = afRadius * afRadius;
        if (fHeight <= fAIMinLocationHeight.uValue.f) {
            fHeight = fAIMinLocationHeight.uValue.f;
        }
        if (fabsf(arTestRef.data.Location.z - arLocPoint.z) <= fHeight) {
            float fX = arTestRef.data.Location.x;
            float fY = arTestRef.data.Location.y;
            float fSq = (fY - arLocPoint.y) * (fY - arLocPoint.y);
            fSq += (fX - arLocPoint.x) * (fX - arLocPoint.x);
            bResult = (fSq <= fRadiusSq);
        }
    }
    return bResult;
}
}   // namespace f4m_1406a32f0
