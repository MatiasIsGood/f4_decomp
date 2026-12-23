// src/f4staging/f4blk_140870000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140877090
namespace f4m_140877090 {
extern "C" void FUN_14086c050(void* buffer, uint32_t capacity);
extern "C" void FUN_1410c3b40(void* source, void* out);

// A block buffer with a bump allocator and a block-relative pointer.  src: reasoned name
struct BlockBuffer
{
    uint8_t* m_pBase;        // 0x000
    uint32_t m_uCapacity;    // 0x008
    uint32_t m_uOffset;      // 0x00c
    uint8_t m_auGap10[0x110];
    uint32_t m_uField120;    // 0x120
};

// src: reasoned name — reserves the block header and copies the relative record.
void FUN_140877090(void* unused, BlockBuffer* buffer, void* out)
{
    uint32_t offset = buffer->m_uOffset + 8;
    FUN_14086c050(buffer, offset);

    uint32_t previous = buffer->m_uOffset;
    buffer->m_uOffset = offset;

    uint8_t* record = buffer->m_pBase + previous;
    if (record)
        *(uint32_t*)(record + 4) = 0;

    FUN_1410c3b40(buffer->m_pBase + buffer->m_uField120 + 4, out);
}
}   // namespace f4m_140877090

// @f4 0x140877180
namespace f4m_140877180 {
void FUN_14086c050(void* object, int value);
void FUN_140d06e20(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_140877180(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    FUN_140d06e20(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace f4m_140877180

// @f4 0x1408771f0
namespace f4m_1408771f0 {
// Scratch record appended into the behavior-tree arena; 0x18 bytes per node.
struct AoeNodeState {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
};

// Arena owner: byte arena at +0x00, write cursor at +0x0c, tail offset at +0x120.
struct AoeArena {
    char* arena;   // 0x00
    int unk08;     // 0x08
    uint32_t cursor;    // 0x0c
    int unk010;    // 0x010
    int unk014;    // 0x014
    int unk018;    // 0x018
    int unk01c;    // 0x01c
    int unk020;    // 0x020
    int unk024;    // 0x024
    int unk028;    // 0x028
    int unk02c;    // 0x02c
    int unk030;    // 0x030
    int unk034;    // 0x034
    int unk038;    // 0x038
    int unk03c;    // 0x03c
    int unk040;    // 0x040
    int unk044;    // 0x044
    int unk048;    // 0x048
    int unk04c;    // 0x04c
    int unk050;    // 0x050
    int unk054;    // 0x054
    int unk058;    // 0x058
    int unk05c;    // 0x05c
    int unk060;    // 0x060
    int unk064;    // 0x064
    int unk068;    // 0x068
    int unk06c;    // 0x06c
    int unk070;    // 0x070
    int unk074;    // 0x074
    int unk078;    // 0x078
    int unk07c;    // 0x07c
    int unk080;    // 0x080
    int unk084;    // 0x084
    int unk088;    // 0x088
    int unk08c;    // 0x08c
    int unk090;    // 0x090
    int unk094;    // 0x094
    int unk098;    // 0x098
    int unk09c;    // 0x09c
    int unk0a0;    // 0x0a0
    int unk0a4;    // 0x0a4
    int unk0a8;    // 0x0a8
    int unk0ac;    // 0x0ac
    int unk0b0;    // 0x0b0
    int unk0b4;    // 0x0b4
    int unk0b8;    // 0x0b8
    int unk0bc;    // 0x0bc
    int unk0c0;    // 0x0c0
    int unk0c4;    // 0x0c4
    int unk0c8;    // 0x0c8
    int unk0cc;    // 0x0cc
    int unk0d0;    // 0x0d0
    int unk0d4;    // 0x0d4
    int unk0d8;    // 0x0d8
    int unk0dc;    // 0x0dc
    int unk0e0;    // 0x0e0
    int unk0e4;    // 0x0e4
    int unk0e8;    // 0x0e8
    int unk0ec;    // 0x0ec
    int unk0f0;    // 0x0f0
    int unk0f4;    // 0x0f4
    int unk0f8;    // 0x0f8
    int unk0fc;    // 0x0fc
    int unk100;    // 0x100
    int unk104;    // 0x104
    int unk108;    // 0x108
    int unk10c;    // 0x10c
    int unk110;    // 0x110
    int unk114;    // 0x114
    int unk118;    // 0x118
    int unk11c;    // 0x11c
    uint32_t unk120;    // 0x120
};

void FUN_14086c050(AoeArena* arena, uint32_t count);
void FUN_14084c540(char* node, void* context);

// FUN_1408771f0: virtual slot 7, node base of CombatBehaviorAOEAttack.
void FUN_1408771f0(void* self, AoeArena* arena, void* context) {
    uint32_t index = arena->cursor;
    uint32_t next = index + 0x18;
    FUN_14086c050(arena, next);
    uint32_t old = arena->cursor;
    arena->cursor = next;
    AoeNodeState* state = (AoeNodeState*)(arena->arena + old);
    if (state) {
        state->unk00 = 0;
        state->unk08 = 0;
        state->unk10 = -3.402823466e38f;
        state->unk14 = -3.402823466e38f;
    }
    FUN_14084c540(arena->arena + arena->unk120, context);
}
}   // namespace f4m_1408771f0

// @f4 0x140877260
namespace f4m_140877260 {
struct BehaviorStateBuffer {
    unsigned char* data;
    uint32_t capacity;
    uint32_t used;
    unsigned char behaviorOffsets[0x110];
    uint32_t advanceOffset;
};

struct AdvanceState {
    uint64_t target;
    uint64_t path;
    uint64_t startTime;
    uint64_t flags;

    AdvanceState() : target(0), path(0), startTime(0), flags(0) {}
};

void FUN_14086c050(BehaviorStateBuffer*, uint32_t);
void FUN_1410f8490(unsigned char*, void*);

struct CombatBehaviorAdvanceNode {
    void FUN_140877260(BehaviorStateBuffer* buffer, void* context);
};

void CombatBehaviorAdvanceNode::FUN_140877260(BehaviorStateBuffer* buffer, void* context)
{
    const uint32_t newSize = buffer->used + sizeof(AdvanceState);
    FUN_14086c050(buffer, newSize);
    const uint32_t offset = buffer->used;
    buffer->used = newSize;
    new (buffer->data + offset) AdvanceState();
    FUN_1410f8490(buffer->data + buffer->advanceOffset, context);
}
}   // namespace f4m_140877260

// @f4 0x1408772d0
namespace f4m_1408772d0 {
extern void FUN_14084bc10(uint64_t, uint64_t);
extern void FUN_14086c050(uint64_t, uint32_t);

void FUN_1408772d0(uint64_t argument1,int64_t *argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t *value2;
  int value3;

  value3 = *(int *)((int64_t)argument2 + 0xc) + 0x28;
  FUN_14086c050((uint64_t)(argument2), (uint32_t)(value3));
  value1 = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(int *)((int64_t)argument2 + 0xc) = value3;
  value2 = (uint64_t *)((uint64_t)value1 + *argument2);
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 2) = 0xff7fffff;
    *(uint32_t *)((int64_t)value2 + 0x14) = 0xff7fffff;
    *value2 = 0;
    value2[1] = 0;
    value2[3] = 0x19;
    *(uint8_t *)(value2 + 4) = 1;
  }
  FUN_14084bc10((uint64_t)((uint64_t)*(uint32_t *)(argument2 + 0x24) + *argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1408772d0

// @f4 0x140877350
namespace f4m_140877350 {
void FUN_14086c050(void* object, int value);
void FUN_1410fada0(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_140877350(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    FUN_1410fada0(object->base + object->unknown120, source);
}
}   // namespace f4m_140877350

// @f4 0x140877430
namespace f4m_140877430 {
struct ReferenceObject;
struct SourceController;

struct ControllerState
{
    ReferenceObject* object;
    float minimum;
    float maximum;

    ControllerState() : object(0), minimum(-FLT_MAX), maximum(-FLT_MAX) {}
};

struct ControllerBuffer
{
    static const size_t ControllerOffsetField = 0x120;

    char* bytes;
    uint32_t capacity;
    uint32_t size;

    ControllerState* GetControllerState()
    {
        const char* storage = reinterpret_cast<const char*>(this);
        const uint32_t offset = *reinterpret_cast<const uint32_t*>(storage + ControllerOffsetField);
        return reinterpret_cast<ControllerState*>(bytes + offset);
    }
};

void FUN_14086c050(ControllerBuffer* buffer, uint32_t requiredCapacity);
void FUN_1410fa6b0(ControllerState* state, const SourceController* source);

struct ControllerFactory
{
    void FUN_140877430(ControllerBuffer* buffer, const SourceController* source);
};

void ControllerFactory::FUN_140877430(ControllerBuffer* buffer, const SourceController* source)
{
    const uint32_t newSize = buffer->size + sizeof(ControllerState);
    FUN_14086c050(buffer, newSize);
    const uint32_t offset = buffer->size;
    buffer->size = newSize;
    new (buffer->bytes + offset) ControllerState;
    return FUN_1410fa6b0(buffer->GetControllerState(), source);
}
}   // namespace f4m_140877430

// @f4 0x1408774a0
namespace f4m_1408774a0 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorFallback {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorFallback()
    {
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
        value00 = 0;
        value10 = -3.402823466e+38f;
        value14 = -3.402823466e+38f;
    }

    uint64_t value00;
    float value08;
    float value0C;
    float value10;
    float value14;

    // CombatBehaviorFallback::LoadGame  // src: modding community (Buffout 4 PDB)
    void FUN_1410f9590(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorFallback and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallback>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorFallback>();
    thread->GetObject<CombatBehaviorFallback>()->FUN_1410f9590(buffer);
}
}   // namespace f4m_1408774a0

// @f4 0x1408775a0
namespace f4m_1408775a0 {
struct CombatAction;

struct ActionBuffer
{
    char* data;
    uint32_t capacity;
    uint32_t usedSize;
};

void FUN_14086c050(ActionBuffer* buffer, uint32_t size);

void FUN_1408775a0(CombatAction*, ActionBuffer* buffer)
{
    const uint32_t newSize = buffer->usedSize + sizeof(uint32_t);
    FUN_14086c050(buffer, newSize);
    buffer->usedSize = newSize;
}
}   // namespace f4m_1408775a0

// @f4 0x1408775d0
namespace f4m_1408775d0 {
void FUN_14086c050(void* object, int value);
void FUN_1410c5060(void* element, float value);
void FUN_1410c50e0(void* pointer, void* source);

extern float DAT_142c5fdb0;

struct Element
{
    float unknown000;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1408775d0(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        FUN_1410c5060(element, DAT_142c5fdb0);
    }
    FUN_1410c50e0(object->base + object->unknown120, source);
}
}   // namespace f4m_1408775d0

// @f4 0x140877630
namespace f4m_140877630 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorRepeat {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorRepeat()
    {
        value00 = 3;
        value04 = 0x3A83126F;
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
    }

    uint32_t value00;
    uint32_t value04;
    float value08;
    float value0C;

    // CombatBehaviorRepeat::LoadGame  // src: modding community (Buffout 4 PDB)
    void FUN_1410c4f80(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorRepeat and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorRepeat>();
    thread->GetObject<CombatBehaviorRepeat>()->FUN_1410c4f80(buffer);
}
}   // namespace f4m_140877630

// @f4 0x1408776a0
namespace f4m_1408776a0 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;    // 0x0
    unsigned char  pad8[4];    // 0x8
    unsigned int   uiSize;     // 0xc
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;            // 0x0
    unsigned char       pad10[0x110];     // 0x10
    unsigned int        uiStackPosition;  // 0x120
};

struct BGSLoadFormBuffer;
struct CombatBehaviorAdvance;

// src: PDB 1.10.155 - CombatBehaviorStack::CheckBuffer
void FUN_14086c050(CombatBehaviorStack* apStack, unsigned int auiSize);
// src: PDB 1.10.155 - CombatBehaviorAdvance::LoadGame
void FUN_1410f8490(CombatBehaviorAdvance* apAdvance, BGSLoadFormBuffer* apBuffer);

// LoadGame, CombatBehaviorTreeNodeObjectBase<CombatBehaviorReposition>  // src: PDB 1.10.155
struct CombatBehaviorTreeNodeObjectBase
{
    void FUN_1408776a0(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer);
};

void CombatBehaviorTreeNodeObjectBase::FUN_1408776a0(
    CombatBehaviorThread* apThread,
    BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int newSize = apThread->Stack.uiSize + 32;
    FUN_14086c050(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;

    unsigned char* slot = &apThread->Stack.pBuffer[oldSize];
    if (slot != nullptr)
    {
        memset(slot, 0, 32);
    }

    FUN_1410f8490(
        (CombatBehaviorAdvance*)&apThread->Stack.pBuffer[apThread->uiStackPosition],
        apLoadGameBuffer);
}
}   // namespace f4m_1408776a0

// @f4 0x140877710
namespace f4m_140877710 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorSequence {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorSequence()
    {
        value00 = 0;
    }

    uint32_t value00;

    // CombatBehaviorSequence::LoadGame  // src: modding community (Buffout 4 PDB)
    void FUN_1410c37b0(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorSequence and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorSequence>();
    thread->GetObject<CombatBehaviorSequence>()->FUN_1410c37b0(buffer);
}
}   // namespace f4m_140877710

// @f4 0x140877770
namespace f4m_140877770 {
void FUN_14086c050(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

void FUN_140877770(void* context, Object* object)
{
    int nextValue = object->unknown00c + 4;
    FUN_14086c050(object, nextValue);
    object->unknown00c = nextValue;
}
}   // namespace f4m_140877770

// @f4 0x140877820
namespace f4m_140877820 {
// Stand-in for the sink member; its constructor is FUN_14085d700.
class Sink_FUN_14085d700
{
public:
    Sink_FUN_14085d700() throw();
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSprintAway>, virtual slot 7)
struct CombatBehaviorSprintAway_140877820
{
    CombatBehaviorSprintAway_140877820() throw() : first(0), second(0) {}

    char tag;                       // 0x00
    Sink_FUN_14085d700 sink;        // 0x01
    void* first;                    // 0x08
    void* second;                   // 0x10
};

struct BehaviorStack_140877820
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

void FUN_14086c050(BehaviorStack_140877820* stack, uint32_t size);
void FUN_14084b4a0(void* frame, void* argument);

void FUN_140877820(void* node, BehaviorStack_140877820* stack, void* argument)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorSprintAway_140877820);
    FUN_14086c050(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorSprintAway_140877820;
    FUN_14084b4a0(stack->data + stack->frame, argument);
}
}   // namespace f4m_140877820

// @f4 0x140877890
namespace f4m_140877890 {
void FUN_14086c050(void* object, int value);
void FUN_1410f8d00(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_140877890(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
    }
    FUN_1410f8d00(object->base + object->unknown120, source);
}
}   // namespace f4m_140877890

// @f4 0x140877ab0
namespace f4m_140877ab0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatChargingSearchData)
class CombatChargingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;
class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyCharge
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatChargingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatChargingSearchData> spSearchData;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyCharge
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown140877ab0SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown140877ab0SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x140877ab0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140877ab0

// @f4 0x140877b20
namespace f4m_140877b20 {
uint64_t FUN_140877a10();
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_1411ecfc0(uint64_t, uint64_t);

uint64_t FUN_140877b20(uint64_t arg1, uint64_t arg2)
{
    FUN_140877a10();
    FUN_140d06e20(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    FUN_140d06e20(arg2, arg1 + 0x1c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    FUN_140d06e20(arg2, arg1 + 0x28, 4, 4);
    FUN_1411ecfc0(arg1 + 0x30, arg2);
    return FUN_140d06e20(arg2, arg1 + 0x48, 4, 4);
}
}   // namespace f4m_140877b20

// @f4 0x140877bb0
namespace f4m_140877bb0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_140877bb0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_140877ab0(void* sub, void* arg);
void FUN_1411de390(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_140877bb0(void* arg) {
    FUN_140878840(this, arg);
    FUN_140877ab0(&sub1, arg);
    FUN_1411de390(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_140877bb0

// @f4 0x140877d20
namespace f4m_140877d20 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_140877d20(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub2;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_140877b20(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_140877d20(void* arg) {
    FUN_140878840(this, arg);
    FUN_140877b20(&sub1, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_140877d20

// @f4 0x140877e90
namespace f4m_140877e90 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_140877e90(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void FUN_140878a10(CombatPathT* self, void* arg);
void FUN_140877ab0(void* sub, void* arg);
void FUN_1411de390(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_140877e90(void* arg) {
    FUN_140878a10(this, arg);
    FUN_140877ab0(&sub1, arg);
    FUN_1411de390(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_140877e90
