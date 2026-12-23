// src/f4staging/f4blk_141000000_e_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"
#include "BSTArray_inst.h"
#include "Setting.h"

// @f4 0x14100e430
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14100e430 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
};
class CombatNavmeshCoverEdge {
public:
  NiPoint3 VertexArray[2];
  BSFastNavmeshEdgeHandle hEdge;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndex;
};
class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
  const BSNavmeshInfo *pNavmeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriangleHandle {
  int iEdge;
};
class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2], Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex, sFlags;
  float fStart, fEnd;
  float fOffsetArray[2];
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class CombatCoverSearchData {
public:
  unsigned hActor;
  int Flags;
  CombatRange OptimalRange;
  CombatRange MaximumRange;
  float fActorRadius, fActorHighAttackOffset, fActorLowAttackOffset,
      fActorSpeed;
  unsigned char ucActorMinCoverHeight, ucActorVeryLowCoverHeight;
  unsigned char ucActorLowCoverHeight, ucActorLowNarrowCoverHeight;
  unsigned char ucActorMidCoverHeight, ucActorHighCoverHeight;
  unsigned char ucActorStandCoverHeight, ucActorCrouchCoverHeight;
  NiPoint3 ActorLocation;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAimLocation;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
  class CombatAimController *spAimController;
};
class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};
class CombatCoverEdgeLocation;
class CombatCoverSearch : public CombatObject {
public:
  CombatCoverSearchData SearchData;
  BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
  BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
  BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
      CoverEdgeLocationArray;
  unsigned char CoverKeySet[48], CoverLocationKeySet[48];
  class CombatCoverSearchResult *pCoverSearchResult;
  const class CombatPathingRequest *pRequest;
  class CombatPathingSearchArea *spSearchArea;
  int eResult;
  NiPoint3 CoverLocation;
  NiPoint3 CurrentLocation;
  float fCurrentDistance, fCurrentCoverOffset;
};
extern SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer;
extern SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime;
extern float DAT_145ac7a08;
extern bool FUN_14101c830(const CombatCoverSearch *, unsigned);
extern void FUN_1408b4ef0(CombatCoverSearch *, unsigned);
extern bool FUN_141008410(const CombatNavmeshCoverEdge *, const NiPoint3 &);
extern bool FUN_1424aec70(const BSNavmesh *, unsigned short);
// The caller passes the timestamp result buffer first and reads it through the
// returned pointer.
extern AITimeStamp *FUN_141010ce0(AITimeStamp *, const BSNavmesh *,
                                  unsigned short);
struct SegmentArray;
// The fourth argument references the small array with space for sixteen edge
// segments.
extern bool FUN_14100f050(const CombatCoverSearchData &,
                          const CombatNavmeshCoverEdge &, CombatCoverEdge &,
                          SegmentArray &);
extern bool FUN_14100e6e0(const CombatCoverEdge &,
                          const CombatCoverEdgeSegment &, CombatCoverSearch *);
struct SegmentStorage;
// Deallocation receives the allocator at the start of the segment storage.
extern void FUN_141b11be0(SegmentStorage *);
// The base constructor and destructor receive the size subobject after the
// inline buffer.
extern void FUN_141b10d00(BSTArrayBase *), FUN_141b10fc0(BSTArrayBase *);
struct SegmentStorage {
  unsigned capacity : 31, local : 1;
  union {
    CombatCoverEdgeSegment *heap;
    CombatCoverEdgeSegment small[16];
  };
  SegmentStorage() {
    capacity = 0;
    local = 1;
  }
  CombatCoverEdgeSegment *data() { return local ? small : heap; }
};
struct SegmentArray : SegmentStorage, BSTArrayBase {
  SegmentArray() { FUN_141b10d00(this); }
  ~SegmentArray() {
    if (local || heap) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  struct Iterator {
    CombatCoverEdgeSegment *p;
    Iterator(CombatCoverEdgeSegment *e) : p(e) {}
    void operator++() { ++p; }
    bool operator!=(const Iterator &other) const { return p != other.p; }
    CombatCoverEdgeSegment &operator*() const { return *p; }
  };
  Iterator begin() { return !size ? 0 : data(); }
  Iterator end() { return !size ? 0 : data() + size; }
};
class CombatCoverUtilities {
protected:
  static bool CheckCoverEdge(const CombatNavmeshCoverEdge &,
                             CombatCoverSearch *);
};
// src: PC_PDB_2019 0x14100e430
bool CombatCoverUtilities::CheckCoverEdge(
    const CombatNavmeshCoverEdge &arNavmeshEdge,
    CombatCoverSearch *apCoverSearch) {
  AITimeStamp update;
  enum Result {
    NoCover = 0,
    NoSegments = 3,
    OutOfRange = 4,
    WrongDirection = 5,
    ObstacleMoved = 6,
    FoundCover = 21
  };
  Result result = NoCover;
  if (!FUN_14101c830(apCoverSearch, arNavmeshEdge.uiCoverKey)) {
    FUN_1408b4ef0(apCoverSearch, arNavmeshEdge.uiCoverKey);
    const CombatCoverSearchData &data = apCoverSearch->SearchData;
    const NiPoint3 &threat = data.ThreatLocation;
    const NiPoint3 midpoint =
        (arNavmeshEdge.VertexArray[0] + arNavmeshEdge.VertexArray[1]) * 0.5f;
    const NiPoint3 delta = midpoint - threat;
    const float squared = delta.Dot(delta);
    const CombatRange &range = data.MaximumRange;
    const float maximum =
        range.fMaxRange + fCombatCoverMidPointMaxRangeBuffer.Float();
    if (squared < range.fMinRange * range.fMinRange ||
        squared > maximum * maximum)
      result = OutOfRange;
    else if (!FUN_141008410(&arNavmeshEdge, threat))
      result = WrongDirection;
    else if (FUN_1424aec70(arNavmeshEdge.hEdge.pNavmesh,
                           arNavmeshEdge.usCoverEdgeIndex) &&
             DAT_145ac7a08 - FUN_141010ce0(&update,
                                           arNavmeshEdge.hEdge.pNavmesh,
                                           arNavmeshEdge.hEdge.usTriangle)
                                 ->fTimeStamp <
                 fCombatCoverObstacleMovedTime.uValue.f)
      result = ObstacleMoved;
    else {
      CombatCoverEdge coverEdge;
      SegmentArray coverEdgeSegmentArray;
      if (!FUN_14100f050(data, arNavmeshEdge, coverEdge, coverEdgeSegmentArray))
        result = NoSegments;
      else {
        const float offset = coverEdge.EdgeVector.Dot(
            apCoverSearch->CurrentLocation - coverEdge.VertexArray[0]);
        apCoverSearch->fCurrentCoverOffset = offset > coverEdge.fLength
                                                 ? coverEdge.fLength
                                             : offset < 0.0f ? 0.0f
                                                             : offset;
        for (auto &segment : coverEdgeSegmentArray)
          if (FUN_14100e6e0(coverEdge, segment, apCoverSearch))
            result = FoundCover;
      }
    }
  }
  return result == FoundCover;
}
}   // namespace f4m_14100e430
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14100e8e0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14100e8e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
};
class CombatNavmeshCoverEdge {
public:
  NiPoint3 VertexArray[2];
  BSFastNavmeshEdgeHandle hEdge;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndex;
};
class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
  const BSNavmeshInfo *pNavmeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriangleHandle {
  int iEdge;
};
class CombatCoverEdge {
public:
  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2], Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
class CombatCoverEdgeSegment {
public:
  int eType;
  unsigned char ucHeight, ucMaxHeight;
  short sFlags;
  float fStart, fEnd;
  float fOffsetArray[2];
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class CombatCoverSearchData {
public:
  unsigned hActor;
  int Flags;
  CombatRange OptimalRange;
  CombatRange MaximumRange;
  float fActorRadius, fActorHighAttackOffset, fActorLowAttackOffset,
      fActorSpeed;
  unsigned char ucActorMinCoverHeight, ucActorVeryLowCoverHeight;
  unsigned char ucActorLowCoverHeight, ucActorLowNarrowCoverHeight;
  unsigned char ucActorMidCoverHeight, ucActorHighCoverHeight;
  unsigned char ucActorStandCoverHeight, ucActorCrouchCoverHeight;
  NiPoint3 ActorLocation;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAimLocation;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
  class CombatAimController *spAimController;
};
class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};
class CombatCoverEdgeLocation;
class CombatCoverSearch : public CombatObject {
public:
  CombatCoverSearchData SearchData;
  BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
  BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
  BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
      CoverEdgeLocationArray;
  unsigned char CoverKeySet[48], CoverLocationKeySet[48];
  class CombatCoverSearchResult *pCoverSearchResult;
  const class CombatPathingRequest *pRequest;
  class CombatPathingSearchArea *spSearchArea;
  int eResult;
  NiPoint3 CoverLocation;
  NiPoint3 CurrentLocation;
  float fCurrentDistance, fCurrentCoverOffset;
};
extern SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer;
class CombatCoverMap;
class BSNavmeshCoverEdge;
template <class T, int N> class BSTSmallArray;
class BSTSmallArrayHeapAllocatorCore;
class CombatCoverEdgeLocation {
public:
  unsigned long long key;
};
class CombatCoverLocation;
class CombatCoverSegment {
public:
  static float ClipStart(float original, float limit) {
    const float result = original > limit ? original : limit;
    return result;
  }
  static float ClipEnd(float original, float limit) {
    const float result = original < limit ? original : limit;
    return result;
  }
  CombatCoverLocation *pCoverLocation;
  float fStart, fEnd;
};
extern bool FUN_141008410(CombatNavmeshCoverEdge const *self,
                          NiPoint3 const &arThreatLocation);
extern bool FUN_14100f050(
    class CombatCoverSearchData const &arSearchData,
    class CombatNavmeshCoverEdge const &arNavmeshEdge,
    class CombatCoverEdge &arCoverEdge,
    BSTSmallArray<CombatCoverEdgeSegment, 16> &arCoverEdgeSegmentArray);
extern void FUN_1410055a0(CombatCoverMap const *self,
                          class CombatCoverEdge const &arCoverEdge,
                          float afOffset, class CombatCoverSegment &arSegment);
extern void FUN_14100eea0(class CombatCoverEdge const &arCoverEdge,
                          float afOffset, unsigned char aucMinHeight,
                          class CombatCoverSegment &arSegment);
extern class BSNavmeshCoverEdge const &
FUN_1424aec50(BSNavmesh const *self, unsigned short ausCoverEdgeIndex);
extern float FUN_1424fad30(class BSNavmeshCoverEdge const &arCoverEdge,
                           unsigned int auiDirection);
extern bool FUN_141003c00(CombatCoverSegment const *self,
                          class CombatCoverSegment const &arSegment);
extern bool
FUN_141004ef0(CombatCoverMap const *self,
              class CombatCoverEdge const &arCoverEdge,
              class CombatCoverEdgeSegment const &arCoverEdgeSegment,
              class CombatCoverSearch const *apCoverSearch,
              BSTSmallArray<float, 32> &arOffsetArray);
extern bool FUN_141003ba0(CombatCoverSegment const *self, float afOffset);
extern class CombatCoverEdgeLocation const &
FUN_14100af70(CombatCoverSearch *self, class CombatCoverEdge const &arCoverEdge,
              class CombatCoverEdgeSegment const &arCoverEdgeSegment,
              float afCoverOffset);
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self);
// The array base follows each embedded buffer. Its constructor runs after the
// capacity bits are set.
extern void FUN_141b10d00(BSTArrayBase *), FUN_141b10fc0(BSTArrayBase *);
extern CombatCoverMap *DAT_145ad73f0;
extern unsigned DAT_145ad7508, DAT_145ad750c, DAT_145ad74f8, DAT_145ad74fc;
extern const void *DAT_142d47ad8[], *DAT_142c496c8[];

template <class T, unsigned N> struct SmallStorage {
  unsigned capacity : 31, local : 1;
  union {
    T *heap;
    unsigned char small[sizeof(T) * N];
  };
  SmallStorage() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? reinterpret_cast<T *>(small) : heap; }
};
template <class T, int N>
class BSTSmallArray : public BSTArray<T, SmallStorage<T, N>> {
public:
  BSTSmallArray() { FUN_141b10d00(this); }
  ~BSTSmallArray() {
    if (local || heap) {
      FUN_141b11be0(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this));
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  struct Iterator {
    T *ptr;
    Iterator(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const Iterator &r) const { return ptr != r.ptr; }
  };
  Iterator begin() { return !size ? 0 : data(); }
  Iterator end() { return !size ? 0 : data() + size; }
  __forceinline void Add(CombatCoverEdgeLocation key, float distance,
                         float travelled, unsigned char direction) {
    // The allocator temporarily borrows the array and resets its table after
    // growth.
    struct Functor {
      const void **vtable;
      SmallStorage<T, N> *alloc;
    };
    Functor functor = {DAT_142d47ad8, this};
    unsigned i = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (i != ~0u) {
      T *dest = data() + i;
      if (dest) {
        dest->key = key;
        dest->fDistance = travelled + distance;
        dest->direction = direction;
      }
    }
  }
};

class CombatConnectedCoverLocation {
public:
  CombatCoverEdgeLocation key;
  float fDistance;
  unsigned char direction;
};
// The low two bits of a reservation offset carry its direction.
union CoverOffset {
  float value;
  unsigned char bytes[4];
  bool HasDirection() const {
    if (!(DAT_145ad750c & 1)) {
      DAT_145ad750c |= 1;
      DAT_145ad7508 = 0;
    }
    return (bytes[DAT_145ad7508] & 2) != 0;
  }
  void SetDirection(unsigned char direction) {
    if (!(DAT_145ad74fc & 1)) {
      DAT_145ad74fc |= 1;
      DAT_145ad74f8 = 0;
    }
    bytes[DAT_145ad74f8] &= ~3;
    bytes[DAT_145ad74f8] |= direction;
  }
};

static inline float VertexOffset(const BSNavmesh *mesh, unsigned short index,
                                 unsigned direction, float length) {
  return FUN_1424fad30(FUN_1424aec50(mesh, index), direction) * length;
}

static inline float OffsetDistance(float current, float offset,
                                   unsigned direction) {
  const float distance = !direction ? current - offset : offset - current;
  return distance;
}
class CombatCoverUtilities {
protected:
  static unsigned FindConnectedCoverLocations(
      const CombatNavmeshCoverEdge &, CombatCoverSearch *, unsigned short,
      unsigned short, unsigned char,
      BSTSmallArray<CombatConnectedCoverLocation, 16> &);
};

// src: PC_PDB_2019 0x14100e8e0
unsigned CombatCoverUtilities::FindConnectedCoverLocations(
    const CombatNavmeshCoverEdge &arNavmeshEdge,
    CombatCoverSearch *apCoverSearch, unsigned short ausCoverIndexStart,
    unsigned short ausCoverIndexEnd, unsigned char aucMinHeight,
    BSTSmallArray<CombatConnectedCoverLocation, 16>
        &arConnectedCoverLocationArray) {
  const CombatCoverSearchData &data = apCoverSearch->SearchData;
  const NiPoint3 &threat = data.ThreatLocation;
  const NiPoint3 midpoint =
      (arNavmeshEdge.VertexArray[0] + arNavmeshEdge.VertexArray[1]) * 0.5f;
  const NiPoint3 delta = midpoint - threat;
  const float squared = delta.Dot(delta);
  const float maximum =
      data.MaximumRange.fMaxRange + fCombatCoverMidPointMaxRangeBuffer.Float();
  unsigned result = 0;
  if (!(squared < data.MaximumRange.fMinRange * data.MaximumRange.fMinRange ||
        squared > maximum * maximum) &&
      FUN_141008410(&arNavmeshEdge, threat)) {
    CombatCoverEdge coverEdge;
    BSTSmallArray<CombatCoverEdgeSegment, 16> coverEdgeSegmentArray;
    if (FUN_14100f050(data, arNavmeshEdge, coverEdge, coverEdgeSegmentArray)) {
      unsigned char height = 255;
      for (auto &segment : coverEdgeSegmentArray) {
        const unsigned char candidate = segment.ucHeight;
        height = height < candidate ? height : candidate;
      }
      CombatCoverSegment validSegment;
      FUN_1410055a0(DAT_145ad73f0, coverEdge,
                    apCoverSearch->fCurrentCoverOffset, validSegment);
      if (height < aucMinHeight)
        FUN_14100eea0(coverEdge, apCoverSearch->fCurrentCoverOffset,
                      aucMinHeight, validSegment);

      float start = ausCoverIndexStart > coverEdge.usCoverEdgeIndexArray[0]
                        ? VertexOffset(arNavmeshEdge.hEdge.pNavmesh,
                                       ausCoverIndexStart, 0, coverEdge.fLength)
                        : 0.0f;
      validSegment.fStart =
          CombatCoverSegment::ClipStart(validSegment.fStart, start);
      float end = ausCoverIndexEnd < coverEdge.usCoverEdgeIndexArray[1]
                      ? VertexOffset(arNavmeshEdge.hEdge.pNavmesh,
                                     ausCoverIndexEnd, 1, coverEdge.fLength)
                      : 3.402823466e38F;
      validSegment.fEnd = CombatCoverSegment::ClipEnd(validSegment.fEnd, end);
      float current = 0.0f;
      if (apCoverSearch->fCurrentCoverOffset > coverEdge.fLength)
        current = coverEdge.fLength;
      else if (apCoverSearch->fCurrentCoverOffset >= 0.0f)
        current = apCoverSearch->fCurrentCoverOffset;
      for (auto &segment : coverEdgeSegmentArray) {
        CombatCoverSegment bounds = {0, segment.fStart, segment.fEnd};
        if (FUN_141003c00(&validSegment, bounds)) {
          BSTSmallArray<float, 32> offsetArray;
          FUN_141004ef0(DAT_145ad73f0, coverEdge, segment, apCoverSearch,
                        offsetArray);
          for (float offset : offsetArray) {
            CoverOffset fcoverOffset = {offset};
            if (FUN_141003ba0(&validSegment, fcoverOffset.value)) {
              unsigned direction = current > fcoverOffset.value ? 0 : 1;
              CoverOffset tagged = {fcoverOffset.value};
              if (!tagged.HasDirection())
                fcoverOffset.SetDirection(
                    static_cast<unsigned char>(direction));
              const CombatCoverEdgeLocation &location = FUN_14100af70(
                  apCoverSearch, coverEdge, segment, fcoverOffset.value);
              float distance =
                  OffsetDistance(current, fcoverOffset.value, direction);
              arConnectedCoverLocationArray.Add(
                  location, distance, apCoverSearch->fCurrentDistance,
                  static_cast<unsigned char>(direction));
            }
          }
        }
      }
      result = (validSegment.fEnd >= coverEdge.fLength - 0.0001f ? 2 : 0) |
               (validSegment.fStart <= 0.0001f ? 1 : 0);
    }
  }
  return result;
}
}   // namespace f4m_14100e8e0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
