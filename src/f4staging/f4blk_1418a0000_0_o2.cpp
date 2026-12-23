// src/f4staging/f4blk_1418a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x1418a04f0
namespace f4m_1418a04f0 {
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() throw() { hkDeallocateStack(begin(), getSize()); }
};

class hkPseudoRandomGenerator {
public:
  float getRandReal01() throw();
};

class hkbBehaviorGraph {
public:
  char m_pad[0xb8];
  hkPseudoRandomGenerator *m_randomGenerator;
};

class hkbStateMachine {
public:
  struct StateInfo {
    char m_pad[0x6c];
    float m_probability;
  };
  char m_pad[0xd0];
  hkArray<StateInfo *> m_states;
  int getRandomState(const int *const stateIndices, int numStates, const hkbBehaviorGraph &behaviorGraph);
};

// src: PC_PDB_2019 0x1418a04f0
int hkbStateMachine::getRandomState(const int *const stateIndices, int numStates,
                                    const hkbBehaviorGraph &behaviorGraph) {
  float zero = 0.0f;
  float total = zero;
  hkLocalBuffer<float> probs(numStates);
  for (int i = 0; i < numStates; i++) {
    const int &index = stateIndices[i];
    probs[i] = m_states[index]->m_probability;
    total += probs[i];
  }
  float r = behaviorGraph.m_randomGenerator->getRandReal01();
  const int last = numStates - 1;
  int chosen = 0;
  float cumulative = zero;
  for (; chosen < last; chosen++) {
    cumulative += (1.0f / total) * probs[chosen];
    if (!(r > cumulative)) {
      return chosen;
    }
  }
  return last;
}
}   // namespace f4m_1418a04f0

// @f4 0x1418a0700
namespace f4m_1418a0700 {
// src: PC_PDB_2019 0x1418a0700

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t DAT_145b02960;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

template <typename K, typename V, typename Ops>
struct hkMapBase {
    struct Pair;
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkMapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    void reserve(hkMemoryAllocator& alloc, int numElements);
    uint32_t insert(hkMemoryAllocator& alloc, K key, V val);
};

template <typename K>
struct hkMapOperations {};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbStateMachine {
public:
    struct StateInfo : public hkReferencedObject {
        void* m_unk10;
        void* m_unk18;
        void* m_unk20;
        void* m_unk28;
        void* m_unk30;
        void* m_unk38;
        void* m_unk40;
        void* m_unk48;
        void* m_unk50;
        void* m_unk58;
        void* m_unk60;
        int m_id;
    };

    void* m_vptr;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    int32_t m_pad0C;
    void* m_userData;
    const char* m_name;
    int32_t m_id;
    int8_t m_cloneState;
    int8_t m_pad25[3];
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    void* m_unk80;
    void* m_unk88;
    void* m_unk90;
    void* m_unk98;
    void* m_unkA0;
    int m_startStateId;
    int m_startStateMode;
    void* m_unkB0;
    void* m_unkB8;
    void* m_unkC0;
    void* m_unkC8;
    hkArray<StateInfo*> m_states;
    void* m_unkE0;
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >* m_stateIdToIndexMap;
    void* m_unkF0;
    void* m_unkF8;
    void* m_unk100;
    void* m_unk108;
    void* m_unk110;
    void* m_unk118;
    void* m_unk120;
    void* m_unk128;
    void* m_unk130;
    int m_unk138;

    void finish();
private:
    void setCurrentStateID(int stateId);
};

void hkbStateMachine::finish() {
    void** tls = (void**)TlsGetValue(DAT_145b02960);
    hkMemoryAllocator* lifo = (hkMemoryAllocator*)tls[11];
    void* mem = lifo->blockAlloc(sizeof(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >));
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >* map =
        new (mem) hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >();
    m_stateIdToIndexMap = map;
    if (m_states.m_size != 0) {
        map->reserve(DAT_14382a4d0, m_states.m_size);
        if (m_states.m_data[0]->m_id != 0) {
            m_stateIdToIndexMap->insert(DAT_14382a4d0, m_states.m_data[0]->m_id, 0);
        }
        for (int i = 1; i < m_states.m_size; ++i) {
            if (m_states.m_data[i]->m_id == 0) {
                m_states.m_data[i]->m_id = i;
            }
            m_stateIdToIndexMap->insert(DAT_14382a4d0, m_states.m_data[i]->m_id, i);
        }
    }
    setCurrentStateID(m_startStateId);
    m_unk138 = m_startStateId;
}
}   // namespace f4m_1418a0700

// @f4 0x1418a0830
namespace f4m_1418a0830 {
class hkbTransitionEffect;
class hkbCondition;

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

static void InsertActiveEvent(hkPointerMap<int, bool>& activeEvents, int eventId) {
    if (eventId >= 0) {
        // The map implementation is the pointer map's sole data member.
        typedef hkPointerMap<int, bool>::Storage Storage;
        hkMap<Storage, Storage>& map = reinterpret_cast<hkMap<Storage, Storage>&>(activeEvents);
        map.hkMapBase<Storage, Storage>::insert(DAT_14382a4d0, eventId, true);
    }
}

class hkbStateMachine {
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    struct TransitionInfo {
        enum Flag {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        int16_t m_priority;
        uint16_t m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    static void insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool>& activeEvents);
};

// src: PC_PDB_2019 0x1418a0830
void hkbStateMachine::insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool>& activeEvents) {
    if (!transitions)
        return;

    const int count = transitions->m_transitions.getSize();
    for (int index = 0; index < count; ++index) {
        const TransitionInfo& transition = transitions->m_transitions[index];
        InsertActiveEvent(activeEvents, transition.m_eventId);

        const uint16_t flags = transition.m_flags;
        if (flags & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) {
            InsertActiveEvent(activeEvents, transition.m_triggerInterval.m_enterEventId);
            InsertActiveEvent(activeEvents, transition.m_triggerInterval.m_exitEventId);
        }
        if (flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) {
            InsertActiveEvent(activeEvents, transition.m_initiateInterval.m_enterEventId);
            InsertActiveEvent(activeEvents, transition.m_initiateInterval.m_exitEventId);
        }
    }
}
}   // namespace f4m_1418a0830

// @f4 0x1418a0960
namespace f4m_1418a0960 {
struct Object_1418a0960
{
    uint8_t unk00[0xd0];             
    void** elements;                 
    uint8_t unk0d8[0x6c];            
    uint16_t flags;                  
};

void FUN_14189b010(void* element, void* arg, Object_1418a0960* self);

void FUN_1418a0960(Object_1418a0960* self, void* arg)
{
    uint16_t flags = self->flags;
    if (flags & 1)
        return;

    void** elements = self->elements;
    uint64_t index = flags;
    FUN_14189b010(elements[index >> 1], arg, self);
    self->flags |= 1;
}
}   // namespace f4m_1418a0960

// @f4 0x1418a09b0
namespace f4m_1418a09b0 {
struct EntryOwner_1418a09b0
{
    uint8_t unk00[0xd0];        
    void** table;               
    uint8_t unkd8[0x6c];        
    uint16_t handle;            
};

void FUN_14189b1b0(void* entry, void* arg, EntryOwner_1418a09b0* owner);

void FUN_1418a09b0(EntryOwner_1418a09b0* owner, void* arg)
{
    uint16_t handle = owner->handle;
    if (handle & 1) {
        void* entry = owner->table[static_cast<size_t>(handle) >> 1];
        FUN_14189b1b0(entry, arg, owner);
        owner->handle &= 0xfffe;
    }
}
}   // namespace f4m_1418a09b0

// @f4 0x1418a0a00
namespace f4m_1418a0a00 {
extern uint64_t FUN_14189bb90(void);

void FUN_1418a0a00(int64_t argument1,uint32_t argument2)
{
  short value1;

  *(uint32_t *)(argument1 + 0xc0) = argument2;
  value1 = (short)FUN_14189bb90();
  *(short *)(argument1 + 0x144) = value1 * 2;
  return;
}
}   // namespace f4m_1418a0a00

// @f4 0x1418a0b30
namespace f4m_1418a0b30 {
struct Allocator_1418a0b30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_1418a0b30(Allocator_1418a0b30* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_1418a0b30

// @f4 0x1418a0d10
namespace f4m_1418a0d10 {
namespace hkTrait {

template <int N>
struct TraitBool {
};

}  // namespace hkTrait

struct hkReferencedObject {
    void* m_vtable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

struct hkbEventBase {
    int m_id;
};

struct hkbEventProperty : hkbEventBase {
    hkReferencedObject* m_payload;
};

class hkArrayUtil {
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418a0d10
template <>
void hkArrayUtil::constructWithCopy<hkbEventProperty>(hkbEventProperty* t, int n, const hkbEventProperty& tcopy,
                                                      hkTrait::TraitBool<0>) {
    for (long long i = 0; i < n; ++i) {
        hkbEventProperty* p = t + i;
        if (p) {
            int id = tcopy.m_id;
            p->m_payload = nullptr;
            p->m_id = id;
            hkReferencedObject* incoming = tcopy.m_payload;
            if (incoming && incoming->m_memSizeAndFlags != 0) {
                long old;
                long next;
                do {
                    old = *reinterpret_cast<long*>(&incoming->m_referenceCount);
                    next = old ^ (((old + 1) ^ old) & 0xFFFF);
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&incoming->m_referenceCount), next, old) !=
                         old);
            }
            hkReferencedObject* previous = p->m_payload;
            if (previous && previous->m_memSizeAndFlags != 0) {
                long old;
                long next;
                do {
                    old = *reinterpret_cast<long*>(&previous->m_referenceCount);
                    next = old ^ (((old - 1) ^ old) & 0xFFFF);
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&previous->m_referenceCount), next, old) !=
                         old);
                if ((next & 0xFFFF) == 0) {
                    void** vtable = reinterpret_cast<void**>(previous->m_vtable);
                    reinterpret_cast<void (*)(void*)>(vtable[3])(previous);
                }
            }
            p->m_payload = incoming;
        }
    }
}
}   // namespace f4m_1418a0d10

// @f4 0x1418a0de0
namespace f4m_1418a0de0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0x8e];
    bool m_isSyncing;       // 0x8e
    char pad8f[0x19];
};

void FUN_1416550a0(void* dst, const void* src, int size) throw();

class hkbGenerator
{
public:
    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char pad80[8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <int A, int B>
    void copySyncInfo(const hkbGenerator* from, const hkbGenerator* to);
    char pad88[0x1b0 - 0x88];
};

// src: PC_PDB_2019 0x1418a0de0
template <>
void hkbBehaviorGraph::copySyncInfo<1, 1>(const hkbGenerator* from, const hkbGenerator* to)
{
    hkbGeneratorSyncInfo* source = from->m_syncInfo;
    hkbGenerator* dst = const_cast<hkbGenerator*>(to);
    if (!dst->m_syncInfo)
        dst->m_syncInfo = new hkbGeneratorSyncInfo();
    hkbGeneratorSyncInfo* dest = dst->m_syncInfo;
    FUN_1416550a0(dest, source, 0xa8);
    dest->m_isSyncing = false;
}
}   // namespace f4m_1418a0de0

// @f4 0x1418a0ea0
namespace f4m_1418a0ea0 {
// src: PC_PDB_2019 0x1418a0ea0

namespace hkTrait
{
    template <int N>
    struct TraitBool
    {
    };
}

struct RefCount
{
    signed short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    unsigned int &value()
    {
        return *reinterpret_cast<unsigned int *>(this);
    }
    unsigned int value() const
    {
        return *reinterpret_cast<const unsigned int *>(this);
    }
};

struct hkbEventPayload;

struct hkbEventPayloadVtbl
{
    void *m_unknown00;
    void *m_unknown08;
    void *m_unknown10;
    void (*m_deleteThis)(const hkbEventPayload *self);
};

struct hkbEventPayload
{
    hkbEventPayloadVtbl *m_vtbl;
    mutable RefCount m_referenceCount;

    __forceinline void removeReference() const
    {
        if (m_referenceCount.m_memSizeAndFlags != 0)
        {
            unsigned int oldValue = m_referenceCount.value();
            unsigned int newValue;
            do
            {
                oldValue = m_referenceCount.value();
                newValue = (oldValue - 1) ^ oldValue;
                newValue = (newValue & 0xFFFF) ^ oldValue;
            }
            while (_InterlockedCompareExchange((long *)&m_referenceCount.value(), (long)newValue, (long)oldValue) != (long)oldValue);

            if ((newValue & 0xFFFF) == 0)
                m_vtbl->m_deleteThis(this);
        }
    }
};

template <typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }

    T *m_ptr;
};

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T *t, int n, hkTrait::TraitBool<0> trait);
};

template <typename T>
void hkArrayUtil::destruct(T *t, int n, hkTrait::TraitBool<0> trait)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkbEventProperty>(hkbEventProperty *t, int n, hkTrait::TraitBool<0> trait);
}   // namespace f4m_1418a0ea0
