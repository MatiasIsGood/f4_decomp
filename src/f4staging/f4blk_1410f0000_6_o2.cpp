// src/f4staging/f4blk_1410f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <emmintrin.h>

// @f4 0x1410f6190
namespace f4m_1410f6190 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410f2590(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_1410f6190(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    FUN_1410f2590(target);
}
}   // namespace f4m_1410f6190

// @f4 0x1410f6200
namespace f4m_1410f6200 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410f1c40(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1410f6200(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    FUN_1410f1c40(self->data + off);
}
}   // namespace f4m_1410f6200

// @f4 0x1410f6260
namespace f4m_1410f6260 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410f2180(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1410f6260(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    FUN_1410f2180(self->data + off);
}
}   // namespace f4m_1410f6260

// @f4 0x1410f62c0
namespace f4m_1410f62c0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void FUN_14086c050(GrowStack4* stack, uint32_t size);   // makes room for the new size
void FUN_1410f2f30(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs FUN_1410f2f30 on the current
// frame.
void FUN_1410f62c0(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    FUN_14086c050(stack, size);
    stack->size = size;
    FUN_1410f2f30(stack->data + stack->frame);
}
}   // namespace f4m_1410f62c0

// @f4 0x1410f6300
namespace f4m_1410f6300 {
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

// The context CombatBehaviorContextBlock behaviors run in.  src: RTTI
class CombatBehaviorContextBlock {
public:
    // CombatBehaviorContextBlock::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410f1860();
    void Enter() { FUN_1410f1860(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextBlock* context = object.Get<CombatBehaviorContextBlock>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1410f6300

// @f4 0x1410f63c0
namespace f4m_1410f63c0 {
// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* FUN_1410f6ed0();
extern "C" void FUN_141164d70(void* apObject);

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

void FUN_1410f63c0(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = FUN_1410f6ed0();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    FUN_141164d70(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace f4m_1410f63c0

// @f4 0x1410f6440
namespace f4m_1410f6440 {
// Runtime data a combat behavior tree node hands to its child-count virtuals:
// the base of the child record buffer and the signed count they adjust.
struct CombatBehaviorNodeData
{
    void* recordBuffer;  // 0x00
    int   unk08;         // 0x08
    int   childCount;    // 0x0C
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "");

// Stand-in for the behavior tree node object base; only the virtual slots
// around slot 3 are declared here.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_1410f6440(CombatBehaviorNodeData* nodeData);
};

// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>
// (src: RTTI): shrinks the child count of the given node data by 4.
void CombatBehaviorTreeNodeObjectBase::FUN_1410f6440(CombatBehaviorNodeData* nodeData)
{
    nodeData->childCount -= 4;
}
}   // namespace f4m_1410f6440

// @f4 0x1410f6450
namespace f4m_1410f6450 {
// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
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
class CombatBehaviorBlock {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x18];
    };

    // CombatBehaviorBlock::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_1410f2ae0();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorBlock>()->FUN_1410f2ae0();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorBlock::Context) + 3) & ~3u;
    CombatBehaviorBlock::Context* context = reinterpret_cast<CombatBehaviorBlock::Context*>(stack.buffer + (stack.size - popped));
    (void)context;
    stack.size -= popped;
}
}   // namespace f4m_1410f6450

// @f4 0x1410f6480
namespace f4m_1410f6480 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1410f2020(uint64_t value);

void FUN_1410f6480(uint64_t context, Object* object)
{
    FUN_1410f2020(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_1410f6480

// @f4 0x1410f64b0
namespace f4m_1410f64b0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1410f2430(uint64_t value);

void FUN_1410f64b0(uint64_t context, Object* object)
{
    FUN_1410f2430(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_1410f64b0

// @f4 0x1410f64e0
namespace f4m_1410f64e0 {
// src: RTTI: virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>.
// Shrinks the signed child counter at +0x0C of the tree node it is given by 4.

class CbParryTreeNodeSlot3
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_1410f64e0(void* node);
};

void CbParryTreeNodeSlot3::FUN_1410f64e0(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410f64e0

// @f4 0x1410f64f0
namespace f4m_1410f64f0 {
struct ScrapStackEntry_1410f64f0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410f64f0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410f64f0* heap;
        ScrapStackEntry_1410f64f0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410f64f0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410f64f0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410f64f0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410f64f0 entries; // 010
};

__declspec(thread) extern ScrapStack_1410f64f0* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_1410f64f0* stack, bool flag);
void FUN_1410c7be0(ScrapStack_1410f64f0* stack);
void FUN_1410c7e40(ScrapStack_1410f64f0* stack);

void FUN_1410f64f0(void* address)
{
    ScrapStack_1410f64f0* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_1410f64f0

// @f4 0x1410f65f0
namespace f4m_1410f65f0 {
extern int DAT_145ad8f88;
extern unsigned char DAT_145ad8f80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebde0();

void* FUN_1410f65f0()
{
    if ((DAT_145ad8f88 & 1) == 0)
    {
        DAT_145ad8f88 = DAT_145ad8f88 | 1;
        FUN_141b41d40(DAT_145ad8f80, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bebde0);
    }
    return DAT_145ad8f80;
}
}   // namespace f4m_1410f65f0

// @f4 0x1410f6650
namespace f4m_1410f6650 {
extern int DAT_145ad8f48;
extern unsigned char DAT_145ad8f40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebdf0();

void* FUN_1410f6650()
{
    if ((DAT_145ad8f48 & 1) == 0)
    {
        DAT_145ad8f48 = DAT_145ad8f48 | 1;
        FUN_141b41d40(DAT_145ad8f40, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebdf0);
    }
    return DAT_145ad8f40;
}
}   // namespace f4m_1410f6650

// @f4 0x1410f66b0
namespace f4m_1410f66b0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad8f58;
extern FixedString DAT_145ad8f50;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bebe00();

// The node type name, built on first use and released at exit.
const FixedString* FUN_1410f66b0()
{
    if (!(DAT_145ad8f58 & 1))
    {
        DAT_145ad8f58 |= 1;
        FUN_141b41d40(&DAT_145ad8f50, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bebe00);
    }
    return &DAT_145ad8f50;
}
}   // namespace f4m_1410f66b0

// @f4 0x1410f6710
namespace f4m_1410f6710 {
extern int DAT_145ad8f38;
extern unsigned char DAT_145ad8f30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe10();

void* FUN_1410f6710()
{
    if ((DAT_145ad8f38 & 1) == 0)
    {
        DAT_145ad8f38 = DAT_145ad8f38 | 1;
        FUN_141b41d40(DAT_145ad8f30, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe10);
    }
    return DAT_145ad8f30;
}
}   // namespace f4m_1410f6710

// @f4 0x1410f6770
namespace f4m_1410f6770 {
extern int DAT_145ad8f68;
extern unsigned char DAT_145ad8f60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe20();

void* FUN_1410f6770()
{
    if ((DAT_145ad8f68 & 1) == 0)
    {
        DAT_145ad8f68 = DAT_145ad8f68 | 1;
        FUN_141b41d40(DAT_145ad8f60, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe20);
    }
    return DAT_145ad8f60;
}
}   // namespace f4m_1410f6770

// @f4 0x1410f67d0
namespace f4m_1410f67d0 {
extern int DAT_145ad8f78;
extern unsigned char DAT_145ad8f70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe30();

void* FUN_1410f67d0()
{
    if ((DAT_145ad8f78 & 1) == 0)
    {
        DAT_145ad8f78 = DAT_145ad8f78 | 1;
        FUN_141b41d40(DAT_145ad8f70, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe30);
    }
    return DAT_145ad8f70;
}
}   // namespace f4m_1410f67d0

// @f4 0x1410f6880
namespace f4m_1410f6880 {
struct Element_1410f6880
{
    uint64_t pad;
    uint32_t offset;    // 0x08
    uint32_t pad2;
};

struct Table_1410f6880
{
    uint64_t base;          // 0x00
    uint64_t pad;
    uint32_t flags;         // 0x10: high bit = inline storage
    uint32_t pad2;
    union {
        Element_1410f6880* heap;
        Element_1410f6880 local[1];
    };                      // 0x18
};

struct ThreadCtx_1410f6880
{
    char pad[0x128];
    Table_1410f6880* table;     // 0x128
    uint64_t index;             // 0x130
};

extern __declspec(thread) ThreadCtx_1410f6880* DAT_146a8c8f0;

uint64_t FUN_1410f6880()
{
    ThreadCtx_1410f6880* ctx = DAT_146a8c8f0;
    Table_1410f6880* table = ctx->table;
    uint64_t index = ctx->index;
    Element_1410f6880* elements = (table->flags & 0x80000000) ? table->local : table->heap;
    return table->base + elements[(uint32_t)index].offset;
}
}   // namespace f4m_1410f6880

// @f4 0x1410f68d0
namespace f4m_1410f68d0 {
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
char* GetThreadScopedEntryAddress_1410f68d0()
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
}   // namespace f4m_1410f68d0

// @f4 0x1410f6920
namespace f4m_1410f6920 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1410f6ed0();

int FUN_1410f6920()
{
    Object* obj = FUN_1410f6ed0();
    return obj->field;
}
}   // namespace f4m_1410f6920

// @f4 0x1410f6940
namespace f4m_1410f6940 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1410f6ed0();

extern "C" uint32_t FUN_1410f6940()
{
    UnkStruct_1410d8d10* ptr = FUN_1410f6ed0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1410f6940

// @f4 0x1410f6960
namespace f4m_1410f6960 {
extern int DAT_145ad8f88;
extern unsigned char DAT_145ad8f80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebde0();

void* FUN_1410f6960()
{
    if ((DAT_145ad8f88 & 1) == 0)
    {
        DAT_145ad8f88 = DAT_145ad8f88 | 1;
        FUN_141b41d40(DAT_145ad8f80, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bebde0);
    }
    return DAT_145ad8f80;
}
}   // namespace f4m_1410f6960

// @f4 0x1410f69c0
namespace f4m_1410f69c0 {
class BSFixedString;
class CombatBehaviorBash;
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    const BSFixedString& GetTypeName() const;
};

extern BSFixedString DAT_145ad8f40;
extern uint32_t DAT_145ad8f48;
extern void FUN_141b41d40(BSFixedString* string, const char* value);
extern void FUN_142bebdf0();
extern int FUN_142936bcc(void (*callback)());

// src: RTTI for CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>; string identifies the node type.
template <>
const BSFixedString& CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetTypeName() const
{
    if (!(DAT_145ad8f48 & 1)) {
        DAT_145ad8f48 |= 1;
        FUN_141b41d40(&DAT_145ad8f40, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebdf0);
    }
    return DAT_145ad8f40;
}
}   // namespace f4m_1410f69c0

// @f4 0x1410f6a20
namespace f4m_1410f6a20 {
extern int DAT_145ad8f58;
extern unsigned char DAT_145ad8f50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe00();

void* FUN_1410f6a20()
{
    if ((DAT_145ad8f58 & 1) == 0)
    {
        DAT_145ad8f58 = DAT_145ad8f58 | 1;
        FUN_141b41d40(DAT_145ad8f50, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe00);
    }
    return DAT_145ad8f50;
}
}   // namespace f4m_1410f6a20

// @f4 0x1410f6a80
namespace f4m_1410f6a80 {
extern int DAT_145ad8f38;
extern unsigned char DAT_145ad8f30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe10();

void* FUN_1410f6a80()
{
    if ((DAT_145ad8f38 & 1) == 0)
    {
        DAT_145ad8f38 = DAT_145ad8f38 | 1;
        FUN_141b41d40(DAT_145ad8f30, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe10);
    }
    return DAT_145ad8f30;
}
}   // namespace f4m_1410f6a80

// @f4 0x1410f6ae0
namespace f4m_1410f6ae0 {
extern int DAT_145ad8f68;
extern unsigned char DAT_145ad8f60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe20();

void* FUN_1410f6ae0()
{
    if ((DAT_145ad8f68 & 1) == 0)
    {
        DAT_145ad8f68 = DAT_145ad8f68 | 1;
        FUN_141b41d40(DAT_145ad8f60, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe20);
    }
    return DAT_145ad8f60;
}
}   // namespace f4m_1410f6ae0

// @f4 0x1410f6b40
namespace f4m_1410f6b40 {
extern int DAT_145ad8f78;
extern unsigned char DAT_145ad8f70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebe30();

void* FUN_1410f6b40()
{
    if ((DAT_145ad8f78 & 1) == 0)
    {
        DAT_145ad8f78 = DAT_145ad8f78 | 1;
        FUN_141b41d40(DAT_145ad8f70, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebe30);
    }
    return DAT_145ad8f70;
}
}   // namespace f4m_1410f6b40

// @f4 0x1410f6ba0
namespace f4m_1410f6ba0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410f6ba0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Value.Expression.Function)();
}
}   // namespace f4m_1410f6ba0

// @f4 0x1410f6cc0
namespace f4m_1410f6cc0 {
void FUN_14086c050(void*, int);

void FUN_1410f6cc0(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410f6cc0

// @f4 0x1410f6cf0
namespace f4m_1410f6cf0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140e8f110(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_1410f6cf0(Cls_1408988d0* self, Cls_1408988d0* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    FUN_14086c050(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    FUN_140e8f110(q, src);
    FUN_140e8f110(q + 8, src);
    FUN_140e8f110(q + 0x10, src);
}
}   // namespace f4m_1410f6cf0

// @f4 0x1410f6d90
namespace f4m_1410f6d90 {
void FUN_14086c050(void* object, int value);
void FUN_140e8f110(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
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

void FUN_1410f6d90(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    FUN_140e8f110(destination, source);
    FUN_140e8f110(destination + 8, source);
}
}   // namespace f4m_1410f6d90

// @f4 0x1410f6e10
namespace f4m_1410f6e10 {
// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void FUN_14086c050(CombatBehaviorStack* stack, unsigned int newSize);
void FUN_140e8f110(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::LoadGame  // src: PDB 1.10.155
void FUN_1410f6e10(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    FUN_14086c050(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* v8 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    FUN_140e8f110(v8, apLoadGameBuffer);
    FUN_140e8f110(v8 + 1, apLoadGameBuffer);
}
}   // namespace f4m_1410f6e10

// @f4 0x1410f6e90
namespace f4m_1410f6e90 {
void FUN_14086c050(void*, int);

void FUN_1410f6e90(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410f6e90

// @f4 0x1410f6ed0
namespace f4m_1410f6ed0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TransferStorage
{
    void* entries;
    uint32_t capacity;
};

struct TransferState
{
    uint32_t count;
};

struct TransferList
{
    TransferStorage storage;
    TransferState state;
};

extern volatile long DAT_145ad8f8c;
extern TransferList DAT_145ad8f90;
extern uint32_t DAT_145ad8fb0;

void FUN_141b10fd0(TransferStorage* storage);
void FUN_141b10d00(TransferState* state);
void FUN_142bebd80();
int FUN_142936bcc(void (*cleanup)());

struct InitializationWait
{
    uint32_t attempts;

    void Pause()
    {
        if (attempts < 10000)
        {
            ++attempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

TransferList* FUN_1410f6ed0()
{
    long state = DAT_145ad8f8c;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145ad8f8c, 1, 0);
        if (state == 1)
        {
            InitializationWait wait = { 0 };
            do
            {
                wait.Pause();
                state = DAT_145ad8f8c;
            } while (state == 1);
        }
    }

    if (!(DAT_145ad8fb0 & 1))
    {
        DAT_145ad8fb0 |= 1;
        FUN_141b10fd0(&DAT_145ad8f90.storage);
        FUN_141b10d00(&DAT_145ad8f90.state);
        FUN_142936bcc(FUN_142bebd80);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145ad8f8c = 2;
    }
    return &DAT_145ad8f90;
}
}   // namespace f4m_1410f6ed0

// @f4 0x1410f6f90
namespace f4m_1410f6f90 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411661c0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1410f6f90(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411661c0(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410f6f90

// @f4 0x1410f6fb0
namespace f4m_1410f6fb0 {
// Does nothing (an empty override or callback).
void FUN_1410f6fb0()
{
}
}   // namespace f4m_1410f6fb0

// @f4 0x1410f6fc0
namespace f4m_1410f6fc0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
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
class CombatBehaviorBlock {
public:
    AITimer aiTimer00;
    AITimer aiTimer08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBlock's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorBlock* object = thread->GetObject<CombatBehaviorBlock>();
    object->aiTimer00.FUN_140e8f060(buffer);
    object->aiTimer08.FUN_140e8f060(buffer);
    object->aiTimer10.FUN_140e8f060(buffer);
}
}   // namespace f4m_1410f6fc0
