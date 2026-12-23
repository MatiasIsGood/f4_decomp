// src/f4staging/f4blk_141990000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419927b0
namespace f4m_1419927b0 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }
class PathBuf;
extern void FUN_14175b850(PathBuf *self, const char *s);
extern void FUN_14175ca10(PathBuf *self);
class PathBuf {
public:
    PathBuf(const char *s) { FUN_14175b850(this, s); }
    ~PathBuf() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
    }
    void pathNormalize() { FUN_14175ca10(this); }
    const char *cString() const { return m_data; }
    char *m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_inplace[128];
};

class hkbProjectAssetManager {
public:
    static void getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath);
    static bool isPathAbsolute(const char* filePath);
};

// src: PC_PDB_2019 0x1419927b0
void hkbProjectAssetManager::getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath)
{
    if (!rootPath)
    {
        fullPath = fileName;
    }
    else if (!fileName)
    {
        fullPath = rootPath;
    }
    else if (isPathAbsolute(fileName))
    {
        fullPath = fileName;
    }
    else
    {
        PathBuf file(fileName);
        fullPath = rootPath;
        fullPath.pathNormalize();
        file.pathNormalize();
        if (fullPath.getLength() == 0)
        {
            fullPath = ".";
        }
        char last = fullPath.cString()[fullPath.getLength() - 1];
        if (last != 0x2f && last != 0x5c)
        {
            fullPath += "\\";
        }
        fullPath += file.cString();
    }
    fullPath.pathNormalize();
}
}   // namespace f4m_1419927b0

// @f4 0x1419928c0
namespace f4m_1419928c0 {
extern const char DAT_142dc4324[];
extern const char DAT_142db9500[];
extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }
class PathBuf;
extern void FUN_14175b850(PathBuf *self, const char *s);
extern unsigned int FUN_14175be70(const PathBuf *self, const char *s);
class PathBuf {
public:
  PathBuf(const char *s) { FUN_14175b850(this, s); }
  ~PathBuf() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  unsigned int startsWith(const char *s) const { return FUN_14175be70(this, s); }
  int getLength() const { return m_size - 1; }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};
// src: PC_PDB_2019 0x1419928c0
bool FUN_1419928c0(const char *path) {
  PathBuf buf(path);
  bool result;
  if (buf.getLength() == 0) {
    result = false;
  } else {
    result = buf.cString()[1] == 0x3a;
    bool rooted = buf.startsWith(DAT_142dc4324) || buf.startsWith(DAT_142db9500);
    if (result || rooted) result = true;
  }
  return result;
}
}   // namespace f4m_1419928c0

// @f4 0x141992b60
namespace f4m_141992b60 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }
class PathBuf;
extern void FUN_14175b850(PathBuf *self, const char *s) throw();
extern void FUN_14175c850(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { FUN_14175b850(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { FUN_14175c850(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

template <class T>
struct hkLocalArray : hkArray<T> {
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

class hkbCharacterStringData;
class hkbAssetLoader;
class hkaSkeleton;
class hkbProjectData;
class hkbCharacter;
class hkbSymbolIdMap;
template <typename V, typename A> class hkStringMap {};

class hkbBehaviorGraph {
public:
  void clearAllJobs();
};

class hkbAnimationBindingSet {
public:
  char m_pad[0x10];
  hkArray<void *> m_bindings;
};

struct hkbProjectStringData {
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

class hkbProjectData {
public:
  char m_pad[0x20];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

class hkbCharacterSetup {
public:
  char m_pad[0x20];
  hkaSkeleton *m_skeleton;
  char m_pad2[0x38 - 0x28];
  hkbAnimationBindingSet *m_animationBindingSet;
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbBehaviorLinkingUtils {
public:
  static void initAnimationBindingSet(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs) throw();
  static void reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                              const hkArrayBase<hkBool> &bindingIndicesUpdated) throw();
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool loadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                               hkbAssetLoader &assetLoader, const hkaSkeleton &skeleton, const char *animationPath,
                               const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                               const hkArrayBase<const char *> *assetsToLoad,
                               hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                               hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
  static hkBool unloadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                                 hkbAssetLoader &assetLoader, const char *animationPath,
                                 const hkArrayBase<const char *> *assetsToUnload,
                                 hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                                 hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
};

class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    void *m_characterSetup;
    void *m_ragdollInterface;
    hkStringPtr m_projectName;
  };

  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };

  void loadOrUnloadAnimationsInternal(hkBool loadAssets, const hkbProjectData *projectData,
                                      const hkbCharacterSetup *characterSetup,
                                      hkbAnimationBindingSet *animationBindingSet,
                                      const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
                                      const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                      const hkArrayBase<hkbCharacter *> *charactersToReactivate);

private:
  AnimationBindingSetInfo *getAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet) throw();

  char m_pad[0x10];
  char m_projectDatas[0x18];
  char m_behaviorGraphs[0x18];
  char m_characterInfos[0x18];
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  void *m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141992b60
void hkbProjectAssetManager::loadOrUnloadAnimationsInternal(
    hkBool loadAssets, const hkbProjectData *projectData, const hkbCharacterSetup *characterSetup,
    hkbAnimationBindingSet *animationBindingSet, const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
    const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (!projectData || !characterSetup || !animationBindingSet) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "Invalid function input.";
    if (hkError::messageError(0x66107571, text, "Utils\\hkbProjectAssetManager.cpp", 0x369))
      __debugbreak();
    return;
  }
  AnimationBindingSetInfo *info = getAnimationBindingSetInfo(animationBindingSet);
  if (!info || (info->m_characters.getSize() == 0 && !m_managementMode))
    return;
  const hkbProjectStringData *projectStringData = projectData->m_stringData;
  PathBuf path(projectStringData->m_rootPath.cString());
  path.append(projectStringData->m_animationPath.cString());
  const hkbCharacterStringData *stringData = characterSetup->m_data->m_stringData;
  hkLocalArray<hkBool> bindingIndicesUpdated(animationBindingSet->m_bindings.getSize());
  hkBool bindingsUpdated;
  if (loadAssets) {
    hkbBehaviorLinkingUtils::initAnimationBindingSet(stringData, animationBindingSet);
    const hkaSkeleton &skeleton = *characterSetup->m_skeleton;
    bindingsUpdated = hkbBehaviorLoadingUtils::loadAnimations(
        stringData, animationBindingSet, *m_behaviorAssetLoader, skeleton, path.cString(),
        annotationToEventIdMap, animationAssetsToLoadOrUnload, &m_animationAssetsToLoadCountMap,
        &bindingIndicesUpdated);
  } else {
    bindingsUpdated = hkbBehaviorLoadingUtils::unloadAnimations(
        stringData, animationBindingSet, *m_behaviorAssetLoader, path.cString(), animationAssetsToLoadOrUnload,
        &m_animationAssetsToLoadCountMap, &bindingIndicesUpdated);
  }
  if (bindingsUpdated) {
    hkbBehaviorLinkingUtils::reactivateClips(charactersToReactivate ? *charactersToReactivate : info->m_characters,
                                             bindingIndicesUpdated);
    for (int i = 0; i < info->m_characters.getSize(); i++) {
      hkbBehaviorGraph *behaviorGraph = info->m_characters[i]->m_behaviorGraph;
      if (behaviorGraph)
        behaviorGraph->clearAllJobs();
    }
  }
}
}   // namespace f4m_141992b60
