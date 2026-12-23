#include <stddef.h>
namespace Scaleform {
namespace GFx {
class ASString {
public:
  struct Node {
    char stringData[28];
    unsigned HashFlags;
  };
  Node *pNode;
};
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher;
extern __int64 FUN_142215a90(const void *, const ASString &, size_t);
extern void FUN_14221dbe0(EventDispatcher *, void *, void *);
extern void FUN_14221dcf0(void *);
extern void FUN_1420c6790(void *);
struct ListenerArray {
  void *Data;
  size_t Size;
};
struct ListenerMap {
  struct Node {
    ASString Key;
    ListenerArray *Value;
  };
  struct Entry {
    ptrdiff_t next;
    Node data;
  };
  struct Table {
    size_t count, SizeMask;
    Entry Entries[1];
  } *pTable;
  Node *find(const ASString &type) const {
    Table *table = pTable;
    if (!table)
      return 0;
    ptrdiff_t i =
        FUN_142215a90(this, type, type.pNode->HashFlags & table->SizeMask);
    return i >= 0 ? &table->Entries[i].data : 0;
  }
  ListenerArray **get(const ASString &type) const {
    Node *node = find(type);
    return node ? &node->Value : 0;
  }
  bool has(const ASString &type) const {
    ListenerArray **p = get(type);
    return p && *p && (*p)->Size > 0;
  }
};
struct Traits {
  char slots[112];
  unsigned __int64 Flags;
  bool isInstance() const {
    return (static_cast<unsigned char>(~(Flags >> 5)) & 1) != 0;
  }
  unsigned TraitsType;
  struct VM {
    char fields[48];
    void *heap;
  };
  VM *pVM;
};
struct FlowPtr {
  EventDispatcher *object;
  FlowPtr() : object(0) {}
  ~FlowPtr();
};
struct CaptureArray {
  void *heap;
  size_t Size, Capacity;
  FlowPtr Static[32];
  FlowPtr *Data;
  CaptureArray(void *h) : heap(h), Size(0), Capacity(32), Data(Static) {}
  ~CaptureArray() { FUN_14221dcf0(this); }
};
class EventDispatcher {
public:
  void *gcLinks[4];
  unsigned RefCount;
  Traits *pTraits;
  void *DynAttrs, *pUserDataHolder, *VMRef;
  struct Maps {
    ListenerMap capture, normal;
  } *pImpl;
  void *eventTarget;
  bool HasEventHandler(const ASString &t, bool capture) const {
    if (!pImpl)
      return false;
    return (capture ? pImpl->capture : pImpl->normal).has(t);
  }
  void willTrigger(bool &result, const ASString &type);
};
class DisplayEventDispatcher : public EventDispatcher {
public:
  void *pLoaderInfo;
  void *pDispObj;
};
inline FlowPtr::~FlowPtr() {
  EventDispatcher *p = object;
  if (p) {
    if (reinterpret_cast<size_t>(p) & 1)
      object =
          reinterpret_cast<EventDispatcher *>(reinterpret_cast<size_t>(p) - 1);
    else if (p->RefCount & 0x3fffff) {
      --p->RefCount;
      FUN_1420c6790(p);
    }
  }
}
// src: PC_PDB_2019 0x14222d200
void EventDispatcher::willTrigger(bool &result, const ASString &type) {
  result = HasEventHandler(type, true);
  if (result)
    return;
  result = HasEventHandler(type, false);
  if (result)
    return;
  const unsigned trait = pTraits->TraitsType;
  if (trait >= 17 && trait <= 29 && pTraits->isInstance()) {
    CaptureArray captureArray(pTraits->pVM->heap);
    FUN_14221dbe0(this, static_cast<DisplayEventDispatcher *>(this)->pDispObj,
                  &captureArray);
    const size_t count = captureArray.Size;
    size_t i = 0;
    if (count) {
      FlowPtr *data = captureArray.Data;
      do {
        EventDispatcher *object = data[i].object;
        if (object->HasEventHandler(type, true)) {
          result = true;
          break;
        }
        result = object->HasEventHandler(type, false);
        if (result)
          break;
      } while (++i < count);
    }
  }
}
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
