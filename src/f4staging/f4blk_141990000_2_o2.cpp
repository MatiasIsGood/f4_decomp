// src/f4staging/f4blk_141990000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141992160
namespace f4m_141992160 {
// Havok's one-byte boolean.
class hkBool {
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

template <class T>
class hkRefPtr {
public:
    operator T*() const { return m_pntr; }

    T* m_pntr;
};

template <class T>
class hkArrayBase;

struct hkContainerHeapAllocator;

template <class V, class A>
class hkStringMap;

class hkbProjectData;
class hkbCharacterSetup;
class hkbAnimationBindingSet;
class hkbProjectAssetManager;

class hkbCharacter {
public:
    hkbAnimationBindingSet* accessAnimationBindingSet();

    uint8_t pad00[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;               // 78
    hkRefPtr<void> m_behaviorGraph;                     // 80
    hkRefPtr<hkbProjectData> m_projectData;            // 88
};

class hkbProjectAssetManager {
public:
    void loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationAssetsToLoad,
                        const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                        const hkArrayBase<hkbCharacter*>* charactersToReactivate);

private:
    void loadOrUnloadAnimationsInternal(hkBool load, const hkbProjectData* projectData, const hkbCharacterSetup* setup,
                                        hkbAnimationBindingSet* bindingSet, const hkArrayBase<const char*>* animationAssetsToLoad,
                                        const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                        const hkArrayBase<hkbCharacter*>* charactersToReactivate);
};

// Loads the given animations for a character.  src: PC_PDB_2019 0x141992160
void hkbProjectAssetManager::loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationAssetsToLoad,
                                            const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                            const hkArrayBase<hkbCharacter*>* charactersToReactivate)
{
    loadOrUnloadAnimationsInternal(true, character.m_projectData, character.m_setup, character.accessAnimationBindingSet(),
                                   animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
}
}   // namespace f4m_141992160

// @f4 0x1419921e0
namespace f4m_1419921e0 {
class hkbProjectData;
class hkbCharacter;
class hkbAnimationBindingSet;
class hkbRagdollInterface;
class hkbCharacterSetup {
public:
  char m_pad[0x38];
  hkbAnimationBindingSet *m_animationBindingSet;
};

struct StringMap {
  char m_pad[0x18];
};

extern "C" unsigned __int64 FUN_1417c8e30(const StringMap *self, unsigned __int64 key, unsigned __int64 def);
extern "C" void FUN_141992b60(void *self, hkBool loadAssets, const hkbProjectData *projectData,
                              const hkbCharacterSetup *characterSetup,
                              hkbAnimationBindingSet *animationBindingSet,
                              const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
                              const void *annotationToEventIdMap,
                              const hkArrayBase<hkbCharacter *> *charactersToReactivate);

class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    hkbRagdollInterface *m_ragdollInterface;
    hkUlong m_projectName;
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };

  void unloadAnimations(const char *characterName,
                        const hkArrayBase<const char *> *animationAssetsToUnload,
                        const hkArrayBase<hkbCharacter *> *charactersToReactivate);

  char m_pad[0x10];
  StringMap m_projectDatas;
  StringMap m_behaviorGraphs;
  StringMap m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x1419921e0
void hkbProjectAssetManager::unloadAnimations(
    const char *characterName, const hkArrayBase<const char *> *animationAssetsToUnload,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (characterName) {
    CharacterInfo *info =
        (CharacterInfo *)FUN_1417c8e30(&m_characterInfos, (unsigned __int64)characterName, 0);
    hkUlong projectName = info->m_projectName;
    hkbCharacterSetup *setup = info->m_characterSetup;
    hkbAnimationBindingSet *bindingSet = setup->m_animationBindingSet;
    hkbProjectData *projectData =
        (hkbProjectData *)FUN_1417c8e30(&m_projectDatas, projectName & ~(hkUlong)1, 0);
    FUN_141992b60(this, hkBool(false), projectData, setup, bindingSet,
                  animationAssetsToUnload, 0, charactersToReactivate);
  } else {
    for (hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *>::Iterator it =
             m_animationBindingSetInfos.getIterator();
         m_animationBindingSetInfos.isValid(it); it = m_animationBindingSetInfos.getNext(it)) {
      hkbAnimationBindingSet *bindingSet =
          const_cast<hkbAnimationBindingSet *>(m_animationBindingSetInfos.getKey(it));
      CharacterInfo *info = m_animationBindingSetInfos.getValue(it)->m_characterInfo;
      hkUlong projectName = info->m_projectName;
      hkbCharacterSetup *setup = info->m_characterSetup;
      hkbProjectData *projectData =
          (hkbProjectData *)FUN_1417c8e30(&m_projectDatas, projectName & ~(hkUlong)1, 0);
      FUN_141992b60(this, hkBool(false), projectData, setup, bindingSet,
                    animationAssetsToUnload, 0, charactersToReactivate);
    }
  }
}
}   // namespace f4m_1419921e0

// @f4 0x141992360
namespace f4m_141992360 {
extern uint64_t FUN_14187ee50(uint64_t);
extern void FUN_141992b60(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141992360(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument2 + 0x78);
  value2 = *(uint64_t *)(argument2 + 0x88);
  value3 = FUN_14187ee50((uint64_t)(argument2));
  FUN_141992b60((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(value2), (uint64_t)(value1), (uint64_t)(value3), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141992360

// @f4 0x1419923e0
namespace f4m_1419923e0 {
class Dummy;
struct hkStringMapOperations {};
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbCharacterSetup;
class hkbBehaviorGraph;

template <class Ops, class A> class hkCachedHashMap {
public:
  Dummy *getIterator() const;
  hkBool isValid(Dummy *it) const;
  hkUlong getValue(Dummy *it) const;
  Dummy *getNext(Dummy *it) const;
  bool valid(Dummy *it) const {
    hkBool result = isValid(it);
    return result;
  }
  hkUlong m_mapState[3];
};

class hkbScriptAssetLoader : public hkReferencedObject {
public:
  virtual void loadScripts();
  virtual void clear();
};
class hkbCharacter;
class hkbProjectAssetManager : public hkReferencedObject {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    void *m_ragdollInterface;
    hkStringPtr m_projectName;
    ~CharacterInfo();
    void operator delete(void *p, hk_size_t n) {
      hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
    }
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
    void operator delete(void *p, hk_size_t n) {
      hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
    }
  };
  struct ProjectDependencies {
    hkArray<hkStringPtr> m_dependentFiles;
    void operator delete(void *p, hk_size_t n) {
      hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
    }
  };
  void unloadAnimations(const char *, const hkArrayBase<const char *> *,
                        const hkArrayBase<hkbCharacter *> *);
  void clearAssets();
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
  Map m_projectDatas, m_behaviorGraphs, m_characterInfos;
  hkPointerMap<const void *, AnimationBindingSetInfo *>
      m_animationBindingSetInfos;
  void *m_behaviorAssetLoader, *m_physicsInterface;
  hkPointerMap<void *, int> m_animationAssetsToLoadCountMap;
  char m_managementMode;
  Map m_projectDependencies;
  hkbScriptAssetLoader *m_scriptLoader;
};
// src: PC_PDB_2019 0x1419923e0
void hkbProjectAssetManager::clearAssets() {
  if (!m_managementMode)
    unloadAnimations(0, 0, 0);
  for (Dummy *it = m_characterInfos.getIterator(); m_characterInfos.valid(it);
       it = m_characterInfos.getNext(it))
    delete reinterpret_cast<CharacterInfo *>(m_characterInfos.getValue(it));
  for (auto it = m_animationBindingSetInfos.getIterator();
       m_animationBindingSetInfos.isValid(it);
       it = m_animationBindingSetInfos.getNext(it))
    delete m_animationBindingSetInfos.getValue(it);
  for (Dummy *it = m_behaviorGraphs.getIterator(); m_behaviorGraphs.valid(it);
       it = m_behaviorGraphs.getNext(it))
    reinterpret_cast<hkReferencedObject *>(m_behaviorGraphs.getValue(it))
        ->removeReference();
  for (Dummy *it = m_projectDatas.getIterator(); m_projectDatas.valid(it);
       it = m_projectDatas.getNext(it))
    reinterpret_cast<hkReferencedObject *>(m_projectDatas.getValue(it))
        ->removeReference();
  for (Dummy *it = m_projectDependencies.getIterator();
       m_projectDependencies.valid(it); it = m_projectDependencies.getNext(it))
    delete reinterpret_cast<ProjectDependencies *>(
        m_projectDependencies.getValue(it));
  m_scriptLoader->clear();
}
}   // namespace f4m_1419923e0

// @f4 0x141992970
namespace f4m_141992970 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbPhysicsInterface : public hkReferencedObject
{
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x141992970
void hkbProjectAssetManager::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
}
}   // namespace f4m_141992970

// @f4 0x141992a00
namespace f4m_141992a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void FUN_1414b0120(void*, int);

void* FUN_141992a00(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_1414b0120(&apArg1->m10, 0);
    return apArg1;
}
}   // namespace f4m_141992a00

// @f4 0x141992a30
namespace f4m_141992a30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkbProjectAssetManager;
struct Object2_141992a30;
struct Object3_141992a30;

struct hkbProjectAssetManager
{
    void init(void* assetLoader, void* physicsInterface, unsigned char assetManagementMode);
    uint8_t pad0[0x68];
    void* m68; // +0x68
    uint8_t pad70[0x18];
    unsigned char m88; // +0x88
    uint8_t pad89[0x1f];
    void* ma8; // +0xa8
};

struct Object2_141992a30
{
    uint8_t pad0[0x58];
    Object3_141992a30* m58; // +0x58
};

struct Object3_141992a30
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int DAT_145b02960;
void* FUN_141992970(void*, void*);
void* FUN_141a5dab0(void*);
extern "C" __declspec(dllimport) Object2_141992a30* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141992a30
void hkbProjectAssetManager::init(void* assetLoader, void* physicsInterface, unsigned char assetManagementMode)
{
    this->m88 = assetManagementMode;
    if (assetLoader != 0)
    {
        HkAddReference(assetLoader);
    }
    if (this->m68 != 0)
    {
        HkRemoveReference(this->m68);
    }
    this->m68 = assetLoader;
    FUN_141992970(this, physicsInterface);
    Object2_141992a30* result2 = (Object2_141992a30*)TlsGetValue(DAT_145b02960);
    void* result3 = result2->m58->vf1(0x30);
    void* value6;
    if (result3 != 0)
    {
        void* result4 = FUN_141a5dab0(result3);
        value6 = result4;
    }
    else
    {
        value6 = 0;
    }
    if (this->ma8 != 0 && (void*)this->ma8 != (void*)value6)
    {
        HkRemoveReference(this->ma8);
    }
    this->ma8 = value6;
}
}   // namespace f4m_141992a30

// @f4 0x141992ee0
#pragma push_macro("s_alloc")
namespace f4m_141992ee0 {
#define s_alloc DAT_14382a4d0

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

class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbCharacterStringData;
class hkbCharacter;

extern "C" unsigned __int64 FUN_1417c8e30(const void *self, unsigned __int64 key, unsigned __int64 def);

struct hkbProjectStringData {
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

struct hkbProjectData {
  char m_pad[0x20];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

struct hkbCharacterSetup {
  char m_pad[0x38];
  hkbAnimationBindingSet *m_animationBindingSet;
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
  char m_pad2[0x90 - 0x80];
  hkbAnimationBindingSet *m_animationBindingSet;
};

class hkbBehaviorLoadingUtils {
public:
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
    __forceinline void operator delete(void *p, hk_size_t) {
      hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(AnimationBindingSetInfo));
    }
  };

  void unloadCharacterInstanceInternal(hkbCharacter *characterInstance);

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

// src: PC_PDB_2019 0x141992ee0
void hkbProjectAssetManager::unloadCharacterInstanceInternal(hkbCharacter *characterInstance)
{
  hkbAnimationBindingSet *abs = characterInstance->m_animationBindingSet;
  if (!abs) {
    hkbCharacterSetup *s = characterInstance->m_setup;
    abs = s ? s->m_animationBindingSet : 0;
  }
  AnimationBindingSetInfo *info = getAnimationBindingSetInfo(abs);
  if (info && info->m_characters.getSize()) {
    const int n = info->m_characters.getSize();
    int i = 0;
    if (n > 0) {
      hkbCharacter *const *p = info->m_characters.begin();
      do {
        if (*p == characterInstance) {
          info->m_characters.removeAt(i);
          break;
        }
        i++;
        p++;
      } while (i < n);
    }
    if (info->m_characters.getSize() == 0) {
      hkbCharacterSetup *setup = characterInstance->m_setup;
      if (m_managementMode == 0) {
        hkbProjectData *projectData =
            (hkbProjectData *)FUN_1417c8e30(m_projectDatas, (hkUlong)info->m_characterInfo->m_projectName.cString(), 0);
        hkbProjectStringData *stringData = projectData->m_stringData;
        PathBuf path(stringData->m_rootPath.cString());
        path.append(stringData->m_animationPath.cString());
        hkbBehaviorLoadingUtils::unloadAnimations(setup->m_data->m_stringData, abs, *m_behaviorAssetLoader,
                                                  path.cString(), 0, &m_animationAssetsToLoadCountMap, 0);
      }
      if (abs != setup->m_animationBindingSet) {
        m_animationBindingSetInfos.remove(abs);
        info->m_characters.clearAndDeallocate();
        AnimationBindingSetInfo::operator delete(info, sizeof(AnimationBindingSetInfo));
      }
    }
  }
}
}   // namespace f4m_141992ee0
#pragma pop_macro("s_alloc")
