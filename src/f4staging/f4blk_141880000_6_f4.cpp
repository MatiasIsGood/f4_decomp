// src/f4staging/f4blk_141880000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141886730
namespace f4m_141886730 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct hkaBone { hkStringPtr m_name; hkBool m_lockTranslation; };
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaSkeletonUtils {
public:
  static hkBool getBoneChain(const hkaSkeleton&, short, short, hkArray<short>&);
};
// src: PC_PDB_2019 0x141886730
hkBool hkaSkeletonUtils::getBoneChain(const hkaSkeleton& skeleton, short startBone, short endBone, hkArray<short>& bonesOut) {
  if (startBone > endBone) {
    bonesOut.clear();
    return false;
  }
  hkLocalArray<short> chain(skeleton.m_bones.getSize());
  short current = endBone;
  while (current > -1 && current != startBone) {
    chain.pushBack(current);
    current = skeleton.m_parentIndices[current];
  }
  hkBool found = current > -1;
  if (found) {
    chain.pushBack(startBone);
    const int count = chain.getSize();
    bonesOut.setSize(count);
    for (int i = 0; i < count; ++i)
      bonesOut[i] = chain[count - 1 - i];
  }
  return found;
}
}   // namespace f4m_141886730

// @f4 0x1418869b0
namespace f4m_1418869b0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkaSkeleton {
public:
  struct Partition {
    const char *m_name;
    short m_startBoneIndex, m_numBones;
    hkBool32 isBonePresentWithinPartition(short bone) const {
      return hkMath::intInRange(bone, m_startBoneIndex,
                                m_startBoneIndex + m_numBones);
    }
  };
  char namedObject[24];
  hkArray<short> m_parentIndices;
  hkArray<void *> m_bones;
  char poseAndSlots[64];
  hkArray<Partition> m_partitions;
};
class hkaSkeletonUtils {
public:
  static hkBool getBoneChainWithinPartition(const hkaSkeleton &, short, short,
                                            hkArray<short> &);
};
// src: PC_PDB_2019 0x1418869b0
hkBool
hkaSkeletonUtils::getBoneChainWithinPartition(const hkaSkeleton &skeleton,
                                              short startBone, short endBone,
                                              hkArray<short> &bonesOut) {
  if (startBone > endBone) {
    bonesOut.clear();
    return false;
  }
  hkLocalArray<short> chain(skeleton.m_bones.getSize());
  const hkArray<hkaSkeleton::Partition> &partitions = skeleton.m_partitions;
  int partition = -1;
  for (int i = 0, n = partitions.getSize(); i < n; ++i)
    if (partitions[i].isBonePresentWithinPartition(endBone))
      partition = i;
  short bone = endBone;
  while (bone > -1 && bone != startBone) {
    if (partition != -1 &&
        !partitions[partition].isBonePresentWithinPartition(bone)) {
      bone = -1;
      break;
    }
    chain.pushBack(bone);
    bone = skeleton.m_parentIndices[bone];
  }
  hkBool found = bone > -1;
  if (found) {
    chain.pushBack(startBone);
    int n = chain.getSize();
    bonesOut.setSize(n);
    for (int i = 0; i < n; ++i)
      bonesOut[i] = chain[n - 1 - i];
  }
  return found;
}
}   // namespace f4m_1418869b0

// @f4 0x141886ce0
namespace f4m_141886ce0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkaSkeleton {
public:
  struct Partition {
    const char *m_name;
    short m_startBoneIndex, m_numBones;
    hkBool32 isBonePresentWithinPartition(short bone) const {
      return hkMath::intInRange(bone, m_startBoneIndex,
                                m_startBoneIndex + m_numBones);
    }
  };
  char namedObject[24];
  hkArray<short> m_parentIndices;
  hkArray<void *> m_bones;
  char poseAndSlots[64];
  hkArray<Partition> m_partitions;
};
class hkaSkeletonUtils {
public:
  static void getDescendants(const hkaSkeleton&, short, hkArray<short>&, bool);
};
// src: PC_PDB_2019 0x141886ce0
void hkaSkeletonUtils::getDescendants(const hkaSkeleton& skeleton, short startBone,
                                      hkArray<short>& bonesOut, bool includeStart) {
  hkLocalArray<hkUint8> included(skeleton.m_bones.getSize());
  included.setSize(skeleton.m_bones.getSize(), 0);
  if (includeStart) bonesOut.pushBack(startBone);
  included[startBone] = 1;
  for (short i = startBone + 1; i < skeleton.m_bones.getSize(); ++i) {
    short parent = skeleton.m_parentIndices[i];
    if (parent != -1 && included[parent]) {
      included[i] = 1;
      bonesOut.pushBack(i);
    }
  }
}
}   // namespace f4m_141886ce0
