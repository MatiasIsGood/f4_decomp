// src/f4staging/f4blk_141770000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141774050
namespace f4m_141774050 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141774050 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141774050
template <>
hkResult hkArrayBase<Elem_141774050>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141774050)));
    }
    return hkResult(0);
}
}   // namespace f4m_141774050

// @f4 0x1417740e0
namespace f4m_1417740e0 {
// src: PC_PDB_2019 0x0x1417740e0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x1417740e0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem_1417740e0
{
	char m_pad[8];
	hkSignal m_signal;

	~Elem_1417740e0()
	{
		m_signal.destroy();
	}
};

template <typename T>
class hkArrayBase_1417740e0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase_1417740e0<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase_1417740e0<Elem_1417740e0>;
}   // namespace f4m_1417740e0

// @f4 0x141774140
namespace f4m_141774140 {
// src: PC_PDB_2019 0x141774140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

class Elem_141774140
{
public:
	char m_head[8];
	hkSignal m_member;

	~Elem_141774140() { m_member.destroy(); }
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141774140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141774140, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141774140

// @f4 0x1417741d0
namespace f4m_1417741d0 {
// src: PC_PDB_2019 0x1417741d0
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_pad6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

struct hknpEventHandlerInput {
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_pad4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void exec(const hkCommand& command);

    void* m_pad8;
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    void* m_pad30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
};

void hknpEventDispatcher::exec(const hkCommand& command) {
    hknpEventHandlerInput input;
    input.m_a = m_a;
    input.m_b = m_b;
    input.m_c = m_c;
    input.m_d = m_d;
    input.m_bodyIndex = 0;

    unsigned short idx = m_bodyHeads[0];
    while (idx != 0xffff) {
        Entry& e = m_entries[idx];
        if (command.m_type == e.m_eventType) {
            e.m_signal.fire(input, command);
        }
        idx = m_entries[idx].m_next;
    }

    unsigned short type = command.m_type;
    if (type < 10) {
        for (int i = 0; i < 2; ++i) {
            int bodyId = static_cast<int>(command.m_bodyIds[i]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                input.m_bodyIndex = i;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(input, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    } else if ((unsigned short)(type - 11) <= 8) {
        int bodyId = static_cast<int>(command.m_bodyIds[0]);
        if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
            input.m_bodyIndex = 0;
            unsigned short bidx = m_bodyHeads[bodyId];
            while (bidx != 0xffff) {
                Entry& e = m_entries[bidx];
                if (command.m_type == e.m_eventType) {
                    e.m_signal.fire(input, command);
                }
                bidx = m_entries[bidx].m_next;
            }
        }
    }
}
}   // namespace f4m_1417741d0

// @f4 0x141774380
namespace f4m_141774380 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hknpEventDispatcher::Entry* expandBy(int n);
};

// src: PC_PDB_2019 0x141774380
template <>
hknpEventDispatcher::Entry* hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::expandBy(int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141774380

// @f4 0x141774420
namespace f4m_141774420 {
struct ListNode_141774420;

struct ListNodeVtbl_141774420 {
    void* (*unk00)(ListNode_141774420* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_141774420* self, void* a, void* b);
};

struct ListNode_141774420 {
    ListNodeVtbl_141774420* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_141774420(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_141774420* node = (ListNode_141774420*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_141774420*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_141774420

// @f4 0x1417744f0
namespace f4m_1417744f0 {
// src: PC_PDB_2019 (hknpEventDispatcher), 88 bytes
class hknpEventDispatcher {
public:
    virtual void flushRemainingEvents();
};

// The base dispatcher has no queued events of its own.
// src: PC_PDB_2019 0x1417744f0
void hknpEventDispatcher::flushRemainingEvents()
{
}
}   // namespace f4m_1417744f0

// @f4 0x141774500
namespace f4m_141774500 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_141774500(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141774500

// @f4 0x141774510
namespace f4m_141774510 {
// src: PC_PDB_2019 0x141774510  int hkArrayBase<hknpEventDispatcher::Entry>::FUN_141774510() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141774510() const;
};

int hkArrayBase::FUN_141774510() const
{
    return size;
}
}   // namespace f4m_141774510

// @f4 0x141774520
namespace f4m_141774520 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


bool FUN_141774520(Object* apArg1)
{
    return (apArg1->m4 < 0xa);
}
}   // namespace f4m_141774520

// @f4 0x141774530
namespace f4m_141774530 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


bool FUN_141774530(Object* apArg1)
{
    return (((unsigned short)(apArg1->m4 - 0xb)) <= 8);
}
}   // namespace f4m_141774530

// @f4 0x141774540
namespace f4m_141774540 {
// src: PC_PDB_2019 0x141774540
extern "C" void FUN_141774540()
{
}
}   // namespace f4m_141774540

// @f4 0x141774550
namespace f4m_141774550 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141774550 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141774550 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141774550
template <>
hkResult hkArray<Elem_141774550, Alloc_141774550>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141774550::get(), this, newCap, static_cast<int>(sizeof(Elem_141774550)));
    }
    return hkResult(0);
}
}   // namespace f4m_141774550

// @f4 0x1417745b0
namespace f4m_1417745b0 {
void FUN_1417733c0(void* object);

extern const char DAT_142dc5138;

struct EventDispatcher_1417745b0 {
    const void* vtable;
    uint8_t unk08[0x50];
    uint64_t* slot58;
    uint32_t words[2];
    uint32_t unk68;
};

EventDispatcher_1417745b0* FUN_1417745b0(EventDispatcher_1417745b0* object)
{
    FUN_1417733c0(object);
    object->vtable = (const void*)&DAT_142dc5138;
    object->words[1] = 0x80000000u;
    object->slot58 = 0;
    object->words[0] = 0;
    return object;
}
}   // namespace f4m_1417745b0

// @f4 0x1417745f0
namespace f4m_1417745f0 {
class hkCommand {
public:
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits, m_primaryType;
  unsigned short m_secondaryType;
};
struct hknpEvent : hkCommand {};
struct hknpBinaryBodyEvent : hknpEvent {
  int m_bodyIds[2];
};
struct hknpUnaryBodyEvent : hknpEvent {
  int m_bodyId;
};
struct hknpTriggerEvent : hknpBinaryBodyEvent {
  unsigned char m_source, m_status;
  unsigned m_shapeKeys[2];
};
struct hknpEventHandlerInput {
  void *m_world;
  void *m_solverData;
  void *m_commandWriter;
  void *m_simulationThreadContext;
  int m_bodiesAreReversed;
};
extern void FUN_141774420(void *, const hknpEventHandlerInput &,
                          const hknpEvent &);

class hknpEventDispatcher : public hkReferencedObject {
protected:
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    void *m_signal;
  };
  void *m_world;
  void *m_solverData;
  void *m_commandWriter;
  void *m_simulationThreadContext;
  int m_firstFreeElement;
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  void fire(unsigned short first, const hknpEventHandlerInput &input,
            const hknpEvent &event) {
    for (unsigned short idx = first; idx != 0xffff;
         idx = m_entryPool[idx].m_nextEntry) {
      Entry &entry = m_entryPool[idx];
      if (event.m_secondaryType == entry.m_eventType)
        FUN_141774420(&entry.m_signal, input, event);
    }
  }
  void dispatchBody(int body, int reversed, hknpEventHandlerInput &input,
                    const hknpEvent &event) {
    if (static_cast<unsigned>(body) <
        static_cast<unsigned>(m_bodyToEntryMap.getSize())) {
      input.m_bodiesAreReversed = reversed;
      fire(m_bodyToEntryMap[body], input, event);
    }
  }

public:
  virtual void exec(const hkCommand &);
};
class hknpEventMergeAndDispatcher : public hknpEventDispatcher {
  struct TriggerEventWithCount {
    hknpTriggerEvent m_event;
    int m_count;
  };
  hkArray<TriggerEventWithCount> m_triggerEvents;

public:
  virtual void exec(const hkCommand &);
};

// src: PC_PDB_2019 0x1417745f0
void hknpEventMergeAndDispatcher::exec(const hkCommand &command) {
  const hknpEvent &event = static_cast<const hknpEvent &>(command);
  if (event.m_secondaryType != 0) {
    hknpEventHandlerInput input = {m_world, m_solverData, m_commandWriter,
                                   m_simulationThreadContext, 0};
    fire(m_bodyToEntryMap[0], input, event);
    if (event.m_secondaryType < 10) {
      const hknpBinaryBodyEvent &pair =
          static_cast<const hknpBinaryBodyEvent &>(event);
      for (int i = 0; i < 2; ++i)
        dispatchBody(pair.m_bodyIds[i], i, input, event);
    } else if (event.m_secondaryType >= 11 && event.m_secondaryType <= 19) {
      dispatchBody(static_cast<const hknpUnaryBodyEvent &>(event).m_bodyId, 0,
                   input, event);
    }
  } else {
    const hknpTriggerEvent &trigger =
        static_cast<const hknpTriggerEvent &>(event);
    int delta = trigger.m_status == 0 ? 1 : -1;
    for (int i = 0; i < m_triggerEvents.getSize(); ++i) {
      const hknpTriggerEvent &previous = m_triggerEvents[i].m_event;
      if (previous.m_bodyIds[0] == trigger.m_bodyIds[0] &&
          previous.m_bodyIds[1] == trigger.m_bodyIds[1] &&
          previous.m_shapeKeys[0] == trigger.m_shapeKeys[0] &&
          previous.m_shapeKeys[1] == trigger.m_shapeKeys[1]) {
        m_triggerEvents[i].m_count += delta;
        return;
      }
    }
    TriggerEventWithCount newEvent = {trigger, delta};
    m_triggerEvents.pushBack(newEvent);
  }
}
}   // namespace f4m_1417745f0

// @f4 0x141774880
namespace f4m_141774880 {
// src: PC_PDB_2019 0x141774880
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_reserved6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

struct hknpPendingEvent : public hkCommand {
    unsigned char m_reserved10;
    unsigned char m_state;
    unsigned char m_reserved12[10];
    int m_counter;
};

struct hknpEventHandlerInput {
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventMergeAndDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_reserved4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void flushRemainingEvents();

    void* m_memSizeAndFlags;
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    void* m_reserved30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
    hknpPendingEvent* m_pendingEventsData;
    int m_pendingEventsSize;
    int m_pendingEventsCap;
};

void hknpEventMergeAndDispatcher::flushRemainingEvents() {
    for (int i = 0; i < m_pendingEventsSize; ++i) {
        hknpPendingEvent& cmd = m_pendingEventsData[i];
        int c = cmd.m_counter;
        cmd.m_state = (c < 0) ? 1 : ((c == 0) ? 2 : 0);

        hknpEventHandlerInput input;
        input.m_a = m_a;
        input.m_b = m_b;
        input.m_c = m_c;
        input.m_d = m_d;
        input.m_bodyIndex = 0;

        const hkCommand& command = m_pendingEventsData[i];
        unsigned short idx = m_bodyHeads[0];
        while (idx != 0xffff) {
            Entry& e = m_entries[idx];
            if (command.m_type == e.m_eventType) {
                e.m_signal.fire(input, command);
            }
            idx = m_entries[idx].m_next;
        }

        unsigned short type = command.m_type;
        if (type < 10) {
            for (int j = 0; j < 2; ++j) {
                int bodyId = static_cast<int>(command.m_bodyIds[j]);
                if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                    input.m_bodyIndex = j;
                    unsigned short bidx = m_bodyHeads[bodyId];
                    while (bidx != 0xffff) {
                        Entry& e = m_entries[bidx];
                        if (command.m_type == e.m_eventType) {
                            e.m_signal.fire(input, command);
                        }
                        bidx = m_entries[bidx].m_next;
                    }
                }
            }
        } else if ((unsigned short)(type - 11) <= 8) {
            int bodyId = static_cast<int>(command.m_bodyIds[0]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                input.m_bodyIndex = 0;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(input, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    }
    m_pendingEventsSize = 0;
}
}   // namespace f4m_141774880

// @f4 0x141774b60
namespace f4m_141774b60 {
// src: PC_PDB_2019 0x140060630 (twin 0x141774b60)

struct hkMemoryAllocator_141774b60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141774b60 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141774b60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141774b60*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141774b60<Elem_141774b60>;
}   // namespace f4m_141774b60

// @f4 0x141774bd0
namespace f4m_141774bd0 {
class Allocator_141774bd0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

struct ValueBufferOwner_141774bd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* data;
    uint32_t unk60;
    int32_t count;
};

void FUN_141773c20(ValueBufferOwner_141774bd0* buffer);

void FUN_141774bd0(ValueBufferOwner_141774bd0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk60 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 32;
        Allocator_141774bd0* allocator = reinterpret_cast<Allocator_141774bd0*>(&DAT_14382a4d0);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    FUN_141773c20(buffer);
}
}   // namespace f4m_141774bd0

// @f4 0x141774c30
namespace f4m_141774c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141774c30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141774c30

// @f4 0x141774d40
namespace f4m_141774d40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141774d40)

struct hkMemoryAllocator_141774d40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141774d40 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141774d40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141774d40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141774d40<Elem_141774d40>;
}   // namespace f4m_141774d40

// @f4 0x141774da0
namespace f4m_141774da0 {
struct IntArray_14177dfd0;

struct Object_141774da0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct EntryArray_141774da0
{
    Object_141774da0* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,IntArray_14177dfd0*,uint32_t);

void FUN_141774da0(EntryArray_141774da0* array, void* lock, const Object_141774da0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (IntArray_14177dfd0*)array, 0x20);

    Object_141774da0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141774da0

// @f4 0x141774e30
namespace f4m_141774e30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141774e30)

struct hkMemoryAllocator_141774e30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141774e30 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141774e30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141774e30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141774e30<Elem_141774e30>;
}   // namespace f4m_141774e30

// @f4 0x141774eb0
namespace f4m_141774eb0 {
struct IntArray_14177dfd0;

struct Object_141774eb0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct EntryArray_141774eb0
{
    Object_141774eb0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_14177dfd0*,uint32_t);

void FUN_141774eb0(EntryArray_141774eb0* array, const Object_141774eb0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_14177dfd0*)array, 0x20);

    Object_141774eb0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141774eb0

// @f4 0x141774f30
namespace f4m_141774f30 {
extern "C" __declspec(dllimport) unsigned long __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot the simulation context keeps its per-thread number in.
extern unsigned long DAT_145b07bd4;

class hknpSimulationContext {
public:
    static int getCurrentThreadNumber();
};

// src: PC_PDB_2019 0x141774f30
int hknpSimulationContext::getCurrentThreadNumber()
{
    return (int)TlsGetValue(DAT_145b07bd4);
}
}   // namespace f4m_141774f30

// @f4 0x141774f50
namespace f4m_141774f50 {
struct Entry
{
    uint64_t m0;
    uint32_t m8;
    uint32_t mc;
    uint64_t m10;
    uint64_t m18;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7140(void*, void*, void*, int, int);

struct CommandGrid
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int newSize)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize)
        {
            int cap2 = cap * 2;
            uint64_t res;
            FUN_1414d7140(&res, DAT_14382a4d0, this, newSize < cap2 ? cap2 : newSize, 0x20);
        }

        int oldSize = m_size;
        int diff = newSize - oldSize;
        Entry* p = m_data + oldSize;
        for (int i = 0; i < diff; ++i)
        {
            Entry* elem = p + i;
            if (elem != 0)
            {
                elem->mc = 0;
                elem->m10 = 0;
            }
        }
        m_size = newSize;
    }

    __forceinline void clearCells()
    {
        for (int i = 0; i < m_size; ++i)
        {
            Entry* e = &m_data[i];
            e->m0 = 0;
            e->mc = 0;
            e->m10 = 0;
        }
    }
};

struct SpaceSplitter
{
    uint8_t pad0[0x20];
    int m20;
};

struct World
{
    uint8_t pad0[0x170];
    SpaceSplitter* m_spaceSplitter;
    uint8_t pad178[0x90];
    uint8_t m_contactCachingEnabled;
};

struct StepInput
{
    uint8_t pad0[0x10];
    int m_numCpuThreads;
    int m_numSpuThreads;
};

struct ThreadContext
{
    uint8_t pad0[0x3e0];
};

struct SimulationContext
{
    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    ThreadContext m_threadContexts[12];
    CommandGrid m_commandGrid;
    uint8_t pad2ea0[0x100];
    void* m_deferredCommandStreamAllocator;

    void FUN_141774f50(World* world, const StepInput& stepInfo, void* tempAllocator);
};

void FUN_14176b1e0(ThreadContext*, World*, CommandGrid*, void*, int, bool, bool);

void SimulationContext::FUN_141774f50(World* world, const StepInput& stepInfo, void* tempAllocator)
{
    int numSpu = stepInfo.m_numSpuThreads;
    int numCpu = stepInfo.m_numCpuThreads;
    m_numCpuThreads = numCpu;
    m_numSpuThreads = stepInfo.m_numSpuThreads;
    m_taskGraph = 0;

    int numCells = world->m_spaceSplitter->m20;
    int totalThreads = numSpu + numCpu;
    m_commandGrid.setSize(numCells);
    m_commandGrid.clearCells();

    for (int i = 0; i < totalThreads; ++i)
    {
        FUN_14176b1e0(&m_threadContexts[i], world, &m_commandGrid, tempAllocator, i, i < stepInfo.m_numCpuThreads, world->m_contactCachingEnabled != 0);
    }
    m_deferredCommandStreamAllocator = 0;
}
}   // namespace f4m_141774f50
