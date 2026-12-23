// src/f4staging/f4blk_141ed0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141ed4000
namespace f4m_141ed4000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    int m74; // +0x74
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142e9ea78[];
extern unsigned char DAT_14382a4d0[];
void FUN_14171ccb0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141ed4000(Object* apArg1)
{
    apArg1->m0 = DAT_142e9ea78;
    int value = (&apArg1->m74)[0];
    apArg1->m70 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m68, value & 0x3fffffff);
    }
    apArg1->m68 = 0;
    (&apArg1->m74)[0] = 0x80000000;
    if (apArg1->m60 != 0)
    {
        HkRemoveReference(apArg1->m60);
    }
    apArg1->m60 = 0;
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141ed4000

// @f4 0x141ed40c0
namespace f4m_141ed40c0 {
// Behavior graph: sizes the per-range activity flags when the modifier is activated.

// src: Havok (class name)
class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
struct hkArrayUtil {
    // src: PC_PDB_2019
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int elemSize);
};

// src: Havok (class name)
struct hkBool {
    char m_bool;  // src: Havok
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newCap = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newCap, sizeof(T));
        }
        return hkResult(0);
    }

    hkResult reserveExactly(int n)
    {
        if (getCapacity() < n) {
            return hkArrayUtil::_reserve(Allocator::get(), this, n, sizeof(T));
        }
        return hkResult(0);
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    void setSize(int n, const T& fill)
    {
        reserve(n);
        const int numToAssign = n - m_size;
        T* dst = m_data + m_size;
        for (int i = 0; i < numToAssign; ++i) {
            dst[i] = fill;
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t unk08;
    uint32_t unk0C;
};

// src: Havok (class name)
class hkbContext;

// src: Havok (class name)
class hkbBindable : public hkReferencedObject {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: Havok (class name)
class hkbNode : public hkbBindable {
public:
    virtual void activate(const hkbContext& context);

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: Havok (class name)
class hkbModifier : public hkbNode {
public:
    uint64_t unk48;
    uint64_t unk50;
};

// src: Havok (class name)
class hkbEventRangeData;

// src: Havok (class name)
class hkbEventRangeDataArray : public hkReferencedObject {
public:
    hkArray<hkbEventRangeData> m_eventData;  // src: Havok
};

// src: Havok (class name)
class hkbEventsFromRangeModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ed40c0
    virtual void activate(const hkbContext& context);

    float m_inputValue;                       // src: Havok
    float m_lowerBound;                       // src: Havok
    hkbEventRangeDataArray* m_eventRanges;    // src: Havok
    hkArray<hkBool> m_wasActiveInPreviousFrame;  // src: Havok
};

// src: PC_PDB_2019 0x141ed40c0
void hkbEventsFromRangeModifier::activate(const hkbContext& context)
{
    if (m_eventRanges) {
        const int numRanges = m_eventRanges->m_eventData.getSize();
        hkBool notActive = { false };
        m_wasActiveInPreviousFrame.setSize(0);
        m_wasActiveInPreviousFrame.reserveExactly(numRanges);
        m_wasActiveInPreviousFrame.setSize(numRanges, notActive);
    }
}
}   // namespace f4m_141ed40c0

// @f4 0x141ed41c0
namespace f4m_141ed41c0 {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void FUN_14164a090(void *, const hkbEvent &);
class hkbCharacter {
public:
  char m_characterData[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
struct hkbEventRangeData {
  float m_upperBound;
  char m_padA[4];
  hkbEventProperty m_event;
  char m_eventMode;
  char m_padB[7];
};
class hkbEventRangeDataArray : public hkReferencedObject {
public:
  hkArray<hkbEventRangeData> m_eventData;
};
class hkbEventsFromRangeModifier : public hkbModifier {
public:
  float m_inputValue;
  float m_lowerBound;
  hkbEventRangeDataArray *m_eventRanges;
  hkArray<hkBool> m_wasActiveInPreviousFrame;
  virtual void update(const hkbContext &, float);
};

static __forceinline void sendEventProperty(const hkbContext &context, hkbEventQueue *queue, const hkbNode *node, const hkbEventProperty &prop)
{
  hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
  hkbBehaviorGraph *root = context.root();
  hkbNode *sender = root->getNodeTemplate(node);
  hkbEvent event = {prop.m_id, prop.m_payload, sender};
  if (map)
    event.m_id = map->getExternalId(prop.m_id);
  FUN_14164a090(queue, event);
}

// src: PC_PDB_2019 0x141ed41c0
void hkbEventsFromRangeModifier::update(const hkbContext &context, float timestep)
{
  if (m_eventRanges && m_eventRanges->m_eventData.getSize() > 0) {
    const bool lowerOk = !(m_lowerBound > m_inputValue);
    bool found = false;
    for (int i = 0; i < m_eventRanges->m_eventData.getSize(); ++i) {
      const hkbEventRangeData &range = m_eventRanges->m_eventData[i];
      if (range.m_upperBound >= m_inputValue && lowerOk && !found) {
        if (range.m_eventMode == 1 || (!m_wasActiveInPreviousFrame[i] && range.m_eventMode == 0)) {
          if (range.m_event.m_id != -1) {
            hkbEventQueue *queue = context.events();
            sendEventProperty(context, queue, this, range.m_event);
          }
        }
        m_wasActiveInPreviousFrame[i] = true;
        found = true;
      } else {
        m_wasActiveInPreviousFrame[i] = false;
      }
    }
  }
}
}   // namespace f4m_141ed41c0

// @f4 0x141ed4350
namespace f4m_141ed4350 {
extern const char DAT_142e9eb50[];   // error: first upper bound below lower bound
extern const char DAT_142e9eba0[];   // error: upper bounds not increasing
class hkStringPtr { public: hkStringPtr& operator=(const char* s); const char* m_stringAndFlag; };
class hkbCharacter;
struct hkbEventRangeData { float m_upperBound; uint32_t unk04; uint64_t unk08; uint64_t unk10; uint64_t unk18; };
class hkbEventRangeDataArray {
public:
    uint64_t unk00;
    uint64_t unk08;
    hkbEventRangeData* m_eventData;   // 10 (hkArray)
    int m_size;                       // 18
    int m_capacityAndFlags;           // 1c
};
class hkbEventsFromRangeModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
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
    uint32_t unk58;
    float m_lowerBound;                        // 5c
    hkbEventRangeDataArray* m_eventRanges;     // 60
};

// src: PC_PDB_2019 0x141ed4350
bool hkbEventsFromRangeModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const {
    if (m_eventRanges) {
        for (int i = 0; i < m_eventRanges->m_size; i++) {
            if (i == 0) {
                if (m_lowerBound >= m_eventRanges->m_eventData[0].m_upperBound) {
                    errorString = DAT_142e9eb50;
                    return false;
                }
            } else if (m_eventRanges->m_eventData[i].m_upperBound <= m_eventRanges->m_eventData[i - 1].m_upperBound) {
                errorString = DAT_142e9eba0;
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141ed4350

// @f4 0x141ed43f0
namespace f4m_141ed43f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed3f60(uint64_t, uint64_t);

void FUN_141ed43f0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  if (value1 == 0) {
    return;
  }
  FUN_141ed3f60((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed43f0

// @f4 0x141ed4440
namespace f4m_141ed4440 {
// src: PC_PDB_2019 0x141ed4440 hkbEventsFromRangeModifier::hkbEventsFromRangeModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbEventsFromRangeModifier : public hkbModifier {
public:
  virtual ~hkbEventsFromRangeModifier();
  char pad3[0x10];      // 0x58 inputValue, lowerBound, eventRanges
  void* m_wasActiveData; // 0x68
  int m_wasActiveSize;   // 0x70
  uint32_t m_wasActiveCap; // 0x74
  hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag f);
};
hkbEventsFromRangeModifier::hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  m_wasActiveData = 0;
  m_wasActiveSize = 0;
  m_wasActiveCap = 0x80000000;
  if (f.m_finishing) m_flagByte = 0x4a;
}
}   // namespace f4m_141ed4440

// @f4 0x141ed4490
namespace f4m_141ed4490 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value - 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                vfn2();
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

struct hkbEventBase
{
    int m_id;
    hkbEventPayload* m_payload;

    __declspec(nothrow) hkbEventBase() : m_id(0), m_payload(nullptr) {}

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

class hkbEventProperty : public hkbEventBase
{
public:
    __declspec(nothrow) hkbEventProperty() : hkbEventBase() {}
    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other) {}
};

struct hkbEventRangeData
{
    float m_upperBound;
    hkbEventProperty m_event;
    signed char m_eventMode;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141ed4490
template <>
void hkArrayUtil::constructWithArray<hkbEventRangeData>(
    hkbEventRangeData* t, int n, const hkbEventRangeData* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbEventRangeData(tcopy[i]);
}
}   // namespace f4m_141ed4490

// @f4 0x141ed4620
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed4620 {
// src: PC_PDB_2019 0x141ed4620
// hkbEventRangeData::hkbEventRangeData(const hkbEventRangeData&) (hkbEventsFromRangeModifier.cpp): the implicit copy
// constructor; the event's payload is shared through its reference count.

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void addReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

#define HK_FORCE_INLINE __forceinline

// src: Havok (hkRefPtr<T>; its members are HK_FORCE_INLINE in Havok's hkRefPtr.h)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}

    HK_FORCE_INLINE void operator=(const hkRefPtr& rp) { *this = rp.m_pntr; }

    HK_FORCE_INLINE void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: Havok (hkbEventPayload)
class hkbEventPayload : public hkReferencedObject
{
};

// src: Havok (hkbEventBase)
class hkbEventBase
{
public:
    HK_FORCE_INLINE explicit hkbEventBase(int id) { m_id = id; }

    int m_id;                              // 00
    hkRefPtr<hkbEventPayload> m_payload;   // 08
};

// src: PC_PDB_2019 (hkbEventProperty)
class hkbEventProperty : public hkbEventBase
{
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& ep) : hkbEventBase(ep.m_id) { m_payload = ep.m_payload; }
};

// src: Havok (hkEnum<ENUM, STORAGE>)
template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

// src: PC_PDB_2019 (hkbEventRangeData)
struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    hkbEventRangeData(const hkbEventRangeData& __that);

    float m_upperBound;                                  // 00
    hkbEventProperty m_event;                            // 08
    hkEnum<EventRangeMode, signed char> m_eventMode;     // 18
};

hkbEventRangeData::hkbEventRangeData(const hkbEventRangeData& __that)
    : m_upperBound(__that.m_upperBound), m_event(__that.m_event), m_eventMode(__that.m_eventMode)
{
}
}   // namespace f4m_141ed4620
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed46e0
namespace f4m_141ed46e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141ed46e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ed46e0();
};

hkRefPtr_141ed46e0::~hkRefPtr_141ed46e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141ed46e0

// @f4 0x141ed4740
namespace f4m_141ed4740 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed4740(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed4740

// @f4 0x141ed4770
namespace f4m_141ed4770 {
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

void FUN_141ed4770(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed4770

// @f4 0x141ed4910
namespace f4m_141ed4910 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141ed4910(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_141ed4910

// @f4 0x141ed4a00
namespace f4m_141ed4a00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ed4000(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ed4a00(hkObj* self, uint32_t flags) {
    FUN_141ed4000(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed4a00

// @f4 0x141ed4a60
namespace f4m_141ed4a60 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141ed4a60
{
    uint32_t value;
};

struct HashTable_141ed4a60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot_141ed4a60* FUN_141ed4a60(HashTable_141ed4a60* table, HashSlot_141ed4a60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ed4a60

// @f4 0x141ed4ab0
namespace f4m_141ed4ab0 {
// src: placeholder name FUN_141ed4ab0 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141ed4ab0 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141ed4ab0(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141ed4ab0::FUN_141ed4ab0(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 1);
    return hkResult(0);
}
}   // namespace f4m_141ed4ab0

// @f4 0x141ed4b00
namespace f4m_141ed4b00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ed4b00 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ed4b00
template <>
void hkArrayBase<Elem_141ed4b00>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ed4b00)));
    }
    m_size = n;
}
}   // namespace f4m_141ed4b00

// @f4 0x141ed4da0
namespace f4m_141ed4da0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    hkResult reserveExactly(int n);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkBool { public: char m_bool; };

// src: PC_PDB_2019 0x141ed4da0
template <>
hkResult hkArray<hkBool, hkContainerHeapAllocator>::reserveExactly(int n) {
    if (this->getCapacity() < n)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(hkBool));
    return hkResult(0);
}
}   // namespace f4m_141ed4da0

// @f4 0x141ed4df0
namespace f4m_141ed4df0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141ed4df0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141ed4df0 {
    uint8_t unk00[1];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ed4df0
template <>
void hkArray<Elem_141ed4df0, Alloc_141ed4df0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ed4df0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ed4df0)));
    }
    m_size = n;
}
}   // namespace f4m_141ed4df0

// @f4 0x141ed4e60
namespace f4m_141ed4e60 {
typedef short hkInt16;
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

enum hkbNodeType
{
	HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER = 0x67
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
	hkbExtractRagdollPoseModifier();

	hkInt16 m_poseMatchingBone0;
	hkInt16 m_poseMatchingBone1;
	hkInt16 m_poseMatchingBone2;
	hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4e60
hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier() :
	hkbModifier(HKB_NODE_TYPE_EXTRACT_RAGDOLL_POSE_MODIFIER),
	m_poseMatchingBone0(-1),
	m_poseMatchingBone1(-1),
	m_poseMatchingBone2(-1),
	m_enableComputeWorldFromModel(false)
{
}
}   // namespace f4m_141ed4e60

// @f4 0x141ed4eb0
namespace f4m_141ed4eb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned short m58; // +0x58
    unsigned short m5a; // +0x5a
    unsigned short m5c; // +0x5c
    unsigned char m5e; // +0x5e
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9ebf8[];
void FUN_1418bb5a0(void*, void*);

void* FUN_141ed4eb0(Object* apArg1, Object2* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9ebf8;
    apArg1->m58 = apArg2->m58;
    apArg1->m5a = apArg2->m5a;
    apArg1->m5c = apArg2->m5c;
    apArg1->m5e = apArg2->m5e;
    return apArg1;
}
}   // namespace f4m_141ed4eb0

// @f4 0x141ed4f20
namespace f4m_141ed4f20 {
class hkbCharacter;
class hkbNodeInfo;

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};

class hkbExtractRagdollPoseModifier : public hkbModifier
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkInt16 m_poseMatchingBone0;
    hkInt16 m_poseMatchingBone1;
    hkInt16 m_poseMatchingBone2;
    hkBool m_enableComputeWorldFromModel;
};

// src: PC_PDB_2019 0x141ed4f20
bool hkbExtractRagdollPoseModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (m_enableComputeWorldFromModel || (bindingSet && bindingSet->findBindingByMemberPath("enableComputeWorldFromModel")))
    {
        const bool bone0Set = (m_poseMatchingBone0 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone0"));
        const bool bone1Set = (m_poseMatchingBone1 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone1"));
        const bool bone2Set = (m_poseMatchingBone2 >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("poseMatchingBone2"));
        const int numBonesSet = int(bone0Set) + int(bone1Set) + int(bone2Set);
        if (numBonesSet > 0)
        {
            if (numBonesSet < 3)
            {
                errorString = "You must specify all three pose matching bones.";
                return false;
            }
            if ((m_poseMatchingBone0 != -1 && m_poseMatchingBone0 == m_poseMatchingBone1) ||
                (m_poseMatchingBone1 != -1 && m_poseMatchingBone1 == m_poseMatchingBone2) ||
                (m_poseMatchingBone2 != -1 && m_poseMatchingBone2 == m_poseMatchingBone0))
            {
                errorString = "Each pose matching bone must be unique.";
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141ed4f20
