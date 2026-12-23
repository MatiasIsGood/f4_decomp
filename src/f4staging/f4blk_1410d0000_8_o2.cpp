// src/f4staging/f4blk_1410d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1410d80c0
namespace f4m_1410d80c0 {
extern int DAT_145ad8c08;
extern unsigned char DAT_145ad8c00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8c0();

void* FUN_1410d80c0()
{
    if ((DAT_145ad8c08 & 1) == 0)
    {
        DAT_145ad8c08 = DAT_145ad8c08 | 1;
        FUN_141b41d40(DAT_145ad8c00, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beb8c0);
    }
    return DAT_145ad8c00;
}
}   // namespace f4m_1410d80c0

// @f4 0x1410d8120
namespace f4m_1410d8120 {
extern int DAT_145ad8bf8;
extern unsigned char DAT_145ad8bf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8d0();

void* FUN_1410d8120()
{
    if ((DAT_145ad8bf8 & 1) == 0)
    {
        DAT_145ad8bf8 = DAT_145ad8bf8 | 1;
        FUN_141b41d40(DAT_145ad8bf0, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beb8d0);
    }
    return DAT_145ad8bf0;
}
}   // namespace f4m_1410d8120

// @f4 0x1410d8180
namespace f4m_1410d8180 {
extern int DAT_145ad8bb0;
extern unsigned char DAT_145ad8ba8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8e0();

void* FUN_1410d8180()
{
    if ((DAT_145ad8bb0 & 1) == 0)
    {
        DAT_145ad8bb0 = DAT_145ad8bb0 | 1;
        FUN_141b41d40(DAT_145ad8ba8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb8e0);
    }
    return DAT_145ad8ba8;
}
}   // namespace f4m_1410d8180

// @f4 0x1410d81e0
namespace f4m_1410d81e0 {
extern int DAT_145ad8ba0;
extern unsigned char DAT_145ad8b98[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8f0();

void* FUN_1410d81e0()
{
    if ((DAT_145ad8ba0 & 1) == 0)
    {
        DAT_145ad8ba0 = DAT_145ad8ba0 | 1;
        FUN_141b41d40(DAT_145ad8b98, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb8f0);
    }
    return DAT_145ad8b98;
}
}   // namespace f4m_1410d81e0

// @f4 0x1410d8240
namespace f4m_1410d8240 {
extern int DAT_145ad8b80;
extern unsigned char DAT_145ad8b78[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb900();

void* FUN_1410d8240()
{
    if ((DAT_145ad8b80 & 1) == 0)
    {
        DAT_145ad8b80 = DAT_145ad8b80 | 1;
        FUN_141b41d40(DAT_145ad8b78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb900);
    }
    return DAT_145ad8b78;
}
}   // namespace f4m_1410d8240

// @f4 0x1410d82a0
namespace f4m_1410d82a0 {
extern int DAT_145ad8b90;
extern unsigned char DAT_145ad8b88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb910();

void* FUN_1410d82a0()
{
    if ((DAT_145ad8b90 & 1) == 0)
    {
        DAT_145ad8b90 = DAT_145ad8b90 | 1;
        FUN_141b41d40(DAT_145ad8b88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb910);
    }
    return DAT_145ad8b88;
}
}   // namespace f4m_1410d82a0

// @f4 0x1410d8300
namespace f4m_1410d8300 {
extern int DAT_145ad8bc0;
extern unsigned char DAT_145ad8bb8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb920();

void* FUN_1410d8300()
{
    if ((DAT_145ad8bc0 & 1) == 0)
    {
        DAT_145ad8bc0 = DAT_145ad8bc0 | 1;
        FUN_141b41d40(DAT_145ad8bb8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb920);
    }
    return DAT_145ad8bb8;
}
}   // namespace f4m_1410d8300

// @f4 0x1410d8360
namespace f4m_1410d8360 {
extern uint32_t DAT_145ad8b74, DAT_145ad8b70;
extern const char DAT_142d66938[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t FUN_1410d8360() {
    if (!(DAT_145ad8b74 & 1)) {
        DAT_145ad8b74 |= 1;
        return DAT_145ad8b70 = FUN_14108a550(DAT_142d66938);
    }
    return DAT_145ad8b70;
}
}   // namespace f4m_1410d8360

// @f4 0x1410d83f0
namespace f4m_1410d83f0 {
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
char* GetThreadScopedEntryAddress_1410d83f0()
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
}   // namespace f4m_1410d83f0

// @f4 0x1410d8440
namespace f4m_1410d8440 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1410d8440(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1410d8440

// @f4 0x1410d8450
namespace f4m_1410d8450 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1410d8450(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1410d8450

// @f4 0x1410d8460
namespace f4m_1410d8460 {
__int64 FUN_1410d8460(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1410d8460

// @f4 0x1410d8470
namespace f4m_1410d8470 {
// FUN_1410d8470: returns address 0x188 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_1410d8470(void* self) { return (char*)self + 0x188; }
}   // namespace f4m_1410d8470

// @f4 0x1410d8480
namespace f4m_1410d8480 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1410d8d10();

int FUN_1410d8480()
{
    Object* obj = FUN_1410d8d10();
    return obj->field;
}
}   // namespace f4m_1410d8480

// @f4 0x1410d84a0
namespace f4m_1410d84a0 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1410d8d10();

extern "C" uint32_t FUN_1410d84a0()
{
    UnkStruct_1410d8d10* ptr = FUN_1410d8d10();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1410d84a0

// @f4 0x1410d84d0
namespace f4m_1410d84d0 {
extern int DAT_145ad8c08;
extern unsigned char DAT_145ad8c00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8c0();

void* FUN_1410d84d0()
{
    if ((DAT_145ad8c08 & 1) == 0)
    {
        DAT_145ad8c08 = DAT_145ad8c08 | 1;
        FUN_141b41d40(DAT_145ad8c00, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beb8c0);
    }
    return DAT_145ad8c00;
}
}   // namespace f4m_1410d84d0

// @f4 0x1410d8530
namespace f4m_1410d8530 {
extern int DAT_145ad8bf8;
extern unsigned char DAT_145ad8bf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8d0();

void* FUN_1410d8530()
{
    if ((DAT_145ad8bf8 & 1) == 0)
    {
        DAT_145ad8bf8 = DAT_145ad8bf8 | 1;
        FUN_141b41d40(DAT_145ad8bf0, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beb8d0);
    }
    return DAT_145ad8bf0;
}
}   // namespace f4m_1410d8530

// @f4 0x1410d8590
namespace f4m_1410d8590 {
extern int DAT_145ad8bb0;
extern unsigned char DAT_145ad8ba8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8e0();

void* FUN_1410d8590()
{
    if ((DAT_145ad8bb0 & 1) == 0)
    {
        DAT_145ad8bb0 = DAT_145ad8bb0 | 1;
        FUN_141b41d40(DAT_145ad8ba8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb8e0);
    }
    return DAT_145ad8ba8;
}
}   // namespace f4m_1410d8590

// @f4 0x1410d85f0
namespace f4m_1410d85f0 {
extern int DAT_145ad8ba0;
extern unsigned char DAT_145ad8b98[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb8f0();

void* FUN_1410d85f0()
{
    if ((DAT_145ad8ba0 & 1) == 0)
    {
        DAT_145ad8ba0 = DAT_145ad8ba0 | 1;
        FUN_141b41d40(DAT_145ad8b98, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb8f0);
    }
    return DAT_145ad8b98;
}
}   // namespace f4m_1410d85f0

// @f4 0x1410d8650
namespace f4m_1410d8650 {
extern int DAT_145ad8b80;
extern unsigned char DAT_145ad8b78[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb900();

void* FUN_1410d8650()
{
    if ((DAT_145ad8b80 & 1) == 0)
    {
        DAT_145ad8b80 = DAT_145ad8b80 | 1;
        FUN_141b41d40(DAT_145ad8b78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb900);
    }
    return DAT_145ad8b78;
}
}   // namespace f4m_1410d8650

// @f4 0x1410d86b0
namespace f4m_1410d86b0 {
extern int DAT_145ad8b90;
extern unsigned char DAT_145ad8b88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb910();

void* FUN_1410d86b0()
{
    if ((DAT_145ad8b90 & 1) == 0)
    {
        DAT_145ad8b90 = DAT_145ad8b90 | 1;
        FUN_141b41d40(DAT_145ad8b88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb910);
    }
    return DAT_145ad8b88;
}
}   // namespace f4m_1410d86b0

// @f4 0x1410d8710
namespace f4m_1410d8710 {
extern int DAT_145ad8bc0;
extern unsigned char DAT_145ad8bb8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb920();

void* FUN_1410d8710()
{
    if ((DAT_145ad8bc0 & 1) == 0)
    {
        DAT_145ad8bc0 = DAT_145ad8bc0 | 1;
        FUN_141b41d40(DAT_145ad8bb8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb920);
    }
    return DAT_145ad8bb8;
}
}   // namespace f4m_1410d8710

// @f4 0x1410d8770
namespace f4m_1410d8770 {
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
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
struct OpEquals {};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410d8770
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals > > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*Value.Expression.Operand1.Function)() == Value.Expression.Operand2;
}
}   // namespace f4m_1410d8770

// @f4 0x1410d87e0
namespace f4m_1410d87e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1410d87e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1410d87e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1410d87e0::FUN_1410d87e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1410d87e0

// @f4 0x1410d8820
namespace f4m_1410d8820 {
class CombatBehaviorContextAcquireObject
{
public:
    bool FUN_1410d8820() const;

    uint64_t unk00;
    TESForm* object;        // 0x08
};

// Condition of the combat behavior tree: the object to acquire has the form type 0x2a or 0x37.
bool CombatBehaviorContextAcquireObject::FUN_1410d8820() const
{
    if (object)
    {
        const int formType = object->cFormType;
        if (formType == 0x2a || formType == 0x37)
            return true;
    }
    return false;
}
}   // namespace f4m_1410d8820

// @f4 0x1410d8a90
namespace f4m_1410d8a90 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned __int64 u18;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_141b10fd0(Blob1*);
void FUN_141b10d00(void*);
void FUN_1410cdb40(Blob2*, unsigned __int64);

void FUN_1410d8a90(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x20;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	FUN_141b10fd0(v2);
	FUN_141b10d00(&v2->k10);
	v2->u18 = 0;
	}
	FUN_1410cdb40((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace f4m_1410d8a90

// @f4 0x1410d8b00
namespace f4m_1410d8b00 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116e6a0(void* ptr);
extern "C" void FUN_14116e7c0(void* ptr, void* src);

struct Cls_1410d8b00 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_1410d8b00(Cls_1410d8b00* self, Cls_1410d8b00* other, void* src)
{
    uint32_t newOffset = other->offset0c + 8;
    FUN_14086c050(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    void* dst = other->data + oldOffset;
    if (dst != nullptr) {
        FUN_14116e6a0(dst);
    }
    void* dst2 = other->data + other->offset120;
    FUN_14116e7c0(dst2, src);
}
}   // namespace f4m_1410d8b00

// @f4 0x1410d8b60
namespace f4m_1410d8b60 {
// The byte buffer grown by this node's slot-7 handler: a data pointer, a
// capacity and a byte count, plus an offset used by the child update.
struct TurretNodeBuffer {
    char* data;
    uint32_t capacity;
    uint32_t size;
    char reserved[0x110];
    uint32_t childOffset;
};

void FUN_14086c050(TurretNodeBuffer* buffer, uint32_t count);
void FUN_140e8f110(void* target, void* source);

void FUN_1410d8b60(void* /*self*/, TurretNodeBuffer* buffer, void* source)
{
    uint32_t oldSize = buffer->size;
    uint32_t newSize = oldSize + 8;
    FUN_14086c050(buffer, newSize);

    uint32_t prevSize = buffer->size;
    buffer->size = newSize;

    int* entry = reinterpret_cast<int*>(buffer->data + prevSize);
    if (entry) {
        entry[0] = static_cast<int>(0xff7fffff);
        entry[1] = static_cast<int>(0xff7fffff);
    }

    void* child = buffer->data + buffer->childOffset;
    FUN_140e8f110(child, source);
}
}   // namespace f4m_1410d8b60

// @f4 0x1410d8bc0
namespace f4m_1410d8bc0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_1410d8d10(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_1410d8bc0(void* arg2);
};

void Context140886780::FUN_1410d8bc0(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_1410d8d10(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_1410d8bc0

// @f4 0x1410d8d00
namespace f4m_1410d8d00 {
struct Record_1410d8d00 { unsigned char unknown[0x48]; float value; };

bool FUN_1410d8d00(const Record_1410d8d00* self)
{
    return !(self->value < 0.0f);
}
}   // namespace f4m_1410d8d00

// @f4 0x1410d8d10
namespace f4m_1410d8d10 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142beb850();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1410d8d10 {
    SingletonArray_1410d8d10() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad8bc4;
extern uint32_t DAT_145ad8be8;
extern SingletonArray_1410d8d10 DAT_145ad8bc8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1410d8d10* GetSingletonArray_1410d8d10()
{
    long state = DAT_145ad8bc4;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad8bc4, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad8bc4;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad8be8 & 1)) {
        DAT_145ad8be8 |= 1;
        DAT_145ad8bc8.SingletonArray_1410d8d10::SingletonArray_1410d8d10();
        FUN_142936bcc(FUN_142beb850);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad8bc4 = 2;
    }
    return &DAT_145ad8bc8;
}
}   // namespace f4m_1410d8d10

// @f4 0x1410d8e10
namespace f4m_1410d8e10 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* FUN_1410d8e10(void* value)
{
    return value;
}
}   // namespace f4m_1410d8e10

// @f4 0x1410d8e60
namespace f4m_1410d8e60 {
// Same code as 0x1425d6290 (matched). Original name unknown.

void* FUN_1410d8e60(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}
}   // namespace f4m_1410d8e60

// @f4 0x1410d8e70
namespace f4m_1410d8e70 {
struct RefCounted_1410d8e70 {
    void* vtable;
    long refCount;
};

struct Holder_1410d8e70 {
    uint64_t unk00[12];
    RefCounted_1410d8e70* ptr;
};

extern "C" RefCounted_1410d8e70** FUN_1410d8e70(Holder_1410d8e70* self, RefCounted_1410d8e70** out)
{
    RefCounted_1410d8e70* p = self->ptr;
    *out = p;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    RefCounted_1410d8e70* old = self->ptr;
    *out = p;
    if (old != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(old->vtable);
            reinterpret_cast<void(*)(RefCounted_1410d8e70*)>(vtbl[1])(old);
        }
    }
    return out;
}
}   // namespace f4m_1410d8e70

// @f4 0x1410d8ed0
namespace f4m_1410d8ed0 {
extern "C" void FUN_1410d9010(void* self, void* arg);
extern "C" void FUN_1410cc620(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

struct Cls_1410d8ed0 {
    uint8_t* ptr00;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void FUN_1410d8ed0(void* self, Cls_1410d8ed0* arg2, void* arg3)
{
    uint8_t* base = arg2->ptr00 + arg2->offset120;
    FUN_1410d9010(base, arg3);
    FUN_1410cc620(base, arg3);
    FUN_1410cc620(base + 0x30, arg3);
    void* v = *reinterpret_cast<void**>(base + 0x60);
    FUN_14108bbf0(arg3, v);
}
}   // namespace f4m_1410d8ed0

// @f4 0x1410d8f20
namespace f4m_1410d8f20 {
uint64_t FUN_14108bbf0(uint64_t, uint64_t);
uint64_t FUN_1410cc620(uint64_t, uint64_t);

uint64_t FUN_1410d8f20(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    FUN_14108bbf0(arg3, value3);
    return FUN_1410cc620((static_cast<uint64_t>(value1) + value2) + 0x10, arg3);
}
}   // namespace f4m_1410d8f20

// @f4 0x1410d8f60
namespace f4m_1410d8f60 {
// Combat object save: writes the packed object state into a save buffer.
extern "C" void FUN_14108bbf0(void* apSaveBuffer, unsigned __int64 aObject);
// CombatAcquireObject::SaveGame  // src: PDB 1.10.155
extern "C" void FUN_1410cc620(void* apObject, void* apSaveBuffer);
// AITimer::SaveGame  // src: PDB 1.10.155
extern "C" void FUN_140e8f060(void* apTimer, void* apSaveBuffer);

// Combat behavior thread: script stack used by the behavior tree nodes.
struct CombatBehaviorThread
{
    unsigned char* pBuffer;         // 0x00
    char pad[0x120 - sizeof(void*)];
    unsigned int uiStackPosition;   // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::SaveGame  // src: PDB 1.10.155
void FUN_1410d8f60(void*, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    unsigned char* pNodeData = &apThread->pBuffer[apThread->uiStackPosition];

    FUN_14108bbf0(apSaveGameBuffer, *(unsigned __int64*)pNodeData);
    FUN_1410cc620(pNodeData + 8, apSaveGameBuffer);
    FUN_140e8f060(pNodeData + 0x40, apSaveGameBuffer);
    FUN_140e8f060(pNodeData + 0x38, apSaveGameBuffer);
}
}   // namespace f4m_1410d8f60

// @f4 0x1410d8fb0
namespace f4m_1410d8fb0 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_1410cda70(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_1410d8fb0(void* unused, LookupSource* source, void* arg)
{
    FUN_1410cda70(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1410d8fb0

// @f4 0x1410d8fd0
namespace f4m_1410d8fd0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_14116e7a0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1410d8fd0(Context* context, Blob* blob, Arg* arg)
{
    FUN_14116e7a0(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410d8fd0

// @f4 0x1410d8ff0
namespace f4m_1410d8ff0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_140e8f060(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1410d8ff0(Context* context, Blob* blob, Arg* arg)
{
    FUN_140e8f060(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410d8ff0
