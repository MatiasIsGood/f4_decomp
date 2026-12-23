// src/f4staging/f4blk_1418b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1418b2070
namespace f4m_1418b2070 {
class hkbNode;
class hkbBehaviorGraph;
class hkbSymbolLinker;
class hkbBehaviorGraphStringData;
class hkbSequenceStringData;

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};

struct NodeBehaviorPair {
  hkbNode *m_node;
  const hkbBehaviorGraph *m_behavior;
};

class hkbBehaviorGraphData {
public:
  char m_pad[0x68];
  hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbNode {
public:
  char m_pad0[0x40];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
};

class hkbSequence : public hkbNode {
public:
  char m_pad1[0xa0 - sizeof(hkbNode)];
  hkRefPtr<hkbSequenceStringData> m_stringData;
};

class hkbBehaviorGraph : public hkbNode {
public:
  char m_pad1[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
  hkbBehaviorGraphData *m_data;
  char m_pad2[0x1ab - 0xd0];
  hkBool m_isLinked;
};

extern void FUN_1418b23c0(hkbBehaviorGraph &behavior, hkbSymbolLinker &attributeLinker) throw();
extern void FUN_1418b2450(hkbBehaviorGraph &behavior, hkbSymbolLinker &variableLinker) throw();
extern void FUN_1418b24e0(hkbBehaviorGraph &behavior, hkbSymbolLinker &eventLinker) throw();
extern void FUN_1418b2850(hkbBehaviorGraph &behavior, hkbSymbolLinker &characterPropertyLinker) throw();
extern void FUN_1418b4600(hkbBehaviorGraph &rootBehavior, hkbBehaviorGraph &subBehavior,
                          hkbSymbolLinker *attributeLinker, hkbSymbolLinker *variableLinker,
                          hkbSymbolLinker *eventLinker, hkbSymbolLinker *characterPropertyLinker) throw();
extern void FUN_1418821c0(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags,
                          hkArray<NodeBehaviorPair, BehaviorTempAllocator> &nodeInfo) throw();
extern void FUN_1418b2570(hkbSequence &sequence, hkbSymbolLinker &variableLinker) throw();
extern void FUN_1418b26d0(hkbSequence &sequence, hkbSymbolLinker &eventLinker) throw();

class hkbBehaviorLinkingUtils {
public:
  static void linkBehaviors(hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator> &behaviorsToBeLinked,
                            hkbSymbolLinker *attributeLinker, hkbSymbolLinker *variableLinker,
                            hkbSymbolLinker *eventLinker, hkbSymbolLinker *characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b2070
void hkbBehaviorLinkingUtils::linkBehaviors(hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator> &behaviorsToBeLinked,
                                            hkbSymbolLinker *attributeLinker, hkbSymbolLinker *variableLinker,
                                            hkbSymbolLinker *eventLinker, hkbSymbolLinker *characterPropertyLinker) {
  hkbBehaviorGraph *rootBehavior = behaviorsToBeLinked[0];
  rootBehavior->m_isLinked = true;
  hkMap<hkUint64, hkUint64> behaviors;
  hkArray<hkbNode *, hkContainerHeapAllocator> sequenceNodes;
  for (int i = 0; i < behaviorsToBeLinked.getSize(); i++) {
    hkArray<NodeBehaviorPair, BehaviorTempAllocator> nodeInfo;
    hkbBehaviorGraph *behavior = behaviorsToBeLinked[i];
    behavior->m_isLinked = true;
    if (i == 0) {
      if (behavior->m_data && behavior->m_data->m_stringData) {
        if (attributeLinker) FUN_1418b23c0(*behavior, *attributeLinker);
        if (variableLinker) FUN_1418b2450(*behavior, *variableLinker);
        if (eventLinker) FUN_1418b24e0(*behavior, *eventLinker);
        if (characterPropertyLinker) FUN_1418b2850(*behavior, *characterPropertyLinker);
      }
    } else {
      FUN_1418b4600(*rootBehavior, *behavior, attributeLinker, variableLinker, eventLinker, characterPropertyLinker);
    }
    FUN_1418821c0(behavior->m_rootGenerator, 0, 0, nodeInfo);
    behaviors.insert(reinterpret_cast<hkUint64>(behavior), 1);
    for (int j = 0; j < nodeInfo.getSize(); j++) {
      hkbNode *node = nodeInfo[j].m_node;
      const int type = node->m_type;
      if (type == 1) {
        hkbBehaviorGraph *subBehavior = static_cast<hkbBehaviorGraph *>(nodeInfo[j].m_node);
        if (subBehavior && !behaviors.isValid(behaviors.findKey(reinterpret_cast<hkUint64>(subBehavior)))) {
          behaviors.insert(reinterpret_cast<hkUint64>(subBehavior), 1);
          FUN_1418b4600(*rootBehavior, *subBehavior, attributeLinker, variableLinker, eventLinker,
                        characterPropertyLinker);
        }
      } else if (type == 0x62) {
        sequenceNodes.pushBack(nodeInfo[j].m_node);
      }
    }
  }
  for (int k = 0; k < sequenceNodes.getSize(); k++) {
    hkbSequence *sequence = static_cast<hkbSequence *>(sequenceNodes[k]);
    if (sequence && sequence->m_stringData) {
      FUN_1418b2570(*sequence, *variableLinker);
      FUN_1418b26d0(*sequence, *eventLinker);
    }
  }
}
}   // namespace f4m_1418b2070

// @f4 0x1418b23c0
namespace f4m_1418b23c0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (expected & ~0xffffL) | ((expected - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkStringPtr;

class hkbSymbolIdMap : public hkReferencedObject
{
public:
};

class hkbSymbolLinker
{
public:
    hkbSymbolIdMap* link(const hkStringPtr* names, int count);
};

template<class T> struct hkArray {
    T* data;
    int size, capacity;
    T* begin() const { return data; }
    int getSize() const { return size; }
};
class hkbStringData
{
public:
    char pad00[0x20];
    hkArray<hkStringPtr> m_attributeNames;
};

class hkbBehaviorGraphData
{
public:
    char pad00[0x68];
    hkbStringData* m_stringData;            // 0x68
};

class hkbBehaviorGraph
{
public:
    void setAttributeIdMap(hkbSymbolIdMap* attributeIdMap);

    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;           // 0xc8
};

class hkbBehaviorLinkingUtils
{
public:
    static void linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& attributeLinker);
};

struct hkRefPtr_hkbSymbolIdMap
{
    explicit hkRefPtr_hkbSymbolIdMap(hkbSymbolIdMap* p) : m_pntr(p) {}
    ~hkRefPtr_hkbSymbolIdMap()
    {
        if (m_pntr)
            m_pntr->removeReference();
    }

    hkbSymbolIdMap* m_pntr;
};

// src: PC_PDB_2019 0x1418b23c0
void hkbBehaviorLinkingUtils::linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& attributeLinker)
{
    hkbStringData& names = *behavior.m_data->m_stringData;
    hkbSymbolIdMap* map = attributeLinker.link(names.m_attributeNames.begin(), names.m_attributeNames.getSize());
    hkRefPtr_hkbSymbolIdMap idMap(map);
    behavior.setAttributeIdMap(map);
}
}   // namespace f4m_1418b23c0

// @f4 0x1418b26d0
namespace f4m_1418b26d0 {
class hkClass;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    // src: reasoned name
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    // src: reasoned name
    virtual const hkClass* getClassType() const;
    // src: reasoned name
    virtual void deleteThisReferencedObject();

    // src: reasoned name
    int getMemorySizeAndFlags() const { return m_counts.m_memSizeAndFlags; }

    // src: reasoned name
    void addReference()
    {
        if (getMemorySizeAndFlags() != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while ((uint32_t)_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    // src: reasoned name
    void removeReference()
    {
        if (getMemorySizeAndFlags() != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while ((uint32_t)_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    // The low half is the reference count, the high half the object size and flags (0 = not reference counted).
    union
    {
        long m_memSizeAndRefCount; // src: reasoned name
        struct
        {
            uint16_t m_referenceCount;  // src: reasoned name
            uint16_t m_memSizeAndFlags; // src: reasoned name
        } m_counts;                     // src: reasoned name
    };
};

// src: reasoned name
template <class TYPE>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
    }

    // src: reasoned name
    void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    // src: reasoned name
    void setAndDontIncrementRefCount(TYPE* e)
    {
        if (m_pntr && m_pntr != e)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    TYPE* operator->() const { return m_pntr; }

    TYPE* m_pntr; // src: reasoned name
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag; // src: reasoned name
};

// src: reasoned name
template <class T>
class hkArray
{
public:
    T* begin() { return m_data; }
    int getSize() const { return m_size; }

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

// src: reasoned name
class hkbSequenceStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames; // src: reasoned name
};

class hkbSymbolLinker
{
public:
    // src: PC_PDB_2019 0x1418b1790
    hkbSymbolIdMap* link(const hkStringPtr* symbols, int numSymbols);
};

class hkbSequence
{
public:
    uint64_t unk00; // src: reasoned name
    uint64_t unk08; // src: reasoned name
    uint64_t unk10; // src: reasoned name
    uint64_t unk18; // src: reasoned name
    uint64_t unk20; // src: reasoned name
    uint64_t unk28; // src: reasoned name
    uint64_t unk30; // src: reasoned name
    uint64_t unk38; // src: reasoned name
    uint64_t unk40; // src: reasoned name
    uint64_t unk48; // src: reasoned name
    uint64_t unk50; // src: reasoned name
    uint64_t unk58; // src: reasoned name
    uint64_t unk60; // src: reasoned name
    uint64_t unk68; // src: reasoned name
    uint64_t unk70; // src: reasoned name
    uint64_t unk78; // src: reasoned name
    uint64_t unk80; // src: reasoned name
    uint64_t unk88; // src: reasoned name
    uint64_t unk90; // src: reasoned name
    uint64_t unk98; // src: reasoned name
    hkRefPtr<hkbSequenceStringData> m_stringData; // src: reasoned name
    uint64_t unkA8; // src: reasoned name
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap; // src: reasoned name
};

class hkbBehaviorLinkingUtils
{
public:
    static void linkSequenceEvents(hkbSequence& sequence, hkbSymbolLinker& linker);
};

// Links the sequence's event names and keeps the resulting id map.
// src: PC_PDB_2019 0x1418b26d0
void hkbBehaviorLinkingUtils::linkSequenceEvents(hkbSequence& sequence, hkbSymbolLinker& linker)
{
    hkRefPtr<hkbSymbolIdMap> eventIdMap;
    eventIdMap.setAndDontIncrementRefCount(linker.link(sequence.m_stringData->m_eventNames.begin(), sequence.m_stringData->m_eventNames.getSize()));
    sequence.m_eventIdMap = eventIdMap;
}
}   // namespace f4m_1418b26d0

// @f4 0x1418b28e0
namespace f4m_1418b28e0 {
class hkbNode;
class hkbBehaviorGraph;
class hkbSymbolIdMap;
class GlobalTransitionData;

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};

struct NodeBehaviorPair {
  hkbNode *m_node;
  const hkbBehaviorGraph *m_behavior;
};

class hkbNode {
public:
  char m_pad0[0x40];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
};

class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char m_pad1[0xa8 - sizeof(hkbNode)];
  hkRefPtr<hkReferencedObject> m_firstRef;
  hkRefPtr<hkReferencedObject> m_secondRef;
};

class hkbBehaviorGraph : public hkbNode {
public:
  char m_pad1[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
  char m_pad2[0x1a8 - 0xc8];
  hkUint16 m_linkedState;
  char m_pad3[1];
  hkBool m_isLinked;
};

extern void FUN_14173cd20(hkbBehaviorGraph *self, hkbSymbolIdMap *eventIdMap) throw();
extern void FUN_14173ce40(hkbBehaviorGraph *self, hkbSymbolIdMap *variableIdMap) throw();
extern void FUN_14173cdb0(hkbBehaviorGraph *self, hkbSymbolIdMap *attributeIdMap) throw();
extern void FUN_14173de90(hkbBehaviorGraph *self, GlobalTransitionData *globalTransitionData) throw();
extern void FUN_1418821c0(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags,
                          hkArray<NodeBehaviorPair, BehaviorTempAllocator> &nodeInfo) throw();

class hkbBehaviorLinkingUtils {
public:
  static void unlinkBehavior(hkbBehaviorGraph &behavior);
};

static __forceinline void resetBehavior(hkbBehaviorGraph &behavior) throw() {
  behavior.m_isLinked = false;
  behavior.m_id = 0;
  behavior.m_linkedState = 0;
  FUN_14173cd20(&behavior, 0);
  FUN_14173ce40(&behavior, 0);
  FUN_14173cdb0(&behavior, 0);
  FUN_14173de90(&behavior, 0);
}

// src: PC_PDB_2019 0x1418b28e0
void hkbBehaviorLinkingUtils::unlinkBehavior(hkbBehaviorGraph &behavior) {
  resetBehavior(behavior);
  hkMap<hkUint64, hkUint64> unlinkedBehaviors;
  unlinkedBehaviors.insert(reinterpret_cast<hkUint64>(&behavior), 1);
  hkArray<NodeBehaviorPair, BehaviorTempAllocator> nodes;
  FUN_1418821c0(behavior.m_rootGenerator, 0, 0, nodes);
  for (int i = 0; i < nodes.getSize(); i++) {
    hkbNode *node = nodes[i].m_node;
    const int type = node->m_type;
    if (type == 1) {
      hkbBehaviorGraph *graph = static_cast<hkbBehaviorGraph *>(nodes[i].m_node);
      if (graph && !unlinkedBehaviors.isValid(unlinkedBehaviors.findKey(reinterpret_cast<hkUint64>(graph)))) {
        resetBehavior(*graph);
        unlinkedBehaviors.insert(reinterpret_cast<hkUint64>(graph), 1);
      }
    } else if (type == 0x62) {
      hkbBehaviorReferenceGenerator *ref = static_cast<hkbBehaviorReferenceGenerator *>(node);
      ref->m_firstRef = 0;
      ref->m_secondRef = 0;
    }
  }
}
}   // namespace f4m_1418b28e0

// @f4 0x1418b2eb0
namespace f4m_1418b2eb0 {
// Havok Behavior: converts the annotations of every clip generator in a behavior graph into clip triggers.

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

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,       // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000  // src: Havok
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
    }

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class V, class Allocator>
class hkStringMap;

// src: Havok (class name)
class hkbSymbolIdMap;

// src: Havok (class name)
class hkbNode {
public:
    enum {
        TYPE_CLIP_GENERATOR = 4  // src: reasoned name
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t m_type;  // src: reasoned name
    uint32_t unk44;
};

// src: Havok (class name)
class hkbGenerator : public hkbNode {
};

// src: Havok (class name)
class hkbBehaviorGraph : public hkbGenerator {
public:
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
    hkbNode* m_rootGenerator;  // src: reasoned name
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    const hkbSymbolIdMap* m_eventIdMap;  // src: reasoned name
};

// src: reasoned name
struct hkbAnimationBinding {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* m_annotations;  // src: reasoned name
};

// src: Havok (class name)
class hkbClipGenerator : public hkbGenerator {
public:
    enum {
        FLAG_IGNORE_ANNOTATIONS = 0x10  // src: reasoned name
    };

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
    uint32_t unkB8;
    int16_t m_animationInternalId;  // src: reasoned name
    uint8_t unkBE;
    uint8_t m_flags;  // src: reasoned name
    uint64_t unkC0;
    uint64_t unkC8;
    hkbAnimationBinding* m_binding;  // src: reasoned name
};

// src: Havok (class name)
class hkbUtils {
public:
    // src: Havok (class name)
    struct NodeBehaviorPair {
        hkbNode* m_node;
        const hkbBehaviorGraph* m_behavior;
    };

    // src: PC_PDB_2019 (symbol name)
    static void collectNodesLeafFirst(hkbNode* root, const hkbBehaviorGraph* rootBehavior, int flags,
                                      hkArray<NodeBehaviorPair, hkContainerTempAllocator>& nodesOut);
};

// src: Havok (class name)
class hkbBehaviorLinkingUtils {
public:
    static void convertAnnotationsToTriggers(hkbBehaviorGraph& behaviorGraph,
                                             const hkStringMap<int, hkContainerHeapAllocator>& eventNameToIdMap);
    // src: PC_PDB_2019 (symbol name)
    static void convertAnnotationsToTriggers(hkbClipGenerator& clipGenerator,
                                             const hkStringMap<int, hkContainerHeapAllocator>& eventNameToIdMap,
                                             const hkbSymbolIdMap* eventIdMap);
};

// src: PC_PDB_2019 0x1418b2eb0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(
    hkbBehaviorGraph& behaviorGraph, const hkStringMap<int, hkContainerHeapAllocator>& eventNameToIdMap)
{
    hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> nodes;
    hkbUtils::collectNodesLeafFirst(behaviorGraph.m_rootGenerator, &behaviorGraph, 4, nodes);
    const int numNodes = nodes.getSize();
    for (int i = 0; i < numNodes; i++) {
        hkbNode* node = nodes[i].m_node;
        if (node->m_type != hkbNode::TYPE_CLIP_GENERATOR) {
            continue;
        }
        hkbClipGenerator* clip = static_cast<hkbClipGenerator*>(node);
        if (clip->m_binding && clip->m_binding->m_annotations
            && (clip->m_flags & hkbClipGenerator::FLAG_IGNORE_ANNOTATIONS) == 0 && clip->m_animationInternalId < 0) {
            convertAnnotationsToTriggers(*clip, eventNameToIdMap, nodes[i].m_behavior->m_eventIdMap);
        }
    }
}
}   // namespace f4m_1418b2eb0

// @f4 0x1418b2fb0
namespace f4m_1418b2fb0 {
class hkbEventPayload : public hkReferencedObject {
public:
  hkbEventPayload() {}
};

class hkbStringEventPayload : public hkbEventPayload {
public:
  hkbStringEventPayload() {}
  hkStringPtr m_data;
};

class hkbEventBase {
public:
  __forceinline hkbEventBase() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventBase(int id) : m_id(id), m_payload(0) {}
  int m_id;
  hkbEventPayload *m_payload;
};

class hkbEventProperty : public hkbEventBase {
public:
  __forceinline hkbEventProperty() {}
  __forceinline hkbEventProperty(int id) : hkbEventBase(id) {}
  __forceinline hkbEventProperty(int id, hkbEventPayload *payload) : hkbEventBase(id) { setPayload(payload); }
  __forceinline hkbEventProperty(const hkbEventProperty &e) : hkbEventBase(e.m_id) { setPayload(e.m_payload); }
  __forceinline ~hkbEventProperty() { setPayload(0); }
  __forceinline void setPayload(hkbEventPayload *payload) {
    if (payload != 0)
      payload->addReference();
    if (m_payload != 0)
      m_payload->removeReference();
    m_payload = payload;
  }
  __forceinline void operator=(const hkbEventProperty &e) {
    m_id = e.m_id;
    setPayload(e.m_payload);
  }
};

struct Annotation {
  hkReal m_time;
  hkStringPtr m_text;
};

class hkaAnnotationTrack {
public:
  hkStringPtr m_trackName;
  hkArray<Annotation> m_annotations;
};

class hkaAnimation : public hkReferencedObject {
public:
  int m_type;
  hkReal m_duration;
  int m_numberOfTransformTracks;
  int m_numberOfFloatTracks;
  void *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaAnimationBinding : public hkReferencedObject {
public:
  char m_pad[0x8];
  hkRefPtr<hkaAnimation> m_animation;
};

struct Trigger {
  hkReal m_time;
  hkbEventProperty m_event;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
  hkRefPtr<hkaAnimationBinding> m_binding;
  hkArray<Trigger> m_triggers;
};

extern unsigned __int64 FUN_1417c8e30(void *self, unsigned __int64 key, unsigned __int64 def) throw();

template <class V, class A>
class hkStringMap {
public:
  __forceinline V getWithDefault(const char *key, V def) const throw() {
    return (V)FUN_1417c8e30((void *)this, (unsigned __int64)key, (unsigned __int64)def);
  }
};

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() { return DAT_14382a4c8; }

class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

extern unsigned int FUN_1418b2b40(const char *apAnnotation, StrBuf &arEventName, StrBuf &arPayload) throw();

class hkbBehaviorLinkingUtils {
public:
  static void convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers *bindingWithTriggers,
                                           const hkStringMap<int, hkContainerHeapAllocator> &annotationToEventIdMap);
};

// src: PC_PDB_2019 0x1418b2fb0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers *bindingWithTriggers,
                                                           const hkStringMap<int, hkContainerHeapAllocator> &annotationToEventIdMap) {
  const hkaAnimation *animation = bindingWithTriggers->m_binding->m_animation;
  const int numTracks = animation->m_annotationTracks.getSize();
  for (int t = 0; t < numTracks; t++) {
    const hkaAnnotationTrack &track = animation->m_annotationTracks[t];
    const int numAnnotations = track.m_annotations.getSize();
    for (int a = 0; a < numAnnotations; a++) {
      const Annotation &annotation = track.m_annotations[a];
      int eventId = annotationToEventIdMap.getWithDefault(annotation.m_text.cString(), -1);
      if (eventId != -1) {
        Trigger trigger;
        trigger.m_time = annotation.m_time;
        trigger.m_event.m_id = eventId;
        bindingWithTriggers->m_triggers.pushBack(trigger);
      } else {
        StrBuf splitEventName;
        StrBuf splitPayload;
        if (FUN_1418b2b40(annotation.m_text.cString(), splitEventName, splitPayload)) {
          eventId = annotationToEventIdMap.getWithDefault(splitEventName.cString(), -1);
          if (eventId != -1) {
            hkbStringEventPayload *payload = new hkbStringEventPayload;
            payload->m_data = splitPayload.cString();
            Trigger trigger;
            trigger.m_time = annotation.m_time;
            trigger.m_event = hkbEventProperty(eventId, payload);
            bindingWithTriggers->m_triggers.pushBack(trigger);
          }
        }
      }
    }
  }
}
}   // namespace f4m_1418b2fb0
