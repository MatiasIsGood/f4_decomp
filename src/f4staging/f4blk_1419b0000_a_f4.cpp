// src/f4staging/f4blk_1419b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419ba6a0
namespace f4m_1419ba6a0 {
struct hkbSyncPoint {
  int m_id;
  hkReal m_time;
};
class hkbGeneratorSyncInfo {
public:
  hkbSyncPoint m_syncPoints[16];
  hkReal m_duration, m_localTime, m_playbackSpeed;
  hkInt8 m_numSyncPoints;
};

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};

class hkbSyncUtils {
public:
  static int computeCommonSyncPoints(hkbGeneratorSyncInfo **syncInfos, int numSyncInfos, int commonSyncPointIdsOut[]);
};

// src: PC_PDB_2019 0x1419ba6a0
int hkbSyncUtils::computeCommonSyncPoints(hkbGeneratorSyncInfo **syncInfos, int numSyncInfos,
                                          int commonSyncPointIdsOut[]) {
  hkLocalPointerMap<int, int> numInfosWithSyncPoint(32);
  hkLocalPointerMap<int, int> syncPointsInInfo(32);
  for (int i = 0; i < numSyncInfos; i++) {
    const hkbGeneratorSyncInfo &info = *syncInfos[i];
    syncPointsInInfo.clear();
    for (int j = 0; j < info.m_numSyncPoints; j++) {
      const int id = info.m_syncPoints[j].m_id;
      if (syncPointsInInfo.getWithDefault(id, -1) == -1) {
        hkPointerMap<int, int>::Iterator it = numInfosWithSyncPoint.findKey(id);
        if (numInfosWithSyncPoint.isValid(it))
          numInfosWithSyncPoint.setValue(it, numInfosWithSyncPoint.getValue(it) + 1);
        else
          numInfosWithSyncPoint.insert(id, 1);
        syncPointsInInfo.insert(id, i);
      }
    }
  }
  int numCommon = 0;
  const hkbGeneratorSyncInfo &first = *syncInfos[0];
  for (int j = 0; j < first.m_numSyncPoints; j++) {
    const int id = first.m_syncPoints[j].m_id;
    if (numInfosWithSyncPoint.getWithDefault(id, -1) == numSyncInfos) {
      commonSyncPointIdsOut[numCommon++] = id;
      numInfosWithSyncPoint.remove(id);
    }
  }
  return numCommon;
}
}   // namespace f4m_1419ba6a0

// @f4 0x1419ba9e0
namespace f4m_1419ba9e0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

template <class T> class hkLocalBuffer {
public:
  __forceinline hkLocalBuffer(int n) : m_data(hkAllocateStack<T>(n)), m_size(n) {}
  __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
  T *m_data;
  int m_size;
  __forceinline T &operator[](int i) { return m_data[i]; }
};

class hkbGeneratorSyncInfo {
public:
  struct SyncPoint {
    int m_id;
    float m_time;
  };
  struct ActiveInterval {
    SyncPoint m_syncPoints[2];
    float m_fraction;
  };
  SyncPoint m_syncPoints[16];
  float m_duration, m_localTime, m_playbackSpeed;
  char m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  ActiveInterval m_activeInterval;
  float m_nativePlaybackSpeed;
  bool computeActiveIntervalFromCommonPoints(int *, int);
  bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &, bool);
};

// Both append calls pass the array as the receiver before the allocator.
extern void FUN_1419bbe70(hkArrayBase<hkbGeneratorSyncInfo *> *self, hkMemoryAllocator &alloc,
                          hkbGeneratorSyncInfo *const *items, int count);

class hkbSyncUtils {
public:
  static void computePlaybackSpeeds(hkbGeneratorSyncInfo **activeSyncInfos,
                                    hkReal *activeBlendWeights, int numActiveSyncInfos,
                                    hkbGeneratorSyncInfo **newSyncInfos, hkReal *newBlendWeights,
                                    int numNewSyncInfos, hkbGeneratorSyncInfo *parentSyncInfo);

  static int computeCommonSyncPoints(hkbGeneratorSyncInfo **, int, int *const);
};

// The static sync helper takes the parent first, with no object argument.
// @f4-second-body 0x1419bb570
hkbGeneratorSyncInfo *FUN_1419bb570(hkbGeneratorSyncInfo *parentSyncInfo, int numActiveSyncInfos,
                                    hkLocalArray<float> &allBlendWeights,
                                    hkLocalArray<hkbGeneratorSyncInfo *> &allSyncInfos,
                                    hkLocalBuffer<float> &durationsToNextSyncPoint,
                                    hkLocalArray<int> &commonSyncPointIds, float &outSumOfWeights) {
  outSumOfWeights = 0;
  for (int i = 0; i < allSyncInfos.getSize(); ++i)
    outSumOfWeights += allBlendWeights[i];
  if (outSumOfWeights <= 0) {
    parentSyncInfo->m_numSyncPoints = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_playbackSpeed = 1;
    parentSyncInfo->m_nativePlaybackSpeed = 1;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    return 0;
  }
  commonSyncPointIds.setSizeUnchecked(hkbSyncUtils::computeCommonSyncPoints(
      allSyncInfos.begin(), allSyncInfos.getSize(), commonSyncPointIds.begin()));
  hkbGeneratorSyncInfo *master;
  if (!numActiveSyncInfos && parentSyncInfo->m_activeInterval.m_fraction != -1)
    master = parentSyncInfo;
  else {
    master = 0;
    hkbGeneratorSyncInfo *active = 0;
    float maxWeight = -1;

    for (int i = 0; i < allSyncInfos.getSize(); ++i) {
      if (allBlendWeights[i] > maxWeight) {
        master = allSyncInfos[i];
        maxWeight = allBlendWeights[i];
        if (master->m_activeInterval.m_fraction != -1)
          active = master;
      }
    }
    master = active ? active : master;
  }
  if (!master->computeActiveIntervalFromCommonPoints(commonSyncPointIds.begin(),
                                                     commonSyncPointIds.getSize())) {
    master->m_duration = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    parentSyncInfo->m_playbackSpeed = 1;
    return 0;
  }
  for (int i = allSyncInfos.getSize() - 1; i >= 0; --i) {
    if (allSyncInfos[i] && allSyncInfos[i] != master) {
      bool recompute = i > numActiveSyncInfos - 1;
      if (!allSyncInfos[i]->computeActiveIntervalFromOther(*master, recompute)) {
        if (!recompute)
          --numActiveSyncInfos;
        allSyncInfos[i]->m_duration = 0;
        outSumOfWeights -= allBlendWeights[i];
        allSyncInfos.removeAtAndCopy(i);
        allBlendWeights.removeAtAndCopy(i);
      }
    }
  }
  for (int i = 0; i < allSyncInfos.getSize(); ++i)
    if (allSyncInfos[i])
      durationsToNextSyncPoint[i] =
          allSyncInfos[i]->m_activeInterval.m_syncPoints[1].m_time - allSyncInfos[i]->m_localTime;
  return master;
}

// The static playback helper takes the sync array first, with no object argument.
// @f4-second-body 0x1419bb850
void FUN_1419bb850(hkLocalArray<hkbGeneratorSyncInfo *> &allSyncInfos,
                   hkbGeneratorSyncInfo *masterSyncInfo, hkbGeneratorSyncInfo *parentSyncInfo,
                   hkLocalBuffer<float> &durationsToNextSyncPoint,
                   float desiredDurationToNextSyncPoint,
                   const hkLocalArray<int> &commonSyncPointIds) {
  if (desiredDurationToNextSyncPoint > 0.0001f &&
      masterSyncInfo->m_activeInterval.m_syncPoints[1].m_id != -2) {
    for (int i = 0; i < allSyncInfos.getSize(); ++i) {
      if (allSyncInfos[i]) {
        allSyncInfos[i]->m_playbackSpeed =
            durationsToNextSyncPoint[i] / desiredDurationToNextSyncPoint;
        if (durationsToNextSyncPoint[i] == 0.0f || desiredDurationToNextSyncPoint <= 0.000001f)
          allSyncInfos[i]->m_playbackSpeed = 1.0f;
      }
    }
  }
  if (masterSyncInfo && masterSyncInfo->m_playbackSpeed != 0.0f) {
    parentSyncInfo->m_numSyncPoints = 0;
    parentSyncInfo->m_nativePlaybackSpeed = masterSyncInfo->m_nativePlaybackSpeed;
    for (int i = 0; i < masterSyncInfo->m_numSyncPoints; ++i) {
      const hkbGeneratorSyncInfo::SyncPoint &point = masterSyncInfo->m_syncPoints[i];
      if (commonSyncPointIds.indexOf(point.m_id) != -1) {
        parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_id = point.m_id;
        parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_time =
            point.m_time / masterSyncInfo->m_playbackSpeed;
        ++parentSyncInfo->m_numSyncPoints;
      }
    }
    parentSyncInfo->m_duration = masterSyncInfo->m_duration / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_localTime = masterSyncInfo->m_localTime / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_activeInterval.m_fraction = -1.0f;
    parentSyncInfo->m_activeInterval = masterSyncInfo->m_activeInterval;
    parentSyncInfo->m_activeInterval.m_syncPoints[0].m_time =
        masterSyncInfo->m_activeInterval.m_syncPoints[0].m_time / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_activeInterval.m_syncPoints[1].m_time =
        masterSyncInfo->m_activeInterval.m_syncPoints[1].m_time / masterSyncInfo->m_playbackSpeed;
  }
  parentSyncInfo->m_playbackSpeed = 1.0f;
}

// src: PC_PDB_2019 0x1419ba9e0
void hkbSyncUtils::computePlaybackSpeeds(hkbGeneratorSyncInfo **activeSyncInfos,
                                         hkReal *activeBlendWeights, int numActiveSyncInfos,
                                         hkbGeneratorSyncInfo **newSyncInfos, hkReal *newBlendWeights,
                                         int numNewSyncInfos, hkbGeneratorSyncInfo *parentSyncInfo) {
  const int numAll = numActiveSyncInfos + numNewSyncInfos;
  hkLocalArray<hkbGeneratorSyncInfo *> allSyncInfos(numAll);
  FUN_1419bbe70(&allSyncInfos, hkContainerHeapAllocator().get(&allSyncInfos),
                activeSyncInfos, numActiveSyncInfos);
  FUN_1419bbe70(&allSyncInfos, hkContainerHeapAllocator().get(&allSyncInfos),
                newSyncInfos, numNewSyncInfos);

  hkLocalArray<hkReal> allBlendWeights(numAll);
  allBlendWeights.append(activeBlendWeights, numActiveSyncInfos);
  allBlendWeights.append(newBlendWeights, numNewSyncInfos);

  hkLocalArray<int> commonSyncPointIds(16);
  hkLocalBuffer<hkReal> durationsToNextSyncPoint(allSyncInfos.getSize());

  hkReal sumOfWeights;
  hkbGeneratorSyncInfo *masterSyncInfo =
      FUN_1419bb570(parentSyncInfo, numActiveSyncInfos, allBlendWeights, allSyncInfos,
                    durationsToNextSyncPoint, commonSyncPointIds, sumOfWeights);
  if (masterSyncInfo && sumOfWeights > 0.0f) {
    hkReal desiredDurationToNextSyncPoint = 0.0f;
    for (int i = 0; i < allSyncInfos.getSize(); ++i)
      desiredDurationToNextSyncPoint += allBlendWeights[i] * durationsToNextSyncPoint[i];
    desiredDurationToNextSyncPoint /= sumOfWeights;
    FUN_1419bb850(allSyncInfos, masterSyncInfo, parentSyncInfo, durationsToNextSyncPoint,
                  desiredDurationToNextSyncPoint, commonSyncPointIds);
  }
}
}   // namespace f4m_1419ba9e0
