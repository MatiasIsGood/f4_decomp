// src/f4staging/f4blk_141330000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141333020
namespace f4m_141333020 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_141333020(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141333020

// @f4 0x141333040
namespace f4m_141333040 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141333040(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141333040

// @f4 0x141333070
namespace f4m_141333070 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_141333070(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_141333070

// @f4 0x141333660
namespace f4m_141333660 {
struct EventString {
  const char *value;
  void FUN_141b41ed0(const EventString &other);
};

struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  EventString firstName, secondName;
  void setNames(const EventString &first, const EventString &second) {
    firstName.FUN_141b41ed0(first);
    secondName.FUN_141b41ed0(second);
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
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
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void FUN_141335c80(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  const EventString &firstName, &secondName;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 1) {
        entry->state = visible;
        entry->setNames(firstName, secondName);
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void FUN_141333660(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.FUN_141335c80(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141333660

// @f4 0x141333a70
namespace f4m_141333a70 {
struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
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
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void FUN_141335c80(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 0) {
        entry->state = visible;
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void FUN_141333a70(EventList &list, const LOSVisitor &visit, bool unordered) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.FUN_141335c80(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_141333a70

// @f4 0x141333f10
namespace f4m_141333f10 {
extern char DAT_142d907f0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_141333f10(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d907f0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141333f10

// @f4 0x141333f90
namespace f4m_141333f90 {
extern char DAT_142d907c0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_141333f90(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d907c0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141333f90
