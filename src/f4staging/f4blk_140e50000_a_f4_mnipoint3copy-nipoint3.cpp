// src/f4staging/f4blk_140e50000_a_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x140e5aa80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e5aa80 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
extern __m128 DAT_142c4a520;

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(const NiPoint3A &p) { put(p.get()); }
  NiPoint3A &operator=(const NiPoint3A &p) { put(p.get()); return *this; }
  NiPoint3A(__m128 p) { put(p); }
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator*(float f) const { return _mm_mul_ps(get(), _mm_set1_ps(f)); }
  NiPoint3A operator+(const NiPoint3A &p) const { return _mm_add_ps(get(), p.get()); }
  NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(get(), p.get()); }
  void Unitize() {
    __m128 direction = get();
    __m128 squares = _mm_mul_ps(direction, direction);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squares, squares, 0));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
    unit = _mm_and_ps(unit, nonzero);
    put(_mm_and_ps(unit, finite));
  }
};

extern const NiPoint3 DAT_145c08da0, DAT_143794cb8;

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class Ref> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *ptr) : pPtr(ptr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->iRefCount);
  }
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, Ref> &o) : pPtr(o.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->iRefCount);
  }
  ~BSTSmartPointer() {
    if (T *pOld = pPtr) {
      if (_InterlockedDecrement(&pOld->iRefCount) == 0)
        delete pOld;
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long iRefCount;
};
class PathingRequest : public BSPathingRequest {
public:
  char pad_010[0x88 - 0x10];
  float fGoalRadius;
  char pad_08c[0x140 - 0x8c];
  PathingRequest();
};
class BSPathingLocation {
public:
  char pad_000[0x30];
  BSPathingLocation();
  BSPathingLocation(const NiPoint3 &arLocation, const BSPathingLocation &arOther);
  ~BSPathingLocation();
};
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
class MovementWarper {
public:
  virtual void v0();
  virtual void Warp(const BSPathingLocation &arLocation, const NiPoint3 &arAngles);
};
class MovementControllerNPC {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual MovementWarper *QueryInterface(const void *apType);
};
class ActorState {
public:
  virtual void s0();
  virtual void s1();
  virtual void s2();
  virtual void s3();
  virtual void GetAngles(NiPoint3 &arAngles);
  bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
  bool DoGetMoveModeBits(unsigned short asBits) const;
};
class TESObjectREFR {
public:
  float GetRelevantWaterHeight() const;
  TESWorldSpace *GetWorldspace();

  char pad_000[0xb8];
  TESObjectCELL *pParentCell;
  char pad_0c0[0xd0 - 0xc0];
  NiPoint3A Location;
};
extern bool FUN_140daf800(const Actor *apActor); // Actor::IsPathing
extern bool FUN_140daf860(const Actor *apActor); // Actor::DidPathingFail
class Actor : public TESObjectREFR {
public:
  bool CheckBreathTimer();
  bool IsFollowing(Actor *apLeader);
  const NiPoint3 &GetLocationOnActor() const;
  const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &QMovementControllerNPC() const;
  NiPoint3 &GetActorRotation(NiPoint3 &arRotation) const;
  bool GetCachedPathingLocation(BSPathingLocation &arLocation) const;
  void StopMoving(float afDecelerationMult);
  void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                    const NiPoint3 &arGoal, TESObjectCELL *apCell, TESWorldSpace *apWorld,
                    float afRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool abWalkingExitsOnly);
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest);

  char pad_0e0[0x128 - 0xe0];
  ActorState State;
};
namespace ActorUtils {
void ApplyActorRotation(const NiPoint3 &arRotation, NiPoint3 &arVector);
}

extern Actor *DAT_145aa4388; // the player
extern char DAT_1465946a0[]; // warp interface id
void *AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

static __forceinline void BuildPathRequest(
    Actor *apActor,
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
    const NiPoint3 &arGoal, float afRadius) {
  TESObjectCELL *pCell = apActor->pParentCell;
  apActor->BuildRequest(aspRequest, arGoal, pCell, apActor->GetWorldspace(), afRadius, 0, false);
}

class AIProcess {
public:
  void ClearRunOncePackage(Actor &arActor);

private:
  void ProcessSurface_High(Actor *apActor);
};

// src: PC_PDB_2019 0x140e5aa80
void AIProcess::ProcessSurface_High(Actor *apActor) {
  if (!apActor)
    return;
  if (!apActor->CheckBreathTimer()) {
    if (FUN_140daf800(apActor) && !FUN_140daf860(apActor))
      return;
    NiPoint3A surfacepos = apActor->Location;
    if (FUN_140daf860(apActor) && apActor->IsFollowing(DAT_145aa4388)) {
      NiPoint3A playerPos(DAT_145aa4388->GetLocationOnActor());
      if (DAT_145aa4388->State.IsSwimming()) {
        NiPoint3A vectToPlayer = playerPos - surfacepos;
        vectToPlayer.z = 0.0f;
        vectToPlayer.Unitize();
        surfacepos = playerPos + vectToPlayer * 200.0f;
      } else if (apActor->QMovementControllerNPC().pPtr) {
        MovementWarper *pWarper =
            apActor->QMovementControllerNPC().pPtr->QueryInterface(DAT_1465946a0);
        if (pWarper) {
          NiPoint3A actorRot(DAT_145c08da0);
          DAT_145aa4388->GetActorRotation(actorRot);
          NiPoint3A offsetVector(DAT_143794cb8);
          ActorUtils::ApplyActorRotation(actorRot, offsetVector);
          offsetVector.z = 0.0f;
          offsetVector.Unitize();
          BSPathingLocation playerLoc;
          DAT_145aa4388->GetCachedPathingLocation(playerLoc);
          BSPathingLocation warpLoc(playerPos - offsetVector * 200.0f, playerLoc);
          NiPoint3 angles;
          apActor->State.GetAngles(angles);
          pWarper->Warp(warpLoc, angles);
          ClearRunOncePackage(*apActor);
          apActor->StopMoving(1.0f);
          return;
        }
      }
    }
    surfacepos.z = apActor->GetRelevantWaterHeight() + 25.0f;
    void *pMemory = AllocateDefaultAlignedBytes(sizeof(PathingRequest));
    PathingRequest *pCreated = pMemory ? new (pMemory) PathingRequest() : 0;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(pCreated);
    BuildPathRequest(apActor, spRequest, surfacepos, 25.0f);
    spRequest.pPtr->fGoalRadius = 25.0f;
    apActor->SetPathfindingGoal(spRequest);
  } else {
    ClearRunOncePackage(*apActor);
    apActor->StopMoving(1.0f);
  }
}
}   // namespace f4m_140e5aa80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
