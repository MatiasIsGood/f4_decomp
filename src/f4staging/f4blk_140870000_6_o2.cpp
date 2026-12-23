// src/f4staging/f4blk_140870000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140876020
namespace f4m_140876020 {
extern int DAT_145a5c748;
extern unsigned char DAT_145a5c740[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fe0();

void* FUN_140876020()
{
    if ((DAT_145a5c748 & 1) == 0)
    {
        DAT_145a5c748 = DAT_145a5c748 | 1;
        FUN_141b41d40(DAT_145a5c740, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fe0);
    }
    return DAT_145a5c740;
}
}   // namespace f4m_140876020

// @f4 0x140876080
namespace f4m_140876080 {
extern int DAT_145a5c668;
extern unsigned char DAT_145a5c660[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4ff0();

void* FUN_140876080()
{
    if ((DAT_145a5c668 & 1) == 0)
    {
        DAT_145a5c668 = DAT_145a5c668 | 1;
        FUN_141b41d40(DAT_145a5c660, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4ff0);
    }
    return DAT_145a5c660;
}
}   // namespace f4m_140876080

// @f4 0x1408760e0
namespace f4m_1408760e0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a5c6e0;
extern uint32_t DAT_145a5c6e8;
void DAT_142bc5000();

void FUN_141b41d40(FixedString* name, const char* text);
int FUN_142936bcc(void (*cleanup)());

FixedString* FUN_1408760e0()
{
    if (!(DAT_145a5c6e8 & 1))
    {
        DAT_145a5c6e8 |= 1;
        FUN_141b41d40(&DAT_145a5c6e0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc5000);
    }
    return &DAT_145a5c6e0;
}
}   // namespace f4m_1408760e0

// @f4 0x140876140
namespace f4m_140876140 {
extern int DAT_145a5c718;
extern unsigned char DAT_145a5c710[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5010();

void* FUN_140876140()
{
    if ((DAT_145a5c718 & 1) == 0)
    {
        DAT_145a5c718 = DAT_145a5c718 | 1;
        FUN_141b41d40(DAT_145a5c710, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5010);
    }
    return DAT_145a5c710;
}
}   // namespace f4m_140876140

// @f4 0x1408761a0
namespace f4m_1408761a0 {
extern int DAT_145a5c608;
extern unsigned char DAT_145a5c600[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5020();

void* FUN_1408761a0()
{
    if ((DAT_145a5c608 & 1) == 0)
    {
        DAT_145a5c608 = DAT_145a5c608 | 1;
        FUN_141b41d40(DAT_145a5c600, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5020);
    }
    return DAT_145a5c600;
}
}   // namespace f4m_1408761a0

// @f4 0x140876200
namespace f4m_140876200 {
extern int DAT_145a5c728;
extern unsigned char DAT_145a5c720[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5030();

void* FUN_140876200()
{
    if ((DAT_145a5c728 & 1) == 0)
    {
        DAT_145a5c728 = DAT_145a5c728 | 1;
        FUN_141b41d40(DAT_145a5c720, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5030);
    }
    return DAT_145a5c720;
}
}   // namespace f4m_140876200

// @f4 0x140876260
namespace f4m_140876260 {
extern int DAT_145a5c628;
extern unsigned char DAT_145a5c620[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5040();

void* FUN_140876260()
{
    if ((DAT_145a5c628 & 1) == 0)
    {
        DAT_145a5c628 = DAT_145a5c628 | 1;
        FUN_141b41d40(DAT_145a5c620, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5040);
    }
    return DAT_145a5c620;
}
}   // namespace f4m_140876260

// @f4 0x1408762c0
namespace f4m_1408762c0 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145a5c648;
extern Obj DAT_145a5c640;
extern void* DAT_142bc5050;
void FUN_141b41d40(Obj* obj, const char* name);
void FUN_142936bcc(void* reg);
// Returns the singleton, constructing it on first use.
Obj* FUN_1408762c0()
{
    if (!(DAT_145a5c648 & 1)) {
        DAT_145a5c648 |= 1;
        FUN_141b41d40(&DAT_145a5c640, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(&DAT_142bc5050);
    }
    return &DAT_145a5c640;
}
}   // namespace f4m_1408762c0

// @f4 0x140876320
namespace f4m_140876320 {
extern int DAT_145a5c6c8;
extern unsigned char DAT_145a5c6c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5060();

void* FUN_140876320()
{
    if ((DAT_145a5c6c8 & 1) == 0)
    {
        DAT_145a5c6c8 = DAT_145a5c6c8 | 1;
        FUN_141b41d40(DAT_145a5c6c0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5060);
    }
    return DAT_145a5c6c0;
}
}   // namespace f4m_140876320

// @f4 0x140876380
namespace f4m_140876380 {
extern int DAT_145a5c6b8;
extern unsigned char DAT_145a5c6b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5070();

void* FUN_140876380()
{
    if ((DAT_145a5c6b8 & 1) == 0)
    {
        DAT_145a5c6b8 = DAT_145a5c6b8 | 1;
        FUN_141b41d40(DAT_145a5c6b0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5070);
    }
    return DAT_145a5c6b0;
}
}   // namespace f4m_140876380

// @f4 0x1408763e0
namespace f4m_1408763e0 {
extern int DAT_145a5c708;
extern unsigned char DAT_145a5c700[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5080();

void* FUN_1408763e0()
{
    if ((DAT_145a5c708 & 1) == 0)
    {
        DAT_145a5c708 = DAT_145a5c708 | 1;
        FUN_141b41d40(DAT_145a5c700, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5080);
    }
    return DAT_145a5c700;
}
}   // namespace f4m_1408763e0

// @f4 0x140876440
namespace f4m_140876440 {
extern int DAT_145a5c688;
extern unsigned char DAT_145a5c680[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5090();

void* FUN_140876440()
{
    if ((DAT_145a5c688 & 1) == 0)
    {
        DAT_145a5c688 = DAT_145a5c688 | 1;
        FUN_141b41d40(DAT_145a5c680, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5090);
    }
    return DAT_145a5c680;
}
}   // namespace f4m_140876440

// @f4 0x1408764a0
namespace f4m_1408764a0 {
void FUN_140871540();

void FUN_1408764a0(void)
{
    FUN_140871540();
    return;
}
}   // namespace f4m_1408764a0

// @f4 0x1408764b0
namespace f4m_1408764b0 {
void FUN_140871640();

void FUN_1408764b0(void)
{
    FUN_140871640();
    return;
}
}   // namespace f4m_1408764b0

// @f4 0x1408764c0
namespace f4m_1408764c0 {
void FUN_140871e00();

void FUN_1408764c0(void)
{
    FUN_140871e00();
    return;
}
}   // namespace f4m_1408764c0

// @f4 0x1408764d0
namespace f4m_1408764d0 {
void FUN_140871f10();

void FUN_1408764d0(void)
{
    FUN_140871f10();
    return;
}
}   // namespace f4m_1408764d0

// @f4 0x1408764e0
namespace f4m_1408764e0 {
extern int DAT_145a59510;
extern unsigned char DAT_145a59508[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc50c0();

void* FUN_1408764e0()
{
    if ((DAT_145a59510 & 1) == 0)
    {
        DAT_145a59510 = DAT_145a59510 | 1;
        FUN_141b41d40(DAT_145a59508, "CombatBehaviorTreeCreateContextNode");
        FUN_142936bcc(FUN_142bc50c0);
    }
    return DAT_145a59508;
}
}   // namespace f4m_1408764e0

// @f4 0x140876540
namespace f4m_140876540 {
// src: reasoned name. An object with a uint32_t field at +0x30.
struct FieldHolder_u32_30 {
    char unk00[0x30];
    uint32_t field;  // 30
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_140876540(const FieldHolder_u32_30* holder)
{
    return holder->field;
}
}   // namespace f4m_140876540

// @f4 0x140876550
namespace f4m_140876550 {
// addr: 0x140876550
// src: reasoned name

struct ValueEntry140876550
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray140876550
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry140876550* heapEntries;
        ValueEntry140876550 localEntries[1];
    };

    ValueEntry140876550* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle140876550
{
    ValueArray140876550* values;
    uint32_t index;
};

struct ThreadContext140876550
{
    char pad000[0x128];
    ValueHandle140876550 handle;
};

extern __declspec(thread) ThreadContext140876550* DAT_146a8c8f0;

inline void* GetValuePointer140876550(ValueArray140876550* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct TargetBaseA140876550
{
    uint64_t unk00;
};

struct TargetBaseB140876550
{
    uint64_t unk00;
};

struct Target140876550 : TargetBaseA140876550, TargetBaseB140876550
{
    bool Evaluate(bool flag);
};

typedef bool (Target140876550::*Evaluator140876550)(bool flag);

struct ValueNode140876550
{
    char pad00[0x30];
    Evaluator140876550 evaluator;
    bool flag;
};

uint32_t FUN_140876550(const ValueNode140876550* node)
{
    return (((Target140876550*)GetValuePointer140876550(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*node->evaluator)(node->flag);
}
}   // namespace f4m_140876550

// @f4 0x1408765c0
namespace f4m_1408765c0 {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry1408765c0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408765c0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408765c0* heapEntries;
        ValueEntry1408765c0 localEntries[1];
    };

    ValueEntry1408765c0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408765c0
{
    ValueArray1408765c0* values;
    uint32_t index;
};

struct ThreadContext1408765c0
{
    char pad000[0x128];
    ValueHandle1408765c0 handle;
};

extern __declspec(thread) ThreadContext1408765c0* DAT_146a8c8f0;

inline void* GetValuePointer1408765c0(ValueArray1408765c0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408765c0
{
    uint64_t unk00;
};

struct ContextBaseB1408765c0
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : ContextBaseA1408765c0, ContextBaseB1408765c0
{
    bool Test() const;
};

typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc1408765c0)() const;

struct ValueNode1408765c0
{
    char pad00[0x30];
    MemberFunc1408765c0 func;
};

uint32_t FUN_1408765c0(const ValueNode1408765c0* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer1408765c0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*node->func)();
}
}   // namespace f4m_1408765c0

// @f4 0x140876620
namespace f4m_140876620 {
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
class CombatBehaviorContextCloseMovement {};
class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {};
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
// src: PC_PDB_2019 0x140876620
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)();
}
}   // namespace f4m_140876620

// @f4 0x140876680
namespace f4m_140876680 {
class StepTarget;

// src: reasoned name. A step: what it is run on at +0x30 (a function) and the source of its argument at +0x38.
struct DeferredCall {
    char unk00[0x30];
    void (*run)(StepTarget* target);  // 30
    char source[8];                   // 38
};

StepTarget* FUN_1410c97a0(void* source);  // resolves the argument

// src: reasoned name (one instance of a template). Resolves the argument and runs the call on it.
void FUN_140876680(DeferredCall* call)
{
    call->run(FUN_1410c97a0(call->source));
}
}   // namespace f4m_140876680

// @f4 0x1408767a0
namespace f4m_1408767a0 {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0xc bytes through a temporary scrap-allocator functor.
void FUN_1408767a0(ScrapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0xc);
}
}   // namespace f4m_1408767a0

// @f4 0x1408767e0
namespace f4m_1408767e0 {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0x40 bytes through a temporary scrap-allocator functor.
void FUN_1408767e0(ScrapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0x40);
}
}   // namespace f4m_1408767e0

// @f4 0x140876880
namespace f4m_140876880 {
// addr: 0x140876880
// src: PC_PDB_2019 0x140876880
// src: reasoned layouts from the disassembly
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert

extern unsigned char DAT_142c49db8[];

struct AllocatorFunctor_140876880 {
    void* vtbl;
    void* allocator;
};

bool FUN_141b10e10(void* base, AllocatorFunctor_140876880& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

struct InnerTuple_140876880 {
    InnerTuple_140876880(const InnerTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    uint32_t first;
    bool second;
};

struct OuterTuple_140876880 {
    OuterTuple_140876880(const OuterTuple_140876880& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    float first;
    InnerTuple_140876880 second;
};

struct ScrapTupleArray_140876880 {
    void* heap;
    OuterTuple_140876880* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

bool FUN_140876880(ScrapTupleArray_140876880* self, uint32_t aiIndex, const OuterTuple_140876880& aValue) {
    AllocatorFunctor_140876880 functor;
    functor.vtbl = DAT_142c49db8;
    functor.allocator = self;
    OuterTuple_140876880* p = self->data;
    bool result = FUN_141b10e10(&self->size, functor, p, self->capacity, aiIndex, sizeof(OuterTuple_140876880));
    if (result) {
        p = &self->data[aiIndex];
        new (p) OuterTuple_140876880(aValue);
    }
    return result;
}
}   // namespace f4m_140876880

// @f4 0x140876910
namespace f4m_140876910 {
struct ScrapEntry_140876910 {
    uint64_t key;            
    uint16_t flags;          
    uint8_t unk0a;           
    uint8_t unk0b;           
    uint32_t unk0c;          
    uint32_t value;          
    uint32_t unk14;          
};

struct ScrapEntryArray_140876910 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;             
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ScrapEntryAllocatorFunctor_140876910;

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140876910(ScrapEntryArray_140876910* array, uint32_t index, const ScrapEntry_140876910* entry)
{
    ScrapEntryAllocatorFunctor_140876910 allocator(&array->allocator);
    bool added = FUN_141b10e10(&array->base, allocator, array->allocator.data, array->allocator.capacity, index, sizeof(ScrapEntry_140876910));
    if (added)
    {
        ScrapEntry_140876910* slot = (ScrapEntry_140876910*)array->allocator.data + index;
        if (slot)
        {
            slot->key = entry->key;
            slot->flags = entry->flags;
            slot->value = entry->value;
        }
    }
    return added;
}
}   // namespace f4m_140876910

// @f4 0x1408769a0
namespace f4m_1408769a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    unsigned short m24; // +0x24
    unsigned char m26; // +0x26
    unsigned char m27; // +0x27
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    unsigned short m24; // +0x24
    unsigned char m26; // +0x26
    unsigned char m27; // +0x27
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
unsigned char FUN_141b10e10(void*, void*, void*, int, int, int);

int FUN_1408769a0(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m8;
    void* value2 = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c4a948;
    unsigned char result = FUN_141b10e10(&apArg1->m10, &tmp, value2, value, apArg2, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
        sub->m24 = apArg3->m24;
        sub->m26 = apArg3->m26;
        sub->m27 = apArg3->m27;
    }
    return result;
}
}   // namespace f4m_1408769a0

// @f4 0x140876a60
namespace f4m_140876a60 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0xc-byte items, passing the current block and capacity with a scrap-allocator functor.
void FUN_140876a60(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0xc);
}
}   // namespace f4m_140876a60

// @f4 0x140876aa0
namespace f4m_140876aa0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current block and capacity with a heap-allocator functor.
void FUN_140876aa0(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x18);
}
}   // namespace f4m_140876aa0

// @f4 0x140876ae0
namespace f4m_140876ae0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x28-byte items, passing the current block and capacity with a heap-allocator functor.
void FUN_140876ae0(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x28);
}
}   // namespace f4m_140876ae0

// @f4 0x140876b20
namespace f4m_140876b20 {
// src: PC_PDB_2019 0x140876b20
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp
// Charge policy goal test: ask the LOS map, or the base policy, whether the
// search node is the goal, then record the goal's charge state.

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE = 0,
        RESULT_DONE = 1
    };
};

class BSFastNavmeshTriLocation
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;             // +0x20
    unsigned short usUserData;   // +0x24
    unsigned char ucGoalIndex;   // +0x26
    unsigned char ucFlags;       // +0x27
};

// Object reached through the policy's first pointer member.
class CombatPathingGoal
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned int uiFlags;        // +0x48
};

class CombatPathingSearch
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned long long unk68;    // +0x68
    unsigned long long unk70;    // +0x70
    unsigned long long unk78;    // +0x78
    unsigned long long unk80;    // +0x80
    unsigned long long unk88;    // +0x88
    unsigned long long unk90;    // +0x90
    unsigned long long unk98;    // +0x98
    unsigned long long unkA0;    // +0xA0
    unsigned long long unkA8;    // +0xA8
    unsigned long long unkB0;    // +0xB0
    unsigned long long unkB8;    // +0xB8
    unsigned long long unkC0;    // +0xC0
    unsigned long long unkC8;    // +0xC8
    unsigned long long unkD0;    // +0xD0
    unsigned long long unkD8;    // +0xD8
    unsigned long long unkE0;    // +0xE0
    unsigned long long unkE8;    // +0xE8
    unsigned long long unkF0;    // +0xF0
    unsigned long long unkF8;    // +0xF8
    unsigned long long unk100;   // +0x100
    unsigned long long unk108;   // +0x108
    unsigned long long unk110;   // +0x110
    CombatPathingGoal* spGoal;   // +0x118
};

// The policy's pointer at +0x28; its +0x68 is compared with 3.
class CombatPathingLOSMap
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned int uiState;        // +0x68
};

class CombatChargingSearchData
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned int uiChargeState;  // +0x58
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy
{
public:
    bool IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatPathingSearch* spSearch;        // +0x00
    unsigned long long unk08;             // +0x08
    unsigned long long unk10;             // +0x10
    unsigned long long unk18;             // +0x18
    unsigned long long unk20;             // +0x20
    CombatPathingLOSMap* spLOSMap;        // +0x28
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    RESULT IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatChargingSearchData* spSearchData;  // +0x30
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyCharge::IsGoal(
    CombatNavmeshSearchNode const& arNode)
{
    RESULT eResult = RESULT_NONE;
    if (spLOSMap)
    {
        if (spLOSMap->uiState == 3)
        {
            eResult = RESULT_DONE;
        }
    }
    else
    {
        eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode)
                      ? RESULT_DONE
                      : RESULT_NONE;
    }

    if (eResult == RESULT_DONE)
    {
        spSearchData->uiChargeState = spSearch->spGoal->uiFlags & 0xF;
    }
    return eResult;
}
}   // namespace f4m_140876b20

// @f4 0x140876c10
namespace f4m_140876c10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_140876c10(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_140876c10, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_140876c10(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_140876c10

// @f4 0x140876cd0
namespace f4m_140876cd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_140876cd0(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_140876cd0, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_140876cd0(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_140876cd0

// @f4 0x140876d90
namespace f4m_140876d90 {
struct SearchPayload_140876d90
{
    uint8_t unk00[8];
};

struct SearchNode_140876d90
{
    uint64_t unk00;
    SearchPayload_140876d90 unk08;
};

struct SearchState_140876d90
{
    uint8_t unk00[8];
};

struct NavSearch_140876d90
{
    uint8_t pad[0x1c0];
    SearchNode_140876d90* unk1C0;
    uint8_t pad2[8];
    SearchState_140876d90 unk1D0;
};

uint8_t FUN_140876b80(SearchState_140876d90* state, SearchPayload_140876d90* payload);
void FUN_1411e6ac0(NavSearch_140876d90* self, SearchNode_140876d90* node);
void FUN_14086baf0(NavSearch_140876d90* self);

bool FUN_140876d90(NavSearch_140876d90* self, SearchNode_140876d90* node)
{
    uint32_t result = FUN_140876b80(&self->unk1D0, &node->unk08);
    if (result == 5) {
        FUN_1411e6ac0(self, node);
        FUN_14086baf0(self);
    } else if (result == 2) {
        self->unk1C0 = node;
    }
    return result == 1;
}
}   // namespace f4m_140876d90

// @f4 0x140876e00
namespace f4m_140876e00 {
// src: RTTI
struct CombatNavmeshSearchT {
    char pad[0x1c0];
    void* field_1c0;
    char pad3[8];
    char field_1d0;
};

// src: reasoned from owner class and call site
struct PathRequest {
    char pad[8];
    char field_8;
};

unsigned char FUN_140876b80(void* a, void* b);
void FUN_1411e6ac0(void* a, void* b);
void FUN_14086baf0(void* a);

bool FUN_140876e00(CombatNavmeshSearchT* self, PathRequest* p)
{
    int status = FUN_140876b80(&self->field_1d0, &p->field_8);
    if (status == 5) {
        FUN_1411e6ac0(self, p);
        FUN_14086baf0(self);
    } else if (status == 2) {
        self->field_1c0 = p;
    }
    return status == 1;
}
}   // namespace f4m_140876e00

// @f4 0x140876e70
namespace f4m_140876e70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned name. Whether the recorded thread id is the calling thread's.
bool FUN_140876e70(const uint32_t* threadId)
{
    return *threadId == GetCurrentThreadId();
}
}   // namespace f4m_140876e70

// @f4 0x140876ea0
namespace f4m_140876ea0 {
float FUN_14108e920(void* object);  // a measure of the object

// src: reasoned name (one instance of a test template). Whether the measure is above zero.
bool FUN_140876ea0(void* object)
{
    return FUN_14108e920(object) > 0.0f;
}
}   // namespace f4m_140876ea0

// @f4 0x140876ed0
namespace f4m_140876ed0 {
struct Object;
struct Type_146a8c8f0;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

struct Type_146a8c8f0
{
	char pad00[0x138];
	unsigned __int64 u138;
	char pad140[0x18];
	unsigned __int64 u158;
};

extern unsigned int DAT_1438cce00;
extern __declspec(thread) Type_146a8c8f0* DAT_146a8c8f0;
extern MemoryManager DAT_1438cc980;
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_140e8f110(void*, unsigned __int64);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1410c7710(unsigned __int64, unsigned __int64, Type_146a8c8f0*);
void FUN_1410c7c80(unsigned __int64, unsigned __int64);
void FUN_1410c80b0(unsigned __int64, unsigned __int64);

void FUN_140876ed0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k10, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k14, 4, 4);
	FUN_140e8f110(&apThis->k18, auiArg1);
	Type_146a8c8f0* v0 = DAT_146a8c8f0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = FUN_1410c7710(r4, v0->u158, v0);
	v1 = r5;
	}
	apThis->u8 = v1;
	FUN_1410c7c80(v1, v0->u138);
	FUN_1410c80b0(auiArg1, apThis->u8);
}
}   // namespace f4m_140876ed0
