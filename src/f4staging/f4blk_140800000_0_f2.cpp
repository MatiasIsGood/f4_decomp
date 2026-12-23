// src/f4staging/f4blk_140800000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include <intrin.h>

// @f4 0x140800140
namespace f4m_140800140 {
// Scrap-heap allocator block of a BSScrapArray.  src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator kAllocator;
    uint32_t uiSize;

    uint32_t size() const { return uiSize; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(kAllocator.pData)[i]; }
};

namespace AnimationSystemUtils {

// One clip being played.  src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData)
struct UtilsClipData {
    const float* pStartTime;
    const float* pEndTime;
    float fPlaybackSpeed;
    const void* pUserData;  // not read here; keeps the 32-byte stride
};

// src: PC_PDB_2019 0x140800140
float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClipData) {
    float fEndTime = 0.0f;
    for (uint32_t i = 0; i < arClipData.size(); ++i) {
        if (arClipData[i].pEndTime && arClipData[i].pStartTime) {
            float fTime = arClipData[i].pEndTime[12] - arClipData[i].pStartTime[3];
            if (fabsf(arClipData[i].fPlaybackSpeed) > FLT_EPSILON) {
                fTime /= fabsf(arClipData[i].fPlaybackSpeed);
            }
            if (fEndTime <= fTime) {
                fEndTime = fTime;
            }
        }
    }
    return fEndTime;
}

}
}   // namespace f4m_140800140

// @f4 0x1408002e0
namespace f4m_1408002e0 {
struct QueueAllocator {
  void *heap;
  void FUN_141b13830();
  QueueAllocator() { FUN_141b13830(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};

struct WeightedClipData {
  unsigned __int64 subgraph;
  void *clipName;
  char blendData[8];
  float playbackSpeed;
  char otherData[20];
};
struct ClipArena : ChunkQueue<WeightedClipData> {
  void FUN_140805660();
};
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long references;
};
class GraphHolder {
public:
  struct Methods {
    void *other[4];
    bool (*get)(const GraphHolder *, BSAnimationGraphManager *&);
  } *methods;
};
class TESObjectREFR {
public:
  char formAndHandle[0x48];
  GraphHolder holder;
};
struct ClipGeneratorData {
  char data[12];
  float startTime;
};
struct AnimationData {
  char data[48];
  float duration;
};
struct AnimationClipData {
  ClipGeneratorData *clip;
  AnimationData *animation;
};
class AnimationClipDataSingleton;
extern AnimationClipDataSingleton *DAT_1458d0770;
extern bool FUN_1416094a0(BSAnimationGraphManager const *, float, ClipArena &,
                          int);
extern bool FUN_14160e970(AnimationClipDataSingleton const *,
                          const unsigned __int64 &, void *const &,
                          AnimationClipData &);
namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x1408002e0
float GetAnimationMaxDuration(const TESObjectREFR &arObjectToCheck) {
  float duration = 0;
  BSAnimationGraphManager *spgraphManager = 0;
  arObjectToCheck.holder.methods->get(&arObjectToCheck.holder, spgraphManager);
  if (spgraphManager) {
    ClipArena clipsA;
    if (FUN_1416094a0(spgraphManager, 0.f, clipsA, -1)) {
      for (const WeightedClipData &entry : clipsA) {
        AnimationClipData clipData;
        clipData.clip = 0;
        clipData.animation = 0;
        if (FUN_14160e970(DAT_1458d0770, entry.subgraph, entry.clipName,
                          clipData) &&
            clipData.animation && clipData.clip) {
          float length =
              clipData.animation->duration - clipData.clip->startTime;
          float speed = fabsf(entry.playbackSpeed);
          if (speed > FLT_EPSILON)
            length /= speed;
          if (!(duration > length))
            duration = length;
        }
      }
    }
    clipsA.FUN_140805660();
  }
  BSAnimationGraphManager *held = spgraphManager;
  if (held && !_InterlockedDecrement(&held->references))
    delete held;
  return duration;
}
} // namespace AnimationSystemUtils
}   // namespace f4m_1408002e0
