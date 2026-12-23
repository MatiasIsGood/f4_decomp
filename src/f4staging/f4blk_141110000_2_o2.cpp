// src/f4staging/f4blk_141110000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x141112020
namespace f4m_141112020 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141109620(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_141112020(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    FUN_141109620(target);
}
}   // namespace f4m_141112020

// @f4 0x141112080
namespace f4m_141112080 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141107a40(void* self);

struct Container_141111fc0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint32_t unk120;
};

extern "C" void FUN_141112080(Container_141111fc0* self, Container_141111fc0* other)
{
    uint32_t newSize = other->unk0c + 0x18;
    FUN_14086c050(other, newSize);
    uint32_t oldSize = other->unk0c;
    other->unk0c = newSize;
    uint8_t* p = reinterpret_cast<uint8_t*>(other->unk00) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    uint8_t* q = reinterpret_cast<uint8_t*>(other->unk00) + other->unk120;
    FUN_141107a40(q);
}
}   // namespace f4m_141112080

// @f4 0x1411120e0
namespace f4m_1411120e0 {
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
};

// The context CombatBehaviorContextFindAttackLocation behaviors run in.  src: RTTI
class CombatBehaviorContextFindAttackLocation {
public:
    // CombatBehaviorContextFindAttackLocation::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_141107740();
    void Enter() { FUN_141107740(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextFindAttackLocation* context = object.Get<CombatBehaviorContextFindAttackLocation>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1411120e0

// @f4 0x1411121a0
namespace f4m_1411121a0 {
struct CombatBehaviorThread {
    uint8_t* stackData;
    uint32_t stackCapacity;
    uint32_t stackSize;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void* currentContext;
    void* currentContextType;
};

extern void FUN_14110b5e0(CombatBehaviorThread* thread);

class CombatBehaviorContextFindAttackLocation;

template <typename T>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void Exit(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>, vtable slot 3) + CommonLibSSE CombatBehaviorTreeNode::Exit
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Exit(CombatBehaviorThread* thread) {
    void** saved = reinterpret_cast<void**>(thread->stackData + (thread->stackSize - static_cast<uint32_t>(sizeof(void*) * 2)));
    void* context = saved[0];
    void* contextType = saved[1];
    thread->stackSize -= static_cast<uint32_t>(sizeof(void*) * 2);
    FUN_14110b5e0(thread);
    thread->currentContext = context;
    thread->currentContextType = contextType;
}
}   // namespace f4m_1411121a0

// @f4 0x1411121f0
namespace f4m_1411121f0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_1411121f0(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411121f0

// @f4 0x141112290
namespace f4m_141112290 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_141112290(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141112290

// @f4 0x141112330
namespace f4m_141112330 {
class CombatBehaviorSetBlackboardData;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 4;
}
}   // namespace f4m_141112330

// @f4 0x141112340
namespace f4m_141112340 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct FrameEntry_141112340
{
    uint64_t key;               // 0x00
    uint32_t offset;            // 0x08
    uint32_t pad0C;
};

template <class T, uint32_t N>
class BSTSmallArray_141112340 : public BSTSmallArrayHeapAllocator<N * sizeof(T)>
{
public:
    T& back()
    {
        uint32_t index = base.size - 1;
        return ((T*)this->GetData())[index];
    }

    BSTArrayBase base;          // 0x108
};

// The thread's combat behavior-tree context: a byte stack plus its frames.
struct BehaviorContext_141112340
{
    char* data;                                             // 0x00
    char pad08[0x10 - 0x8];
    BSTSmallArray_141112340<FrameEntry_141112340, 0x10> frames;   // 0x10

    void FUN_1410c7fd0(bool flag);
    void FUN_1410c7be0();
    void FUN_1410c7e40();
};

extern __declspec(thread) BehaviorContext_141112340* DAT_146a8c8f0;

// If the behavior is the current (top) frame, finishes it (FUN_1410c7fd0(true), FUN_1410c7be0); otherwise FUN_1410c7e40.
void FUN_141112340(void* behavior)
{
    BehaviorContext_141112340* context = DAT_146a8c8f0;
    if (context->data + context->frames.back().offset == behavior)
    {
        context->FUN_1410c7fd0(true);
        context->FUN_1410c7be0();
    }
    else
    {
        context->FUN_1410c7e40();
    }
}
}   // namespace f4m_141112340

// @f4 0x1411123b0
namespace f4m_1411123b0 {
struct Item_1411123b0;
bool FUN_140885ea0(Item_1411123b0* item, void* key);

struct List_1411123b0
{
    Item_1411123b0** data;   // 0x00
    uint32_t capacity;       // 0x08
    uint32_t pad0c;
    uint32_t size;           // 0x10
};

Item_1411123b0* FUN_1411123b0(List_1411123b0* list, void* key)
{
    uint32_t index = 0xffffffff;
    uint32_t count = list->size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffff)
            break;
        Item_1411123b0** items = list->data;
        if (FUN_140885ea0(items[i], key))
            index = i;
    }
    return index != 0xffffffff ? list->data[index] : 0;
}
}   // namespace f4m_1411123b0

// @f4 0x141112440
namespace f4m_141112440 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_141112440(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_141112440

// @f4 0x141112470
namespace f4m_141112470 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_141112470(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_141112470

// @f4 0x1411124a0
namespace f4m_1411124a0 {
void FUN_1411edae0();

void FUN_1411124a0(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1411124a0

// @f4 0x1411124b0
namespace f4m_1411124b0 {
struct HashEntry1124b0_1411124b0 {
    uint32_t key;                  
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    HashEntry1124b0_1411124b0* next;         
};

struct HashTable1124b0_1411124b0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1124b0_1411124b0* end;          
};

HashEntry1124b0_1411124b0* FUN_1411124b0(HashTable1124b0_1411124b0* table, HashEntry1124b0_1411124b0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1124b0_1411124b0* found = 0;
    if (buckets != 0) {
        HashEntry1124b0_1411124b0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1411124b0

// @f4 0x141112500
namespace f4m_141112500 {
// Returns the object it was given (src: reasoned name).
void* FUN_141112500(void* object)
{
    return object;
}
}   // namespace f4m_141112500

// @f4 0x141112510
namespace f4m_141112510 {
void FUN_14110bb80();

void FUN_141112510(void)
{
    FUN_14110bb80();
    return;
}
}   // namespace f4m_141112510

// @f4 0x141112520
namespace f4m_141112520 {
extern int DAT_145ad9210;
extern unsigned char DAT_145ad9208[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec150();

void* FUN_141112520()
{
    if ((DAT_145ad9210 & 1) == 0)
    {
        DAT_145ad9210 = DAT_145ad9210 | 1;
        FUN_141b41d40(DAT_145ad9208, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec150);
    }
    return DAT_145ad9208;
}
}   // namespace f4m_141112520

// @f4 0x141112580
namespace f4m_141112580 {
extern int DAT_145ad91f0;
extern unsigned char DAT_145ad91e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec160();

void* FUN_141112580()
{
    if ((DAT_145ad91f0 & 1) == 0)
    {
        DAT_145ad91f0 = DAT_145ad91f0 | 1;
        FUN_141b41d40(DAT_145ad91e8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec160);
    }
    return DAT_145ad91e8;
}
}   // namespace f4m_141112580

// @f4 0x1411125e0
namespace f4m_1411125e0 {
extern int DAT_145ad9200;
extern unsigned char DAT_145ad91f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec170();

void* FUN_1411125e0()
{
    if ((DAT_145ad9200 & 1) == 0)
    {
        DAT_145ad9200 = DAT_145ad9200 | 1;
        FUN_141b41d40(DAT_145ad91f8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec170);
    }
    return DAT_145ad91f8;
}
}   // namespace f4m_1411125e0

// @f4 0x141112640
namespace f4m_141112640 {
extern int DAT_145ad91e0;
extern unsigned char DAT_145ad91d8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec180();

void* FUN_141112640()
{
    if ((DAT_145ad91e0 & 1) == 0)
    {
        DAT_145ad91e0 = DAT_145ad91e0 | 1;
        FUN_141b41d40(DAT_145ad91d8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec180);
    }
    return DAT_145ad91d8;
}
}   // namespace f4m_141112640

// @f4 0x1411126a0
namespace f4m_1411126a0 {
extern int DAT_145ad9220;
extern unsigned char DAT_145ad9218[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec190();

void* FUN_1411126a0()
{
    if ((DAT_145ad9220 & 1) == 0)
    {
        DAT_145ad9220 = DAT_145ad9220 | 1;
        FUN_141b41d40(DAT_145ad9218, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec190);
    }
    return DAT_145ad9218;
}
}   // namespace f4m_1411126a0

// @f4 0x141112700
namespace f4m_141112700 {
void FUN_141b10470(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145ad91bc;
extern uint32_t DAT_145ad91b8;
extern uint32_t DAT_145ad91a4;
extern uint32_t DAT_145ad91a0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// CRC of a type name.
struct NameCRC
{
    uint32_t value;

    explicit NameCRC(const char* name) : value(0) { FUN_141b10470(&value, name, 0, 0); }
};

// Type ID of CombatPathingGoalPolicyFindAttackLocation, computed on first use.
inline uint32_t FindAttackLocationGoalTypeID()
{
    if (!(DAT_145ad91a4 & 1))
    {
        DAT_145ad91a4 |= 1;
        DAT_145ad91a0 = NameCRC("CombatPathingGoalPolicyFindAttackLocation").value;
    }
    return DAT_145ad91a0;
}

// Type ID of CombatPathingSearchPolicyStandard, computed on first use.
inline uint32_t StandardSearchTypeID()
{
    if (!(DAT_145a5ce5c & 1))
    {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = NameCRC("CombatPathingSearchPolicyStandard").value;
    }
    return DAT_145a5ce58;
}

// Type ID of the generic path request specialised for the find-attack-location goal and standard search,
// computed on first use from the IDs of its parts.
uint32_t FUN_141112700()
{
    if (!(DAT_145ad91bc & 1))
    {
        DAT_145ad91bc |= 1;
        DAT_145ad91b8 = FUN_14108a550("CombatPathRequestGeneric") ^ FindAttackLocationGoalTypeID() ^ StandardSearchTypeID();
    }
    return DAT_145ad91b8;
}
}   // namespace f4m_141112700

// @f4 0x1411127e0
namespace f4m_1411127e0 {
extern uint32_t DAT_145ad91d4;
extern uint32_t DAT_145ad91d0;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_141112700();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411127e0()
{
    if ((DAT_145ad91d4 & 1) == 0) {
        DAT_145ad91d4 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_141112700() ^ FUN_140872020() ^ base;
        DAT_145ad91d0 = id;
        return id;
    }
    return DAT_145ad91d0;
}
}   // namespace f4m_1411127e0

// @f4 0x141112870
namespace f4m_141112870 {
extern uint32_t DAT_145ad91cc;
extern uint32_t DAT_145ad91c8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_141112700();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_141112870()
{
    if ((DAT_145ad91cc & 1) == 0) {
        DAT_145ad91cc |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_141112700() ^ FUN_1408720a0() ^ base;
        DAT_145ad91c8 = id;
        return id;
    }
    return DAT_145ad91c8;
}
}   // namespace f4m_141112870

// @f4 0x141112900
namespace f4m_141112900 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad91c0;
extern uint32_t DAT_145ad91c4;

uint32_t FUN_141112700();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141112900()
{
    if ((DAT_145ad91c4 & 1) == 0) {
        DAT_145ad91c4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ad91c0 = FUN_141112700() ^ value2 ^ value;
    }
    return DAT_145ad91c0;
}
}   // namespace f4m_141112900

// @f4 0x1411129b0
namespace f4m_1411129b0 {
extern uint32_t DAT_145ad91b0;
extern uint32_t DAT_145ad91b4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_141112700();

inline uint32_t GetCombatPathId()
{
    if (!(DAT_145a594f4 & 1))
    {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
}

inline uint32_t GetDestinationId()
{
    if (!(DAT_145a594fc & 1))
    {
        DAT_145a594fc |= 1;
        return DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

uint32_t FUN_1411129b0()
{
    if (!(DAT_145ad91b4 & 1))
    {
        DAT_145ad91b4 |= 1;
        const uint32_t pathId = GetCombatPathId();
        const uint32_t destinationId = GetDestinationId();
        return DAT_145ad91b0 = FUN_141112700() ^ destinationId ^ pathId;
    }
    return DAT_145ad91b0;
}
}   // namespace f4m_1411129b0

// @f4 0x141112a60
namespace f4m_141112a60 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad91ac;
extern uint32_t DAT_145ad91a8;
extern uint32_t DAT_145ad91a4;
extern uint32_t DAT_145ad91a0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d6a858[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ad91a4 & 1)) {
        DAT_145ad91a4 |= 1;
        DAT_145ad91a0 = StringHash(DAT_142d6a858);
    }
    return DAT_145ad91a0;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_141112a60()
{
    if (!(DAT_145ad91ac & 1)) {
        DAT_145ad91ac |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad91a8 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad91a8;
}
}   // namespace f4m_141112a60

// @f4 0x141112b70
namespace f4m_141112b70 {
extern unsigned int DAT_145ad91a4;
extern unsigned int DAT_145ad91a0;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindAttackLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindAttackLocation()
{
    if (!(DAT_145ad91a4 & 1))
    {
        DAT_145ad91a4 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFindAttackLocation", 0, 0);
        DAT_145ad91a0 = crc;
    }
    return DAT_145ad91a0;
}
}   // namespace f4m_141112b70

// @f4 0x141112be0
namespace f4m_141112be0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6a858[];
extern uint32_t DAT_145ad91a4;
extern uint32_t DAT_145ad91a0;
}

void* FUN_141112be0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad91a4 & 1)) {
        DAT_145ad91a4 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6a858, 0, 0);
        val = tmp;
        DAT_145ad91a0 = val;
    } else {
        val = DAT_145ad91a0;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141112be0

// @f4 0x141112c60
namespace f4m_141112c60 {
// Lazily registered combat goal-policy identifier and its cached value.
extern "C" {
extern unsigned int DAT_145ad91a4;
extern unsigned int DAT_145ad91a0;
void FUN_141b10470(unsigned int* out, const char* name, unsigned int mode, unsigned int seed);
}

// Returns the goal-policy object at offset 0x1d0 when the requested policy id
// matches the FindAttackLocation goal policy, otherwise null.
void* FUN_141112c60(void* self, unsigned int policyId)
{
    unsigned int id;
    if ((DAT_145ad91a4 & 1u) == 0) {
        DAT_145ad91a4 |= 1u;
        unsigned int registered = 0;
        FUN_141b10470(&registered, "CombatPathingGoalPolicyFindAttackLocation", 0, 0);
        id = registered;
        DAT_145ad91a0 = id;
    } else {
        id = DAT_145ad91a0;
    }

    if (id == policyId && self)
        return (char*)self + 0x1d0;
    return nullptr;
}
}   // namespace f4m_141112c60

// @f4 0x141112ce0
namespace f4m_141112ce0 {
struct Data141112ce0 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data141112ce0* FUN_141115550(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t FUN_141112ce0(void* object)
{
    return FUN_141115550(object)->value;
}
}   // namespace f4m_141112ce0

// @f4 0x141112d00
namespace f4m_141112d00 {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0x30];
        void* unknown030;
    };

    Entry* FUN_141112d00(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_141112d00(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->unknown030 == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141112d00
