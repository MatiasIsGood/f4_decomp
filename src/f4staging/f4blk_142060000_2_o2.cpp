// src/f4staging/f4blk_142060000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x142062010
namespace f4m_142062010 {
struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ObservedLayout2 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
};

uint64_t FUN_142062010(ObservedLayout1* typed1, const ObservedLayout2* typed2, uint64_t arg3, uint64_t arg4)
{
    typed1->field0 = arg3;
    typed1->field8 = arg4;
    const uint32_t value71 = typed2->field0;
    typed1->field10 = value71;
    const uint64_t value121 = typed2->field8;
    typed1->field18 = value121;
    const uint64_t value231 = typed2->field10;
    typed1->field20 = value231;
    const uint64_t value311 = typed2->field18;
    typed1->field28 = value311;
    const uint32_t value391 = typed2->field0;
    if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value391 >> 9)) & 1) == 0)) {
            const uint64_t value591 = typed2->field8;
            *reinterpret_cast<uint32_t*>(value591) = (*reinterpret_cast<const uint32_t*>(value591) + 1);
        } else {
            if (!((value391 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value391 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value861 = typed2->field18;
                            if (!(value861 == 0)) {
                                const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(value861 + 0x20);
                                *reinterpret_cast<uint32_t*>(value861 + 0x20) = ((value1011 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value921 = typed2->field10;
                        if (!(value921 == 0)) {
                            const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(value921 + 0x20);
                            *reinterpret_cast<uint32_t*>(value921 + 0x20) = ((value1011 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1181 = typed2->field10;
                *reinterpret_cast<uint32_t*>(value1181 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1181 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_142062010

// @f4 0x1420620a0
namespace f4m_1420620a0 {
// src: reasoned 0x1420620a0
struct GASObj
{
    uint8_t pad[0x20];
    volatile uint32_t refCount;   // 0x20
};
struct PropRef
{
    volatile uint64_t flags;   // 0x00
    uint64_t pad8;             // 0x08
    volatile uint32_t kind;    // 0x10
    uint32_t pad14;            // 0x14
    volatile uint64_t field18; // 0x18
    GASObj* volatile obj;      // 0x20
    PropRef(GASObj* o, uint64_t f);
};

PropRef::PropRef(GASObj* o, uint64_t f)
{
    this->flags = f | 1;
    this->kind = 0xc;
    this->field18 = 0;
    this->obj = o;
    if (o)
    {
        uint32_t r = o->refCount;
        ++r;
        r &= 0x8fbfffff;
        o->refCount = r;
    }
}
}   // namespace f4m_1420620a0

// @f4 0x1420620d0
namespace f4m_1420620d0 {
// The reference-counted payload whose flags word is at +0x20.  src: reasoned name
struct Payload {
    char pad00[0x20];
    uint32_t flags;   // +0x20
};

// The object initialised here.  src: reasoned name
struct Holder {
    void* first;      // +0x00
    void* second;     // +0x08
    uint32_t kind;    // +0x10
    char pad14[0x04];
    void* field18;    // +0x18
    Payload* payload; // +0x20
};

// Initialises the holder and takes the payload reference.  src: reasoned name
Holder* FUN_1420620d0(Holder* self, Payload* payload, void* first, void* second)
{
    self->first = first;
    self->second = second;
    self->kind = 0xc;
    self->field18 = NULL;
    self->payload = payload;

    if (self->payload != NULL) {
        Payload* p = self->payload;
        p->flags = (p->flags + 1) & 0x8fbfffff;
    }

    return self;
}
}   // namespace f4m_1420620d0

// @f4 0x142062100
namespace f4m_142062100 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18_142062100(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_142062100

// @f4 0x142062120
namespace f4m_142062120 {
struct Object;
struct Arg1;
struct Type2_1d8;
class Type3_c8;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x80];
	Member88_Object k88;
};

struct Arg1
{
	char pad00[0x1d8];
	Type2_1d8* p1d8;
};

struct Type2_1d8
{
	char pad00[0xc8];
	Type3_c8* pc8;
};

class Type3_c8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	char pad08[0x80];
	unsigned __int64 u88;
};

extern char DAT_142eaf7b0[];
void FUN_14205ef80();
void FUN_1420d17d0(void*, unsigned __int64);

Object* FUN_142062120(Object* apThis, Arg1* apArg1)
{
	FUN_14205ef80();
	apThis->p0 = DAT_142eaf7b0;
	Type3_c8* v0 = apArg1->p1d8->pc8;
	if (!v0->u88)
	{
	v0->V10();
	}
	FUN_1420d17d0(&apThis->k88, v0->u88);
	return apThis;
}
}   // namespace f4m_142062120

// @f4 0x142062190
namespace f4m_142062190 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x80];
	Member88_Object k88;
};

extern char DAT_142eaf7b0[];
void FUN_14205ef80();
void FUN_1420d17d0(void*, unsigned __int64);

Object* FUN_142062190(Object* apThis, void*, void*, unsigned __int64 auiArg3)
{
	FUN_14205ef80();
	apThis->p0 = DAT_142eaf7b0;
	FUN_1420d17d0(&apThis->k88, auiArg3);
	return apThis;
}
}   // namespace f4m_142062190

// @f4 0x1420621d0
namespace f4m_1420621d0 {
struct RenderContext;
struct RenderOwner;
struct ContextHandle
{
    RenderContext* context;
};

struct SharedResource
{
    uint8_t resourceState[0x18];
    uint32_t referenceCount;
};

struct ResourceReference
{
    SharedResource* resource;

    ResourceReference(const ResourceReference& source) : resource(source.resource)
    {
        ++resource->referenceCount;
    }
};

struct RenderBase
{
    const void* dispatch;
    uint8_t baseState[0xc0];
};

struct RenderObject : RenderBase
{
    RenderContext* context;
    ResourceReference reference;

    RenderObject* FUN_1420621d0(RenderOwner* owner, const ResourceReference& resource,
        ContextHandle renderContext, RenderBase* parent, bool enabled, bool deferred);
};

extern const char DAT_142eaf730;
void FUN_142064360(RenderBase*, RenderOwner*, RenderBase*, bool, bool);

RenderObject* RenderObject::FUN_1420621d0(RenderOwner* owner, const ResourceReference& resource,
    ContextHandle renderContext, RenderBase* parent, bool enabled, bool deferred)
{
    FUN_142064360(this, owner, parent, enabled, deferred);
    context = renderContext.context;
    dispatch = &DAT_142eaf730;
    reference.ResourceReference::ResourceReference(resource);
    return this;
}
}   // namespace f4m_1420621d0

// @f4 0x142062230
namespace f4m_142062230 {
// src: PC_PDB_2019 0x142062230 (function name, class names)
// src: PDB 1.10.155 (class, struct, union, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    class MemoryHeap
    {
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member pHeap)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        explicit ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

        MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, the constructor from a heap, Resize, GetDataPtr)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        explicit ArrayBase(MemoryHeap* heap) : Data(heap) {}

        void Resize(unsigned __int64 newSize);
        T* GetDataPtr() const { return Data.Data; }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    public:
        explicit ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >(heap) {}
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the default constructor; the rest is a gap)
            class Value
            {
            public:
                Value() : Flags(0), Bonus() {}

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                };

                unsigned long Flags;
                Extra Bonus;
                unsigned char unknown010[0x10];
            };

            typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

            // src: PDB 1.10.155 (class, members pCurrent and pStack, TopN, ReleaseN)
            class VSBase
            {
            public:
                Value& TopN(unsigned short n) const { return *(pCurrent - n); }
                void ReleaseN(unsigned __int64 n) { pCurrent -= n; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members pHeap and OpStack, GetMemoryHeap); the members between are gaps
            class VM
            {
            public:
                MemoryHeap* GetMemoryHeap() const { return pHeap; }

                unsigned char unknown000[0x30];
                MemoryHeap* pHeap;
                unsigned char unknown038[8];
                ValueStack OpStack;
                unsigned char unknown060[0x270];
            };

            // src: PDB 1.10.155 (class, members VMRef and OpStack, the constructor, GetOpStack)
            class StackReader
            {
            public:
                StackReader(VM& vm)
                    : VMRef(vm)
                    , OpStack(vm.OpStack)
                {
                }

            protected:
                ValueStack& GetOpStack() const { return OpStack; }

            private:
                VM& VMRef;
                ValueStack& OpStack;
            };

            // src: PDB 1.10.155 (struct, base, members ArgNum, FixedArr and CallArgs, the constructor)
            struct ReadArgs : public StackReader
            {
                ReadArgs(VM& vm, unsigned long arg_count);

            private:
                enum { eFixedArrSize = 8 };

                const unsigned ArgNum;
                Value FixedArr[eFixedArrSize];
                ValueArrayDH CallArgs;
            };

            // The call arguments are taken off the operand stack: up to eight stay in the fixed array, more go to the
            // heap array; the stack drops them
            // src: PC_PDB_2019 0x142062230 (function name)
            // written after the Scaleform GFx 4.3 source
            ReadArgs::ReadArgs(VM& vm, unsigned long arg_count)
                : StackReader(vm)
                , ArgNum(arg_count)
                , CallArgs(vm.GetMemoryHeap())
            {
                if (arg_count)
                {
                    ValueStack& stackRef = GetOpStack();

                    if (arg_count <= eFixedArrSize)
                    {
                        memcpy(FixedArr, &stackRef.TopN(static_cast<unsigned short>(arg_count - 1)), arg_count * sizeof(Value));
                    }
                    else
                    {
                        CallArgs.Resize(arg_count);
                        memcpy(CallArgs.GetDataPtr(), &stackRef.TopN(static_cast<unsigned short>(arg_count - 1)), arg_count * sizeof(Value));
                    }

                    stackRef.ReleaseN(arg_count);
                }
            }
        }
    }
}
}   // namespace f4m_142062230

// @f4 0x142062590
namespace f4m_142062590 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Member138_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x138];
	Member138_Object k138;
};

void FUN_142062230(Object*, unsigned __int64);
void FUN_1420614a0(void*, Arg1*, unsigned __int64);
void FUN_1420c38d0(Object*, void*);

Object* FUN_142062590(Object* apThis, Arg1* apArg1, void*, unsigned __int64 auiArg3)
{
	FUN_142062230(apThis, apArg1->u28);
	FUN_1420614a0(&apThis->k138, apArg1, auiArg3);
	FUN_1420c38d0(apThis, &apThis->k138);
	return apThis;
}
}   // namespace f4m_142062590

// @f4 0x1420625f0
namespace f4m_1420625f0 {
uint64_t FUN_142062330(uint64_t, uint64_t);
uint64_t FUN_1420614a0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1420c3a60(uint64_t, uint64_t);

uint64_t FUN_1420625f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    FUN_142062330(arg1, value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x140) = arg2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0xb0);
    FUN_1420614a0(arg1 + 0x148, arg2, ((static_cast<uint64_t>(static_cast<uint32_t>(arg5)) << 4) + value5));
    const uint64_t callResult3 = FUN_1420c3a60(arg1, arg1 + 0x148);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + static_cast<uint32_t>(callResult3));
    return arg1;
}
}   // namespace f4m_1420625f0

// @f4 0x142062660
namespace f4m_142062660 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x128];
    unsigned char m138;
    uint8_t pad139[0x2f];
    unsigned char m168;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct Object5
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern "C" void FUN_142062230(void*, void*, void*, void*);
extern "C" void FUN_1420614a0(void*, void*, void*);
extern "C" void FUN_1420c38d0(void*, void*);
extern "C" void FUN_1420835b0(void*, Object5*, void*);

void* FUN_142062660(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    FUN_142062230(apArg1, apArg2->m28, apArg3, apArg4);
    FUN_1420614a0(&apArg1->m138, apArg2, apArg4);
    FUN_1420c38d0(apArg1, &apArg1->m138);
    Object5* sub = (Object5*)&apArg1->m168;
    Object3* value3 = apArg1->m8;
    sub->m0 = value3->m0->m0;
    sub->m8 = value3->m0->m8;
    Object4* value4 = value3->m0;
    sub->m10 = value4->m10;
    sub->m18 = value4->m18;
    (*(__int64*)&value3->m0) += -0x20;
    FUN_1420835b0(apArg1, sub, value3);
    return apArg1;
}
}   // namespace f4m_142062660

// @f4 0x142062700
namespace f4m_142062700 {
struct Arg1;
struct Object;
struct Type2_98;
struct Arg2;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x68];
	Type2_98* p98;
};

struct Member148_Object
{
	char data[0x30];
};

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x12c];
	Arg1* p140;
	Member148_Object k148;
	Member178_Object k178;
};

struct Type2_98
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

struct Member38_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x38];
	Member38_Arg2 k38;
};

void FUN_142062330(Object*, unsigned __int64);
void FUN_1420614a0(void*, Arg1*, unsigned __int64);
unsigned int FUN_1420c3a60(Object*, void*);
void FUN_1420be580(void*, void*);

Object* FUN_142062700(Object* apThis, Arg1* apArg1, Arg2* apArg2, void*, unsigned int auiArg4)
{
	FUN_142062330(apThis, apArg1->u28);
	apThis->p140 = apArg1;
	FUN_1420614a0(&apThis->k148, apArg1, ((unsigned __int64)((unsigned int)auiArg4) << 4) + apArg1->p98->ub0);
	unsigned int r2 = FUN_1420c3a60(apThis, &apThis->k148);
	apThis->u10 = apThis->u10 + (unsigned int)r2;
	FUN_1420be580(&apArg2->k38, &apThis->k178);
	++apThis->u10;
	return apThis;
}
}   // namespace f4m_142062700

// @f4 0x142062790
namespace f4m_142062790 {
struct Arg1;
struct Object;
struct Type2_8;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Member138_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x8];
	Type2_8* p8;
	char pad10[0x128];
	Member138_Object k138;
	unsigned __int64 u168;
};

struct Type2_8
{
	unsigned __int64 u0;
};

void FUN_142062230(Object*, unsigned __int64);
void FUN_1420614a0(void*, Arg1*, unsigned __int64);
void FUN_1420c38d0(Object*, void*);
void FUN_1420835b0(Object*, unsigned __int64);

Object* FUN_142062790(Object* apThis, Arg1* apArg1, void*, unsigned __int64 auiArg3)
{
	FUN_142062230(apThis, apArg1->u28);
	FUN_1420614a0(&apThis->k138, apArg1, auiArg3);
	FUN_1420c38d0(apThis, &apThis->k138);
	unsigned __int64 v0 = apThis->p8->u0;
	apThis->u168 = v0;
	FUN_1420835b0(apThis, v0);
	return apThis;
}
}   // namespace f4m_142062790

// @f4 0x142062810
namespace f4m_142062810 {
struct OpStack;

struct ValueData
{
    uint64_t lo;
    uint64_t hi;
};

struct Value
{
    uint32_t flags;
    void* bonus;
    ValueData value;

    void PickTop(OpStack& stack);
};

struct OpStack
{
    Value* top;
};

inline void Value::PickTop(OpStack& stack)
{
    flags = stack.top->flags;
    bonus = stack.top->bonus;
    value = stack.top->value;
    --stack.top;
}

struct VM;

struct ExtraArgs
{
    Value* data;
    uint64_t size;
    uint64_t capacity;
    void* heap;
};

// Reads the call arguments off the operand stack, then pops the receiver into `self`.
struct ReadArgsObject
{
    VM* vm;
    OpStack* opStack;
    uint32_t argCount;
    Value fixedArgs[8];
    ExtraArgs extraArgs;
    Value self;

    ReadArgsObject* FUN_142062810(VM* machine, uint32_t count);
    ReadArgsObject* FUN_142062230(VM* machine, uint32_t count);
    void FUN_1420835b0(const Value& object);
};

ReadArgsObject* ReadArgsObject::FUN_142062810(VM* machine, uint32_t count)
{
    FUN_142062230(machine, count);
    self.PickTop(*opStack);
    FUN_1420835b0(self);
    return this;
}
}   // namespace f4m_142062810

// @f4 0x142062870
namespace f4m_142062870 {
extern "C" void FUN_142062330(void* self);
extern "C" void FUN_1420be580(void* a, void* b);

struct Cls_142062870 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x12C];
};

extern "C" Cls_142062870* FUN_142062870(Cls_142062870* self, void* arg2, uint8_t* arg3)
{
    FUN_142062330(self);
    FUN_1420be580(arg3 + 0x38, reinterpret_cast<uint8_t*>(self) + 0x140);
    self->unk10++;
    return self;
}
}   // namespace f4m_142062870

// @f4 0x1420628b0
namespace f4m_1420628b0 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x128];
	unsigned __int64 u138;
};

struct Type1_8
{
	unsigned __int64 u0;
};

void FUN_142062230();
void FUN_1420835b0(Object*, unsigned __int64);

Object* FUN_1420628b0(Object* apThis)
{
	FUN_142062230();
	unsigned __int64 v0 = apThis->p8->u0;
	apThis->u138 = v0;
	FUN_1420835b0(apThis, v0);
	return apThis;
}
}   // namespace f4m_1420628b0

// @f4 0x1420628e0
namespace f4m_1420628e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

struct AS3Value
{
    unsigned int type;
    unsigned char pad04[4];
    unsigned long long data[3];
};

class ReadArgs
{
public:
    void* stack;
    unsigned char pad08[0x130];
};

class ReadArgsObjectValue : public ReadArgs
{
public:
    ReadArgsObjectValue(VM& vm, unsigned long arg_count);
    unsigned char pad138[0x20];
    AS3Value value;
};

} } }

extern "C" void FUN_142062230(void* obj, void* vm, unsigned long arg_count);
extern "C" void FUN_1420835b0(void* obj, const void* value);

// src: PC_PDB_2019 0x1420628e0
Scaleform::GFx::AS3::ReadArgsObjectValue::ReadArgsObjectValue(Scaleform::GFx::AS3::VM& vm, unsigned long arg_count)
{
    FUN_142062230(this, &vm, arg_count);

    unsigned char** stack = (unsigned char**)((unsigned char*)this + 8);
    unsigned char* stackPtr = *stack;
    Scaleform::GFx::AS3::AS3Value* target = (Scaleform::GFx::AS3::AS3Value*)((unsigned char*)this + 0x138);

    Scaleform::GFx::AS3::AS3Value* first = *(Scaleform::GFx::AS3::AS3Value**)stackPtr;
    target->type = first->type;
    target->data[0] = (*(Scaleform::GFx::AS3::AS3Value**)stackPtr)->data[0];
    Scaleform::GFx::AS3::AS3Value* firstAlt = *(Scaleform::GFx::AS3::AS3Value**)stackPtr;
    target->data[1] = firstAlt->data[1];
    target->data[2] = firstAlt->data[2];
    *(unsigned long long*)stackPtr -= 0x20;

    FUN_1420835b0(this, target);

    unsigned char* stackPtr2 = *(unsigned char**)((unsigned char*)this + 8);
    Scaleform::GFx::AS3::AS3Value* second = *(Scaleform::GFx::AS3::AS3Value**)stackPtr2;
    value.type = second->type;
    value.data[0] = (*(Scaleform::GFx::AS3::AS3Value**)stackPtr2)->data[0];
    Scaleform::GFx::AS3::AS3Value* secondAlt2 = *(Scaleform::GFx::AS3::AS3Value**)stackPtr2;
    value.data[1] = secondAlt2->data[1];
    value.data[2] = secondAlt2->data[2];
    *(unsigned long long*)stackPtr2 -= 0x20;
}
}   // namespace f4m_1420628e0

// @f4 0x142062970
namespace f4m_142062970 {
struct Field_142062970 { char pad[0x20]; };

struct Source_142062970
{
    char pad00[0x38];
    Field_142062970 field;      // 0x38
};

struct Object_142062970
{
    char pad00[0x10];
    int32_t count;              // 0x10
    char pad14[0x140 - 0x14];
    Field_142062970 first;      // 0x140
    Field_142062970 second;     // 0x160
};

void FUN_142062330(Object_142062970* self, void* a, Source_142062970* source);
void FUN_1420be580(Field_142062970* from, Field_142062970* to);

Object_142062970* FUN_142062970(Object_142062970* self, void* a, Source_142062970* source)
{
    FUN_142062330(self, a, source);
    FUN_1420be580(&source->field, &self->first);
    ++self->count;
    FUN_1420be580(&source->field, &self->second);
    ++self->count;
    return self;
}
}   // namespace f4m_142062970

// @f4 0x1420629c0
namespace f4m_1420629c0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
};

void FUN_1420614a0(void*);
void FUN_1420c38d0(Object*, void*);

Object* FUN_1420629c0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u28;
	apThis->u0 = v0;
	apThis->u8 = v0 + 0x40;
	FUN_1420614a0(&apThis->k10);
	FUN_1420c38d0(apThis, &apThis->k10);
	return apThis;
}
}   // namespace f4m_1420629c0

// @f4 0x142062a00
namespace f4m_142062a00 {
// src: PC_PDB_2019 0x142062a00
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile { public: uint8_t pad[0x28]; void* f28; };
namespace Abc { class File {}; }
class Multiname { public: uint8_t pad[16]; };
namespace TR { class StackReader {}; }
void FUN_1420614a0(Multiname* self, VMFile& f, const Abc::File& a);
int  FUN_1420c3a60(void* self, Multiname& m);

}}}

using namespace Scaleform::GFx::AS3;

struct VMAbcFile : VMFile
{
    uint8_t pad[0x68];
    void* f98;                 // 0x98
};
struct State { uint8_t pad[0x38]; uint8_t f38[8]; };

struct ReadMn : TR::StackReader
{
    void* volatile f0;             // 0x00
    State* volatile f8;            // 0x08
    int volatile f10;              // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;       // 0x18
    Multiname mn;                  // 0x20
    ReadMn(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMn::ReadMn(VMAbcFile& file, State& s, unsigned long mn_index)
{
    void* f28 = file.f28;
    this->f8 = &s;
    this->f10 = 0;
    this->f0 = f28;
    this->f18 = &file;
    uint8_t* base = *(uint8_t**)((uint8_t*)&file + 0x98);
    uint64_t idx = mn_index;
    Abc::File* elem = (Abc::File*)(*(uint8_t**)(base + 0xb0) + idx * 16);
    FUN_1420614a0(&this->mn, file, *elem);
    int r = FUN_1420c3a60(this, this->mn);
    this->f10 += r;
}
}   // namespace f4m_142062a00

// @f4 0x142062aa0
namespace f4m_142062aa0 {
// src: PC_PDB_2019 0x142062aa0
void FUN_1420be580(void* a, void* b);

struct VMAbcFile
{
    uint8_t pad0[0x28];
    void* f28;          // 0x28
    uint8_t pad2[0x68];
    void* f98;          // 0x98
};
struct State
{
    uint8_t pad0[0x38];
    uint8_t f38[8];     // 0x38
};
struct Value { uint8_t data[0x20]; };

struct ReadMnCt
{
    void* f0;           // 0x00
    State* f8;          // 0x08
    uint32_t f10;       // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;  // 0x18
    void* f20;          // 0x20
};

struct ReadMnCtValue : ReadMnCt
{
    Value value;        // 0x28
    ReadMnCtValue(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMnCtValue::ReadMnCtValue(VMAbcFile& file, State& s, unsigned long mn_index)
{
    this->f0 = file.f28;
    this->f8 = &s;
    this->f10 = 0;
    this->f18 = &file;
    void* arr = file.f98;
    this->f20 = (uint8_t*)*(void**)((uint8_t*)arr + 0xb0) + (uint64_t)mn_index * 16;
    FUN_1420be580(&s.f38, &this->value);
    ++this->f10;
}
}   // namespace f4m_142062aa0

// @f4 0x142062b00
namespace f4m_142062b00 {
// src: PC_PDB_2019 0x142062b00
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile { public: uint8_t pad[0x28]; void* f28; };
namespace Abc { class File {}; }
class Multiname { public: uint8_t pad[16]; };
namespace TR { class StackReader {}; }
void FUN_1420614a0(Multiname* self, VMFile& f, const Abc::File& a);
int  FUN_1420c3a60(void* self, Multiname& m);

struct Value { uint32_t Flags; uint8_t pad[12]; uint64_t p10; uint64_t p18; };
void FUN_1420be580(void* self, Value& out);

}}}

using namespace Scaleform::GFx::AS3;

struct VMAbcFile : VMFile
{
    uint8_t pad[0x68];
    void* f98;                 // 0x98
};
struct State
{
    uint8_t pad[0x38];
    uint8_t OpStack[0x40];     // 0x38
};

struct ReadMnObject : TR::StackReader
{
    void* volatile f0;             // 0x00
    State* volatile f8;            // 0x08
    int volatile f10;              // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;       // 0x18
    Multiname mn;                  // 0x20
    uint8_t pad2[0x20];            // 0x30 .. 0x4f
    Value ArgObject;               // 0x50
    ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMnObject::ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index)
{
    void* f28 = file.f28;
    this->f8 = &s;
    this->f10 = 0;
    this->f0 = f28;
    this->f18 = &file;
    uint8_t* base = *(uint8_t**)((uint8_t*)&file + 0x98);
    uint64_t idx = mn_index;
    Abc::File* elem = (Abc::File*)(*(uint8_t**)(base + 0xb0) + idx * 16);
    FUN_1420614a0(&this->mn, file, *elem);
    int r = FUN_1420c3a60(this, this->mn);
    this->f10 += r;
    FUN_1420be580(&s.OpStack[0], this->ArgObject);
    ++this->f10;
}
}   // namespace f4m_142062b00

// @f4 0x142062b80
namespace f4m_142062b80 {
extern "C" void FUN_1420614a0(void* self);
extern "C" void FUN_1420c38d0(void* self, void* ptr);
extern "C" void FUN_1420835b0(void* self);

struct Cls_142062b80 {
    uint8_t unk00[0x08];
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20[0x20];
    void* unk40;
};

extern "C" Cls_142062b80* FUN_142062b80(Cls_142062b80* self, void* src)
{
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(src) + 0x28);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(rcx - 0x10) = p;
    void* q = static_cast<uint8_t*>(p) + 0x40;
    *reinterpret_cast<void**>(rcx - 8) = q;
    FUN_1420614a0(rcx);
    FUN_1420c38d0(self, &self->unk10);
    void** v = static_cast<void**>(self->unk08);
    self->unk40 = *v;
    FUN_1420835b0(self);
    return self;
}
}   // namespace f4m_142062b80

// @f4 0x142062be0
namespace f4m_142062be0 {
// A tagged, reference-counted value.  src: reasoned name
struct Value {
    int32_t type;    // 0x00
    int32_t pad04;   // 0x04
    void* ref;       // 0x08
    void* data10;    // 0x10
    void* data18;    // 0x18
};

// The container holding the values.  src: reasoned name
struct ValueArray {
    Value* items;     // 0x00
    uint64_t size;    // 0x08
    void* data10;     // 0x10
    void* data18;     // 0x18
};

// The object whose last value is snapshotted.  src: reasoned name
struct Source {
    unsigned char unknown000[0x38];
    ValueArray values;  // 0x38
};

// The snapshot entry: who owns it, the source and the copied value.
// src: reasoned name
struct Snapshot {
    void* owner;       // 0x00
    void* source;      // 0x08
    uint32_t count;    // 0x10
    Value value;       // 0x18
};

// Copies the last value of the container into the out slot.  src: reasoned name
extern "C" void FUN_1420be580(ValueArray* array, Value* out);

// Builds a snapshot from the source's newest value and returns it.
// src: reasoned name
void* FUN_142062be0(Snapshot* self, void* owner, Source* source)
{
    self->owner = owner;
    self->source = source;
    self->count = 0;
    FUN_1420be580(&source->values, &self->value);
    ++self->count;
    return self;
}
}   // namespace f4m_142062be0

// @f4 0x142062c10
namespace f4m_142062c10 {
uint64_t FUN_1420835b0(uint64_t, uint64_t);

uint64_t FUN_142062c10(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2 + 0x40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value3;
    FUN_1420835b0(arg1, value3);
    return arg1;
}
}   // namespace f4m_142062c10

// @f4 0x142062c80
namespace f4m_142062c80 {
uint64_t FUN_1420be580(uint64_t, uint64_t);

uint64_t FUN_142062c80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    FUN_1420be580(arg3 + 0x38, arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    return arg1;
}
}   // namespace f4m_142062c80

// @f4 0x142062d30
namespace f4m_142062d30 {
uint64_t FUN_1420be580(uint64_t, uint64_t);
uint64_t FUN_1420614a0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1420c3a60(uint64_t, uint64_t);

uint64_t FUN_142062d30(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint32_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    FUN_1420be580(arg3 + 0x38, arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = arg2;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0xb0);
    FUN_1420614a0(arg1 + 0x40, arg2, ((static_cast<uint64_t>(arg4) << 4) + value9));
    const uint64_t callResult3 = FUN_1420c3a60(arg1, arg1 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + static_cast<uint32_t>(callResult3));
    return arg1;
}
}   // namespace f4m_142062d30

// @f4 0x142062dc0
namespace f4m_142062dc0 {
void FUN_1420614a0(__int64, __int64, __int64, __int64);
void FUN_1420835b0(__int64, __int64, __int64);
void FUN_1420c38d0(__int64, __int64);

__int64 FUN_142062dc0(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr = *(__int64*)((char*)obj2 + 0x28);
    *(__int64*)obj = ptr;
    __int64 ptr2 = ptr + 64;
    __int64 ptr3 = obj + 48;
    *(__int64*)((char*)ptr3 - 0x28) = ptr2;
    *(int*)((char*)ptr3 - 0x20) = (unsigned int)*(int*)*(__int64*)ptr2;
    __int64 value2 = *(__int64*)((char*)*(__int64*)ptr2 + 8);
    *(__int64*)((char*)ptr3 - 0x18) = value2;
    __int64 ptr4 = *(__int64*)ptr2;
    *(__int64*)((char*)ptr3 - 0x10) = *(__int64*)((char*)ptr4 + 0x10);
    *(__int64*)((char*)ptr3 - 8) = *(__int64*)((char*)ptr4 + 0x18);
    *(__int64*)ptr2 += (__int64)-32;
    FUN_1420614a0(ptr3, obj2, value, value2);
    FUN_1420c38d0(obj, obj + 48);
    __int64 ptr5 = *(__int64*)((char*)obj + 8);
    __int64 ptr6 = obj + 96;
    *(int*)ptr6 = (unsigned int)*(int*)*(__int64*)ptr5;
    *(__int64*)((char*)ptr6 + 8) = *(__int64*)((char*)*(__int64*)ptr5 + 8);
    __int64 ptr7 = *(__int64*)ptr5;
    *(__int64*)((char*)ptr6 + 0x10) = *(__int64*)((char*)ptr7 + 0x10);
    *(__int64*)((char*)ptr6 + 0x18) = *(__int64*)((char*)ptr7 + 0x18);
    *(__int64*)ptr5 += (__int64)-32;
    FUN_1420835b0(obj, ptr6, ptr5);
    return obj;
}
}   // namespace f4m_142062dc0

// @f4 0x142062e70
namespace f4m_142062e70 {
struct Source_142062e70;
struct Parent_142062e70
{
    char pad00[0x38];
    char list[8];                   // 0x38
};

struct Table_142062e70
{
    char pad00[0xb0];
    char* entries;                  // 0xb0
};

struct Mid_142062e70
{
    char pad00[0x98];
    Table_142062e70* table;         // 0x98
};

struct Source_142062e70
{
    char pad00[0x28];
    void* first;                    // 0x28
    char pad30[0x68];
    Table_142062e70* table;         // 0x98
};

struct Node_142062e70
{
    void* first;                    // 0x00
    Parent_142062e70* parent;       // 0x08
    int count;                      // 0x10
    char pad14[4];
    char link[0x20];                // 0x18
    Source_142062e70* source;       // 0x38
    char block[0x30];               // 0x40
    char tail[0x10];                // 0x70
};

void FUN_1420be580(void* list, void* link);
void FUN_1420614a0(void* block, Source_142062e70* source, char* entry);
int FUN_1420c3a60(Node_142062e70* node, void* block);

Node_142062e70* FUN_142062e70(Node_142062e70* node, Source_142062e70* source, Parent_142062e70* parent, uint32_t index)
{
    node->first = source->first;
    node->parent = parent;
    node->count = 0;
    FUN_1420be580(parent->list, node->link);
    ++node->count;
    node->source = source;
    FUN_1420614a0(node->block, source, source->table->entries + ((uint64_t)index << 4));
    node->count += FUN_1420c3a60(node, node->block);
    FUN_1420be580(parent->list, node->tail);
    ++node->count;
    return node;
}
}   // namespace f4m_142062e70

// @f4 0x142062f20
namespace f4m_142062f20 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint8_t pad04[4];
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct ValueStack {
    Value* data;
};

struct VM {
    uint8_t pad00[0x40];
    ValueStack OpStack;
};

extern void FUN_1420835b0(void* self, const Value& value);

struct ReadValue {
    VM* vm;
    ValueStack* stack;
    Value first;
    Value second;
};

struct ReadValueObject : ReadValue {
    ReadValueObject(VM& vm);
};

// src: PC_PDB_2019 0x142062f20
ReadValueObject::ReadValueObject(VM& vm)
{
    this->vm = &vm;
    ValueStack* stack = &vm.OpStack;
    this->stack = stack;
    this->first.Flags = stack->data->Flags;
    this->first.field08 = stack->data->field08;
    Value* source = stack->data;
    this->first.field10 = source->field10;
    this->first.field18 = source->field18;
    Value* dest = &this->second;
    stack->data = (Value*)((uint8_t*)stack->data - 0x20);
    ValueStack* current = this->stack;
    source = current->data;
    dest->Flags = source->Flags;
    source = current->data;
    dest->field08 = source->field08;
    source = current->data;
    dest->field10 = source->field10;
    dest->field18 = source->field18;
    current->data = (Value*)((uint8_t*)current->data - 0x20);
    FUN_1420835b0(this, this->second);
}

}}}
}   // namespace f4m_142062f20

// @f4 0x142062fa0
namespace f4m_142062fa0 {
// FUN_142062fa0: sets up a two-slot snapshot of a source's state: records the owner and the
// source, then copies the source's state into both slots, counting them. Returns the snapshot.

struct StateSlot
{
    unsigned char pad00[0x20];
};

struct SourceState
{
    void FUN_1420be580(StateSlot* a_slot);
};

struct StateSource
{
    unsigned char pad00[0x38];
    SourceState state;
};

struct StateSnapshot
{
    StateSnapshot* FUN_142062fa0(void* a_owner, StateSource* a_source);

    void* owner;
    StateSource* source;
    uint32_t count;
    uint32_t pad14;
    StateSlot slots[2];
};

StateSnapshot* StateSnapshot::FUN_142062fa0(void* a_owner, StateSource* a_source)
{
    owner = a_owner;
    source = a_source;
    count = 0;
    SourceState* state = &a_source->state;
    state->FUN_1420be580(&slots[0]);
    ++count;
    state->FUN_1420be580(&slots[1]);
    ++count;
    return this;
}
}   // namespace f4m_142062fa0
