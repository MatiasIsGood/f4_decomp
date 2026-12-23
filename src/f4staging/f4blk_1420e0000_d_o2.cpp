// src/f4staging/f4blk_1420e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1420ed060
namespace f4m_1420ed060 {
struct Object;
struct Type1_68;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	char pad48[0x20];
	Type1_68* p68;
};

struct Member60_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x60];
	Member60_Type1_68 k60;
};

unsigned __int64 FUN_1420bdf30(void*, unsigned __int64);

void FUN_1420ed060(Object* apThis)
{
	unsigned __int64 r0 = FUN_1420bdf30(&apThis->p68->k60, apThis->u40);
	unsigned __int64 v0 = r0;
	apThis->u40 = apThis->u40 + 0xffffffffffffffe0;
}
}   // namespace f4m_1420ed060

// @f4 0x1420ed090
namespace f4m_1420ed090 {
// src: PC_PDB_2019 0x1420ed090 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, enumerators)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    template <int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heap, unsigned __int64 target);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        // grow or shrink; new slots are default-built in place
        void Resize(unsigned __int64 wanted)
        {
            unsigned __int64 before = this->Size;
            this->ResizeNoConstruct(pHeap, wanted);
            if (wanted > before)
            {
                T* slot = this->Data + before;
                for (unsigned __int64 n = wanted - before; n != 0; --n, ++slot)
                {
                    new (slot) T();
                }
            }
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PopBack, Back, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }
        T& Back() { return Data.Data[Data.Size - 1]; }
        T& operator[](unsigned __int64 i) { return Data.Data[i]; }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (class, member pData, Set)
    template <class Allocation>
    class FixedBitSetBase
    {
    public:
        // set one bit: the byte holding it gets its bit or-ed in
        void Set(unsigned bitIndex)
        {
            pData[bitIndex >> 3] |= static_cast<unsigned char>(1 << (bitIndex & 7));
        }

        unsigned char* pData;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type, enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_setlocal = 0x63
                    };
                };
            }

            class WeakProxy;

            // src: PDB 1.10.155 (members, Assign, assignment)
            class Value
            {
            public:
                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(0) {}

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

                unsigned long Flags;
                Extra Bonus;
                unsigned char unknown010[0x10];
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members up to CF, PushNewOpCode)
            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode code, unsigned __int64 offset);

                unsigned char unknown000[0x28];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to RegistersAlive, exec_setlocal)
                class State
                {
                public:
                    void exec_setlocal(unsigned long rnum);

                    Tracer& GetTracer() const { return *pTracer; }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }
                    Value& BackOpValue() { return OpStack.Back(); }

                    void SetRegister(AbsoluteIndex index, const Value& v)
                    {
                        Registers[index.Get()] = v;
                        RegistersAlive.Set(index.Get());
                    }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x20];
                    FixedBitSetBase<AllocatorLH<341> > RegistersAlive;
                    unsigned char unknown080[0x8];
                };

                // src: PC_PDB_2019 0x1420ed090 (function name)
                // written after the Scaleform GFx 4.3 source
                void State::exec_setlocal(unsigned long rnum)
                {
                    // the top of the stack goes into the register, which is then marked as holding a value
                    GetTracer().PushNewOpCode(Abc::Code::op_setlocal, rnum);

                    Value& value = BackOpValue();

                    SetRegister(AbsoluteIndex(rnum), value);

                    PopOp();
                }
            }
        }
    }
}
}   // namespace f4m_1420ed090

// @f4 0x1420ed160
namespace f4m_1420ed160 {
uint64_t FUN_1420bdf30(uint64_t, uint64_t);

uint64_t FUN_1420ed160(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    const uint64_t callResult1 = FUN_1420bdf30(((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 5) + value2), value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x40) + 0xffffffffffffffe0ULL);
    return callResult1;
}
}   // namespace f4m_1420ed160

// @f4 0x1420ed7c0
namespace f4m_1420ed7c0 {
struct ASStringNode_1420ed7c0
{
    const char* pData;
    void* pManager;
    ASStringNode_1420ed7c0* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420ed7c0* node);

struct ASString_1420ed7c0
{
    ASStringNode_1420ed7c0* pNode;

    void Release()
    {
        ASStringNode_1420ed7c0* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420ed7c0
{
    void* pOwner;
    ASString_1420ed7c0 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420ed7c0
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420ed7c0* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420ed7c0* FUN_14205fb80(NamedValue_1420ed7c0* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420ed7c0* value, void* info);

void FUN_1420ed7c0(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420ed7c0 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420ed7c0

// @f4 0x1420ed820
namespace f4m_1420ed820 {
struct ASStringNode_1420ed820
{
    const char* pData;
    void* pManager;
    ASStringNode_1420ed820* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420ed820* node);

struct ASString_1420ed820
{
    ASStringNode_1420ed820* pNode;

    void Release()
    {
        ASStringNode_1420ed820* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420ed820
{
    void* pOwner;
    ASString_1420ed820 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420ed820
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420ed820* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420ed820* FUN_14205fb80(NamedValue_1420ed820* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420ed820* value, void* info);

void FUN_1420ed820(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420ed820 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420ed820

// @f4 0x1420ed880
namespace f4m_1420ed880 {
struct ASStringNode_1420ed880
{
    const char* pData;
    void* pManager;
    ASStringNode_1420ed880* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420ed880* node);

struct ASString_1420ed880
{
    ASStringNode_1420ed880* pNode;

    void Release()
    {
        ASStringNode_1420ed880* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420ed880
{
    void* pOwner;
    ASString_1420ed880 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420ed880
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420ed880* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420ed880* FUN_14205fb80(NamedValue_1420ed880* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420ed880* value, void* info);

void FUN_1420ed880(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420ed880 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420ed880

// @f4 0x1420ed8e0
namespace f4m_1420ed8e0 {
struct ASStringNode_1420ed8e0
{
    const char* pData;
    void* pManager;
    ASStringNode_1420ed8e0* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420ed8e0* node);

struct ASString_1420ed8e0
{
    ASStringNode_1420ed8e0* pNode;

    void Release()
    {
        ASStringNode_1420ed8e0* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420ed8e0
{
    void* pOwner;
    ASString_1420ed8e0 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420ed8e0
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420ed8e0* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420ed8e0* FUN_14205fb80(NamedValue_1420ed8e0* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420ed8e0* value, void* info);

void FUN_1420ed8e0(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420ed8e0 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420ed8e0

// @f4 0x1420ed940
namespace f4m_1420ed940 {
struct ASStringNode_1420ed940
{
    const char* pData;
    void* pManager;
    ASStringNode_1420ed940* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420ed940* node);

struct ASString_1420ed940
{
    ASStringNode_1420ed940* pNode;

    void Release()
    {
        ASStringNode_1420ed940* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420ed940
{
    void* pOwner;
    ASString_1420ed940 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420ed940
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420ed940* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420ed940* FUN_14205fb80(NamedValue_1420ed940* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420ed940* value, void* info);

void FUN_1420ed940(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420ed940 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420ed940

// @f4 0x1420ed9a0
namespace f4m_1420ed9a0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct WeakProxy {
    uint32_t RefCount;
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    WeakProxy* Bonus;
    uint64_t V1;
    uint64_t V2;

    void SetBool(bool v);

private:
    friend class VM;
    void ReleaseInternal();
};

bool StrictEqual(const Value& l, const Value& r);

struct ValueStack {
    Value* pCurrent;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    void PopBack() {
        pCurrent -= 1;
    }
};

struct OpStackFrame {
    Value v;
    Value* pTop;
    ~OpStackFrame() {}
};

class VM {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ValueStack OpStack;

    void exec_strictequals();
};

// src: PC_PDB_2019 0x1420ed9a0
void VM::exec_strictequals() {
    Value* top = OpStack.pCurrent;
    WeakProxy* object = top->Bonus;
    uint32_t type = top->Flags;

    {
        OpStackFrame stack;
        uint64_t v1 = top->V1;
        stack.v.Flags = type;
        stack.v.V1 = v1;
        stack.v.V2 = top->V2;
        stack.v.Bonus = object;
        OpStack.PopBack();
        Value* frame = OpStack.pCurrent;
        stack.pTop = frame;

        frame->SetBool(StrictEqual(*frame, stack.v));

        if ((int32_t)(type & 0x1f) > 9) {
            if ((uint8_t)(type >> 9) & 1) {
                if (--object->RefCount != 0)
                    return;
            } else {
                stack.v.ReleaseInternal();
                return;
            }
        } else {
            return;
        }
    }

    DAT_146577eb0->Free(object);
}
}
}
}
}   // namespace f4m_1420ed9a0

// @f4 0x1420eda50
namespace f4m_1420eda50 {
struct E_1420eda50 { char pad[0xc8]; void* value; };
struct D_1420eda50 { char pad[0x1f8]; E_1420eda50* e; };
struct C_1420eda50 { char pad[0x28]; D_1420eda50* d; };
struct B_1420eda50 { char pad[0x28]; C_1420eda50* c; };
struct A_1420eda50 { char pad[0x20]; B_1420eda50* b; };
struct Ctx_1420eda50 { A_1420eda50* a; };

void FUN_1420c49d0(Ctx_1420eda50* ctx, int id, void* value, int n);

void FUN_1420eda50(Ctx_1420eda50* ctx)
{
    int n = 0x7d;
    FUN_1420c49d0(ctx, n + 0x24, ctx->a->b->c->d->e->value, n);
}
}   // namespace f4m_1420eda50

// @f4 0x1420edc40
namespace f4m_1420edc40 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c49d0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420edc40(Object* apThis)
{
	FUN_1420c49d0(apThis, 0xc6, apThis->p0->p20->p28->p28->p200->uc8, 0x7a);
}
}   // namespace f4m_1420edc40

// @f4 0x1420edc70
namespace f4m_1420edc70 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    __declspec(noalias) void SetSInt32(long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_subtract_i();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertRightOperand(Value& right)
{
    long converted;
    if (right.Convert2Int32(converted))
    {
        right.SetSInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2Int32(converted))
        return ConversionFailed;
    left.SetSInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    long& Reference;
    const bool Passed;
    OperandView(long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    long& Get() const { return Reference; }
};

inline OperandView SelectOperand(long& normal, long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420edc70
void VM::exec_subtract_i()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertRightOperand(right);
    const long subtrahend =
        SelectOperand(right.value.VInt, DAT_146577cc8, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long* operand = &DAT_146577cc8;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand -= subtrahend;
}

} } }
}   // namespace f4m_1420edc70

// @f4 0x1420eddc0
namespace f4m_1420eddc0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_1420c2b00(unsigned __int64, unsigned int);
void FUN_1420d7e90(Object*);

void FUN_1420eddc0(Object* apThis, unsigned char auiArg1)
{
	if (!(unsigned char)auiArg1)
	{
	FUN_1420c2b00(apThis->u0, 0x2b);
	}
	FUN_1420d7e90(apThis);
}
}   // namespace f4m_1420eddc0

// @f4 0x1420eddf0
namespace f4m_1420eddf0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned int Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct Payload {
        uintptr_t first, second;
    } value;
public:
    enum PickType { PickValue };
    Value(Value& other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.Flags = 0;
    }

    void PickUnsafe(Value& other);
};

template<class T>
inline void PrefetchObj(const T* object) {
    for (size_t offset = 0; offset < sizeof(T); offset += 32)
        _mm_prefetch(reinterpret_cast<const char*>(object) + offset, _MM_HINT_T1);
}

inline void Value::PickUnsafe(Value& other) {
    PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}

class VSBase {
    Value* pCurrent;
    Value* pStack;
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return pCurrent[-1]; }
public:
    void SwapTop();
};

inline void VSBase::SwapTop() {
    Value saved(Top0(), Value::PickValue);
    Top0().PickUnsafe(Top1());
    Top1().PickUnsafe(saved);
}

class ValueStack : public VSBase {
    void* pCurrentPage;
    void* pReservedPage;
};

class VM {
public:
    virtual ~VM();
    void exec_swap();
private:
    bool Initialized, InDestructor, LoadingAbcFile;
    void* StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420eddf0
void VM::exec_swap() {
    OpStack.SwapTop();
}

}}}
}   // namespace f4m_1420eddf0

// @f4 0x1420ede60
namespace f4m_1420ede60 {
// src: reasoned names from the record initialization and offset calculations
struct FixupRecord {
    FixupRecord() : kind(0), target(0) {}

    uint32_t kind;
    void* target;
    uint64_t offset;
    uint64_t length;
};

struct FixupRecords {
    void PopBack(void* allocator);

    FixupRecord* data;
    size_t size;
    size_t capacity;
};

struct OffsetLookup;
struct FixupTarget;
struct FixupTable;

struct FixupWriter {
    uint64_t position;
    uint64_t start;
    uint64_t limit;
    void* output;
    void* allocator;
    void* labels;
    uint64_t baseOffset;
    uint64_t endOffset;
    void* relocations;
    OffsetLookup* offsets;
};

struct FixupTable {
    FixupWriter* writer;
    void* parent;
    uint64_t startOffset;
    uint64_t endOffset;
    void* labels;
    void* targets;
    void* allocator;
    FixupRecords records;
    void* recordAllocator;
};

struct FixupTarget {
    uint64_t offset;
};

void FUN_14207ad30(FixupWriter* writer, FixupTable* table, uint64_t offset, int kind, bool relative);
void FUN_1420c2b00(FixupWriter* writer, int kind);
void FUN_1420c2ec0(FixupWriter* writer, int64_t index);
void FUN_1420cbf50(FixupRecords* records, void* allocator, size_t size);
void FUN_1420d6100(FixupWriter* writer, uint64_t offset, FixupTable* table, uint32_t displacement,
                   int slot);
uint32_t FUN_1421a8790(OffsetLookup* offsets, FixupTarget* target);
int FUN_1421a88e0(OffsetLookup* offsets, FixupTarget* target);

inline void FixupRecords::PopBack(void* allocator) {
    size_t oldSize = size;
    size_t newSize = oldSize - 1;
    FUN_1420cbf50(this, allocator, newSize);
    if (newSize > oldSize) {
        FixupRecord* record = data + oldSize;
        size_t count = newSize - oldSize;
        while (count != 0) {
            new (record) FixupRecord;
            ++record;
            --count;
        }
    }
}

// src: reasoned name from the lookup switch opcode and case operands
void EmitLookupSwitch(FixupTable* table, FixupTarget* target) {
    FixupWriter* writer = table->writer;
    FUN_1420c2b00(writer, 27);

    table->records.PopBack(table->recordAllocator);

    uint64_t baseOffset = writer->baseOffset;
    uint32_t offset = FUN_1421a8790(writer->offsets, target);
    FUN_1420d6100(writer, target->offset, table,
                   static_cast<uint32_t>(baseOffset) - static_cast<uint32_t>(target->offset) + offset,
                   1);

    int lastIndex = FUN_1421a88e0(writer->offsets, target);
    FUN_1420c2ec0(writer, lastIndex);
    for (int index = 0; index <= lastIndex; ++index) {
        offset = FUN_1421a8790(writer->offsets, target);
        FUN_1420d6100(writer, target->offset, table,
                       static_cast<uint32_t>(baseOffset) - static_cast<uint32_t>(target->offset) +
                           offset,
                       index + 3);
    }
    FUN_14207ad30(writer, table, target->offset, 1, true);
}
}   // namespace f4m_1420ede60

// @f4 0x1420edf90
namespace f4m_1420edf90 {
struct ASStringNode_1420edf90
{
    const char* pData;
    void* pManager;
    ASStringNode_1420edf90* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420edf90* node);

struct ASString_1420edf90
{
    ASStringNode_1420edf90* pNode;

    void Release()
    {
        ASStringNode_1420edf90* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420edf90
{
    void* pOwner;
    ASString_1420edf90 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420edf90
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420edf90* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420edf90* FUN_14205fb80(NamedValue_1420edf90* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420edf90* value, void* info);

void FUN_1420edf90(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420edf90 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420edf90

// @f4 0x1420edff0
namespace f4m_1420edff0 {
struct ASStringNode_1420edff0
{
    const char* pData;
    void* pManager;
    ASStringNode_1420edff0* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420edff0* node);

struct ASString_1420edff0
{
    ASStringNode_1420edff0* pNode;

    void Release()
    {
        ASStringNode_1420edff0* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420edff0
{
    void* pOwner;
    ASString_1420edff0 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420edff0
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420edff0* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420edff0* FUN_14205fb80(NamedValue_1420edff0* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420edff0* value, void* info);

void FUN_1420edff0(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420edff0 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420edff0
