// src/f4staging/f4blk_140eb0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x140ebd2f0
namespace f4m_140ebd2f0 {
// src: PC_PDB_2019 0x140ebd2f0 (declaration types; members are read and written at byte offsets)

extern float DAT_142c4b1ac;
extern float DAT_14371ba08;
extern float DAT_14372b040;
extern float DAT_14372b670;
extern float DAT_143795a00;
extern float DAT_143795a04;
extern float DAT_143796180;
extern float DAT_145b5b6d0;
extern uint32_t DAT_1438cce04;
extern uint64_t DAT_1458ceb30;
extern uint64_t DAT_1458cee98;
extern uint8_t DAT_145ac7bb7;
extern uint8_t DAT_145ac7bc0;
float FUN_140400470(uint8_t*);
float FUN_140d7a290(uint8_t*);
float FUN_140e3ce70(uint8_t*);
float FUN_140e457a0(uint8_t*);
uint8_t* FUN_140396840(uint8_t*, float, uint8_t*);
uint8_t* FUN_14039b5d0();
void FUN_140e3ce00(uint8_t*, float);
void FUN_140e3ce90(uint64_t, float);
void FUN_140e45770(uint8_t*);
void FUN_140e796e0(uint8_t*, uint8_t*, bool);
void FUN_140e7a670(uint8_t*, uint8_t*, float);
void FUN_140e99c60(uint8_t*);
void FUN_140eb82a0(uint8_t*);
void FUN_140eb86d0(uint8_t*);
void FUN_140ec69e0(float);
void FUN_140f06120(uint8_t*);

void FUN_140ebd2f0(uint8_t* self, float a1)
{
    float v0;
    float v1;
    float v2;
    float v3;
    float v4;
    float v5;
    float v6;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    float v12;
    float t0;
    float t1;
    uint64_t t2;
    float r3;
    uint64_t t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    float t10;
    float t11;
    float r12;
    float t13;
    float t14;
    uint8_t* r15;
    float t16;
    uint64_t t17;
    float r18;
    uint64_t t19;
    float t20;
    float r21;
    float t22;
    float t23;
    float t24;
    t0 = *(float*)(self + 0x3a0);
    if (!(t0 <= 0.0f)) {
        t1 = DAT_145b5b6d0;
        *(float*)(self + 0x3a0) = (t0 - t1);
        v0 = (t0 - t1);
    } else {
        *(uint32_t*)(self + 0x39c) = 0;
        v0 = t0;
    }
    t2 = *(uint64_t*)(self + 0x300);
    r3 = FUN_140e457a0((uint8_t*)t2);
    t4 = *(uint64_t*)(self + 0x300);
    if (!(r3 <= 0.0f)) {
        FUN_140e45770((uint8_t*)t4);
    } else {
        FUN_140e3ce00((uint8_t*)t4, 0.0f);
    }
    if (((uint8_t)(*(uint8_t*)(self + 0xdfe) & (uint8_t)0x8) != (uint8_t)0x0)) {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)DAT_1458ceb30 + 0x4c) == (uint8_t)0x0)) {
            t5 = *(float*)(self + 0xcbc);
            if (!(t5 > 0.0f)) {
                FUN_140e99c60(self);
                v1 = DAT_14372b040;
            } else {
                v1 = (t5 - DAT_145b5b6d0);
            }
            *(float*)(self + 0xcbc) = v1;
        }
    }
    t6 = *(float*)(self + 0xa0c);
    if (!(t6 <= 0.0f)) {
        *(float*)(self + 0xa0c) = (t6 - a1);
        v2 = (t6 - a1);
    } else {
        *(uint32_t*)(self + 0xa0c) = 0xbf800000u;
        v2 = t6;
    }
    t7 = *(float*)(self + 0xa14);
    if (!(t7 <= 0.0f)) {
        *(float*)(self + 0xa14) = (t7 - a1);
        v3 = (t7 - a1);
    } else {
        *(uint32_t*)(self + 0xa14) = 0xbf800000u;
        v3 = t7;
    }
    t8 = *(float*)(self + 0xbbc);
    if (!(t8 > 0.0f)) {
        FUN_140f06120((uint8_t*)DAT_1458cee98);
        v4 = DAT_14371ba08;
    } else {
        v4 = (t8 - a1);
    }
    t9 = *(uint64_t*)(self + 0x300);
    *(float*)(self + 0xbbc) = v4;
    FUN_140e796e0((uint8_t*)t9, self, true);
    FUN_140eb82a0(self);
    FUN_140eb86d0(self);
    if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)(*(uint8_t*)(self + 0xdfd) & (uint8_t)0x80) == (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)*(uint8_t*)(self + 0xdfe) & (uint8_t)0x2) == (uint8_t)0x0)) {
                FUN_140e7a670((uint8_t*)*(uint64_t*)(self + 0x300), self, a1);
            }
        }
    }
    FUN_140400470(self);
    t10 = *(float*)(self + 0xb9c);
    if (!(t10 <= 0.0f)) {
        if (!((t10 - a1) >= 0.0f)) {
            v5 = 0.0f;
        } else {
            v5 = (t10 - a1);
        }
        *(float*)(self + 0xb9c) = v5;
        v6 = v5;
    } else {
        v6 = t10;
    }
    if ((DAT_145ac7bb7 != (uint8_t)0x0)) {
        t11 = DAT_143795a00;
        DAT_143795a00 = (t11 - a1);
        if (!((t11 - a1) > 0.0f)) {
            r12 = FUN_140d7a290(self);
            FUN_140ec69e0(r12);
            t13 = DAT_143796180;
            DAT_143795a00 = t13;
            v7 = t13;
        } else {
            v7 = (t11 - a1);
        }
        v8 = v7;
    } else {
        v8 = v6;
    }
    if ((DAT_145ac7bc0 != (uint8_t)0x0)) {
        t14 = DAT_143795a04;
        DAT_143795a04 = (t14 - a1);
        if (!((t14 - a1) >= 0.0f)) {
            r15 = FUN_14039b5d0();
            FUN_140396840(r15, DAT_142c4b1ac, 0);
            t16 = DAT_14372b670;
            DAT_143795a04 = t16;
            v9 = t16;
        } else {
            v9 = (t14 - a1);
        }
        v10 = v9;
    } else {
        v10 = v8;
    }
    t17 = *(uint64_t*)(self + 0x300);
    r18 = FUN_140e3ce70((uint8_t*)t17);
    if (!(r18 <= 0.0f)) {
        t19 = *(uint64_t*)(self + 0x300);
        t20 = DAT_145b5b6d0;
        r21 = FUN_140e3ce70((uint8_t*)t19);
        FUN_140e3ce90(*(uint64_t*)(self + 0x300), (r21 - t20));
    } else {
        *(uint32_t*)(self + 0xd78) = DAT_1438cce04;
    }
    t22 = *(float*)(self + 0xd8c);
    if (!(t22 <= 0.0f)) {
        *(float*)(self + 0xd8c) = (t22 - a1);
        v11 = (t22 - a1);
    } else {
        *(uint32_t*)(self + 0xd8c) = 0xbf800000u;
        v11 = t22;
    }
    t23 = *(float*)(self + 0xce0);
    if (!(t23 <= 0.0f)) {
        t24 = DAT_145b5b6d0;
        *(float*)(self + 0xce0) = (t23 - t24);
        v12 = (t23 - t24);
    } else {
        v12 = t23;
    }
}
}   // namespace f4m_140ebd2f0

// @f4 0x140ebdf00
namespace f4m_140ebdf00 {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw()
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  float w;
  __m128 Packed() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(Packed(), other.Packed()));
    return result;
  }
  float SqrLength() const {
    __m128 sq = _mm_mul_ps(Packed(), Packed());
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, yz));
  }
};

class MapMarkerData;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3A location;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  MapMarkerData *GetMapMarkerData() throw();
  TESWorldSpace *GetWorldspace() throw();
  float GetRadius() const throw();
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      aHandle.uiHandle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class Event> class BSTEventSource {
public:
  void Notify(const Event &arEvent) throw();
};

namespace TravelMarkerStateChange {
struct Event {
  Event(const unsigned &handle, MapMarkerData *apMarkerData) throw() {
    pMarkerData = apMarkerData;
    hMarker = handle;
    eState = 0;
    bFlag = true;
  }
  unsigned int hMarker;
  MapMarkerData *pMarkerData;
  int eState;
  bool bFlag;
};
} // namespace TravelMarkerStateChange

extern BSTEventSource<TravelMarkerStateChange::Event> &FUN_140ec3aa0() throw();

class MapMarkerData {
public:
  bool GetVisible() const throw();
  bool GetTravelLoc() const throw();
  const char *GetLocationName() const throw();
  void SetVisible(bool) throw();
  void SetTravelLoc(bool) throw();
};
class TESObjectWEAP;
class Actor : public TESObjectREFR {
public:
  void RewardExperience(float, bool, TESObjectREFR *, TESObjectWEAP *) throw();
};
struct XPChangeData {
  unsigned playerLevel;
  float initialExperiencePoints, experiencePointsAdded;
  bool syncedXP;
};
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  void Reset() {
    if (engaged) {
      engaged = false;
      value.~T();
    }
  }
};
namespace SendHUDMessage {
void ShowLocationName(const char *) throw();
void ShowDiscoveryNotification(const MapMarkerData &,
                               const XPChangeData &) throw();
} // namespace SendHUDMessage
class BGSEntryPoint {
public:
  enum ENTRY_POINT { ModifyDiscoveryExperience = 0x78 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
class BSPrecisionTimer {
public:
  static __int64 GetTimer() throw();
};
extern BSSpinLock DAT_145ac7c28;
extern TESObjectREFR *DAT_145aa4388;
extern unsigned DAT_145ac8b20;
extern __int64 DAT_145ac8b08, DAT_145ac8b10;
extern unsigned DAT_145ac8b18;
extern bool DAT_145ac8b1c;
extern float DAT_143795be8, DAT_143845850;
extern int DAT_14372c0f0;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
class PlayerCharacter : public Actor {
public:
  char actorState[0x738 - 0xe0];
  BSTArray<BSPointerHandle<TESObjectREFR>> CurrentMapMarkers;
  char playerState[0xa54 - 0x750];
  unsigned uiMapMarkerIterator;
  char locationState[0xde0 - 0xa58];
  BSTOptional<XPChangeData> syncedXPChange;
  char discoveryState[0xdfc - 0xde0 - sizeof(BSTOptional<XPChangeData>)];
  bool insideMemoryHUDMode : 1;
  bool xpSyncedWithHUDNotification : 1;

protected:
  void UpdateNearbyMapMarkers() throw();
};
// src: PC_PDB_2019 0x140ebdf00
void PlayerCharacter::UpdateNearbyMapMarkers() throw() {
  BSAutoLock<BSSpinLock> guard(DAT_145ac7c28);
  TESWorldSpace *world = DAT_145aa4388->GetWorldspace();
  if (world) {
    unsigned index = uiMapMarkerIterator;
    if (!(DAT_145ac8b20 & 1)) {
      DAT_145ac8b20 |= 1;
      DAT_145ac8b08 = 0;
      DAT_145ac8b10 = 0;
    }
    float budget = DAT_143795be8;
    DAT_145ac8b18 = 0;
    DAT_145ac8b1c = false;
    DAT_145ac8b08 = BSPrecisionTimer::GetTimer();
    DAT_145ac8b10 = static_cast<__int64>(DAT_143845850 * budget);
    for (; index < CurrentMapMarkers.size; ++index) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
          GetSmartPointer(CurrentMapMarkers[index], spref);
      if (spref && !spref.pObject->TestFlag(11) &&
          spref.pObject->GetWorldspace() == world) {
        MapMarkerData *marker = spref.pObject->GetMapMarkerData();
        if (marker) {
          float distanceSq = (spref.pObject->location - location).SqrLength();
          float radius = spref.pObject->GetRadius();
          if (distanceSq < radius * radius) {
            if (marker->GetVisible() && marker->GetTravelLoc()) {
              SendHUDMessage::ShowLocationName(marker->GetLocationName());
            } else {
              marker->SetVisible(true);
              marker->SetTravelLoc(true);
              spref.pObject->AddChange(0x80000000);
              float fvalue = static_cast<float>(DAT_14372c0f0);
              BGSEntryPoint::HandleEntryPoint(
                  BGSEntryPoint::ModifyDiscoveryExperience, this, &fvalue);
              xpSyncedWithHUDNotification = true;
              RewardExperience(fvalue, false, 0, 0);
              SendHUDMessage::ShowDiscoveryNotification(*marker,
                                                        syncedXPChange.value);
              xpSyncedWithHUDNotification = false;
              syncedXPChange.Reset();
              const unsigned handle = CurrentMapMarkers[index].uiHandle;
              FUN_140ec3aa0().Notify(
                  TravelMarkerStateChange::Event(handle, marker));
            }
          }
        }
      }
      if (!DAT_145ac8b1c && ++DAT_145ac8b18 >= 5) {
        DAT_145ac8b18 = 0;
        DAT_145ac8b1c =
            BSPrecisionTimer::GetTimer() - DAT_145ac8b08 > DAT_145ac8b10;
      }
      if (DAT_145ac8b1c)
        break;
    }
    uiMapMarkerIterator = index < CurrentMapMarkers.size ? index : 0;
  }
}
}   // namespace f4m_140ebdf00
