// src/f4staging/f4blk_141880000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141882320
#pragma push_macro("s_alloc")
namespace f4m_141882320 {
#define s_alloc DAT_14382a4c8

class hkClass {
public:
  hkBool isSuperClass(const hkClass &k) const throw();
};
class hkbBehaviorGraph;
class hkbNode;

struct hkVtableClassRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual const hkClass *getClassFromVirtualInstance(const void *obj) const;
};
struct hkBuiltinTypeRegistryLike {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual hkVtableClassRegistryLike *getVtableClassRegistry();
};
extern hkBuiltinTypeRegistryLike *DAT_145b02b90;

extern void FUN_1418821c0(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags, void *nodeInfo) throw();

struct NodeBehaviorPair {
  hkbNode *m_nodeTemplate;
  hkbBehaviorGraph *m_behavior;
};

class hkbNode {
public:
  virtual void slot0();
};
struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
};

class hkbBehaviorGraph {
public:
  char m_pad[0xc0];
  hkbNode *m_rootGenerator;
  char m_pad2[0x18];
  hkArray<hkbNodeInfo *> *m_templates;
};

static __forceinline hkVtableClassRegistryLike *vtableRegistry() throw() {
  return DAT_145b02b90->getVtableClassRegistry();
}
static __forceinline const hkClass *getClass(hkVtableClassRegistryLike *r, hkbNode *n) throw() {
  return r->getClassFromVirtualInstance(n);
}
static __forceinline const hkClass *classOf(hkbNode *n) throw() {
  return getClass(vtableRegistry(), n);
}

// src: PC_PDB_2019 0x141882320
void FUN_141882320(const hkClass &klass, hkbNode *rootNode, const hkbBehaviorGraph *rootBehavior, int flags,
                   hkArray<hkbNode *, hkContainerTempAllocator> &nodeTemplates)
{
  if ((flags & 1) && rootBehavior && (!rootNode || rootNode == rootBehavior->m_rootGenerator)) {
    hkArray<hkbNodeInfo *> *all = rootBehavior->m_templates;
    const int numNodes = all->getSize();
    for (int i = 0; i < numNodes; i++) {
      hkbNode *n = (*all)[i]->m_nodeTemplate;
      if (klass.isSuperClass(*classOf(n))) {
        nodeTemplates.pushBack(n);
      }
    }
  } else {
    hkArray<NodeBehaviorPair, hkContainerTempAllocator> nodeInfo;
    FUN_1418821c0(rootNode, rootBehavior, flags, &nodeInfo);
    const int numInfo = nodeInfo.getSize();
    for (int i = 0; i < numInfo; i++) {
      if (klass.isSuperClass(*DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(nodeInfo[i].m_nodeTemplate))) {
        nodeTemplates.pushBack(nodeInfo[i].m_nodeTemplate);
      }
    }
  }
}
}   // namespace f4m_141882320
#pragma pop_macro("s_alloc")

// @f4 0x141882ca0
namespace f4m_141882ca0 {
class hkbEventPayload;
class hkbNode;

class hkbEventBase {
public:
  __forceinline hkbEventBase() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
  int m_id;
  hkbEventPayload *m_payload;
};

class hkbEvent : public hkbEventBase {
public:
  __forceinline hkbEvent() : m_sender(0) {}
  __forceinline hkbEvent(const hkbEvent &e) : hkbEventBase(e), m_sender(e.m_sender) {}
  hkbNode *m_sender;
};

template <class T>
class hkQueue {
public:
  void FUN_14164a9d0(int n);
  __forceinline void setCapacity(int n) { FUN_14164a9d0(n); }
  __forceinline void increaseCapacity() {
    if (m_capacity == 0)
      setCapacity(8);
    else
      setCapacity(m_capacity * 2);
  }
  __forceinline void enqueue(const T &element) {
    if (m_elementsInUse >= m_capacity)
      increaseCapacity();
    if (m_tail == m_capacity)
      m_tail = 0;
    m_data[m_tail++] = element;
    m_elementsInUse++;
  }
  __forceinline void dequeue(T &data) {
    data = m_data[m_head];
    if (++m_head == m_capacity)
      m_head = 0;
    m_elementsInUse--;
  }
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  __forceinline const hkbEvent dequeue() {
    hkbEvent e;
    m_queue.dequeue(e);
    return e;
  }
  __forceinline void enqueueWithExternalId(hkbEvent event) { m_queue.enqueue(event); }
  hkQueue<hkbEvent> m_queue;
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

class hkbUtils {
public:
  static void removeDuplicateEvents(hkbEventQueue &queue);
};

// src: PC_PDB_2019 0x141882ca0
void hkbUtils::removeDuplicateEvents(hkbEventQueue &queue) {
  int numEvents = queue.m_queue.m_elementsInUse;
  hkLocalPointerMap<int, hkbEventPayload *> idToPayloadMap(numEvents);
  hkbEvent *withPayload = hkAllocateStack<hkbEvent>(numEvents);
  int numWithPayload = 0;
  for (int i = 0; i < numEvents; i++) {
    hkbEvent event = queue.dequeue();
    hkbEventPayload *payload = event.m_payload;
    hkPointerMap<int, hkbEventPayload *>::Iterator it = idToPayloadMap.findKey(event.m_id);
    if (idToPayloadMap.isValid(it)) {
      if (idToPayloadMap.getValue(it) == payload)
        continue;
      if (payload == 0) {
        idToPayloadMap.insert(event.m_id, payload);
      } else {
        bool dup = false;
        for (int j = 0; j < numWithPayload; j++) {
          if (withPayload[j].m_id == event.m_id && withPayload[j].m_payload == payload) {
            dup = true;
            break;
          }
        }
        if (dup)
          continue;
      }
    } else {
      idToPayloadMap.insert(event.m_id, payload);
    }
    queue.enqueueWithExternalId(event);
    if (payload != 0)
      withPayload[numWithPayload++] = event;
  }
  hkDeallocateStack(withPayload, numEvents);
}
}   // namespace f4m_141882ca0
