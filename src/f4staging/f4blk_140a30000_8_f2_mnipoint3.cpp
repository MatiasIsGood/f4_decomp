// src/f4staging/f4blk_140a30000_8_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140a386e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140a386e0 {
#define NIPOINT3_SPECIAL_MEMBERS

class NiPoint2 {
public:
    float x;
    float y;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}

    NiPoint3 operator-(const NiPoint3A& arRhs) const {
        __m128 diff = _mm_sub_ps(
            _mm_load_ps(&x),
            _mm_load_ps(&arRhs.x));
        return NiPoint3(
            _mm_cvtss_f32(diff),
            _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0x55)),
            _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xAA)));
    }

    float w;
};

extern NiPoint3 DAT_145c08da0;
extern NiPoint2 DAT_145c08fd8;

extern SettingT<GameSettingCollection> fDoorMarkerDisplayHeight;
extern SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight;
extern SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold;
extern SettingT<GameSettingCollection> fArbUnits;

template <int Bits, int GenerationBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : iHandle(arOther.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

enum MarkerIconTypes {
    kMarkerIconQuestDoor = 3,
    kMarkerIconMapMarker = 5,
    kMarkerIconPowerArmor = 7,
    kMarkerIconDogmeat = 8,
    kMarkerIconCompanion = 9
};

enum RelativeMarkerHeight {
    kRelativeHeightBelow = 1,
    kRelativeHeightSame = 2,
    kRelativeHeightAbove = 3
};

enum MapMarkerSubCategories {
    kMapMarkerSubCatNone = 0,
    kMapMarkerSubCatUndiscovered = 1,
    kMapMarkerSubCatDiscovered = 2
};

enum MARKER_TYPE {
    kMarkerTypePowerArmor = 0x57,
    kMarkerTypeDogmeat = 0x58,
    kMarkerTypeCompanion = 0x59,
    kMarkerTypeInvalid = 0x5A
};

class DoorTeleportData;

class MapMarkerData {
public:
    MARKER_TYPE GetMarkerType() const;
    bool GetTravelLoc() const;
};

class TESObjectCELL : public TESForm {
public:
    float GetNorthRotation();
};

class BSHandleRefObject : public NiRefObject {
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
class Event;
}
namespace ActorValueEvents {
class ActorValueChangedEvent;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> sinks;
    BSTArray<BSTEventSink<T>*> pendingAdds;
    BSTArray<BSTEventSink<T>*> pendingRemoves;
    BSSpinLock lock;
    bool bNotifying;
};

struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
    : public TESForm,
      public BSHandleRefObject,
      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
      public BSTEventSink<BSAnimationGraphEvent>,
      public BSTEventSink<BGSInventoryListEvent::Event>,
      public IAnimationGraphManagerHolder,
      public IKeywordFormBase,
      public ActorValueOwner,
      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Predestroy();
    virtual void GetEditorLocation();
    virtual void GetEditorLocation1();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialogueWithPlayer();
    virtual void GetFullLODRef();
    virtual void GetFullLODRefConst();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void HasKeywordHelper();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void PauseCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void RemoveByType();
    virtual void EquipItem();
    virtual void UnequipItem();
    virtual void AddObjectToContainer();
    virtual void GetWornItem();
    virtual void GetInventoryItemCount();
    virtual void RemoveAllItems();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetWorldSpace();
    virtual void GetCurrentLocation();
    virtual void GetActorValueOwner();
    virtual void GetKeywordFormBase();
    virtual void IsCrimeToActivate();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetScale();
    virtual void SetScale();
    virtual NiPoint3 GetDisplayLocation() const;

    BSPointerHandle<TESObjectREFR> GetHandle();
    DoorTeleportData* GetTeleport() const;
    MapMarkerData* GetMapMarkerData();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern TESObjectREFR* DAT_145aa4388;

class HUDMarkerData {
public:
    HUDMarkerData(
        TESObjectREFR& arTargetREFR,
        MarkerIconTypes aeMarkerFrame,
        bool abShowFloatingQuestMarker,
        bool abHostile);

    BSPointerHandle<TESObjectREFR> hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
    RelativeMarkerHeight eRelativeMarkerHeight;
    MapMarkerSubCategories eMapMarkerSubCategories;
    MARKER_TYPE eMapMarkerType;
    bool bShowFloatingQuestMarker;
    bool bHostile;
};

static inline void SetMarkerLocation(
    NiPoint3& arDest,
    const NiPoint3& arBase,
    float afZOffset) {
    float fX = arBase.x;
    float fY = arBase.y;
    arDest.z = arBase.z + afZOffset;
    arDest.x = fX;
    arDest.y = fY;
}

// src: PC_PDB_2019 0x140a386e0
HUDMarkerData::HUDMarkerData(
    TESObjectREFR& arTargetREFR,
    MarkerIconTypes aeMarkerFrame,
    bool abShowFloatingQuestMarker,
    bool abHostile)
    : hMarkerTarget(arTargetREFR.GetHandle()) {
    tMarkerLocation.x = DAT_145c08da0.x;
    tMarkerLocation.y = DAT_145c08da0.y;
    tMarkerLocation.z = DAT_145c08da0.z;
    MovieCoords = DAT_145c08fd8;
    fHeading = 0.0f;
    fDistanceToPlayerSqr = 0.0f;
    fMarkerDisplayDistance = 0.0f;
    eMarkerIconType = aeMarkerFrame;
    eRelativeMarkerHeight = kRelativeHeightSame;
    eMapMarkerSubCategories = kMapMarkerSubCatNone;
    eMapMarkerType = kMarkerTypeInvalid;
    bShowFloatingQuestMarker = abShowFloatingQuestMarker;
    bHostile = abHostile;

    float fZOffset = arTargetREFR.GetTeleport()
        ? fDoorMarkerDisplayHeight.uValue.f
        : fFloatQuestMarkerFloatHeight.uValue.f;

    SetMarkerLocation(tMarkerLocation, arTargetREFR.GetDisplayLocation(), fZOffset);

    NiPoint3 TargetDisplacementToPlayer =
        arTargetREFR.data.location - DAT_145aa4388->data.location;

    fDistanceToPlayerSqr = (eMarkerIconType == kMarkerIconQuestDoor)
        ? (TargetDisplacementToPlayer.x * TargetDisplacementToPlayer.x
           + TargetDisplacementToPlayer.y * TargetDisplacementToPlayer.y)
        : (TargetDisplacementToPlayer.x * TargetDisplacementToPlayer.x
           + TargetDisplacementToPlayer.y * TargetDisplacementToPlayer.y
           + TargetDisplacementToPlayer.z * TargetDisplacementToPlayer.z);
    fMarkerDisplayDistance = sqrtf(fDistanceToPlayerSqr) / fArbUnits.uValue.f;

    if (TargetDisplacementToPlayer.x != 0.0f || TargetDisplacementToPlayer.y != 0.0f) {
        fHeading = TargetDisplacementToPlayer.GetUnclampedZAngleFromVector();
        if (DAT_145aa4388->pParentCell) {
            fHeading += DAT_145aa4388->pParentCell->GetNorthRotation();
        }
    }

    if (eMarkerIconType != kMarkerIconQuestDoor) {
        float fZThreshold = fQuestMarkerZDiffThreshold.uValue.f;
        bool bBelow = (TargetDisplacementToPlayer.z < -fZThreshold);
        if (TargetDisplacementToPlayer.z > fZThreshold) {
            eRelativeMarkerHeight = kRelativeHeightAbove;
        }
        if (!(TargetDisplacementToPlayer.z > fZThreshold) && bBelow) {
            eRelativeMarkerHeight = kRelativeHeightBelow;
        }
    }

    if (eMarkerIconType == kMarkerIconMapMarker) {
        MapMarkerData* pMapMarker = arTargetREFR.GetMapMarkerData();
        if (pMapMarker) {
            eMapMarkerType = pMapMarker->GetMarkerType();
            eMapMarkerSubCategories = pMapMarker->GetTravelLoc()
                ? kMapMarkerSubCatDiscovered
                : kMapMarkerSubCatUndiscovered;
        }
    } else if (eMarkerIconType == kMarkerIconPowerArmor) {
        eMapMarkerType = kMarkerTypePowerArmor;
    } else if (eMarkerIconType == kMarkerIconDogmeat) {
        eMapMarkerType = kMarkerTypeDogmeat;
    } else if (eMarkerIconType == kMarkerIconCompanion) {
        eMapMarkerType = kMarkerTypeCompanion;
    }
}
}   // namespace f4m_140a386e0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
