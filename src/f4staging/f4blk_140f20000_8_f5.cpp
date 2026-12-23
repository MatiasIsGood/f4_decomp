// src/f4staging/f4blk_140f20000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x140f28370
namespace f4m_140f28370 {
class IAnimationGraphManagerHolder {};
class SpeedQuery;
struct SpeedMethods {
  void *queryMethods[5];
  float (*speed)(const SpeedQuery *);
};
class SpeedQuery {
public:
  SpeedMethods *methods;
};
class MovementActor {
public:
  char reference[0x48];
  IAnimationGraphManagerHolder graph;
  char actorState[0x128 - 0x49];
  SpeedQuery speedQuery;
};
extern void FUN_141b13830(void *self);
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

protected:
  BSTObjectArenaScrapAllocBase() { FUN_141b13830(this); }
};
class ChunkQueue_140de4120 : private BSTObjectArenaScrapAllocBase {
  struct Page;
  Page *head, **next, *tail, *freePages;
  char *end, *begin;
  unsigned size;

public:
  ChunkQueue_140de4120()
      : head(0), next(&head), tail(0), freePages(0), end(0), begin(0), size(0) {
  }
  ~ChunkQueue_140de4120();
};
struct ActiveSyncInfo {
  ChunkQueue_140de4120 otherSyncInfo;
  float currentAnimTime, animSpeedMult, totalAnimTime;
  ActiveSyncInfo() {
    currentAnimTime = 0.0f;
    animSpeedMult = 1.0f;
    totalAnimTime = -1.0f;
  }
};
extern bool FUN_140801d30(const IAnimationGraphManagerHolder &arHolder,
                          void *arReturnVal);
extern bool FUN_140801dc0(float afRequestedSpeedC, float afCurrentDistToAnimC,
                          void *arCurrentSyncInfoC,
                          float afTimeBeforeTargetFootfallC,
                          void *arClosestSyncC, float &arfReturnedSpeedDelta);
extern float DAT_1437926b8;
class MovementControllerNPC {
  char movementState[0x58];
  MovementActor *actor;

public:
  virtual bool GetAdjustedSpeedForIdle(float, float, const float (&)[4],
                                       float &) const;
};
// src: PC_PDB_2019 0x140f28370
bool MovementControllerNPC::GetAdjustedSpeedForIdle(
    float afRequestedSpeedC, float afCurrentDistToAnimC,
    const float (&arSyncAnimTimesC)[4], float &arfAdjustedSpeed) const {
  bool result = true;
  arfAdjustedSpeed = FLT_MAX;
  unsigned eearliestType = 4;
  float earliest = -FLT_MAX;
  for (unsigned i = 0; i < 4; ++i) {
    float t = arSyncAnimTimesC[i];
    if (t >= 0.0f && (earliest == -FLT_MAX || t < earliest)) {
      earliest = t;
      eearliestType = i;
    }
  }
  if (actor && earliest >= 0.0f) {
    float speed = actor->speedQuery.methods->speed(&actor->speedQuery);
    ActiveSyncInfo syncInfo;
    if (fabsf(afRequestedSpeedC - speed) < DAT_1437926b8 * afRequestedSpeedC &&
        FUN_140801d30(*(actor ? &actor->graph : 0), &syncInfo)) {
      float fspeedAdjustment = 0.0f;
      result = FUN_140801dc0(afRequestedSpeedC, afCurrentDistToAnimC, &syncInfo,
                             earliest, &eearliestType, fspeedAdjustment);
      arfAdjustedSpeed = afRequestedSpeedC + fspeedAdjustment;
    }
  }
  return result;
}
}   // namespace f4m_140f28370
