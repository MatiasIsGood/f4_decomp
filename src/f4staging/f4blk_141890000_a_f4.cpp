// src/f4staging/f4blk_141890000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14189a170
namespace f4m_14189a170 {
struct hkbGeneratorSyncInfo {
    char pad00[0x8e];
    unsigned char m_unk8e;
    char pad8f[0xa8 - 0x8f];

    hkbGeneratorSyncInfo();

    static void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};

void FUN_1416550a0(void* dst, const void* src, int size);

class hkbNode {
public:
    virtual ~hkbNode();
    char pad08[0x3b];
    unsigned char m_type;
    char pad44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbGenerator : public hkbNode {
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbCharacter {
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbStateMachine : public hkbGenerator {
private:
    const hkbGenerator* getCurrentActiveChild() const;
public:
    virtual void updateSync(hkbContext const& context);
};

// src: PC_PDB_2019 0x14189a170
void hkbStateMachine::updateSync(hkbContext const& context)
{
    hkbNode* activeChild = const_cast<hkbGenerator*>(getCurrentActiveChild());
    hkbGeneratorSyncInfo* childSyncInfo = (static_cast<unsigned char>(activeChild->m_type - 0x30) <= 0x0f)
        ? activeChild->m_syncInfo
        : (context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph)->getNodeClone(activeChild)->m_syncInfo;

    if (!m_syncInfo) {
        m_syncInfo = new hkbGeneratorSyncInfo();
    }
    hkbGeneratorSyncInfo* syncInfo = m_syncInfo;
    FUN_1416550a0(syncInfo, childSyncInfo, sizeof(hkbGeneratorSyncInfo));
    syncInfo->m_unk8e = 0;
}
}   // namespace f4m_14189a170

// @f4 0x14189a300
namespace f4m_14189a300 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hkbStateMachine {
public:
    struct TransitionInfo {
        char intervals[0x20];
        hkReferencedObject* transition;
        hkReferencedObject* condition;
        char stateData[0x18];
    };
    class TransitionInfoArray : public hkReferencedObject {
    public:
        virtual ~TransitionInfoArray();
    private:
        TransitionInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

// src: PC_PDB_2019 0x14189a300
hkbStateMachine::TransitionInfoArray::~TransitionInfoArray()
{
    ptrdiff_t remaining = m_size;
    if (remaining > 0) {
        size_t i = 0;
        do {
            TransitionInfo& info = m_data[i];
            if (info.transition)
                info.transition->removeReference();
            if (info.condition)
                info.condition->removeReference();
            ++i;
        } while (--remaining);
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(TransitionInfo));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_14189a300

// @f4 0x14189a4c0
namespace f4m_14189a4c0 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbStateListener;
struct hkbSyncVariableSetup;

class hkbVariableBindingSet : public hkReferencedObject {};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity);
    ~hkLocalArray();

private:
    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

protected:
    hkbBindable(const hkbBindable& other)
        : hkReferencedObject(other), m_variableBindingSet(other.m_variableBindingSet), m_areBindablesCached(false),
          m_hasEnableChanged(false)
    {
    }

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {};
class hkbGenerator : public hkbNode {};

class hkbStateMachine
{
public:
    class EventPropertyArray : public hkReferencedObject {};
    class TransitionInfoArray : public hkReferencedObject {};

    class StateInfo : public hkbBindable
    {
    public:
        virtual ~StateInfo();

    private:
        StateInfo(const StateInfo& other, const hkLocalArray<hkbStateListener*>& listeners);

        hkArray<hkbStateListener*> m_listeners;
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
    };
};

// src: shared symbol registry (decorated constructor name)
hkbStateMachine::StateInfo::StateInfo(const StateInfo& other, const hkLocalArray<hkbStateListener*>& listeners)
    : hkbBindable(other), m_generator(other.m_generator), m_stateId(other.m_stateId),
      m_probability(other.m_probability), m_enable(other.m_enable)
{
    m_name.setPointerAligned(other.m_name.cString());
    m_transitions = other.m_transitions;
    m_enterNotifyEvents = other.m_enterNotifyEvents;
    m_exitNotifyEvents = other.m_exitNotifyEvents;
    m_listeners = listeners;
}
}   // namespace f4m_14189a4c0

// @f4 0x14189a7f0
namespace f4m_14189a7f0 {
// src: PC_PDB_2019 0x14189a7f0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkbBindable : public hkReferencedObject {
public:
    virtual ~hkbBindable();
    uint8_t unk10[0x20];
};

namespace hkbStateMachine {
    class StateInfo : public hkbBindable {
    public:
        virtual ~StateInfo();
        hkPodArray<hkReferencedObject*> m_unk30; // +0x30
        hkRefPtr<hkReferencedObject> m_unk40;    // +0x40
        hkRefPtr<hkReferencedObject> m_unk48;    // +0x48
        hkRefPtr<hkReferencedObject> m_unk50;    // +0x50
        hkRefPtr<hkReferencedObject> m_unk58;    // +0x58
        hkStringPtr m_unk60;                     // +0x60
    };
}

hkbStateMachine::StateInfo::~StateInfo() {
    for (int32_t i = 0; i < m_unk30.m_size; ++i) {
        m_unk30.m_data[i]->removeReference();
    }
}
}   // namespace f4m_14189a7f0

// @f4 0x14189aba0
namespace f4m_14189aba0 {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline hkbEventProperty() throw() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventProperty(int id, hkbEventPayload *p) throw() : m_id(id), m_payload(0) { setPayload(p); }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
  __forceinline void setPayload(hkbEventPayload *p) throw() {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline ~hkbEventProperty() throw() { setPayload(0); }
};

class hkbStateMachine {
public:
  class EventPropertyArray : public hkReferencedObject {
  public:
    hkArray<hkbEventProperty> m_events;
  };
  class StateInfo {
  public:
    char m_pad0[0x40];
    hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
    void addEnterNotifyEvent(int eventId, hkbEventPayload *eventPayload);
  };
};

// src: PC_PDB_2019 0x14189aba0
void hkbStateMachine::StateInfo::addEnterNotifyEvent(int eventId, hkbEventPayload *eventPayload)
{
  if (!m_enterNotifyEvents) {
    m_enterNotifyEvents.setAndDontIncrementRefCount(new EventPropertyArray());
  }
  hkbEventProperty property(eventId, eventPayload);
  m_enterNotifyEvents->m_events.pushBack(property);
}
}   // namespace f4m_14189aba0

// @f4 0x14189ad90
namespace f4m_14189ad90 {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline hkbEventProperty() throw() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventProperty(int id, hkbEventPayload *p) throw() : m_id(id), m_payload(0) { setPayload(p); }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
  __forceinline void setPayload(hkbEventPayload *p) throw() {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline ~hkbEventProperty() throw() { setPayload(0); }
};

class hkbStateMachine {
public:
  class EventPropertyArray : public hkReferencedObject {
  public:
    hkArray<hkbEventProperty> m_events;
  };
  class StateInfo {
  public:
    char m_pad0[0x40];
    hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
    hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
    void addExitNotifyEvent(int eventId, hkbEventPayload *eventPayload);
  };
};

// src: PC_PDB_2019 0x14189ad90
void hkbStateMachine::StateInfo::addExitNotifyEvent(int eventId, hkbEventPayload *eventPayload)
{
  if (!m_exitNotifyEvents) {
    m_exitNotifyEvents.setAndDontIncrementRefCount(new EventPropertyArray());
  }
  hkbEventProperty property(eventId, eventPayload);
  m_exitNotifyEvents->m_events.pushBack(property);
}
}   // namespace f4m_14189ad90
