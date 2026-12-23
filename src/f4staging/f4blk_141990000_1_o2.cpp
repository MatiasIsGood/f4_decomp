// src/f4staging/f4blk_141990000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141991450
namespace f4m_141991450 {
extern uint64_t FUN_1417c8e30(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1418795d0(uint64_t);
extern void FUN_1418b27c0(uint64_t, uint64_t);

void FUN_141991450(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint64_t value1;
  uint64_t *value2;
  int64_t value3;

  value2 = (uint64_t *)FUN_1417c8e30((uint64_t)(argument1 + 0x40), (uint64_t)(argument2), (uint64_t)(0));
  value1 = *value2;
  value3 = FUN_1418795d0((uint64_t)(value1));
  if (value3 == 0) {
    FUN_1418b27c0((uint64_t)(value1), (uint64_t)(argument3 + 0xb8));
  }
  return;
}
}   // namespace f4m_141991450

// @f4 0x1419914a0
namespace f4m_1419914a0 {
struct Object_1419914a0 {
    uint8_t unk00[0x1ab];
    uint8_t flag1ab;
};

struct Source_1419914a0 {
    uint8_t unk00[0x40];
    uint8_t field40[0x28];
    uint8_t field68[0x28];
    uint8_t field90[0x28];
    uint8_t fieldb8[8];
};

void* FUN_141991d60(void* a, void* b);
void FUN_141993210(void* obj, void* other);
void FUN_1418b1f80(Object_1419914a0* obj, void* rdx, void* r8, void* r9, void* stack);
void FUN_14173df30(Object_1419914a0* obj, int* out);
void FUN_14173dce0(Object_1419914a0* obj);

void FUN_1419914a0(void* a, void* b, Source_1419914a0* source)
{
    void* result = FUN_141991d60(a, b);
    Object_1419914a0* obj = (Object_1419914a0*)result;
    FUN_141993210(a, result);

    if (obj->flag1ab == 0)
    {
        FUN_1418b1f80(obj, &source->field90, &source->field68, &source->field40, &source->fieldb8);
        int local = 0;
        FUN_14173df30(obj, &local);
    }

    FUN_14173dce0(obj);
}
}   // namespace f4m_1419914a0

// @f4 0x141991530
namespace f4m_141991530 {
class Dummy;
struct hkStringMapOperations {};
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbCharacterSetup;
class hkbBehaviorGraph;

template <class Ops, class A> class hkCachedHashMap {
public:
  Dummy *getIterator() const throw();
  hkBool isValid(Dummy *it) const;
  hkUlong getValue(Dummy *it) const throw();
  Dummy *getNext(Dummy *it) const throw();
  __forceinline bool valid(Dummy *it) const throw() { hkBool b = isValid(it); return b; }
  hkUlong m_pad[3];
};

class hkbCharacterSetup {
public:
  const hkbSymbolIdMap *getCharacterPropertyIdMap() const throw();
};

class hkbBehaviorGraph {
public:
  void computeUniqueNodeIds(int &nextIdInOut) throw();
  void initializeGlobalTransitionData() throw();
  char m_pad[0x1ab];
  hkBool m_isLinked;
};

class hkbBehaviorLinkingUtils {
public:
  static void linkCharacterProperties(hkbCharacterSetup &characterSetup, hkbSymbolLinker &characterPropertyLinker) throw();
  static void linkBehavior(hkbBehaviorGraph &rootBehavior, hkbSymbolLinker *attributeLinker,
                           hkbSymbolLinker *variableLinker, hkbSymbolLinker *eventLinker,
                           hkbSymbolLinker *characterPropertyLinker) throw();
};

class hkbProjectAssetManager {
public:
  void linkAll(hkbSymbolLinker *eventLinker, hkbSymbolLinker *variableLinker, hkbSymbolLinker *attributeLinker,
               hkbSymbolLinker *characterPropertyLinker);
private:
  void unlinkBehavior(hkbBehaviorGraph *rootBehaviorTemplate) throw();
  char m_pad[0x10];
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_projectDatas;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_behaviorGraphs;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_characterInfos;
};

struct CharacterInfo {
  hkbCharacterSetup *m_characterSetup;
};

// src: PC_PDB_2019 0x141991530
void hkbProjectAssetManager::linkAll(hkbSymbolLinker *eventLinker, hkbSymbolLinker *variableLinker,
                                     hkbSymbolLinker *attributeLinker, hkbSymbolLinker *characterPropertyLinker)
{
  if (characterPropertyLinker) {
    for (Dummy *it = m_characterInfos.getIterator(); m_characterInfos.valid(it);
         it = m_characterInfos.getNext(it)) {
      hkbCharacterSetup *setup = ((CharacterInfo *)m_characterInfos.getValue(it))->m_characterSetup;
      if (!setup->getCharacterPropertyIdMap()) {
        hkbBehaviorLinkingUtils::linkCharacterProperties(*setup, *characterPropertyLinker);
      }
    }
  }

  int nextId = 0;
  for (Dummy *it = m_behaviorGraphs.getIterator(); m_behaviorGraphs.valid(it); it = m_behaviorGraphs.getNext(it)) {
    unlinkBehavior((hkbBehaviorGraph *)m_behaviorGraphs.getValue(it));
  }

  for (Dummy *it = m_behaviorGraphs.getIterator(); m_behaviorGraphs.valid(it); it = m_behaviorGraphs.getNext(it)) {
    hkbBehaviorGraph *graph = (hkbBehaviorGraph *)m_behaviorGraphs.getValue(it);
    if (!graph->m_isLinked) {
      hkbBehaviorLinkingUtils::linkBehavior(*graph, attributeLinker, variableLinker, eventLinker,
                                            characterPropertyLinker);
      graph->computeUniqueNodeIds(nextId);
    }
    graph->initializeGlobalTransitionData();
  }
}
}   // namespace f4m_141991530

// @f4 0x141991730
namespace f4m_141991730 {
extern void FUN_141991530(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141991730(uint64_t argument1,int64_t argument2)
{
  FUN_141991530((uint64_t)(argument1), (uint64_t)(argument2 + 0x40), (uint64_t)(argument2 + 0x68), (uint64_t)(argument2 + 0x90), (uint64_t)(argument2 + 0xb8));
  return;
}
}   // namespace f4m_141991730

// @f4 0x141991c20
namespace f4m_141991c20 {
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbProjectData;
class hkbRagdollInterface;
class hkbWorld;

template <class T, class ALLOCATOR>
class hkStringMap;

struct hkStringMapOperations
{
};

template <class OPERATIONS, class ALLOCATOR>
class hkCachedHashMap
{
public:
    struct Elem
    {
        unsigned __int64 m_hash;
        unsigned __int64 m_key;
        unsigned __int64 m_value;
    };

    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPERATIONS m_ops;
};

template <class T, class ALLOCATOR>
class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, ALLOCATOR> m_map;
};

template <class T, class ALLOCATOR>
class hkStorageStringMap : public hkStringMap<T, ALLOCATOR>
{
};

// src: PDB 1.10.155
class hkbCharacterSetup : public hkReferencedObject
{
public:
    unsigned char m_skeletonMappers[0x30];   // 0x10: skeleton mappers, skeletons and the binding set
    hkRefPtr<hkbCharacterData> m_data;       // 0x40
};

// src: PDB 1.10.155
class hkbCharacterStringData : public hkReferencedObject
{
public:
    unsigned char m_stringArrays[0x90];   // 0x10: skin, bundle, property, lod and mirrored-name arrays
    hkStringPtr m_name;                   // 0xa0
    hkStringPtr m_rigName;                // 0xa8
    hkStringPtr m_ragdollName;            // 0xb0
    hkStringPtr m_behaviorFilename;       // 0xb8
};

// src: PDB 1.10.155
class hkbCharacterData : public hkReferencedObject
{
public:
    unsigned char m_controllerSetupAndVectors[0xa0];   // 0x10: controller setup, model axes, property arrays, driver infos
    hkRefPtr<hkbCharacterStringData> m_stringData;     // 0xb0
};

// src: PDB 1.10.155
class hkbProjectAssetManager : public hkReferencedObject
{
public:
    class CharacterInfo
    {
    public:
        hkRefPtr<hkbCharacterSetup> m_characterSetup;      // 0x00
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;  // 0x08
        hkStringPtr m_projectName;                         // 0x10
    };

    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_projectDatas;      // 0x10
    hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> m_behaviorGraphs;  // 0x28
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_characterInfos;     // 0x40

    // src: PC_PDB_2019 0x141991c20
    hkbCharacter* createCharacter(char const* characterName, hkbWorld* world, int characterCapabilities,
                                  hkStringMap<int, hkContainerHeapAllocator> const* annotationToEventIdMap,
                                  hkStringMap<int, hkContainerHeapAllocator> const* eventNameToEventIdMap,
                                  hkArrayBase<char const*> const* assetsToLoad,
                                  hkbAnimationBindingSet* uniqueAnimationBindingSet);

    // src: PC_PDB_2019 0x141991760
    hkbCharacter* createCharacter(char const* projectName, char const* characterName, char const* behaviorFilename,
                                  hkbWorld* world, int characterCapabilities,
                                  hkStringMap<int, hkContainerHeapAllocator> const* annotationToEventIdMap,
                                  hkStringMap<int, hkContainerHeapAllocator> const* eventNameToEventIdMap,
                                  hkArrayBase<char const*> const* assetsToLoad,
                                  hkbAnimationBindingSet* uniqueAnimationBindingSet);
};

hkbCharacter* hkbProjectAssetManager::createCharacter(char const* characterName, hkbWorld* world,
                                                      int characterCapabilities,
                                                      hkStringMap<int, hkContainerHeapAllocator> const* annotationToEventIdMap,
                                                      hkStringMap<int, hkContainerHeapAllocator> const* eventNameToEventIdMap,
                                                      hkArrayBase<char const*> const* assetsToLoad,
                                                      hkbAnimationBindingSet* uniqueAnimationBindingSet)
{
    CharacterInfo* characterInfo = (CharacterInfo*)m_characterInfos.m_map.getWithDefault((unsigned __int64)characterName, 0);
    hkbCharacterData* characterData = characterInfo->m_characterSetup->m_data;
    return characterData ? createCharacter(characterInfo->m_projectName.cString(), characterName,
                                          characterData->m_stringData->m_behaviorFilename.cString(), world,
                                          characterCapabilities, annotationToEventIdMap, eventNameToEventIdMap,
                                          assetsToLoad, uniqueAnimationBindingSet)
                         : 0;
}
}   // namespace f4m_141991c20

// @f4 0x141991d00
namespace f4m_141991d00 {
// src: PC_PDB_2019 0x141991d00
// hkbProjectAssetManager::findCharacterData(char const* characterName) const

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

// The string map's cached-hash base. The map values are hkUlongs.
template <class OPS, class ALLOC>
struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

template <class T, class ALLOC>
struct hkStorageStringMap : hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
    void* m_storage;
};

struct hkReferencedObject
{
    void* m_vtable;
    int m_refCount;
    int m_unused;
};

struct hkbCharacterData {};

struct hkbProjectData
{
    void* m_stringData;
    void* m_worldData;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    hkbCharacterData* m_characterData;
};

struct CharacterInfo
{
    hkbProjectData* m_projectData;
};

class hkbProjectAssetManager
{
public:
    hkReferencedObject m_base;
    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_projectDatas;
    hkStorageStringMap<void*, hkContainerHeapAllocator> m_behaviorGraphs;
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_characterInfos;

    const hkbCharacterData* findCharacterData(const char* characterName) const;
};

const hkbCharacterData* hkbProjectAssetManager::findCharacterData(const char* characterName) const
{
    CharacterInfo* info = reinterpret_cast<CharacterInfo*>(
        m_characterInfos.getWithDefault(reinterpret_cast<unsigned __int64>(characterName), 0));
    if (info)
    {
        return info->m_projectData->m_characterData;
    }
    return 0;
}
}   // namespace f4m_141991d00

// @f4 0x141991d30
namespace f4m_141991d30 {
// src: PC_PDB_2019 0x141991d30

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    unsigned long long getWithDefault(unsigned long long key, unsigned long long defaultValue) const;
};

class hkbCharacterSetup;

class hkbProjectAssetManager
{
public:
    const hkbCharacterSetup* findCharacterSetup(const char* characterName) const;

private:
    unsigned char m_state[0x40];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
};

const hkbCharacterSetup* hkbProjectAssetManager::findCharacterSetup(const char* characterName) const
{
    const hkbCharacterSetup* const* entry = (const hkbCharacterSetup* const*)m_map.getWithDefault(
        (unsigned long long)characterName, 0);
    return entry ? *entry : 0;
}
}   // namespace f4m_141991d30

// @f4 0x141991d60
namespace f4m_141991d60 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_1417c8e30(void*, void*, int);

void FUN_141991d60(Object* apArg1, void* apArg2)
{
    FUN_1417c8e30(&apArg1->m28, apArg2, 0);
}
}   // namespace f4m_141991d60

// @f4 0x141991d80
namespace f4m_141991d80 {
// src: PC_PDB_2019 0x141991d80 hkbProjectAssetManager::getDependentResources
struct hkAllocObj;
struct hkAllocVT { void* v0; void* v1; void* v2; void* v3; void (*bufFreeAlt)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj DAT_14382a4c8;
extern char DAT_14382a4d0;
struct hkStringBuf { char* data; int size; int capAndFlags; char buf[0x80]; };
struct hkStringPtr { const char* p; };
struct hkStrArr { hkStringPtr* data; int size; int capAndFlags; };
struct hkbProjectAssetManager;
void FUN_14175b850(hkStringBuf* b, const char* s);
void FUN_14175ca10(hkStringBuf* b);
hkStrArr* FUN_1417c8e30(void* map, const char* key, hkStrArr* def);
void FUN_1414b0180(hkStringPtr* dst, const hkStringPtr* src);
void FUN_1414d7200(void* alloc, void* arr, int elemSize);
void FUN_141991d80(char* self, const char* projectPath, hkStrArr* out)
{
  hkStringBuf path;
  FUN_14175b850(&path, projectPath);
  FUN_14175ca10(&path);
  hkStrArr* deps = FUN_1417c8e30(self + 0x90, path.data, 0);
  if (deps) {
    for (int i = 0; i < deps->size; i++) {
      hkStringPtr* src = &deps->data[i];
      if (out->size == (out->capAndFlags & 0x3fffffff)) FUN_1414d7200(&DAT_14382a4d0, out, 8);
      hkStringPtr* dst = out->data + out->size;
      if (dst) FUN_1414b0180(dst, src);
      out->size++;
    }
  }
  path.size = 0;
  if (path.capAndFlags >= 0) DAT_14382a4c8.vt->bufFreeAlt(&DAT_14382a4c8, path.data, path.capAndFlags & 0x3fffffff);
}
}   // namespace f4m_141991d80

// @f4 0x141991ea0
namespace f4m_141991ea0 {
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

class hkbAssetLoader : public hkReferencedObject
{
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    void setAssetLoader(hkbAssetLoader* assetLoader);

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
    hkRefPtr<hkbAssetLoader> m_behaviorAssetLoader;
};

// src: PC_PDB_2019 0x141991ea0
void hkbProjectAssetManager::setAssetLoader(hkbAssetLoader* assetLoader)
{
    m_behaviorAssetLoader = assetLoader;
}
}   // namespace f4m_141991ea0

// @f4 0x141991f30
namespace f4m_141991f30 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
};


void* FUN_141991f30(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141991f30

// @f4 0x141991f40
namespace f4m_141991f40 {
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

class hkbScriptAssetLoader : public hkReferencedObject
{
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    void setScriptAssetLoader(hkbScriptAssetLoader* scriptAssetLoader);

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
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    hkRefPtr<hkbScriptAssetLoader> m_scriptLoader;
};

// src: PC_PDB_2019 0x141991f40
void hkbProjectAssetManager::setScriptAssetLoader(hkbScriptAssetLoader* scriptAssetLoader)
{
    m_scriptLoader = scriptAssetLoader;
}
}   // namespace f4m_141991f40

// @f4 0x141991fd0
namespace f4m_141991fd0 {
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

  void loadAnimations(const char *characterName,
                        const hkArrayBase<const char *> *animationAssetsToLoad,
                        const void *annotationToEventIdMap,
                        const hkArrayBase<hkbCharacter *> *charactersToReactivate);

  char m_pad[0x10];
  StringMap m_projectDatas;
  StringMap m_behaviorGraphs;
  StringMap m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x141991fd0
void hkbProjectAssetManager::loadAnimations(
    const char *characterName, const hkArrayBase<const char *> *animationAssetsToLoad,
    const void *annotationToEventIdMap,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (characterName) {
    CharacterInfo *info =
        (CharacterInfo *)FUN_1417c8e30(&m_characterInfos, (unsigned __int64)characterName, 0);
    hkUlong projectName = info->m_projectName;
    hkbCharacterSetup *setup = info->m_characterSetup;
    hkbAnimationBindingSet *bindingSet = setup->m_animationBindingSet;
    hkbProjectData *projectData =
        (hkbProjectData *)FUN_1417c8e30(&m_projectDatas, projectName & ~(hkUlong)1, 0);
    FUN_141992b60(this, hkBool(true), projectData, setup, bindingSet,
                  animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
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
      FUN_141992b60(this, hkBool(true), projectData, setup, bindingSet,
                    animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
    }
  }
}
}   // namespace f4m_141991fd0
