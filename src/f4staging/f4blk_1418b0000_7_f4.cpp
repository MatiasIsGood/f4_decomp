// src/f4staging/f4blk_1418b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b7230
namespace f4m_1418b7230 {
// src: PC_PDB_2019 (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void unk08();
};

// src: PC_PDB_2019 (class name)
class hkReferencedObject : public hkBaseObject {
public:
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    // Size of the object in the upper half; zero marks an object that is not reference counted.
    uint16_t getMemorySizeAndFlags() const { return static_cast<uint16_t>(m_memSizeAndRefCount >> 16); }

    // src: PC_PDB_2019 0x1400597d0
    void addReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    // src: PC_PDB_2019 0x1400273b0
    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    mutable long m_memSizeAndRefCount;
};

// src: PC_PDB_2019 (class name)
class hkClass;

// src: PC_PDB_2019 (class name)
class hkBool {
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

// src: PC_PDB_2019 (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: PC_PDB_2019 (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        }
    }
};

// The iterator type of Havok's hash maps.  src: PC_PDB_2019 (class name)
class Dummy;

// src: PC_PDB_2019 (class name)
struct hkStringMapOperations {
};

// src: PC_PDB_2019 (class name)
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(uint64_t key) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c8e30
    uint64_t getWithDefault(uint64_t key, uint64_t def) const;
    // src: PC_PDB_2019 0x1417c8ee0
    void insert(uint64_t key, uint64_t value);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
template <class V, class Allocator>
class hkStringMap {
public:
    hkBool hasKey(const char* key) const { return m_map.isValid(m_map.findKey(uint64_t(key))); }
    V getWithDefault(const char* key, V def) const { return V(m_map.getWithDefault(uint64_t(key), uint64_t(def))); }
    void insert(const char* key, V value) { m_map.insert(uint64_t(key), uint64_t(value)); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    const char* cString() const { return reinterpret_cast<const char*>(m_stringAndFlag & ~uint64_t(1)); }

    uint64_t m_stringAndFlag;
};

// src: PC_PDB_2019 (class name)
class hkbNode : public hkReferencedObject {
};

// src: PC_PDB_2019 (class name)
class hkbGenerator : public hkbNode {
};

// src: PC_PDB_2019 (class name)
class hkbBehaviorGraph : public hkbGenerator {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    hkbGenerator* m_rootGenerator;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
    // src: PC_PDB_2019 0x1418a9dc0
    void setBehavior(hkbBehaviorGraph* behavior);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    hkStringPtr m_behaviorName;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hkbAssetLoader : public hkReferencedObject {
public:
    // src: reasoned name
    virtual void* loadAsset(const char* rootPath, const char* filename, const hkClass& klass);
};

// src: PC_PDB_2019 (class name)
class hkbUtils {
public:
    // src: PC_PDB_2019 0x141882320
    static void collectNodesByClass(const hkClass& klass, hkbNode* root, const hkbBehaviorGraph* behavior, int flags,
                                    hkArray<hkbNode*, hkContainerTempAllocator>& nodesOut);
};

// The class descriptions of hkbBehaviorGraph and hkbBehaviorReferenceGenerator.
extern const hkClass DAT_145b07470;
extern const hkClass DAT_145b077f0;

// src: PC_PDB_2019 (class name)
class hkbBehaviorLoadingUtils {
public:
    static hkbBehaviorGraph* loadBehavior(const char* rootDirectory, const char* behaviorFilename,
                                          hkbAssetLoader& assetLoader,
                                          hkStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>& behaviorMap);
};

// Loads a behavior graph and, recursively, every behavior its reference generators name; graphs already in the
// map are shared.
// src: PC_PDB_2019 0x1418b7230
hkbBehaviorGraph* hkbBehaviorLoadingUtils::loadBehavior(const char* rootDirectory, const char* behaviorFilename,
                                                        hkbAssetLoader& assetLoader,
                                                        hkStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>& behaviorMap)
{
    if (!behaviorMap.hasKey(behaviorFilename)) {
        hkbBehaviorGraph* behavior =
            static_cast<hkbBehaviorGraph*>(assetLoader.loadAsset(rootDirectory, behaviorFilename, DAT_145b07470));
        if (behavior) {
            behaviorMap.insert(behaviorFilename, behavior);

            hkArray<hkbNode*, hkContainerTempAllocator> nodes;
            hkbUtils::collectNodesByClass(DAT_145b077f0, behavior->m_rootGenerator, 0, 12, nodes);
            for (int i = 0; i < nodes.getSize(); i++) {
                hkbBehaviorReferenceGenerator* reference = static_cast<hkbBehaviorReferenceGenerator*>(nodes[i]);
                const char* name = reference->m_behaviorName.cString();
                hkbBehaviorGraph* referencedBehavior = 0;
                if (name) {
                    referencedBehavior = loadBehavior(rootDirectory, name, assetLoader, behaviorMap);
                }
                reference->setBehavior(referencedBehavior);
                if (referencedBehavior) {
                    referencedBehavior->removeReference();
                }
            }
        }
        return behavior;
    } else {
        hkbBehaviorGraph* behavior = behaviorMap.getWithDefault(behaviorFilename, 0);
        if (behavior) {
            behavior->addReference();
        }
        return behavior;
    }
}
}   // namespace f4m_1418b7230

// @f4 0x1418b7420
namespace f4m_1418b7420 {
// src: PC_PDB_2019 0x1418b7420
// static void hkbBehaviorLoadingUtils::saveBehavior(hkbBehaviorGraph* behavior, const char* behaviorPath,
//     const char* behaviorFilename, hkbAssetSaver& assetSaver, hkStringMap<hkbBehaviorGraph*>& savedBehaviors)
// (Havok/Behavior/Utilities/Utils/hkbBehaviorLoadingUtils.cpp): saves a behavior graph once under its file name,
// then every behavior it references, recursively.

// hkbBehaviorGraphClass and hkbBehaviorReferenceGeneratorClass (the reflection classes; not bound yet)
extern const hkClass DAT_145b07470;
extern const hkClass DAT_145b077f0;

struct hkStringMapOperations;

// src: PC_PDB_2019 (hkCachedHashMap<OPS, Allocator>: string-keyed map with cached hashes)
template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	Iterator findKey(hkUlong key) const;
	hkBool isValid(Iterator it) const;
	void insert(hkUlong key, hkUlong val);
};

// src: Havok (hkStringMap<V>: typed wrapper over the cached hash map)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

	Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }
	hkBool hasKey(const char* key) const { return isValid(findKey(key)); }
	void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

	hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;

// src: PC_PDB_2019 (hkbNode, hkbGenerator: only their size matters here)
class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

// src: PC_PDB_2019 (hkbBehaviorGraph, reduced)
class hkbBehaviorGraph : public hkbGenerator
{
public:
	char m_unk10[0xc0 - 0x10];
	hkRefPtr<hkbGenerator> m_rootGenerator;   // c0
};

// src: PC_PDB_2019 (hkbBehaviorReferenceGenerator, reduced)
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
	char m_unk10[0x88 - 0x10];
	// The hkStringPtr m_behaviorName (hkStringPtr is only forward-declared by the shared header): the low bit of the
	// pointer is its ownership flag.
	const char* getBehaviorName() const { return reinterpret_cast<const char*>(hkUlong(m_behaviorName) & ~hkUlong(1)); }

	const char* m_behaviorName;               // 88
	hkRefPtr<hkbBehaviorGraph> m_behavior;    // 90
};

// src: PC_PDB_2019 (hkbAssetSaver)
class hkbAssetSaver : public hkReferencedObject
{
public:
	virtual void saveAsset(void* asset, const char* path, const char* filename, const hkClass& klass) = 0;   // 20
};

// src: PC_PDB_2019 (hkbUtils)
class hkbUtils
{
public:
	static void collectNodesByClass(const hkClass& klass, hkbNode* rootNode, const hkbBehaviorGraph* behaviorGraph, int flags,
		hkArray<hkbNode*, hkContainerTempAllocator>& nodesOut);
};

class hkbBehaviorLoadingUtils
{
public:
	static void saveBehavior(hkbBehaviorGraph* behavior, const char* behaviorPath, const char* behaviorFilename,
		hkbAssetSaver& assetSaver, hkStringMap<hkbBehaviorGraph*>& savedBehaviors);
};

void hkbBehaviorLoadingUtils::saveBehavior(hkbBehaviorGraph* behavior, const char* behaviorPath, const char* behaviorFilename,
	hkbAssetSaver& assetSaver, hkStringMap<hkbBehaviorGraph*>& savedBehaviors)
{
	if (!savedBehaviors.hasKey(behaviorFilename))
	{
		assetSaver.saveAsset(behavior, behaviorPath, behaviorFilename, DAT_145b07470);
		savedBehaviors.insert(behaviorFilename, behavior);

		hkArray<hkbNode*, hkContainerTempAllocator> behaviorReferenceInstances;
		hkbUtils::collectNodesByClass(DAT_145b077f0, behavior->m_rootGenerator, 0, 12, behaviorReferenceInstances);
		for (int i = 0; i < behaviorReferenceInstances.getSize(); i++)
		{
			hkbBehaviorReferenceGenerator* reference = static_cast<hkbBehaviorReferenceGenerator*>(behaviorReferenceInstances[i]);
			saveBehavior(reference->m_behavior, behaviorPath, reference->getBehaviorName(), assetSaver, savedBehaviors);
		}
	}
}
}   // namespace f4m_1418b7420

// @f4 0x1418b7570
namespace f4m_1418b7570 {
class hkClass;
extern const hkClass DAT_145b072f0;
extern const char DAT_142dce878[];
extern int FUN_1416ddfb0(int id, const char *description, const char *file, int line);

template <typename V, typename A>
class hkStringMap {
};

class hkaSkeleton : public hkReferencedObject {
};

class hkaAnimation : public hkReferencedObject {
public:
  virtual void d0();
  virtual void d1();
  virtual void d2();
  virtual void d3();
  virtual void d4();
  virtual void d5();
  virtual void d6();
  virtual void d7();
  virtual void d8();
  virtual void d9();
  virtual void d10();
  virtual void d11();
  virtual void d12();
  virtual void d13();
  virtual bool requiresSkeleton() const;
  virtual const hkaSkeleton *getSkeleton() const;
  virtual void setSkeleton(const hkaSkeleton *skeleton);
};

class hkaAnimationBinding : public hkReferencedObject {
public:
  char m_pad[0x08];
  hkaAnimation *m_animation;
};

class hkaDefaultAnimationControl : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkaDefaultAnimationControl(const hkaAnimationBinding *binding, hkBool startEasedIn = true, int maxCycles = -1);
  char m_pad[0xc0 - 0x10];
};

class hkbAssetLoader : public hkReferencedObject {
public:
  virtual void *loadAsset(const char *rootPath, const char *filename, const hkClass &refClass) = 0;
};

class hkbSymbolIdMap;
class hkbAnimationBindingSet;
class hkbCharacterStringData;

class hkbBehaviorGraph {
public:
  char m_pad[0xf0];
  hkbSymbolIdMap *m_eventIdMap;
};

class hkbClipGenerator {
public:
  char m_pad[0x90];
  hkStringPtr m_animationName;
  char m_pad2[0xbf - 0x98];
  hkInt8 m_flags;
  void setAnimationControl(hkaDefaultAnimationControl *animationControl);
};

struct hkbUtils {
  struct NodeBehaviorPair {
    hkbClipGenerator *m_node;
    hkbBehaviorGraph *m_behavior;
  };
};

class hkbBehaviorLinkingUtils {
public:
  static void initAnimationBindingSet(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs);
  static void linkClipBindings(const hkbCharacterStringData *stringData, hkbBehaviorGraph *rootBehavior,
                               hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink);
  static void convertAnnotationsToTriggers(hkbClipGenerator &clipGenerator,
                                           const hkStringMap<int, hkContainerHeapAllocator> &annotationToEventIdMap,
                                           const hkbSymbolIdMap *eventIdMap);
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool loadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                               hkbAssetLoader &assetLoader, const hkaSkeleton &skeleton, const char *animationPath,
                               const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                               const hkArrayBase<const char *> *assetsToLoad,
                               hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                               hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated);
  static void loadClips(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                        hkbAssetLoader &assetLoader, hkbBehaviorGraph *rootBehavior, const hkaSkeleton &skeleton,
                        const char *animationPath,
                        const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                        const hkArrayBase<const char *> *animationAssetsToLoad,
                        hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap);
};

// src: PC_PDB_2019 0x1418b7570
void hkbBehaviorLoadingUtils::loadClips(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                                        hkbAssetLoader &assetLoader, hkbBehaviorGraph *rootBehavior,
                                        const hkaSkeleton &skeleton, const char *animationPath,
                                        const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                        const hkArrayBase<const char *> *animationAssetsToLoad,
                                        hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap) {
  hkbBehaviorLinkingUtils::initAnimationBindingSet(stringData, bindingSet);
  loadAnimations(stringData, bindingSet, assetLoader, skeleton, animationPath, annotationToEventIdMap,
                 animationAssetsToLoad, animationAssetsToLoadCountMap, 0);
  if (rootBehavior) {
    hkArray<hkbUtils::NodeBehaviorPair> clipsFailingToLink;
    hkbBehaviorLinkingUtils::linkClipBindings(stringData, rootBehavior, clipsFailingToLink);
    for (int i = 0; i < clipsFailingToLink.getSize(); i++) {
      hkbClipGenerator *clip = clipsFailingToLink[i].m_node;
      const char *animationName = clip->m_animationName.cString();
      hkaAnimationBinding *binding =
          static_cast<hkaAnimationBinding *>(assetLoader.loadAsset(animationPath, animationName, DAT_145b072f0));
      hkaDefaultAnimationControl *control = new hkaDefaultAnimationControl(binding, true, -1);
      if (binding == 0) {
        char text[512];
        hkErrStream stream(text, sizeof(text));
        stream << "Could not load fallback animation " << animationName;
        FUN_1416ddfb0(0xc77182a1, text, "Utils\\hkbBehaviorLoadingUtils.cpp", 155);
      } else {
        char text[512];
        {
          hkErrStream stream(text, sizeof(text));
          stream << DAT_142dce878 << animationName << "\"; it will not be automatically unloaded.";
          FUN_1416ddfb0(0x16d3be86, text, "Utils\\hkbBehaviorLoadingUtils.cpp", 159);
        }
        hkaAnimation *animation = binding->m_animation;
        if (animation && animation->requiresSkeleton() && binding->m_animation->getSkeleton() == 0) {
          binding->m_animation->setSkeleton(&skeleton);
        }
        binding->removeReference();
      }
      clip->setAnimationControl(control);
      control->removeReference();
      if (binding && annotationToEventIdMap && !(clip->m_flags & 0x10)) {
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(*clip, *annotationToEventIdMap,
                                                               clipsFailingToLink[i].m_behavior->m_eventIdMap);
      }
    }
  }
}
}   // namespace f4m_1418b7570

// @f4 0x1418b78c0
namespace f4m_1418b78c0 {
class hkClass;
extern const hkClass DAT_145b08c20;
extern const hkClass DAT_145b072f0;

class Dummy;
struct hkStringMapOperations {};

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  void reserve(int numElements) throw();
  void insert(hkUlong key, hkUlong val) throw();
  Dummy *findKey(hkUlong key) const throw();
  hkBool isValid(Dummy *it) const throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  void reserve(int numElements) { m_map.reserve(numElements); }
  void insert(const char *key, V val) { m_map.insert((hkUlong)key, (hkUlong)val); }
  hkBool hasKey(const char *key) const { return m_map.isValid(m_map.findKey((hkUlong)key)); }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

struct hkbAssetBundleStringData {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_assetNames;
};

class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbAssetBundleStringData> m_animationBundleNameData;
  hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
};

class hkaSkeleton : public hkReferencedObject {};
class hkaAnimationBinding : public hkReferencedObject {};

class hkbAssetBundle : public hkReferencedObject {
public:
  hkArray<hkRefVariant> m_assets;
  hkStringPtr m_name;
  hkInt8 m_type;
};

class hkbAssetLoader : public hkReferencedObject {
public:
  virtual void *loadAsset(const char *rootPath, const char *filename, const hkClass &refClass) = 0;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
  hkRefPtr<hkaAnimationBinding> m_binding;
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
  hkArray<hkbAnimationBindingWithTriggers *> m_bindings;
  hkArray<hkRefPtr<hkbAssetBundle> > m_assetBundles;
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool loadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                               hkbAssetLoader &assetLoader, const hkaSkeleton &skeleton, const char *animationPath,
                               const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                               const hkArrayBase<const char *> *animationAssetsToLoad,
                               hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                               hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated);

private:
  static bool assignAnimationBinding(hkbAnimationBindingWithTriggers *bwt, hkaAnimationBinding *animationBinding,
                                     const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
                                     const hkaSkeleton &skeleton);
};

// src: PC_PDB_2019 0x1418b78c0
hkBool hkbBehaviorLoadingUtils::loadAnimations(const hkbCharacterStringData *stringData,
    hkbAnimationBindingSet *bindingSet, hkbAssetLoader &assetLoader, const hkaSkeleton &skeleton,
    const char *animationPath, const hkStringMap<int, hkContainerHeapAllocator> *annotationToEventIdMap,
    const hkArrayBase<const char *> *animationAssetsToLoad,
    hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
    hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated)
{
  if (!stringData || !bindingSet || bindingSet->m_bindings.getSize() == 0) {
    return false;
  }

  if (bindingIndicesUpdated) {
    bindingIndicesUpdated->clear();
    bindingIndicesUpdated->setSize(bindingSet->m_bindings.getSize(), false);
  }

  hkStringMap<int, hkContainerHeapAllocator> animationAssetsToLoadMap;
  if (animationAssetsToLoad) {
    animationAssetsToLoadMap.reserve(animationAssetsToLoad->getSize());
    for (int i = 0; i < animationAssetsToLoad->getSize(); i++) {
      animationAssetsToLoadMap.insert((*animationAssetsToLoad)[i], 0);
    }
  }

  hkBool bindingsChanged = false;
  int animationIndex = 0;
  for (int bundleIndex = 0; bundleIndex < stringData->m_animationBundleNameData.getSize(); bundleIndex++) {
    const hkbAssetBundleStringData &bundleStrings = stringData->m_animationBundleNameData[bundleIndex];
    const char *bundleName = bundleStrings.m_bundleName.cString();
    if (bundleName) {
      if (!animationAssetsToLoad || animationAssetsToLoadMap.hasKey(bundleName)) {
        if (!bindingSet->m_assetBundles[bundleIndex] && !bindingSet->m_bindings[animationIndex]->m_binding) {
          const char *filename = bundleName;
          if (bundleIndex < stringData->m_animationBundleFilenameData.getSize() && stringData->m_animationBundleFilenameData[bundleIndex].m_bundleName.cString()) {
            filename = stringData->m_animationBundleFilenameData[bundleIndex].m_bundleName.cString();
          }
          hkbAssetBundle *bundle = static_cast<hkbAssetBundle *>(assetLoader.loadAsset(animationPath, filename, DAT_145b08c20));
          if (bundle) {
            if (animationAssetsToLoadCountMap) {
              animationAssetsToLoadCountMap->insert(bundle, animationAssetsToLoadCountMap->getWithDefault(bundle, 0) + 1);
            }
            bindingSet->m_assetBundles[bundleIndex].setAndDontIncrementRefCount(bundle);
            bundle->m_name = bundleName;
            for (int j = 0; j < bundle->m_assets.getSize(); j++) {
              const hkRefVariant &asset = bundle->m_assets[j];
              if (bindingIndicesUpdated) {
                (*bindingIndicesUpdated)[animationIndex + j] = true;
              }
              hkaAnimationBinding *binding = static_cast<hkaAnimationBinding *>(asset.val());
              if (assignAnimationBinding(bindingSet->m_bindings[animationIndex + j], binding, annotationToEventIdMap, skeleton)) {
                binding->addReference();
                bindingsChanged = true;
              }
            }
          }
        }
      }
    } else {
      for (int j = 0; j < bundleStrings.m_assetNames.getSize(); j++) {
        int bindingIndex = animationIndex + j;
        const char *assetName = bundleStrings.m_assetNames[j].cString();
        if (!animationAssetsToLoad || animationAssetsToLoadMap.hasKey(assetName)) {
          if (!bindingSet->m_bindings[bindingIndex]->m_binding) {
            const char *filename = assetName;
            if (stringData->m_animationBundleFilenameData.getSize() != 0 &&
                j < stringData->m_animationBundleFilenameData[0].m_assetNames.getSize() && stringData->m_animationBundleFilenameData[0].m_assetNames[j].cString()) {
              filename = stringData->m_animationBundleFilenameData[0].m_assetNames[j].cString();
            }
            hkaAnimationBinding *binding = static_cast<hkaAnimationBinding *>(assetLoader.loadAsset(animationPath, filename, DAT_145b072f0));
            if (binding) {
              if (animationAssetsToLoadCountMap) {
                animationAssetsToLoadCountMap->insert(binding, animationAssetsToLoadCountMap->getWithDefault(binding, 0) + 1);
              }
              if (bindingIndicesUpdated) {
                (*bindingIndicesUpdated)[bindingIndex] = true;
              }
              if (assignAnimationBinding(bindingSet->m_bindings[bindingIndex], binding, annotationToEventIdMap, skeleton)) {
                bindingsChanged = true;
              }
            }
          }
        }
      }
    }
    animationIndex += bundleStrings.m_assetNames.getSize();
  }
  return bindingsChanged;
}
}   // namespace f4m_1418b78c0

// @f4 0x1418b7ec0
namespace f4m_1418b7ec0 {
class Dummy;
struct hkStringMapOperations {};

template <typename OPS, typename A>
class hkCachedHashMap {
public:
  hkCachedHashMap(OPS ops);
  ~hkCachedHashMap();
  void reserve(int numElements);
  void insert(hkUlong key, hkUlong val);
  Dummy *findKey(hkUlong key) const;
  hkBool isValid(Dummy *it) const;
  __forceinline hkBool hasKey(hkUlong key) const { return isValid(findKey(key)); }
private:
  struct Element;
  Element *m_elem;
  int m_numElems;
  int m_hashMod;
  OPS m_ops;
};

class hkaAnimationBinding : public hkReferencedObject {};

class hkbAssetLoader : public hkReferencedObject {
public:
  virtual void *loadAsset(const char *rootPath, const char *filename, const hkClass &refClass) = 0;
  virtual void unloadAsset(const char *rootPath, const char *filename) = 0;
};

struct hkbAssetBundleStringData {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_assetNames;
};

class hkbCharacterStringData : public hkReferencedObject {
public:
  hkArray<hkStringPtr> m_skinNames;
  hkArray<hkStringPtr> m_boneAttachmentNames;
  hkArray<hkbAssetBundleStringData> m_animationBundleNameData;
  hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
};

class hkbAssetBundle : public hkReferencedObject {
public:
  hkArray<hkRefVariant> m_assets;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
  hkRefPtr<hkaAnimationBinding> m_binding;
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
  hkArray<hkbAnimationBindingWithTriggers *> m_bindings;
  hkArray<hkRefPtr<hkbAssetBundle> > m_assetBundles;
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool unloadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *bindingSet,
                                 hkbAssetLoader &assetLoader, const char *animationPath,
                                 const hkArrayBase<const char *> *animationAssetsToUnload,
                                 hkPointerMap<void *, int> *animationAssetsToLoadCountMap,
                                 hkArray<hkBool> *bindingIndicesUpdated);
};

// src: PC_PDB_2019 0x1418b7ec0
hkBool hkbBehaviorLoadingUtils::unloadAnimations(const hkbCharacterStringData *stringData,
                                                 hkbAnimationBindingSet *bindingSet, hkbAssetLoader &assetLoader,
                                                 const char *animationPath,
                                                 const hkArrayBase<const char *> *animationAssetsToUnload,
                                                 hkPointerMap<void *, int> *animationAssetsToLoadCountMap,
                                                 hkArray<hkBool> *bindingIndicesUpdated) {
  if (!stringData || !bindingSet || bindingSet->m_bindings.getSize() == 0)
    return false;

  if (bindingIndicesUpdated) {
    hkArray<hkBool> &updated = *bindingIndicesUpdated;
    updated.clear();
    updated.setSize(bindingSet->m_bindings.getSize(), false);
  }

  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> assetsToUnload((hkStringMapOperations()));
  if (animationAssetsToUnload) {
    assetsToUnload.reserve(animationAssetsToUnload->getSize());
    for (int i = 0; i < animationAssetsToUnload->getSize(); i++)
      assetsToUnload.insert((hkUlong)(*animationAssetsToUnload)[i], 0);
  }

  hkBool changed = false;
  int bindingIndex = 0;
  for (int b = 0; b < stringData->m_animationBundleNameData.getSize(); b++) {
    const hkbAssetBundleStringData &bundleData = stringData->m_animationBundleNameData[b];
    const char *bundleName = bundleData.m_bundleName.cString();
    if (bundleName) {
      hkbAssetBundle *bundle = 0;
      if (!animationAssetsToUnload || assetsToUnload.hasKey((hkUlong)bundleName))
        bundle = bindingSet->m_assetBundles[b];
      if (bundle && bindingSet->m_bindings[bindingIndex]->m_binding.val()) {
        for (int i = 0; i < bundle->m_assets.getSize(); i++) {
          if (bindingIndicesUpdated)
            (*bindingIndicesUpdated)[bindingIndex + i] = true;
          bindingSet->m_bindings[bindingIndex + i]->m_binding = 0;
        }
        bindingSet->m_assetBundles[b] = 0;
        changed = true;
        int count = 1;
        if (animationAssetsToLoadCountMap) {
          count = animationAssetsToLoadCountMap->getWithDefault(bundle, 0);
          if (count <= 1)
            animationAssetsToLoadCountMap->remove(bundle);
          else
            animationAssetsToLoadCountMap->insert(bundle, count - 1);
        }
        if (--count <= 0) {
          const char *name = bundleName;
          if (b < stringData->m_animationBundleFilenameData.getSize() &&
              stringData->m_animationBundleFilenameData[b].m_bundleName.cString()) {
            name = stringData->m_animationBundleFilenameData[b].m_bundleName.cString();
          }
          assetLoader.unloadAsset(animationPath, name);
        }
      }
    } else {
      for (int j = 0; j < bundleData.m_assetNames.getSize(); j++) {
        int index = bindingIndex + j;
        const char *assetName = bundleData.m_assetNames[j].cString();
        if (animationAssetsToUnload && !assetsToUnload.hasKey((hkUlong)assetName))
          continue;
        if (!bindingSet->m_bindings[index]->m_binding.val())
          continue;
        if (bindingIndicesUpdated)
          (*bindingIndicesUpdated)[index] = true;
        hkbAnimationBindingWithTriggers *bwt = bindingSet->m_bindings[index];
        int count = 1;
        if (animationAssetsToLoadCountMap) {
          count = animationAssetsToLoadCountMap->getWithDefault(bwt->m_binding.val(), 0);
          if (count <= 1)
            animationAssetsToLoadCountMap->remove(bwt->m_binding.val());
          else
            animationAssetsToLoadCountMap->insert(bwt->m_binding.val(), count - 1);
        }
        --count;
        bwt->m_binding = 0;
        changed = true;
        if (count <= 0) {
          const char *name = assetName;
          if (stringData->m_animationBundleFilenameData.getSize() &&
              j < stringData->m_animationBundleFilenameData[0].m_assetNames.getSize() &&
              stringData->m_animationBundleFilenameData[0].m_assetNames[j].cString()) {
            name = stringData->m_animationBundleFilenameData[0].m_assetNames[j].cString();
          }
          assetLoader.unloadAsset(animationPath, name);
        }
      }
    }
    bindingIndex += bundleData.m_assetNames.getSize();
  }
  return changed;
}
}   // namespace f4m_1418b7ec0
