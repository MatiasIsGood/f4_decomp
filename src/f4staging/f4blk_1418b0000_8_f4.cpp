// src/f4staging/f4blk_1418b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b8480
namespace f4m_1418b8480 {
class hkClass;
extern const hkClass DAT_145b06ab0;
extern const hkClass DAT_145b073f0;
extern const char *FUN_1414ff3b0(const hkClass *self) throw();

class hkRootLevelContainer {
public:
  void *findObjectByType(const char *typeName, const void *prevObject = 0) const;
};

class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};

class hkbAssetLoader : public hkReferencedObject {
public:
  virtual void *loadAsset(const char *rootPath, const char *filename, const hkClass &refClass) = 0;
};

class hkbCharacterStringData : public hkReferencedObject {
public:
  char m_pad[0x60 - sizeof(hkReferencedObject)];
  hkArray<hkStringPtr> m_retargetingSkeletonMapperNames;
};

class hkbCharacterData : public hkReferencedObject {
public:
  char m_pad[0xb0 - sizeof(hkReferencedObject)];
  hkbCharacterStringData *m_stringData;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
  hkArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
  const hkaSkeleton *m_animationSkeleton;
  char m_pad1[0x40 - 0x28];
  hkbCharacterData *m_data;
};

class hkbBehaviorLoadingUtils {
public:
  static void loadRetargetingSkeletonMappers(hkbCharacterSetup *setup, hkbAssetLoader &assetLoader,
                                             const char *characterPath, hkArray<hkStringPtr> &loadedFiles);
};

// src: PC_PDB_2019 0x1418b8480
void hkbBehaviorLoadingUtils::loadRetargetingSkeletonMappers(hkbCharacterSetup *setup, hkbAssetLoader &assetLoader,
                                                             const char *characterPath,
                                                             hkArray<hkStringPtr> &loadedFiles) {
  if (setup) {
    const hkaSkeleton *skeleton = setup->m_animationSkeleton;
    if (skeleton && setup->m_data) {
      hkbCharacterStringData *stringData = setup->m_data->m_stringData;
      if (stringData) {
        const int numNames = stringData->m_retargetingSkeletonMapperNames.getSize();
        for (int i = 0; i < numNames; i++) {
          hkRootLevelContainer *container = static_cast<hkRootLevelContainer *>(assetLoader.loadAsset(
              characterPath, stringData->m_retargetingSkeletonMapperNames[i].cString(), DAT_145b06ab0));
          if (container) {
            loadedFiles.pushBack(stringData->m_retargetingSkeletonMapperNames[i]);
            const hkaSkeletonMapper *mapper = static_cast<const hkaSkeletonMapper *>(
                container->findObjectByType(FUN_1414ff3b0(&DAT_145b073f0), 0));
            while (mapper) {
              if (hkString::strCmp(skeleton->m_name.cString(), mapper->m_skeletonB->m_name.cString()) == 0) {
                setup->m_retargetingSkeletonMappers.pushBack(mapper);
              }
              mapper = static_cast<const hkaSkeletonMapper *>(
                  container->findObjectByType(FUN_1414ff3b0(&DAT_145b073f0), mapper));
            }
          }
        }
      }
    }
  }
}
}   // namespace f4m_1418b8480

// @f4 0x1418b8cd0
namespace f4m_1418b8cd0 {
// src: PC_PDB_2019 0x1418b8cd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkaAnimationBinding(hkFinishLoadedObjectFlag);

    hkStringPtr m_originalSkeletonName;   // 10
    uint8_t m_animation[0x8];   // 18 hkRefPtr<hkaAnimation>
    uint8_t m_transformTrackToBoneIndices[0x10];   // 20 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_floatTrackToFloatSlotIndices[0x10];   // 30 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_partitionIndices[0x10];   // 40 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_blendHint[0x8];   // 50 hkEnum<enum hkaAnimationBinding::BlendHint,signed char>
};

hkaAnimationBinding::hkaAnimationBinding(hkFinishLoadedObjectFlag flag)
    : m_originalSkeletonName(flag)
{
}
}   // namespace f4m_1418b8cd0
