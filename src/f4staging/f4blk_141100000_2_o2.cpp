// src/f4staging/f4blk_141100000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x141102040
namespace f4m_141102040 {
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

// The context CombatBehaviorContextCloseMovement behaviors run in.  src: RTTI
class CombatBehaviorContextCloseMovement {
public:
    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410f7360();
    void Enter() { FUN_1410f7360(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextCloseMovement* context = object.Get<CombatBehaviorContextCloseMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_141102040

// @f4 0x1411020f0
namespace f4m_1411020f0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextCloseMovement
{
public:
    ~CombatBehaviorContextCloseMovement();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 16;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1411020f0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_1411020f0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1411020f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextCloseMovement>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1411020f0

// @f4 0x141102170
namespace f4m_141102170 {
// Slot 3 of the CombatBehavior tree-node base vtable (RTTI): reduces the
// signed value at +0x0C of the node it is given by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    void FUN_141102170(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_141102170(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_141102170

// @f4 0x141102180
namespace f4m_141102180 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void FUN_141102180(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141102180

// @f4 0x1411021c0
namespace f4m_1411021c0 {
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
void FUN_1411021c0(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411021c0

// @f4 0x141102200
namespace f4m_141102200 {
// CombatBehaviorMovementIdle's override of virtual function slot 3 of
// CombatBehaviorTreeNodeObjectBase (src: RTTI).
// Lowers a counter in the behavior data block by 8.
struct CBehaviorData {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
};

void FUN_141102200(void* node, CBehaviorData* data)
{
    data->unk0C -= 8;
}
}   // namespace f4m_141102200

// @f4 0x141102210
namespace f4m_141102210 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_141102210(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FUN_140885ea0(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_141102210

// @f4 0x141102290
namespace f4m_141102290 {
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

void FUN_141102290(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_141102290

// @f4 0x1411022c0
namespace f4m_1411022c0 {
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

void FUN_1411022c0(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1411022c0

// @f4 0x1411022f0
namespace f4m_1411022f0 {
void FUN_1411edae0();

void FUN_1411022f0(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1411022f0

// @f4 0x141102300
namespace f4m_141102300 {
// Returns the object it was given (src: reasoned name).
void* FUN_141102300(void* object)
{
    return object;
}
}   // namespace f4m_141102300

// @f4 0x141102310
namespace f4m_141102310 {
void FUN_1410fe330();

void FUN_141102310(void)
{
    FUN_1410fe330();
    return;
}
}   // namespace f4m_141102310

// @f4 0x141102320
namespace f4m_141102320 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* FUN_141102320(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_141102320

// @f4 0x141102350
namespace f4m_141102350 {
extern int DAT_145ad9078;
extern unsigned char DAT_145ad9070[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebef0();

void* FUN_141102350()
{
    if ((DAT_145ad9078 & 1) == 0)
    {
        DAT_145ad9078 = DAT_145ad9078 | 1;
        FUN_141b41d40(DAT_145ad9070, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bebef0);
    }
    return DAT_145ad9070;
}
}   // namespace f4m_141102350

// @f4 0x1411023b0
namespace f4m_1411023b0 {
extern int DAT_145ad9038;
extern unsigned char DAT_145ad9030[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf00();

void* FUN_1411023b0()
{
    if ((DAT_145ad9038 & 1) == 0)
    {
        DAT_145ad9038 = DAT_145ad9038 | 1;
        FUN_141b41d40(DAT_145ad9030, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf00);
    }
    return DAT_145ad9030;
}
}   // namespace f4m_1411023b0

// @f4 0x141102410
namespace f4m_141102410 {
extern int DAT_145ad9058;
extern unsigned char DAT_145ad9050[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf10();

void* FUN_141102410()
{
    if ((DAT_145ad9058 & 1) == 0)
    {
        DAT_145ad9058 = DAT_145ad9058 | 1;
        FUN_141b41d40(DAT_145ad9050, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf10);
    }
    return DAT_145ad9050;
}
}   // namespace f4m_141102410

// @f4 0x141102470
namespace f4m_141102470 {
extern int DAT_145ad9048;
extern unsigned char DAT_145ad9040[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf20();

void* FUN_141102470()
{
    if ((DAT_145ad9048 & 1) == 0)
    {
        DAT_145ad9048 = DAT_145ad9048 | 1;
        FUN_141b41d40(DAT_145ad9040, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf20);
    }
    return DAT_145ad9040;
}
}   // namespace f4m_141102470

// @f4 0x1411024d0
namespace f4m_1411024d0 {
extern int DAT_145ad9068;
extern unsigned char DAT_145ad9060[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebf30();

void* FUN_1411024d0()
{
    if ((DAT_145ad9068 & 1) == 0)
    {
        DAT_145ad9068 = DAT_145ad9068 | 1;
        FUN_141b41d40(DAT_145ad9060, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebf30);
    }
    return DAT_145ad9060;
}
}   // namespace f4m_1411024d0

// @f4 0x141102530
namespace f4m_141102530 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad9080;
extern uint32_t DAT_145ad907c;
extern uint32_t DAT_145ad902c;
extern uint32_t DAT_145ad9028;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_141102530()
{
    if (!(DAT_145ad9080 & 1)) {
        DAT_145ad9080 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad902c & 1)) {
            DAT_145ad902c |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyRetreat", 0, 0);
            DAT_145ad9028 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad9028;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad907c = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad907c;
}
}   // namespace f4m_141102530

// @f4 0x141102610
namespace f4m_141102610 {
extern uint32_t DAT_145ad9088;
extern uint32_t DAT_145ad9084;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_141102530();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_141102610()
{
    if ((DAT_145ad9088 & 1) == 0) {
        DAT_145ad9088 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_141102530() ^ FUN_140872020() ^ base;
        DAT_145ad9084 = id;
        return id;
    }
    return DAT_145ad9084;
}
}   // namespace f4m_141102610

// @f4 0x1411026a0
namespace f4m_1411026a0 {
extern uint32_t DAT_145ad9098;
extern uint32_t DAT_145ad9094;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_141102530();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411026a0()
{
    if ((DAT_145ad9098 & 1) == 0) {
        DAT_145ad9098 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_141102530() ^ FUN_1408720a0() ^ base;
        DAT_145ad9094 = id;
        return id;
    }
    return DAT_145ad9094;
}
}   // namespace f4m_1411026a0

// @f4 0x141102730
namespace f4m_141102730 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad908c;
extern uint32_t DAT_145ad9090;

uint32_t FUN_141102530();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141102730()
{
    if ((DAT_145ad9090 & 1) == 0) {
        DAT_145ad9090 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad908c = FUN_141102530() ^ value2 ^ value;
    }
    return DAT_145ad908c;
}
}   // namespace f4m_141102730

// @f4 0x1411027e0
namespace f4m_1411027e0 {
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t FUN_141102530();

extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145ad90a0;
extern uint32_t DAT_145ad909c;

inline uint32_t GetCombatPathTypeID()
{
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
}

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// src: STRING "CombatPathDestinationNone" (type id combined from the base path type and the destination name)
uint32_t CombatPathDestinationNone_GetTypeID()
{
    if (!(DAT_145ad90a0 & 1)) {
        DAT_145ad90a0 |= 1;
        DAT_145ad909c = GetCombatPathTypeID() ^ GetCombatPathDestinationNoneNameID() ^ FUN_141102530();
    }
    return DAT_145ad909c;
}
}   // namespace f4m_1411027e0

// @f4 0x141102890
namespace f4m_141102890 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad90a8;
extern uint32_t DAT_145ad90a4;
extern uint32_t DAT_145ad902c;
extern uint32_t DAT_145ad9028;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d69af8[];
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
    if (!(DAT_145ad902c & 1)) {
        DAT_145ad902c |= 1;
        DAT_145ad9028 = StringHash(DAT_142d69af8);
    }
    return DAT_145ad9028;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_141102890()
{
    if (!(DAT_145ad90a8 & 1)) {
        DAT_145ad90a8 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad90a4 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad90a4;
}
}   // namespace f4m_141102890

// @f4 0x1411029a0
namespace f4m_1411029a0 {
extern uint32_t DAT_145ad9024, DAT_145ad9020;
extern const char DAT_142d69ad0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatApproachTargetPathController; caches the registered type ID.
uint32_t FUN_1411029a0() {
    if (!(DAT_145ad9024 & 1)) {
        DAT_145ad9024 |= 1;
        return DAT_145ad9020 = FUN_14108a550(DAT_142d69ad0);
    }
    return DAT_145ad9020;
}
}   // namespace f4m_1411029a0

// @f4 0x1411029e0
namespace f4m_1411029e0 {
extern "C" int32_t FUN_141b10470(void* out, const char* name, uint32_t r8d, uint32_t r9d);
extern "C" uint32_t DAT_145ad902c;
extern "C" int32_t DAT_145ad9028;

extern "C" int32_t FUN_1411029e0()
{
    if ((DAT_145ad902c & 1) == 0) {
        DAT_145ad902c |= 1;
        int32_t value = 0;
        FUN_141b10470(&value, "CombatPathingGoalPolicyRetreat", 0, 0);
        DAT_145ad9028 = value;
    }
    return DAT_145ad9028;
}
}   // namespace f4m_1411029e0

// @f4 0x141102a80
namespace f4m_141102a80 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* DAT_146a8c8f0;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_141102a80()
{
    ScopedOffsetContext* context = DAT_146a8c8f0;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_141102a80

// @f4 0x141102ad0
namespace f4m_141102ad0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d69af8[];
extern uint32_t DAT_145ad902c;
extern uint32_t DAT_145ad9028;
}

void* FUN_141102ad0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad902c & 1)) {
        DAT_145ad902c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d69af8, 0, 0);
        val = tmp;
        DAT_145ad9028 = val;
    } else {
        val = DAT_145ad9028;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141102ad0

// @f4 0x141102b50
namespace f4m_141102b50 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d69af8[];
extern uint32_t DAT_145ad902c;
extern uint32_t DAT_145ad9028;
}

void* FUN_141102b50(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad902c & 1)) {
        DAT_145ad902c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d69af8, 0, 0);
        val = tmp;
        DAT_145ad9028 = val;
    } else {
        val = DAT_145ad9028;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141102b50
