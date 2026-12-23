// src/f4staging/f4blk_1408a0000_1_f2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1408a1d80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1408a1d80 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class BSPathingLocation {
public:
  NiPoint3 point;
  char alignment[4];
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
};
class BSPathingStart {
public:
  BSPathingLocation Location;
  float zDelta, radius;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  BSTArrayIterator(T *p) throw() : ptr(p) {}

  T &operator*() const { return *ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &rhs) const { return ptr != rhs.ptr; }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T *beginPtr() throw() {
    T *first = static_cast<T *>(data);
    if (!size)
      first = 0;
    return first;
  }
  T *endPtr() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return last;
  }
  ~BSScrapArray() throw() {
    T *first = static_cast<T *>(data);
    if (first) {
      unsigned n = size;
      if (n) {
        size_t count = n;
        do {
          first->~T();
          ++first;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace CombatMathUtilities {
class GenericShape;
}
class CombatPathingRequest;
class CombatArea {
public:
  virtual ~CombatArea();
  virtual void DeleteThis() throw();
  virtual void slot02();
  virtual void slot03();
  virtual void slot04();
  virtual bool Contains(const BSPathingLocation &, float) throw();
  virtual void slot06();
  virtual void slot07();
  virtual void slot08();
  virtual void slot09();
  virtual void SetupPathingRequest(CombatPathingRequest *) throw();
};
class CombatPathingRequest {
public:
  virtual ~CombatPathingRequest();
  virtual void PathOperation1();
  virtual void PathOperation2();
  virtual void PathOperation3();
  virtual void PathOperation4();
  virtual void PathOperation5();
  virtual void PathOperation6();
  virtual void PathOperation7();
  virtual void PathOperation8();
  virtual void PathOperation9();
  virtual void PathOperation10();
  virtual void PathOperation11();
  virtual void PathOperation12();
  virtual void PathOperation13();

  virtual unsigned GetClassType() const throw();
  char startState[0x50];
  BSPathingLocation GoalLocation;
  char goalRange[4];
  float fGoalRadius;
  char restrictions[0xba - 0x90];
  unsigned short searchFlags;
  char parameters[0x144 - 0xbc];
  union {
    unsigned flags;
    unsigned char flagBytes[4];
  };
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
  bool HasGoalFlag(unsigned bit) const {
    return (GoalLocation.uiFlags & (1u << bit)) > 0u;
  }
  void AddPreferredSearchArea(const CombatMathUtilities::GenericShape &,
                              unsigned short, bool) throw();
  void AddAlternatePathStart(const BSPathingStart &) throw();
};
namespace CombatMathUtilities {
class Box {
public:
  int type;
  __m128 Orientation[3];
  NiPoint3 Center, HalfExtents;
  void AddPoint(const NiPoint3 &, float) throw();
};
class GenericShape {
public:
  __declspec(align(16)) unsigned char shape[0xa0];
  GenericShape(const Box &box) throw() {
    memcpy_s(shape, sizeof(shape), &box, sizeof(box));
  }
};
} // namespace CombatMathUtilities
class CombatCluster {
public:
  static unsigned short GetShapeID() throw();
  char clusterState[0x30];
  CombatMathUtilities::Box Box;
};
class CombatGroup {
public:
  const CombatCluster *GetMemberCluster(Actor &) const throw();
};
class CombatThreatMap {
public:
  void SetupPathingRequest(CombatPathingRequest *) const throw();
};
struct TESCombatStyle {
  char general[0x44];
  float avoidThreatChance;
};
class CombatPathBuilderStandard {
public:
  static unsigned GetClassType() throw();
};
class CombatPathUtilities {
public:
  static bool
  CalculateAlternatePathStartLocations(Actor *,
                                       BSScrapArray<BSPathingStart> &) throw();
};
extern CombatThreatMap *DAT_1458d3478;

extern void FUN_1424c2730(CombatPathingRequest *, int) throw();
struct StaticAvoidNodeManager;
struct AddStaticAvoidNode {
  CombatPathingRequest **request;
};
extern StaticAvoidNodeManager *DAT_145a5cd60;
extern int FUN_1408a4c60(StaticAvoidNodeManager *,
                         AddStaticAvoidNode &) throw();

extern const float DAT_14371d288;

class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char behaviorState[0x20];
  ActorHandle hAttacker;
  char stanceState[0x14];
  TESCombatStyle *pCurrentCombatStyle;
  char movementState[0x70];
  CombatArea *pActiveCombatArea;
  char selectorState[0x78];
  Actor *spCachedAttacker;
  bool SetupPathingRequest(CombatPathingRequest *apRequest) const throw();
};
// src: PC_PDB_2019 0x1408a1d80
bool CombatController::SetupPathingRequest(
    CombatPathingRequest *apRequest) const throw() {
  bool success = true;
  ActorRef spattacker(
      ActorSource(spCachedAttacker, ActorHandle(hAttacker.value)));
  if (pActiveCombatArea) {
    if (!apRequest->HasGoalFlag(1) && !apRequest->HasFlag(21) &&
        !(apRequest->searchFlags & 1) &&
        apRequest->GetClassType() ==
            CombatPathBuilderStandard::GetClassType() &&
        !pActiveCombatArea->Contains(apRequest->GoalLocation,
                                     apRequest->fGoalRadius)) {
      success = false;
      goto done;
    }
    pActiveCombatArea->SetupPathingRequest(apRequest);
  }
  {
    BSScrapArray<BSPathingStart> pathStartArray;
    if (!apRequest->HasFlag(22) &&
        CombatPathUtilities::CalculateAlternatePathStartLocations(
            spattacker.actor, pathStartArray)) {
      for (BSTArrayIterator<BSPathingStart> i(pathStartArray.beginPtr()),
           end(pathStartArray.endPtr());
           i != end; ++i)
        apRequest->AddAlternatePathStart(*i);
    }
    if (pCurrentCombatStyle->avoidThreatChance > 0)
      DAT_1458d3478->SetupPathingRequest(apRequest);
    FUN_1424c2730(apRequest, 5);
    AddStaticAvoidNode visitor = {&apRequest};
    FUN_1408a4c60(DAT_145a5cd60, visitor);
    const CombatCluster *cluster =
        pCombatGroup->GetMemberCluster(*spattacker.actor);
    if (cluster && !(apRequest->flagBytes[2] & 1)) {
      CombatMathUtilities::Box area;
      area.type = cluster->Box.type;
      for (unsigned i = 0; i < 3; ++i)
        area.Orientation[i] = cluster->Box.Orientation[i];
      area.Center.x = cluster->Box.Center.x;
      area.Center.y = cluster->Box.Center.y;
      area.Center.z = cluster->Box.Center.z;
      area.HalfExtents.x = cluster->Box.HalfExtents.x;
      area.HalfExtents.z = cluster->Box.HalfExtents.z;
      area.HalfExtents.y = cluster->Box.HalfExtents.y;
      area.HalfExtents.x += DAT_14371d288;
      area.HalfExtents.y += DAT_14371d288;
      area.HalfExtents.z += DAT_14371d288;
      area.AddPoint(spattacker.actor->location, DAT_14371d288);
      CombatMathUtilities::GenericShape shape(area);
      apRequest->AddPreferredSearchArea(shape, CombatCluster::GetShapeID(),
                                        true);
    }
  }
done:
  return success;
}
}   // namespace f4m_1408a1d80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
