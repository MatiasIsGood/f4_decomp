// src/f4staging/f4blk_141470000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14147cd00
namespace f4m_14147cd00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
namespace BSScript {
class Object {
public:
  unsigned FUN_1426ed210();
  void FUN_1426ebfa0();
};
} // namespace BSScript
namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
  long references;
  BSScript::Object *pObject;
  unsigned __int64 hObj1, hObj2;
  float fDistanceSq;
  unsigned eEventType;
};
} // namespace Internal
} // namespace GameScript
using GameScript::Internal::DistanceEventData;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
typedef BSTSmartPointer<DistanceEventData, BSTSmartPointerIntrusiveRefCount>
    DistancePointer;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<DistancePointer, BSTArrayHeapAllocator> EventList;
struct EventIterator {
  DistancePointer *entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
template <>
class BSTArray<DistancePointer, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  DistancePointer *values() { return static_cast<DistancePointer *>(data); }
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
  void FUN_14147ee70(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.size ? 0 : list.values() + index;
}

enum VisitAction { Stop, Continue };
template <class T> struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};
typedef BSTThreadScrapSTLAllocator<void> Allocator;
struct Dispatch;
struct SendMethods {
  void *operations[4];
  void (*dispose)(Dispatch *, bool);
};
extern const SendMethods DAT_142db5f88;
struct Callback {
  void *captured;
  explicit Callback(void *value) : captured(value) {}
};
struct Dispatch {
  const SendMethods *methods;
  void *captured;
  typedef BSTThreadScrapSTLAllocator<Dispatch> LocalAllocator;
  LocalAllocator allocator;
  explicit Dispatch(const Callback &fn,
                    const LocalAllocator &alloc = LocalAllocator())
      : methods(&DAT_142db5f88), captured(fn.captured), allocator(alloc) {}
};
struct SendEvent {
  void *storage[3];
  Dispatch *current;
  void construct(const Callback &fn, Allocator alloc) {
    Dispatch *impl = ::new (storage) Dispatch(fn);
    current = impl;
  }
  void reset(const Callback &fn, Allocator alloc) { construct(fn, alloc); }
  SendEvent(const Callback &fn) { reset(fn, Allocator()); }
  ~SendEvent() {
    if (current)
      current->methods->dispose(current, (void *)current != (void *)storage);
  }
};
struct ObjectHandlePolicy;
bool FUN_14147b410(DistanceEventData *, const ObjectHandlePolicy *,
                   const SendEvent &);
struct UpdateDistanceEvent {
  const ObjectHandlePolicy *policy;
  void *const *receiver;
  VisitAction operator()(const DistancePointer &entry, bool &remove) const {
    remove = !entry.ptr;
    if (!remove)
      remove = FUN_14147b410(entry.ptr, policy, SendEvent(Callback(*receiver)));
    return Continue;
  }
};
// src: PC_PDB_2019 0x14147cd00
template <>
void EventList::ConditionalRemove<UpdateDistanceEvent>(
    const UpdateDistanceEvent &aFunctor, bool abRemoveFast) {
  EventList &list = *this;
  EventIterator curr(list, 0u);
  VisitAction action = Continue;
  while (curr != EventIterator(list, list.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        DistancePointer *entries = list.values();
        unsigned index = static_cast<unsigned>(curr.entry - entries);
        unsigned remaining = list.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        DistanceEventData *event = entries[index].ptr;
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            BSScript::Object *object = event->pObject;
            if (object && !object->FUN_1426ed210()) {
              object->FUN_1426ebfa0();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.size - moved;
        list.MoveItems(list.values(), index, source, moved, sizeof(event));
        --list.size;
        curr = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.values());
        list.FUN_14147ee70(index, 1);
        curr = EventIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace f4m_14147cd00
