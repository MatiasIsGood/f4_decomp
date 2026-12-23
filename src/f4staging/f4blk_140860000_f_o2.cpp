// src/f4staging/f4blk_140860000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14086f000
namespace f4m_14086f000 {
// src: PDB 1.10.155
struct AITimer
{
	float fStartTime;
	float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
	unsigned __int8* pBuffer;
	unsigned int uiBufferSize;
	unsigned int uiSize;
};

// src: PDB 1.10.155 (only the members this function touches; StackFrameArray and the tail are padding here)
struct CombatBehaviorThread
{
	CombatBehaviorStack Stack;
	unsigned __int8 gap0010[0x110]; // BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, 16> StackFrameArray
	unsigned int uiStackPosition;
};

// src: PDB 1.10.155
struct ConditionalChildSelector
{
};

// src: PDB 1.10.155 (CombatBehaviorDynamicSelector<Selector>: CombatBehaviorNode, Selector; both bases empty)
template <class Selector>
struct CombatBehaviorDynamicSelector
{
	unsigned __int8 gap0;
	CombatBehaviorThread* pChildThread;
	unsigned int uiCurrentChild;
	float fInterval;
	AITimer UpdateTimer;
};

// src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
	void* pvfTable; // CombatBehaviorTreeNode_vtbl*
	unsigned __int8 padName[8]; // BSFixedString Name
	CombatBehaviorTreeNode* pParent;
	CombatBehaviorTreeNode** pChildArray;
	unsigned int uiChildCount;
};

// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<NodeT> is an empty base between the two)
template <class NodeT, class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
	DataT Data1;
};

// AITimer::fTimer (src: PDB 1.10.155)
extern float DAT_145ac7a08;

// CombatBehaviorStack::CheckBuffer (src: PDB 1.10.155)
void FUN_14086c050(CombatBehaviorStack* pStack, unsigned int uiSize);

// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter (src: PDB 1.10.155)
void FUN_14086ec80(CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector);

// CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>::Enter
// (src: PDB 1.10.155; RTTI virtual slot 2 of the node object class)
void FUN_14086f000(
	CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>* pThis,
	CombatBehaviorThread* apThread)
{
	unsigned int uiNewSize =
		apThread->Stack.uiSize + sizeof(CombatBehaviorDynamicSelector<ConditionalChildSelector>);
	FUN_14086c050(&apThread->Stack, uiNewSize);

	unsigned int uiOldSize = apThread->Stack.uiSize;
	apThread->Stack.uiSize = uiNewSize;

	CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector =
		(CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(apThread->Stack.pBuffer + uiOldSize);
	if (pSelector != nullptr)
	{
		float fTimer;
		float Data1 = pThis->Data1;
		pSelector->pChildThread = nullptr;
		pSelector->uiCurrentChild = -1;
		pSelector->fInterval = Data1;
		AITimer* pUpdateTimer = &pSelector->UpdateTimer;
		pUpdateTimer->fStartTime = -FLT_MAX;
		pUpdateTimer->fTargetTime = -FLT_MAX;
		fTimer = DAT_145ac7a08;
		pUpdateTimer->fTargetTime = Data1;
		pUpdateTimer->fStartTime = fTimer;
	}

	FUN_14086ec80((CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(
		apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace f4m_14086f000

// @f4 0x14086f110
namespace f4m_14086f110 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410c5060(uint64_t, float);

uint64_t FUN_14086f110(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t callResult1 = FUN_14086c050(arg2, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((static_cast<uint64_t>(value3) + value5) == 0) {
        return callResult1;
    }
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x28);
    const uint64_t callResult2 = FUN_1410c5060((static_cast<uint64_t>(value3) + value5), value6);
    return callResult2;
}
}   // namespace f4m_14086f110

// @f4 0x14086f160
namespace f4m_14086f160 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_14116d750(uint64_t, uint64_t, uint32_t);

uint64_t FUN_14086f160(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t callResult1 = FUN_14086c050(arg2, (value1 + 4));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((static_cast<uint64_t>(value3) + value5) == 0) {
        return callResult1;
    }
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg1 + 0x30);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t callResult2 = FUN_14116d750((static_cast<uint64_t>(value3) + value5), value7, static_cast<uint32_t>(value6));
    return callResult2;
}
}   // namespace f4m_14086f160

// @f4 0x14086f1b0
namespace f4m_14086f1b0 {
struct Source_14086f1b0 {
    uint8_t unk00[0x28];                 
    uint32_t firstValue;                 
    uint32_t secondValue;                
};

struct Object_14086f1b0 {
    uint8_t* data;                       
    uint8_t unk08[4];                    
    uint32_t offset;                     
    uint8_t unk10[0x110];                
    uint32_t tailOffset;                 
};

struct Record_14086f1b0 {
    uint8_t unk00;                       
    uint8_t unk01;                       
    uint8_t unk02[2];                    
    uint32_t firstValue;                 
    uint32_t secondValue;                
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint8_t unk28;                       
};

void FUN_14086c050(Object_14086f1b0* buffer, uint32_t size);
void FUN_14085d780(void* target);
void FUN_1408494e0(uint8_t* data);

void FUN_14086f1b0(Source_14086f1b0* source, Object_14086f1b0* buffer)
{
    uint32_t end = buffer->offset + 0x30;
    FUN_14086c050(buffer, end);
    uint32_t start = buffer->offset;
    buffer->offset = end;
    Record_14086f1b0* record = (Record_14086f1b0*)(buffer->data + start);

    if (record != 0)
    {
        uint32_t second = source->secondValue;
        uint32_t first = source->firstValue;
        FUN_14085d780(&record->unk01);
        record->firstValue = first;
        record->secondValue = second;
        (&record->unk10)[0] = 0;
        record->unk18 = 0;
        record->unk20 = 0;
        record->unk28 = 0;
    }

    FUN_1408494e0(buffer->data + buffer->tailOffset);
}
}   // namespace f4m_14086f1b0

// @f4 0x14086f240
namespace f4m_14086f240 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x4];
    int mc;
    int8_t pad10[0x110];
    int m120;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
    volatile int m2c;
    void FUN_14086f240(Object* apArg2);
    uint8_t m30;
    
};

struct Object3
{
    void* __restrict m0;
    void* m8;
    uint32_t m10;
    unsigned int m14;
    uint32_t m18;
    int m1c;
    unsigned char m20;
};

void FUN_14084b590(void*);
void FUN_14086c050(Object*, int) throw();
void Object2::FUN_14086f240(Object* apArg2)
{
    auto t1 = apArg2->mc;
    int value = t1 + 0x28;
    FUN_14086c050(apArg2, value);
    int value2 = apArg2->mc;
    apArg2->mc = value;
    auto t3 = (uint8_t*)apArg2->m0;
    Object3* sub = (Object3*)(((unsigned __int64)(uint32_t)value2) + (t3));
    if (sub)
    {
        unsigned char value4 = this->m30;
        int value3 = this->m2c;
        int value5 = (&this->m28)[0];
        auto t4 = (uint64_t*)sub;
        sub->m10 = 0xff7fffff;
        (&sub->m14)[0] = 0xff7fffff;
        
        (t4)[0] = 0;
        ((uint64_t*)sub)[1] = 0;
        sub->m1c = value3;
        sub->m18 = value5;
        sub->m20 = value4;
    }
    auto t2 = (uint8_t*)apArg2->m0;
    auto t5 = apArg2->m120;
    FUN_14084b590(t2 + ((unsigned __int64)(unsigned int)(t5)));
}
}   // namespace f4m_14086f240

// @f4 0x14086f350
namespace f4m_14086f350 {
struct BehaviorChildArray;

struct SelectorSaveBuffer {
    unsigned char* records;
    uint32_t capacity;
    uint32_t usedBytes;
    unsigned char recordState[0x110];
    uint32_t selectorOffset;
};

struct SelectorRecord {
    uint32_t kind;
    uint32_t triedChildren;

    SelectorRecord() : triedChildren(0) {}
};

struct BehaviorSaveRegistry {
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
};

extern __declspec(thread) BehaviorSaveRegistry* DAT_146a8c8f0;
extern void FUN_14086c050(SelectorSaveBuffer*, uint32_t);
extern int FUN_1410c3970(uint32_t*, BehaviorChildArray*, int);
extern void FUN_1410c7c40(BehaviorSaveRegistry*, int);
extern void FUN_1410c7fd0(BehaviorSaveRegistry*, bool);
extern void FUN_1410c7be0(BehaviorSaveRegistry*);

struct RandomChanceNode {
    void FUN_14086f350(SelectorSaveBuffer& buffer);
};

void RandomChanceNode::FUN_14086f350(SelectorSaveBuffer& buffer)
{
    const uint32_t nextSize = buffer.usedBytes + sizeof(SelectorRecord);
    FUN_14086c050(&buffer, nextSize);
    const uint32_t offset = buffer.usedBytes;
    buffer.usedBytes = nextSize;
    new (buffer.records + offset) SelectorRecord;

    SelectorRecord* selector = reinterpret_cast<SelectorRecord*>(buffer.records + buffer.selectorOffset);
    BehaviorSaveRegistry*& registry = DAT_146a8c8f0;
    BehaviorChildArray* children = DAT_146a8c8f0->children;
    const int index = FUN_1410c3970(&selector->triedChildren, children, -1);
    if (index != -1)
        return FUN_1410c7c40(registry, index);
    FUN_1410c7fd0(registry, true);
    return FUN_1410c7be0(registry);
}
}   // namespace f4m_14086f350

// @f4 0x14086f3f0
namespace f4m_14086f3f0 {
void FUN_14086c050(void* object, int value);
void FUN_14086ed10(void* pointer);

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

void FUN_14086f3f0(void* context, Object* object)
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
    FUN_14086ed10(object->base + object->unknown120);
}
}   // namespace f4m_14086f3f0

// @f4 0x14086f440
namespace f4m_14086f440 {
struct CombatBehaviorNode;

// Per-node frame: two cleared handles and two scores starting at the lowest float.
struct AttackFrame
{
    uint64_t target;
    uint64_t timer;    // 0x08
    float bestScore;   // 0x10
    float lastScore;   // 0x14

    AttackFrame() : target(0), timer(0), bestScore(-FLT_MAX), lastScore(-FLT_MAX) {}
};

// Execution stack: a byte buffer, its used size, and the offset of the current frame.
struct ExecutionStack
{
    uint8_t* buffer;
    uint32_t capacity;     // 0x08
    uint32_t used;         // 0x0c
    uint8_t pad10[0x110];
    uint32_t frameOffset;  // 0x120
};

void FUN_14086c050(ExecutionStack* stack, uint32_t size);
void FUN_14084bcd0(void* frame);

// Enter: pushes a fresh frame, then starts the current one.
void FUN_14086f440(CombatBehaviorNode* node, ExecutionStack* stack)
{
    uint32_t newUsed = stack->used + sizeof(AttackFrame);
    FUN_14086c050(stack, newUsed);
    uint32_t offset = stack->used;
    stack->used = newUsed;
    void* memory = stack->buffer + offset;
    if (memory)
        new (memory) AttackFrame;
    FUN_14084bcd0(stack->buffer + stack->frameOffset);
}
}   // namespace f4m_14086f440

// @f4 0x14086f4a0
namespace f4m_14086f4a0 {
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

// class key unknown (no RTTI)
class CombatBehaviorAdvance {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
    };

    // CombatBehaviorAdvance::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1410f7be0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorAdvance>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorAdvance::Context>();
    thread->GetObject<CombatBehaviorAdvance>()->FUN_1410f7be0();
}
}   // namespace f4m_14086f4a0

// @f4 0x14086f500
namespace f4m_14086f500 {
void FUN_14086c050(void* object, int value);
void FUN_1410fa710(void* pointer);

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

void FUN_14086f500(void* context, Object* object)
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
    FUN_1410fa710(object->base + object->unknown120);
}
}   // namespace f4m_14086f500

// @f4 0x14086f5c0
namespace f4m_14086f5c0 {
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

// class key unknown (no RTTI)
class CombatBehaviorCircle {
public:
    // The data it keeps on the behavior stack (16 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
    };

    // CombatBehaviorCircle::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1410f9cc0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCircle>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorCircle::Context>();
    thread->GetObject<CombatBehaviorCircle>()->FUN_1410f9cc0();
}
}   // namespace f4m_14086f5c0

// @f4 0x14086f620
namespace f4m_14086f620 {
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

// class key unknown (no RTTI)
class CombatBehaviorFallback {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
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
    };

    // CombatBehaviorFallback::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1410f8d50();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFallback>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorFallback::Context>();
    thread->GetObject<CombatBehaviorFallback>()->FUN_1410f8d50();
}
}   // namespace f4m_14086f620

// @f4 0x14086f700
namespace f4m_14086f700 {
struct Arg1;

struct Arg1
{
	char pad00[0xc];
	unsigned int uc;
};

extern __declspec(thread) unsigned __int64 DAT_146a8c8f0;
void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c7fd0(unsigned __int64, unsigned char);
void FUN_1410c7be0(unsigned __int64);

void FUN_14086f700(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 4;
	FUN_14086c050(apArg1, v0);
	apArg1->uc = v0;
	unsigned __int64 v1 = DAT_146a8c8f0;
	FUN_1410c7fd0(v1, 1);
	FUN_1410c7be0(v1);
}
}   // namespace f4m_14086f700

// @f4 0x14086f760
namespace f4m_14086f760 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat() : count(3), delay(0.001f), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {
        DAT_146a8c8f0->FUN_1410c7c40(0);
    }

    uint32_t count;
    float delay;
    float startTime;
    float endTime;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorRepeat))) CombatBehaviorRepeat;
    thread->GetObject<CombatBehaviorRepeat>()->Enter();
}
}   // namespace f4m_14086f760

// @f4 0x14086f7e0
namespace f4m_14086f7e0 {
// FUN_14086f7e0: appends a zeroed 32-byte record to a growable buffer, then hands the header to a callee.
struct Record_14086f7e0 {
    Record_14086f7e0() : a(0), b(0), c(0), d(0) {}
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Buffer_14086f7e0 {
    char* data;             // 0x00
    char pad08[4];
    uint32_t used;          // 0x0c
    char pad10[0x110];
    uint32_t headerOffset;  // 0x120
};

void FUN_14086c050(Buffer_14086f7e0* buffer, uint32_t size);
void* FUN_1410f8580(void* header);

class Node_14086f7e0 {
public:
    void* FUN_14086f7e0(Buffer_14086f7e0* buffer);
};

void* Node_14086f7e0::FUN_14086f7e0(Buffer_14086f7e0* buffer)
{
    uint32_t newSize = buffer->used + 0x20;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->used;
    buffer->used = newSize;
    new (buffer->data + offset) Record_14086f7e0();
    return FUN_1410f8580(buffer->data + buffer->headerOffset);
}
}   // namespace f4m_14086f7e0

// @f4 0x14086f840
namespace f4m_14086f840 {
// src: reasoned name. A byte stack of entries: the block, the byte offset past the top entry, and the offset of a
// marked entry.
struct MarkedByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

// src: reasoned name. The 0x4-byte entry pushed here; it starts zeroed.
struct PushedEntry4 {
    PushedEntry4() : value(0) {}

    uint32_t value;  // 00
};

void FUN_14086c050(MarkedByteStack* stack, uint32_t size);  // makes room for the given byte size
void FUN_1410c3680(void* entry);  // handles the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a zeroed
// 0x4-byte entry, then hands the marked entry to 0x1410c3680.
void FUN_14086f840(void* owner, MarkedByteStack* stack)
{
    uint32_t top = stack->top + 0x4;
    FUN_14086c050(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) PushedEntry4;
    FUN_1410c3680(stack->data + stack->markOffset);
}
}   // namespace f4m_14086f840

// @f4 0x14086f960
namespace f4m_14086f960 {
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

// class key unknown (no RTTI)
class CombatBehaviorSurround {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorSurround::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1410f8750();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSurround>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorSurround::Context>();
    thread->GetObject<CombatBehaviorSurround>()->FUN_1410f8750();
}
}   // namespace f4m_14086f960

// @f4 0x14086fa30
namespace f4m_14086fa30 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

void FUN_1410c7fd0(ThreadState* state, bool flag);  // the first step
void FUN_1410c7be0(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void FUN_14086fa30()
{
    ThreadState* state = DAT_146a8c8f0;
    FUN_1410c7fd0(state, true);
    FUN_1410c7be0(state);
}
}   // namespace f4m_14086fa30

// @f4 0x14086fab0
namespace f4m_14086fab0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float FUN_14108e920(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14103f8d0();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1408a0b90();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float DAT_145ac7a08;
// The values of two game settings (30 and 60).  src: reasoned (.data, a setting's value at +8)
extern float DAT_14371ff28;
extern float DAT_14371ff40;

// src: modding community (Buffout 4 PDB)
namespace BSRandom {
// BSRandom::Float(float,float)  // src: modding community (Buffout 4 PDB)
float FUN_141b12e50(float low, float high);
}

// The context CombatBehaviorContextChargingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextChargingMovement {
public:
    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410f7360();

    // Starts like close movement, then picks a random time to charge.  src: reasoned
    void Enter()
    {
        FUN_1410f7360();
        float delay = BSRandom::FUN_141b12e50(0.0f, BSRandom::FUN_141b12e50(DAT_14371ff28, DAT_14371ff40));
        chargeTime = DAT_145ac7a08 + delay;
    }

    // CombatBehaviorContextChargingMovement::Update(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1408467a0();
    void Update() { FUN_1408467a0(); }

    uint8_t pad000[0x30];
    float chargeTime;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextChargingMovement* context = object.Get<CombatBehaviorContextChargingMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_14086fab0

// @f4 0x14086fbb0
namespace f4m_14086fbb0 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_14084ac10(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14086fbb0(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_14084ac10(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fbb0

// @f4 0x14086fc00
namespace f4m_14086fc00 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_140846ac0(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14086fc00(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_140846ac0(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fc00

// @f4 0x14086fc50
namespace f4m_14086fc50 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_140846c10(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14086fc50(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_140846c10(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fc50

// @f4 0x14086fca0
namespace f4m_14086fca0 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_14084dd90(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14086fca0(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_14084dd90(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fca0

// @f4 0x14086fcf0
namespace f4m_14086fcf0 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_140849160(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14086fcf0(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_140849160(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fcf0

// @f4 0x14086fd40
namespace f4m_14086fd40 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_14084b360(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14086fd40(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_14084b360(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fd40

// @f4 0x14086fd90
namespace f4m_14086fd90 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14086fd90 {
public:
    void* f00;        // +0x00

    void FUN_14086fd90(void* a2);
};

extern void FUN_1409b3c40(void**, void*);
extern void* FUN_1409b3c20(Cls14086fd90*);
extern void FUN_140849de0(void*, void*);
extern void FUN_1409b3c70(void**);

void Cls14086fd90::FUN_14086fd90(void* a2)
{
    void* guard;
    FUN_1409b3c40(&guard, f00);
    FUN_140849de0(FUN_1409b3c20(this), a2);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14086fd90

// @f4 0x14086fdf0
namespace f4m_14086fdf0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* FUN_140879730();
extern "C" void FUN_140846590(void* apObject);

struct ObjectPtr {
    void* p0;
    void* p1;
};

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit)
void FUN_14086fdf0(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = FUN_140879730();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    FUN_140846590(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace f4m_14086fdf0

// @f4 0x14086fe70
namespace f4m_14086fe70 {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VRandomChanceChildSelector@@
// (RTTI). Shrinks a signed counter at +0x0C of the given node by 8.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::ShrinkChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -8;
}
}   // namespace f4m_14086fe70

// @f4 0x14086fe80
namespace f4m_14086fe80 {
extern void FUN_1408588e0(void* value);

void FUN_14086fe80(void*, void* value)
{
    FUN_1408588e0(value);
}
}   // namespace f4m_14086fe80

// @f4 0x14086fe90
namespace f4m_14086fe90 {
// stand-in for the per-thread data stack the combat behaviour nodes push their state on; only the size is known
struct CombatBehaviorDataStack {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
};

class NextChildSelector;

template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >, vtable slot 3)
template <class Node>
class CombatBehaviorTreeNodeObjectBase {
public:
    // pops this node's 8 bytes of state off the thread's data stack
    virtual void FUN_14086fe90(CombatBehaviorDataStack* stack)
    {
        stack->size -= 8;
    }
};

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::FUN_14086fe90(CombatBehaviorDataStack* stack);
}   // namespace f4m_14086fe90

// @f4 0x14086ff00
namespace f4m_14086ff00 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_1410f83e0(void* entry);  // called on the marked entry
void FUN_1408633d0(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void FUN_14086ff00(void* owner, EntryByteStack* stack)
{
    FUN_1410f83e0(stack->data + stack->markOffset);
    FUN_1408633d0(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace f4m_14086ff00

// @f4 0x14086ff30
namespace f4m_14086ff30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object*);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_14086ff30(void* apArg1, Object* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)(apArg2->mc - 0x28)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1(apArg2);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->mc += -0x28;
}
}   // namespace f4m_14086ff30

// @f4 0x14086ff90
namespace f4m_14086ff90 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x10-byte entry, which releases the object it holds, then pops it.
void FUN_14086ff90(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x10))->~ObjectStackEntry();
    stack->top -= 0x10;
}
}   // namespace f4m_14086ff90

// @f4 0x14086ffd0
namespace f4m_14086ffd0 {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement_1408634b0 {
    char bytes[0x40];

    void FUN_1408634b0();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it; the
// first argument is unused.
void FUN_14086ffd0(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement_1408634b0*>(stack->block + (stack->used - 0x40))->FUN_1408634b0();
    stack->used -= 0x40;
}
}   // namespace f4m_14086ffd0
