// src/f4staging/f4blk_1419c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419cd010
namespace f4m_1419cd010 {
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

void FUN_1419cd010(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419cd010

// @f4 0x1419cd060
namespace f4m_1419cd060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419ccf00(void* self);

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

hkObj* target_1419cd060(hkObj* self, uint32_t flags) {
    FUN_1419ccf00(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419cd060

// @f4 0x1419cd0c0
namespace f4m_1419cd0c0 {
// src: PC_PDB_2019 0x1419cd0c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkArray_hkbEventSequencedData_hkContainerHeapAll_65c5
{
    hkArray_hkbEventSequencedData_hkContainerHeapAll_65c5() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbRealVariableSequencedData_hkContainer_5e13
{
    hkArray_hkbRealVariableSequencedData_hkContainer_5e13() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbBoolVariableSequencedData_hkContainer_3b82
{
    hkArray_hkbBoolVariableSequencedData_hkContainer_3b82() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbIntVariableSequencedData_hkContainerH_a72
{
    hkArray_hkbIntVariableSequencedData_hkContainerH_a72() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkRefPtr_hkbSequenceStringData
{
    hkRefPtr_hkbSequenceStringData() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbSymbolIdMap
{
    hkRefPtr_hkbSymbolIdMap() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbSymbolIdMap_B0
{
    hkRefPtr_hkbSymbolIdMap_B0() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator_C8
{
    hkArray_int_hkContainerHeapAllocator_C8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator_D8
{
    hkArray_int_hkContainerHeapAllocator_D8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator_E8
{
    hkArray_int_hkContainerHeapAllocator_E8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

class hkbSequence : public hkbModifier
{
public:
    hkbSequence();

    hkArray_hkbEventSequencedData_hkContainerHeapAll_65c5 m_eventSequencedData;   // 58 hkArray<hkbEventSequencedData *,hkContainerHeapAllocator>
    hkArray_hkbRealVariableSequencedData_hkContainer_5e13 m_realVariableSequencedData;   // 68 hkArray<hkbRealVariableSequencedData *,hkContainerHeapAllocator>
    hkArray_hkbBoolVariableSequencedData_hkContainer_3b82 m_boolVariableSequencedData;   // 78 hkArray<hkbBoolVariableSequencedData *,hkContainerHeapAllocator>
    hkArray_hkbIntVariableSequencedData_hkContainerH_a72 m_intVariableSequencedData;   // 88 hkArray<hkbIntVariableSequencedData *,hkContainerHeapAllocator>
    int m_enableEventId;   // 98
    int m_disableEventId;   // 9C
    hkRefPtr_hkbSequenceStringData m_stringData;   // A0 hkRefPtr<hkbSequenceStringData>
    hkRefPtr_hkbSymbolIdMap m_variableIdMap;   // A8 hkRefPtr<hkbSymbolIdMap>
    hkRefPtr_hkbSymbolIdMap_B0 m_eventIdMap;   // B0 hkRefPtr<hkbSymbolIdMap>
    hkArray_int_hkContainerHeapAllocator m_nextSampleEvents;   // B8 hkArray<int,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator_C8 m_nextSampleReals;   // C8 hkArray<int,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator_D8 m_nextSampleBools;   // D8 hkArray<int,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator_E8 m_nextSampleInts;   // E8 hkArray<int,hkContainerHeapAllocator>
    float m_time;   // F8
    hkBool m_isEnabled;   // FC hkBool
};

hkbSequence::hkbSequence()
    : hkbModifier((hkbNodeType)0x62), m_eventSequencedData(), m_realVariableSequencedData(), m_boolVariableSequencedData(), m_intVariableSequencedData(), m_enableEventId((int)0xffffffff), m_disableEventId((int)0xffffffff), m_stringData(), m_variableIdMap(), m_eventIdMap(), m_nextSampleEvents(), m_nextSampleReals(), m_nextSampleBools(), m_nextSampleInts(), m_time(0.0f), m_isEnabled()
{
}
}   // namespace f4m_1419cd0c0

// @f4 0x1419cda90
namespace f4m_1419cda90 {
class hkbContext;
class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    class hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
    hkBool m_enable, m_padModifier[3];
};
class hkbSequence : public hkbModifier {
    hkArray<class hkbEventSequencedData*> m_eventSequencedData;
    hkArray<class hkbRealVariableSequencedData*> m_realVariableSequencedData;
    hkArray<class hkbBoolVariableSequencedData*> m_boolVariableSequencedData;
    hkArray<class hkbIntVariableSequencedData*> m_intVariableSequencedData;
    int m_enableEventId, m_disableEventId;
    class hkbSequenceStringData* m_stringData;
    class hkbSymbolIdMap *m_variableIdMap, *m_eventIdMap;
    hkArray<int> m_nextSampleEvents, m_nextSampleReals, m_nextSampleBools, m_nextSampleInts;
    float m_time;
    hkBool m_isEnabled;
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x1419cda90
void hkbSequence::activate(const hkbContext& context)
{
    m_time = 0.0f;
    m_isEnabled = m_enableEventId == -1;
    {
        const int count = m_eventSequencedData.getSize();
        m_nextSampleEvents.reserveExactly(count);
        m_nextSampleEvents.setSize(count);
        hkString::memSet4(m_nextSampleEvents.begin(), 0, count);
    }
    {
        const int count = m_realVariableSequencedData.getSize();
        m_nextSampleReals.reserveExactly(count);
        m_nextSampleReals.setSize(count);
        hkString::memSet4(m_nextSampleReals.begin(), 0, count);
    }
    {
        const int count = m_boolVariableSequencedData.getSize();
        m_nextSampleBools.reserveExactly(count);
        m_nextSampleBools.setSize(count);
        hkString::memSet4(m_nextSampleBools.begin(), 0, count);
    }
    {
        const int count = m_intVariableSequencedData.getSize();
        m_nextSampleInts.reserveExactly(count);
        m_nextSampleInts.setSize(count);
        hkString::memSet4(m_nextSampleInts.begin(), 0, count);
    }
}
}   // namespace f4m_1419cda90

// @f4 0x1419cdcd0
namespace f4m_1419cdcd0 {
// src: PC_PDB_2019 0x1419cdcd0

class hkbContext;
class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void __first_virtual_table_function__();
    virtual void unk10();
    virtual void deleteThisReferencedObject();
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
};

class hkbEventBase
{
public:
    int m_id;
    char m_pad04[12];
};

class hkbEvent : public hkbEventBase
{
public:
    void* m_sender;
};

class hkbSequence
{
public:
    virtual ~hkbSequence();
    virtual void handleEvent(hkbContext const& context, hkbEvent e);

    char m_pad08[0x90];
    int m_enableEventId;
    int m_disableEventId;
    char m_padA0[0x10];
    hkbSymbolIdMap* m_eventIdMap;
    char m_padB8[0x40];
    float m_time;
    bool m_isEnabled;
    char m_padFD[3];
};

void hkbSequence::handleEvent(hkbContext const& context, hkbEvent e)
{
    int eventId = m_eventIdMap ? m_eventIdMap->getInternal(e.m_id) : e.m_id;

    if (!m_isEnabled && m_enableEventId == eventId)
    {
        m_isEnabled = true;
        m_time = 0.0f;
    }
    else if (m_isEnabled && m_disableEventId == eventId)
    {
        m_isEnabled = false;
    }
}
}   // namespace f4m_1419cdcd0

// @f4 0x1419cdd40
namespace f4m_1419cdd40 {
struct SequenceEvent {
  virtual void reserved0() = 0;
  virtual void reserved1() = 0;
  virtual void reserved2() = 0;
  virtual void reserved3() = 0;
  virtual void update(int64_t *seq, int64_t *evt, float time, int64_t name, uint64_t a5, uint64_t a6, uint64_t a7) = 0;
};

void FUN_1419cdd40(int64_t argument1,int64_t *argument2,float argument3)
{
  int64_t *value1;
  int value2;
  int64_t value3;
  int value4;
  int64_t value5;

  if (*(char *)(argument1 + 0xfc) != '\0') {
    value3 = argument2[4];
    if (value3 == 0) {
      value3 = *(int64_t *)(*argument2 + 0xb8);
    }
    value4 = 0;
    value2 = 0;
    *(float *)(argument1 + 0xf8) = argument3 + *(float *)(argument1 + 0xf8);
    if (0 < *(int *)(argument1 + 0x60)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x58));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 0xb8) + (int64_t)value2 * 4));
        value2 = value2 + 1;
        value5 = value5 + 8;
      } while (value2 < *(int *)(argument1 + 0x60));
    }
    value2 = 0;
    if (0 < *(int *)(argument1 + 0x70)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x68));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 200) + (int64_t)value2 * 4));
        value2 = value2 + 1;
        value5 = value5 + 8;
      } while (value2 < *(int *)(argument1 + 0x70));
    }
    value2 = 0;
    if (0 < *(int *)(argument1 + 0x80)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x78));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 0xd8) + (int64_t)value2 * 4));
        value2 = value2 + 1;
        value5 = value5 + 8;
      } while (value2 < *(int *)(argument1 + 0x80));
    }
    if (0 < *(int *)(argument1 + 0x90)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x88));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 0xe8) + (int64_t)value4 * 4));
        value4 = value4 + 1;
        value5 = value5 + 8;
      } while (value4 < *(int *)(argument1 + 0x90));
    }
  }
  return;
}
}   // namespace f4m_1419cdd40

// @f4 0x1419cdf70
namespace f4m_1419cdf70 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1419cd1d0(uint64_t, uint64_t);

void FUN_1419cdf70(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x100));
  if (value1 == 0) {
    return;
  }
  FUN_1419cd1d0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1419cdf70

// @f4 0x1419cdfc0
namespace f4m_1419cdfc0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

struct hkContainerHeapAllocator;

template <typename T, typename ALLOCATOR>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray(hkFinishLoadedObjectFlag flag)
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct hkbSymbolIdMap;

template <typename T>
struct hkRefPtr
{
    T* m_pointer;

    hkRefPtr(hkFinishLoadedObjectFlag flag)
        : m_pointer(nullptr)
    {
    }
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_58[0x58 - 0x44];
};

class hkbSequence : public hkbNode
{
public:
    hkbSequence(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding58_A8[0xa8 - 0x58];
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleEvents;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleReals;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleBools;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleInts;
};

// src: PC_PDB_2019 0x1419cdfc0
hkbSequence::hkbSequence(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
    , m_variableIdMap(flag)
    , m_eventIdMap(flag)
    , m_nextSampleEvents(flag)
    , m_nextSampleReals(flag)
    , m_nextSampleBools(flag)
    , m_nextSampleInts(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x62;
    }
}
}   // namespace f4m_1419cdfc0
