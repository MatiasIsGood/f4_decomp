// src/f4staging/f4blk_1419a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a85e0
namespace f4m_1419a85e0 {
extern hkError *DAT_145b03130;
extern const char DAT_142de3ce8[];
extern int FUN_1416ddfb0(int id, const char *description, const char *file,
                         int line);
struct hkaBone {
  hkStringPtr m_name;
  hkBool m_lockTranslation;
};
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaSkeletonMapperData {
public:
  struct SimpleMapping {
    short m_boneA, m_boneB;
    hkQsTransformf m_aFromBTransform;
  };
  hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
  hkArray<short> m_partitionMap;
  struct PartitionMappingRange;
  hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges,
      m_chainMappingPartitionRanges;
  hkArray<SimpleMapping> m_simpleMappings;
};
class hkaSkeletonMapperUtils {
public:
  static hkResult lockTranslationsAutomatically(const hkaSkeletonMapperData &);
};
// src: PC_PDB_2019 0x1419a85e0
hkResult hkaSkeletonMapperUtils::lockTranslationsAutomatically(
    const hkaSkeletonMapperData &mapperData) {
  hkaSkeleton &a = *const_cast<hkaSkeleton *>(mapperData.m_skeletonA.val());
  hkaSkeleton &b = *const_cast<hkaSkeleton *>(mapperData.m_skeletonB.val());
  hkArray<hkaBone> &bonesA = a.m_bones;
  int boneA = a.m_bones.getSize(), boneB = b.m_bones.getSize();
  for (int i = 0; i < mapperData.m_simpleMappings.getSize(); ++i) {
    const hkaSkeletonMapperData::SimpleMapping &map =
        mapperData.m_simpleMappings[i];
    if (map.m_boneA < boneA) {
      if (map.m_boneB < boneB) {
        boneA = map.m_boneA;
        boneB = map.m_boneB;
        break;
      } else {
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "Invalid mapping - cannot lock translation based on it";
          FUN_1416ddfb0(0xabba782a, assertBuf, DAT_142de3ce8, 1052);
        }
        return HK_FAILURE;
      }
    }
  }
  if (boneA == a.m_bones.getSize()) {
    {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Invalid mapping - cannot lock translations based on it";
      FUN_1416ddfb0(0xabba782a, assertBuf, DAT_142de3ce8, 1061);
    }
    return HK_FAILURE;
  }
  DAT_145b03130->sectionBegin(0x87e5654e, "lockTranslationsAutomatically");
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Locking translations in skeleton " << a.m_name << " from bone "
         << bonesA[boneA].m_name;
    hkError::messageReport(-1, reportBuf, DAT_142de3ce8, 1069);
  }
  for (int i = 0; i < a.m_bones.getSize(); ++i)
    bonesA[i].m_lockTranslation = i > boneA;
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Locking translations in skeleton " << b.m_name << " from bone "
         << b.m_bones[boneB].m_name;
    hkError::messageReport(-1, reportBuf, DAT_142de3ce8, 1078);
  }
  for (int i = 0; i < b.m_bones.getSize(); ++i)
    b.m_bones[i].m_lockTranslation = i > boneB;
  DAT_145b03130->sectionEnd();
  return HK_SUCCESS;
}
}   // namespace f4m_1419a85e0
