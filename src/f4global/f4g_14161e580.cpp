#define HKVOLATILE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "hkbContext.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <new>
#include <stdlib.h>

class hkbEventPayload : public hkReferencedObject {};
class hkbStringEventPayload : public hkbEventPayload {
public:
  hkStringPtr m_data;
};
struct hkbEvent {
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventQueue {
public:
  hkbEvent *m_data;
  int m_capacity, m_head, m_tail, m_numElements;
  hkbEventQueue()
      : m_data(0), m_capacity(0), m_head(0), m_tail(0), m_numElements(0) {}
  ~hkbEventQueue() {
    if (m_capacity)
      hkMemHeapBlockFree(m_data, m_capacity);
  }
  void clear() {
    m_head = 0;
    m_tail = 0;
    m_numElements = 0;
  }
  hkbEvent dequeue() {
    hkbEvent e = m_data[m_head];
    if (++m_head == m_capacity)
      m_head = 0;
    --m_numElements;
    return e;
  }
  void enqueueAll(hkbEventQueue &);
};
class hkbCharacter {
public:
  char characterData[0xb8];
  hkbEventQueue *m_eventQueue;
};
class hkbBehaviorGraph {
public:
  char graphData[0x1aa];
  bool m_isActive;
  void handleEvents(const hkbContext &, hkbEventQueue &);
};
class hkbUtils {
public:
  static void removeDuplicateEvents(hkbEventQueue &);
};
template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(const A &a, const B &b) : first(a), second(b) {}
  bool operator==(const BSTTuple &other) const {
    return first.pData == other.first.pData &&
           second.pData == other.second.pData;
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
typedef BSTTuple<BSFixedString, BSFixedString> EventPair;
typedef BSScrapArray<EventPair> EventArray;
// Remove receives the scrap array as its object, followed by the index and count.
extern void FUN_141644450(EventArray *, unsigned, unsigned);
static __forceinline int Find(const EventArray &events, const EventPair &key) {
  int found = -1;
  for (unsigned i = 0; i < events.size && found == -1; ++i)
    if (static_cast<EventPair *>(events.data)[i] == key)
      found = i;
  return found;
}
static __forceinline bool RemoveEvent(EventArray &events,
                                      const EventPair &key) {
  int found = Find(events, key);
  if (found != -1)
    FUN_141644450(&events, found, 1);
  return found != -1;
}
static __forceinline void AddEvent(EventArray &events, const EventPair &key) {
  if (Find(events, key) != -1)
    return;
  unsigned i = events.AddUninitialized(
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&events), events.capacity,
      sizeof(key));
  if (i != ~0u)
    new (static_cast<EventPair *>(events.data) + i) EventPair(key);
}
namespace BShkbHkxDB {
struct ProjectDBData {
  char projectData[0xd8];
  BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;
};
} // namespace BShkbHkxDB
typedef hkRefPtr<hkbEventPayload> EventRef;
struct BSTSmallArrayHeapAllocatorCore {
  unsigned capacity;
  union {
    EventRef *heap;
    void *local;
  } storage;
  EventRef *buffer() {
    return capacity >> 31 ? reinterpret_cast<EventRef *>(&storage)
                          : storage.heap;
  }
  void Deallocate();
};
struct LoadedPayloads : BSTSmallArrayHeapAllocatorCore {
  unsigned size;
  __forceinline void clear() {
    if (buffer()) {
      const unsigned count = size;
      EventRef *first = buffer();
      for (unsigned i = 0; i < count; ++i)
        first[i].~EventRef();
      Deallocate();
      size = 0;
    }
  }
};
extern const char DAT_142cde914[];
extern const char DAT_142cbd620[];
extern BSFixedString DAT_145b02e80;
extern unsigned DAT_145b02e88;
extern void FUN_142bfc120();
static __forceinline const BSFixedString &Enter() {
  if (!(DAT_145b02e88 & 1)) {
    DAT_145b02e88 |= 1;
    new (&DAT_145b02e80) BSFixedString(DAT_142cbd620);
    atexit(FUN_142bfc120);
  }
  return DAT_145b02e80;
}
extern BSFixedString DAT_145b02e90;
extern unsigned DAT_145b02e98;
extern void FUN_142bfc130();
static __forceinline const BSFixedString &Exit() {
  if (!(DAT_145b02e98 & 1)) {
    DAT_145b02e98 |= 1;
    new (&DAT_145b02e90) BSFixedString(DAT_142cde914);
    atexit(FUN_142bfc130);
  }
  return DAT_145b02e90;
}
class BShkbAnimationGraph {
public:
  char graphData[0x2e8];
  LoadedPayloads LoadedEventPayloadA;
  char queues[0x358 - 0x300];
  BSSpinLock SwapDataLock;
  char projectHandle[0x10];
  BShkbHkxDB::ProjectDBData *pProjectDBData;
  hkbBehaviorGraph *sphkbBehaviorGraph;
  char outputState[0x3c3 - 0x380];
  bool bIsInLoad;
  void UseContextEventQueue(const hkbContext &arContext,
                            EventArray *apEventQueue);
};
// src: PC_PDB_2019 0x14161e580
void BShkbAnimationGraph::UseContextEventQueue(const hkbContext &arContext,
                                               EventArray *apEventQueue) {
  // The context owns this queue. Pending events occupy a separate local queue.
  hkbEventQueue *__restrict queue = arContext.m_eventQueue
                                        ? arContext.m_eventQueue
                                        : arContext.m_character->m_eventQueue;
  if (!queue)
    return;
  if (bIsInLoad) {
    queue->clear();
    return;
  }
  hkbEventQueue pending;
  if (sphkbBehaviorGraph->m_isActive) {
    BSAutoLock<BSSpinLock> lock(SwapDataLock);
    for (unsigned short pass = 0; queue->m_numElements && pass < 5; ++pass) {
      if (apEventQueue)
        pending.enqueueAll(*queue);
      hkbUtils::removeDuplicateEvents(*queue);
      if (sphkbBehaviorGraph)
        sphkbBehaviorGraph->handleEvents(arContext, *queue);
    }
  } else if (apEventQueue)
    pending.enqueueAll(*queue);
  if (queue->m_numElements)
    queue->clear();
  while (pending.m_numElements && apEventQueue) {
    hkbEvent e = pending.dequeue();
    if (static_cast<unsigned>(e.m_id) < pProjectDBData->EventNamesA.size) {
      BSFixedString payload(
          e.m_payload ? static_cast<hkbStringEventPayload *>(e.m_payload)
                            ->m_data.cString()
                      : "");
      const BSFixedString &name = static_cast<BSFixedString *>(
          pProjectDBData->EventNamesA.data)[static_cast<unsigned>(e.m_id)];
      bool add = true;
      if (payload.pData == Enter().pData) {
        add = !RemoveEvent(*apEventQueue, EventPair(name, Exit()));
      } else if (payload.pData == Exit().pData) {
        add = !RemoveEvent(*apEventQueue, EventPair(name, Enter()));
      }
      if (add)
        AddEvent(*apEventQueue, EventPair(name, payload));
    }
  }
  LoadedEventPayloadA.clear();
}
