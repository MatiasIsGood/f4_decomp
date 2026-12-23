// src/f4staging/f4blk_141ed0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ed00b0
namespace f4m_141ed00b0 {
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

class hkbNode
{
public:
    virtual ~hkbNode();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();

    char pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();
};

struct hkbCharacter
{
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

struct hkbContext
{
    hkbCharacter* m_character;              // 0x00
    hkbBehaviorGraph* m_rootBehavior;       // 0x08
};

struct ActiveTransitionInfo
{
    hkbNode* m_transitionEffect;            // 0x00
    char pad08[0x20];
};

template <class T>
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return ((T*)m_data)[i]; }
};

class hkbDockingGenerator : public hkbNode
{
public:
    virtual void updateSync(const hkbContext& context);

    char pad80[0x38];
    hkbNode* m_child;               // 0xb8
};

// src: PC_PDB_2019 0x141ed00b0
void hkbDockingGenerator::updateSync(const hkbContext& context)
{
    hkbBehaviorGraph* graph = context.m_rootBehavior;
    if (!graph)
        graph = context.m_character->m_behaviorGraph;
    hkbNode* node = graph->getNodeClone(m_child);
    hkbGeneratorSyncInfo* source = node->m_syncInfo;
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    hkbGeneratorSyncInfo* dest = m_syncInfo;
    FUN_1416550a0(dest, source, 0xa8);
    dest->m_isSyncing = false;
}
}   // namespace f4m_141ed00b0

// @f4 0x141ed0140
namespace f4m_141ed0140 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141ed0140()
{
    return true;
}
}   // namespace f4m_141ed0140

// @f4 0x141ed0540
namespace f4m_141ed0540 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x38];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb890
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbDockingGenerator : public hkbGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    char pad88[0xe0 - 0x88];
};

// src: PC_PDB_2019 0x141ed0540
hkbDockingGenerator::hkbDockingGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xb;
}
}   // namespace f4m_141ed0540

// @f4 0x141ed0600
namespace f4m_141ed0600 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void FUN_1418a4df0(void*);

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

void FUN_141ed0600(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        HkRemoveReference(apArg1->mb8);
    }
    apArg1->mb8 = 0;
    FUN_1418a4df0(apArg1);
}
}   // namespace f4m_141ed0600

// @f4 0x141ed0660
namespace f4m_141ed0660 {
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

void FUN_141ed0660(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed0660

// @f4 0x141ed0690
namespace f4m_141ed0690 {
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

void FUN_141ed0690(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed0690

// @f4 0x141ed09a0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed09a0 {
#define HK_FORCE_INLINE __forceinline

// src: PC_PDB_2019 0x141ed09a0
// hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier()
// (Havok/Behavior/Behavior/Modifier/EvaluateExpression/hkbEvaluateExpressionModifier.cpp):
// builds the modifier node, then gives it a fresh, empty expression array.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) throw();
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class __declspec(novtable) hkReferencedObject
{
public:
    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    hkReferencedObject() : m_countAndSize(0xffff0001) {}
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    HK_FORCE_INLINE void removeReference() const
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
        mutable long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkArray: data, size, capacity and flags)
template <class T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hkbExpressionDataArray)
class hkbExpressionDataArray : public hkReferencedObject
{
public:
    struct hkbExpressionData;

    hkbExpressionDataArray() {}
    virtual ~hkbExpressionDataArray();

    hkArray<hkbExpressionData> m_expressionsData;   // 10
};

class hkbCompiledExpressionSet;

// src: Havok (hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_EVALUATE_EXPRESSION_MODIFIER = 0x49,
};

// src: PC_PDB_2019 (hkbNode, reduced)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    unsigned __int64 m_userData;   // 30
    char unk38[0x50 - 0x38];
};

// src: PC_PDB_2019 (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: PC_PDB_2019 (hkbEvaluateExpressionModifier)
class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData;

    hkbEvaluateExpressionModifier() throw();
    virtual ~hkbEvaluateExpressionModifier();

    hkRefPtr<hkbExpressionDataArray> m_expressions;                  // 58
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;      // 60
    hkArray<InternalExpressionData> m_internalExpressionsData;       // 68
};

hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier() throw()
    : hkbModifier(HKB_NODE_TYPE_EVALUATE_EXPRESSION_MODIFIER)
{
    m_userData |= 2;
    m_expressions.setAndDontIncrementRefCount(new hkbExpressionDataArray());
}
}   // namespace f4m_141ed09a0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed0bb0
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace f4m_141ed0bb0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

class hkbNode;
class hkbEventPayload : public hkReferencedObject {};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
struct hkbEvent {
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventQueue {};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  hkbNode *getNodeTemplate(const hkbNode *) const throw();
};
class hkbCharacter {
public:
  char m_characterData[128];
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

extern void FUN_14164a090(void *self, const hkbEvent &element) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  bool evaluateExpression(const hkbContext &context, int expressionIndex, float &result) const throw();
};

struct hkbExpressionData {
  enum ExpressionEventMode { EVENT_MODE_SEND_ONCE, EVENT_MODE_SEND_ON_TRUE, EVENT_MODE_SEND_ON_FALSE_TO_TRUE, EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE };
  hkStringPtr m_expression;
  hkInt32 m_assignmentVariableIndex;
  hkInt32 m_assignmentEventIndex;
  hkEnum<ExpressionEventMode, hkInt8> m_eventMode;
  hkBool m_raisedEvent;
  hkBool m_wasTrueInPreviousFrame;
};
class hkbExpressionDataArray : public hkReferencedObject {
public:
  hkArray<hkbExpressionData> m_expressionsData;
};

extern void FUN_141ed1ac0(int variableIndex, const hkbContext &context, float variableValue) throw();

class hkbEvaluateExpressionModifier : public hkReferencedObject {
public:
  virtual void update(const hkbContext &context, float timestep) throw();
  char m_pad[0x48];
  hkRefPtr<hkbExpressionDataArray> m_expressions;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x141ed0bb0
void hkbEvaluateExpressionModifier::update(const hkbContext &context, float timestep) throw() {
  if (m_expressions && !m_expressions->m_expressionsData.isEmpty()) {
    TIMER_INTERN("TthkbEvaluateExpressionModifier::update")
    hkbEventQueue *queue = context.events();
    for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
      float result = 0.0f;
      TIMER_INTERN("TtevaluateExpression")
      bool ok = m_compiledExpressionSet->evaluateExpression(context, i, result);
      TIMER_INTERN(DAT_142c630d0)
      if (ok) {
        TIMER_INTERN("TtsetVariableValue")
        if (m_expressions->m_expressionsData[i].m_assignmentVariableIndex != -1)
          FUN_141ed1ac0(m_expressions->m_expressionsData[i].m_assignmentVariableIndex, context, result);
        TIMER_INTERN(DAT_142c630d0)
        TIMER_INTERN("Ttsend event")
        hkbExpressionData &data = m_expressions->m_expressionsData[i];
        int eventId = m_expressions->m_expressionsData[i].m_assignmentEventIndex;
        const hkEnum<hkbExpressionData::ExpressionEventMode, hkInt8> mode = data.m_eventMode;
        if (eventId != -1) {
          bool send = false;
          if (mode == hkbExpressionData::EVENT_MODE_SEND_ONCE)
            send = !data.m_raisedEvent && result > 0.0f;
          else if (mode == hkbExpressionData::EVENT_MODE_SEND_ON_TRUE) {
            if (result > 0.0f)
              send = true;
            else
              send = false;
          } else if (mode == hkbExpressionData::EVENT_MODE_SEND_ON_FALSE_TO_TRUE)
            send = !data.m_wasTrueInPreviousFrame && result > 0.0f;
          else if (mode == hkbExpressionData::EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE)
            send = data.m_raisedEvent || result > 0.0f;
          if (send) {
            hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
            hkbBehaviorGraph *root = context.root();
            hkbEvent event;
            event.m_id = eventId;
            event.m_payload = 0;
            event.m_sender = root->getNodeTemplate(reinterpret_cast<hkbNode *>(this));
            if (map)
              event.m_id = map->getExternalId(eventId);
            FUN_14164a090(queue, event);
            data.m_raisedEvent = 1;
          }
        }
        data.m_wasTrueInPreviousFrame = result > 0.0f;
        TIMER_INTERN(DAT_142c630d0)
      }
    }
    TIMER_INTERN(DAT_142c630d0)
  }
}
}   // namespace f4m_141ed0bb0
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")

// @f4 0x141ed0f90
namespace f4m_141ed0f90 {
// The context the behaviour graph activates a modifier in.
class hkbContext;

// One expression of an evaluate-expression modifier.
struct hkbExpressionData
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint8_t unk10;                   // 0x10
    uint8_t m_assignmentType;        // 0x11
    uint8_t m_falloffType;           // 0x12
    uint8_t unk13;                   // 0x13
    uint32_t unk14;                  // 0x14
};

// The expression array of the modifier: its block, its element count.
struct hkbExpressionDataArray
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    hkbExpressionData* m_pData;      // 0x10
    uint32_t m_uiSize;               // 0x18
    uint32_t m_uiCapacity;           // 0x1c
};

// src: PC_PDB_2019 0x141ed0f90 (Havok/Behavior/Behavior/Modifier/EvaluateExpression/hkbEvaluateExpressionModifier.cpp)
class hkbEvaluateExpressionModifier
{
public:
    virtual void activate(hkbContext const& context);

    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t unk20;                  // 0x20
    uint64_t unk28;                  // 0x28
    uint64_t unk30;                  // 0x30
    uint64_t unk38;                  // 0x38
    uint64_t unk40;                  // 0x40
    uint64_t unk48;                  // 0x48
    uint64_t unk50;                  // 0x50
    hkbExpressionDataArray* m_pExpressions;   // 0x58
};

// Every expression starts out with no assignment type and no falloff type.
void hkbEvaluateExpressionModifier::activate(hkbContext const& context)
{
    if (!m_pExpressions)
        return;
    const int iCount = m_pExpressions->m_uiSize;
    for (int i = 0; i < iCount; ++i) {
        hkbExpressionData& expr = m_pExpressions->m_pData[i];
        expr.m_assignmentType = 0;
        expr.m_falloffType = 0;
    }
}
}   // namespace f4m_141ed0f90

// @f4 0x141ed0fd0
namespace f4m_141ed0fd0 {
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
inline hkMemoryAllocator &getTempAllocator() throw() { return DAT_14382a4c8; }

class StrBuf;
extern void FUN_14175b8e0(StrBuf *self, const hkStringPtr &s) throw();
class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  explicit StrBuf(const hkStringPtr &s) throw() { FUN_14175b8e0(this, s); }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct hkStringMapOperations {};
template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  void insert(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};
template <class V, class A> class hkStringMap {
public:
  hkStringMap() throw() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) throw() { m_map.insert((hkUlong)key, (hkUlong)val); }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

class hkbContext;
extern bool FUN_141ed17c0(StrBuf &expression, StrBuf &errorStr, int &assignmentEventIndex,
                          int &assignmentVariableIndex, const hkbContext *context,
                          const hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap) throw();
extern bool FUN_141a62e30(void *self, const char *expression, void *varNameToIdMap, void *characterPropertyNameToIdMap,
                          StrBuf &errorStr) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbCompiledExpressionSet() throw();
  bool addExpression(const char *expression, hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap,
                     hkStringMap<int, hkContainerHeapAllocator> *characterPropertyNameToIdMap, StrBuf &errorStr) throw() {
    return FUN_141a62e30(this, expression, varNameToIdMap, characterPropertyNameToIdMap, errorStr);
  }
  char m_pad[0x38 - 0x10];
};

struct hkbBehaviorGraphStringData {
  char m_pad[0x30];
  hkArray<hkStringPtr> m_variableNames;
  hkArray<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
  char m_pad[0x68];
  hkbBehaviorGraphStringData *m_stringData;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
};
class hkbContext {
public:
  char m_pad[0x10];
  hkbBehaviorGraph *m_behavior;
};

struct hkbExpressionData {
  hkStringPtr m_expression;
  hkInt32 m_assignmentVariableIndex;
  hkInt32 m_assignmentEventIndex;
  hkInt8 m_eventMode;
  hkBool m_raisedEvent;
  hkBool m_wasTrueInPreviousFrame;
};

class hkbExpressionDataArray : public hkReferencedObject {
public:
  hkArray<hkbExpressionData> m_expressionsData;
};

class hkbEvaluateExpressionModifier : public hkReferencedObject {
public:
  virtual void precompute(const hkbContext &context) throw();
  char m_pad[0x48];
  hkRefPtr<hkbExpressionDataArray> m_expressions;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x141ed0fd0
void hkbEvaluateExpressionModifier::precompute(const hkbContext &context) throw() {
  if (m_compiledExpressionSet == 0) {
    m_compiledExpressionSet.setAndDontIncrementRefCount(new hkbCompiledExpressionSet());
    if (m_expressions && !m_expressions->m_expressionsData.isEmpty()) {
      hkStringMap<int, hkContainerHeapAllocator> variableNameToIdMap;
      hkStringMap<int, hkContainerHeapAllocator> characterPropertyNameToIdMap;
      const hkbBehaviorGraphData *data = context.m_behavior->m_data;
      if (data) {
        const hkbBehaviorGraphStringData *stringData = data->m_stringData;
        const int numVariables = stringData->m_variableNames.getSize();
        for (int i = 0; i < numVariables; i++)
          variableNameToIdMap.insert(stringData->m_variableNames[i].cString(), i);
        const int numProperties = stringData->m_characterPropertyNames.getSize();
        for (int i = 0; i < numProperties; i++)
          characterPropertyNameToIdMap.insert(stringData->m_characterPropertyNames[i].cString(), i);
      }
      StrBuf errorStr;
      for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
        StrBuf expression(m_expressions->m_expressionsData[i].m_expression);
        FUN_141ed17c0(expression, errorStr, m_expressions->m_expressionsData[i].m_assignmentEventIndex,
                      m_expressions->m_expressionsData[i].m_assignmentVariableIndex, &context, &variableNameToIdMap);
        m_compiledExpressionSet->addExpression(expression.cString(), &variableNameToIdMap,
                                               &characterPropertyNameToIdMap, errorStr);
      }
    }
  }
}
}   // namespace f4m_141ed0fd0
