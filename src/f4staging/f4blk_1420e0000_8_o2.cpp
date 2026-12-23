// src/f4staging/f4blk_1420e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <new>

// @f4 0x1420e8320
namespace f4m_1420e8320 {
uint64_t FUN_1420c2b00(uint64_t, uint32_t);
uint64_t FUN_1421a8790(uint64_t, uint64_t);
uint64_t FUN_1420d6100(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_14207ad30(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

void FUN_1420e8320(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1420c2b00(value1, 16);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x48);
    const uint64_t callResult2 = FUN_1421a8790(value3, arg2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_1420d6100(value1, value5, arg1, static_cast<uint32_t>(callResult2), 0xffffffffu);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_14207ad30(value1, arg1, value7, 1, 1);
}
}   // namespace f4m_1420e8320

// @f4 0x1420e83b0
namespace f4m_1420e83b0 {
struct Object_1420e83b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Owner_1420e83b0 {
    uint8_t unk00[0x68];
    Object_1420e83b0* entries;
};

extern uint32_t DAT_146577d08;
extern uint64_t DAT_146577d10;
extern uint32_t DAT_146577d28;

void FUN_142936bcc(void (*callback)());
void FUN_142c01110();
void* FUN_142080fd0(Object_1420e83b0* entry, uint32_t* shared);

void* FUN_1420e83b0(Owner_1420e83b0* owner, uint32_t index)
{
    uint32_t flags = DAT_146577d28;
    uint32_t idx = index;
    Owner_1420e83b0* ownerPtr = owner;
    if ((flags & 1) == 0) {
        DAT_146577d28 = flags | 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(FUN_142c01110);
    }
    return FUN_142080fd0(&ownerPtr->entries[idx], &DAT_146577d08);
}
}   // namespace f4m_1420e83b0

// @f4 0x1420e8570
namespace f4m_1420e8570 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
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

struct ClassInfo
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
    ClassInfo* pClass;
};

extern char DAT_142ebe2d0;

NamedValue* FUN_14205fb80(NamedValue* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue* value, void* info);

void FUN_1420e8570(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420e8570

// @f4 0x1420e85c0
namespace f4m_1420e85c0 {
struct MovieRoot;
struct EventBinding;
struct EventReference
{
    void* dispatch;
    void* movie;
    void* owner;
    uint32_t references;
};

struct DisplayEvent
{
    uint32_t id;
    EventReference* reference;
};

struct MovieState
{
    void* stateFields[5];
    MovieRoot* root;
};

struct DisplayObject
{
    void* objectFields[5];
    MovieState* movie;
};

struct EventTarget
{
    void* targetFields[4];
    DisplayObject* displayObject;
};

struct EventAction
{
    EventTarget* target;
};

extern const EventBinding DAT_142ebe2d0;

DisplayEvent* FUN_14205fb80(DisplayEvent* event, uint32_t id, MovieRoot* root);
void FUN_1420d8400(MovieRoot* root, DisplayEvent* event, const EventBinding* binding);
void FUN_1421aca00(EventReference* reference);

void FUN_1420e85c0(const EventAction* action)
{
    MovieRoot* root = action->target->displayObject->movie->root;
    DisplayEvent event;
    FUN_1420d8400(root, FUN_14205fb80(&event, 1001, root), &DAT_142ebe2d0);
    EventReference* reference = event.reference;
    if (--reference->references == 0)
    {
        FUN_1421aca00(reference);
    }
}
}   // namespace f4m_1420e85c0

// @f4 0x1420e8620
namespace f4m_1420e8620 {
struct ASStringNode_1420e8620
{
    const char* pData;
    void* pManager;
    ASStringNode_1420e8620* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420e8620* node);

struct ASString_1420e8620
{
    ASStringNode_1420e8620* pNode;

    void Release()
    {
        ASStringNode_1420e8620* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420e8620
{
    void* pOwner;
    ASString_1420e8620 Name;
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

struct ClassInfo_1420e8620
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
    ClassInfo_1420e8620* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420e8620* FUN_14205fb80(NamedValue_1420e8620* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420e8620* value, void* info);

void FUN_1420e8620(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420e8620 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420e8620

// @f4 0x1420e8670
namespace f4m_1420e8670 {
struct ASStringNode_1420e8670
{
    const char* pData;
    void* pManager;
    ASStringNode_1420e8670* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420e8670* node);

struct ASString_1420e8670
{
    ASStringNode_1420e8670* pNode;

    void Release()
    {
        ASStringNode_1420e8670* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420e8670
{
    void* pOwner;
    ASString_1420e8670 Name;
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

struct ClassInfo_1420e8670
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
    ClassInfo_1420e8670* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420e8670* FUN_14205fb80(NamedValue_1420e8670* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420e8670* value, void* info);

void FUN_1420e8670(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420e8670 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420e8670

// @f4 0x1420e86c0
namespace f4m_1420e86c0 {
struct ASStringNode_1420e86c0
{
    const char* pData;
    void* pManager;
    ASStringNode_1420e86c0* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420e86c0* node);

struct ASString_1420e86c0
{
    ASStringNode_1420e86c0* pNode;

    void Release()
    {
        ASStringNode_1420e86c0* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420e86c0
{
    void* pOwner;
    ASString_1420e86c0 Name;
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

struct ClassInfo_1420e86c0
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
    ClassInfo_1420e86c0* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420e86c0* FUN_14205fb80(NamedValue_1420e86c0* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420e86c0* value, void* info);

void FUN_1420e86c0(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420e86c0 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420e86c0

// @f4 0x1420e8710
namespace f4m_1420e8710 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    Object3* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* DAT_146577eb0;
void FUN_1420c6890(void*);

int32_t FUN_1420e8710(Object* apArg1)
{
    void* value13 = apArg1->m40;
    int value14 = apArg1->m40->m10;
    if (((int)(0x1f & apArg1->m40->m0)) > 9)
    {
        void* value11;
        int value12;
        if ((((uint8_t)(apArg1->m40->m0 >> 9) & 1)) != 0)
        {
            Object2* value = apArg1->m40;
            int value3 = value14;
            void* value5;
            value5 = apArg1->m40->m8;
            if (--apArg1->m40->m8->m0 == 0)
            {
                DAT_146577eb0->vf12(value5);
            }
            value->m8 = 0;
            value->m0 &= -0x220;
            (*(void**)&value->m10) = 0;
            (&value->m18)[0] = 0;
            value11 = value;
            value12 = value3;
        }
        else
        {
            void* value7 = apArg1->m40;
            int value8 = value14;
            FUN_1420c6890(apArg1->m40);
            value11 = value7;
            value12 = value8;
            value13 = value11;
        }
        value14 = value12;
    }
    (*(__int64*)&apArg1->m40) += -0x20;
    return value14;
}
}   // namespace f4m_1420e8710

// @f4 0x1420e8790
namespace f4m_1420e8790 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;
extern "C" unsigned long DAT_146577ccc;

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
    CheckResult Convert2UInt32(unsigned long& result) const;
    __declspec(noalias) void SetSInt32(long number);
    __declspec(noalias) void SetUInt32(unsigned long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        unsigned long VUInt;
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
    void exec_lshift();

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

inline ConversionStatus ConvertShiftCount(Value& right)
{
    unsigned long converted;
    if (right.Convert2UInt32(converted))
    {
        right.SetUInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    ConversionStatus status = ConversionSucceeded;
    if (IsConversionSuccessful(passed) && left.Convert2Int32(converted))
        left.SetSInt32(converted);
    else
        status = ConversionFailed;
    return status;
}

template <class T>
struct OperandView
{
    T& Reference;
    const bool Passed;
    OperandView(T& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    T& Get() const { return Reference; }
};

template <class T>
__forceinline OperandView<T> SelectOperand(T& normal, T& fallback, bool flag)
{
    const OperandView<T> operand(normal, flag);
    if (operand.Succeeded())
        return OperandView<T>(operand.Get(), flag);
    return OperandView<T>(fallback, flag);
}

// src: PC_PDB_2019 0x1420e8790
void VM::exec_lshift()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertShiftCount(right);
    const unsigned long shift =
        SelectOperand(right.value.VUInt, DAT_146577ccc, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long& operand =
        SelectOperand(left.value.VInt, DAT_146577cc8, IsConversionSuccessful(passed)).Get();
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        operand <<= shift & 0x1f;
}

} } }
}   // namespace f4m_1420e8790

// @f4 0x1420e88c0
namespace f4m_1420e88c0 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" double DAT_146577cd0;

namespace Scaleform {

struct MemoryHeap
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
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
                value.References.First = 0;
                value.References.Second = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2NumberInline(double& result) const;
    __declspec(noalias) void SetNumber(double number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        double VNumber;
        struct { void* First; void* Second; } References;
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
    void exec_modulo();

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

class NumberConversion
{
public:
    NumberConversion(const Value& value, double& number)
        : Result(value.Convert2NumberInline(number))
    {
    }

    bool Succeeded() const { return Result; }

private:
    CheckResult Result;
};

inline ConversionStatus ConvertOperand(Value& operand, ConversionStatus passed)
{
    double converted;
    if (IsConversionSuccessful(passed) && NumberConversion(operand, converted).Succeeded())
    {
        operand.SetNumber(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

struct OperandView
{
    double& Reference;
    const bool Passed;
    OperandView(double& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    double& Get() const { return Reference; }
};

inline OperandView SelectOperand(double& normal, double& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420e88c0
void VM::exec_modulo()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertOperand(right, ConversionSucceeded);
    const double divisor =
        SelectOperand(right.value.VNumber, DAT_146577cd0, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertOperand(left, passed);
    double* operand = &DAT_146577cd0;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VNumber;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand = fmod(*operand, divisor);
}

} } }
}   // namespace f4m_1420e88c0

// @f4 0x1420e89f0
namespace f4m_1420e89f0 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f8;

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
	char pad00[0x1f8];
	Type5_1f8* p1f8;
};

struct Type5_1f8
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c49d0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420e89f0(Object* apThis)
{
	FUN_1420c49d0(apThis, 0xa2, apThis->p0->p20->p28->p28->p1f8->uc8, 0x7e);
}
}   // namespace f4m_1420e89f0

// @f4 0x1420e8be0
namespace f4m_1420e8be0 {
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

void FUN_1420e8be0(Object* apThis)
{
	FUN_1420c49d0(apThis, 0xc7, apThis->p0->p20->p28->p28->p200->uc8, 0x7b);
}
}   // namespace f4m_1420e8be0

// @f4 0x1420e8c10
namespace f4m_1420e8c10 {
namespace Scaleform {
// src: reasoned interface prefix for the global heap.
class MemoryHeap {
    virtual void UnknownVirtual0() = 0;
    virtual void UnknownVirtual1() = 0;
    virtual void UnknownVirtual2() = 0;
    virtual void UnknownVirtual3() = 0;
    virtual void UnknownVirtual4() = 0;
    virtual void UnknownVirtual5() = 0;
    virtual void UnknownVirtual6() = 0;
    virtual void UnknownVirtual7() = 0;
    virtual void UnknownVirtual8() = 0;
    virtual void UnknownVirtual9() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual11() = 0;
public:
    virtual void Free(void* allocation) = 0;
};

namespace GFx {
namespace AS3 {

typedef long SInt32;  // src: PC_PDB_2019 0x142087060

// src: PC_PDB_2019 0x142087060
class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator==(bool expected) const { return Result == expected; }
    bool operator!() const { return !Result; }
private:
    CheckResult& operator=(const CheckResult&);
};

// src: PC_PDB_2019 0x14208b330
struct WeakProxy {
    int RefCount;
};

extern "C" SInt32 DAT_146577cc8;
extern "C" MemoryHeap* DAT_146577eb0;
class Value;
extern "C" void FUN_1420c6890(Value* value);

// src: PC_PDB_2019 0x142087060
class Value {
public:
    // src: reasoned names for the value kind and weak-reference flag.
    enum {
        KindMask = 0x1f,
        LastUnmanagedKind = 9,
        WeakRefShift = 9,
        WeakRefFlag = 1 << WeakRefShift
    };

    // src: reasoned names for the fields used by the reference cleanup.
    long Flags;
    WeakProxy* Proxy;
    union {
        struct { void* Primary; void* Secondary; } References;
        SInt32 Int;
    } Payload;
    CheckResult Convert2Int32(SInt32& result) const;  // src: PC_PDB_2019 0x142087060
    void SetSInt32(SInt32 value);  // src: PC_PDB_2019 0x1420d21f0
};

// src: PC_PDB_2019 0x142065ea0
struct ValueStack {
    Value* pCurrent;  // src: reasoned name for the top operand pointer.
};

class XMLSupport;
class StringManager;
class FlashUI;

// src: PC_PDB_2019 0x1420e8c10
class VM {
    virtual ~VM();  // src: PC_PDB_2019 0x14206e5c0

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard
    {
        void* Collector;  // src: reasoned name for the guarded collector.
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
public:
    void exec_multiply_i();
};

// src: PC_PDB_2019 0x1420e8c10
void VM::exec_multiply_i() {
    SInt32 result;
    Value* rightValue = OpStack.pCurrent;

    int rightConverted;
    if (rightValue->Convert2Int32(result)) {
        rightValue->SetSInt32(result);
        rightConverted = 1;
    } else {
        rightConverted = 0;
    }

    SInt32* leftOperand = &DAT_146577cc8;
    SInt32* rightOperand;
    if (static_cast<unsigned char>(rightConverted))
        rightOperand = &rightValue->Payload.Int;
    else
        rightOperand = &DAT_146577cc8;
    SInt32 right = *rightOperand;

    Value& next = OpStack.pCurrent[-1];
    int operandsConverted = 1;
    if (!static_cast<unsigned char>(rightConverted) || !next.Convert2Int32(result)) {
        operandsConverted = 0;
    } else {
        next.SetSInt32(result);
    }

    if ((operandsConverted & 0xff) != 0)
        leftOperand = &next.Payload.Int;

    Value* top = OpStack.pCurrent;
    if ((top->Flags & Value::KindMask) > Value::LastUnmanagedKind) {
        if (static_cast<unsigned char>(static_cast<unsigned long>(top->Flags) >> Value::WeakRefShift) & 1) {
            WeakProxy* proxy = top->Proxy;
            if (--proxy->RefCount == 0)
                DAT_146577eb0->Free(proxy);
            top->Flags &= ~(Value::WeakRefFlag | Value::KindMask);
            top->Proxy = nullptr;
            top->Payload.References.Primary = nullptr;
            top->Payload.References.Secondary = nullptr;
        } else {
            FUN_1420c6890(top);
        }
    }
    --OpStack.pCurrent;
    if (static_cast<unsigned char>(operandsConverted))
        *leftOperand *= right;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e8c10

// @f4 0x1420e8d60
namespace f4m_1420e8d60 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f8;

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
	char pad00[0x1f8];
	Type5_1f8* p1f8;
};

struct Type5_1f8
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c48f0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420e8d60(Object* apThis)
{
	FUN_1420c48f0(apThis, 0x90, apThis->p0->p20->p28->p28->p1f8->uc8, 0x54);
}
}   // namespace f4m_1420e8d60

// @f4 0x1420e8d90
namespace f4m_1420e8d90 {
// The byte-pair flags word and the value built from the lookup.
struct Target {
    char pad00[0x10];
    double value;  // +0x10
};

// The object holding the target reference.  src: reasoned name
struct Holder {
    char pad00[0x40];
    Target* target;  // +0x40
};

// Looks the value up, returning validity in the byte and the value itself.
// src: reasoned name
extern "C" void FUN_142087300(Target* target, bool* valid, double* value);

// Applies the looked-up value.  src: reasoned name
extern "C" void FUN_1420d0e90(Target* target, double value);

// Applies the current value and negates the stored one.  src: reasoned name
void FUN_1420e8d90(Holder* self)
{
    Target* target = self->target;

    bool valid;
    double value;
    FUN_142087300(target, &valid, &value);

    if (valid)
    {
        FUN_1420d0e90(target, value);
        target->value = -target->value;
    }
}
}   // namespace f4m_1420e8d90

// @f4 0x1420e8de0
namespace f4m_1420e8de0 {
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

void FUN_1420c48f0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420e8de0(Object* apThis)
{
	FUN_1420c48f0(apThis, 0xc4, apThis->p0->p20->p28->p28->p200->uc8, 0x3f);
}
}   // namespace f4m_1420e8de0

// @f4 0x1420e8e10
namespace f4m_1420e8e10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    ~CheckResult() {}
    uint8_t unknown000;
};

class Value
{
public:
    uint8_t unknown000[0x10];
    int unknown010;
    CheckResult Convert2Int32(long&) const;
    void SetSInt32(long);
};

class VM
{
public:
    uint8_t unknown000[0x40];
    Value* opStack;
};

}}}

void FUN_1420e8e10(Scaleform::GFx::AS3::VM* const object)
{
    Scaleform::GFx::AS3::Value* value = object->opStack;
    long number;
    if (value->Convert2Int32(number).unknown000 != 0)
    {
        value->SetSInt32(number);
        value->unknown010 = -value->unknown010;
    }
}
}   // namespace f4m_1420e8e10

// @f4 0x1420e8e80
namespace f4m_1420e8e80 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <typename T, int SID>
struct AllocatorDH {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t Policy;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template <typename T, int SID, typename SizePolicy>
struct ArrayDH {
    ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy> Data;
    const void* pHeap;

    void PushBack(const T& val) {
        Data.ResizeNoConstruct(pHeap, Data.Size + 1);
        T* p = &Data.Data[Data.Size - 1];
        if (p) {
            new (p) T(val);
        }
    }
};

namespace GFx {
namespace AS3 {

namespace Abc {
namespace Code {
enum OpCode {
    op_newactivation = 0x57
};
}

class MbiInd {
public:
    int32_t Ind;
};
}

namespace InstanceTraits {
class Traits;
}

class VMFile {
public:
    InstanceTraits::Traits& GetActivationInstanceTraits(Abc::MbiInd mbi_ind);
};

struct VMAbcFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    VMFile* pFile;
    Abc::MbiInd MbiIndVal;
};

class Value {
public:
    uint32_t Flags;
    uint64_t Bonus;
    void* V1;
    uint64_t V2;

    Value(InstanceTraits::Traits* v) : Flags(8), Bonus(0), V1(v) {}
    Value(const Value& other) {
        V1 = other.V1;
        Flags = other.Flags;
        V2 = other.V2;
        Bonus = other.Bonus;
    }
};

namespace TR {
class State;
}

class Tracer {
    friend class TR::State;
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VMAbcFile* pFile;

private:
    void PushNewOpCode(Abc::Code::OpCode op);
};

namespace TR {

class State {
public:
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    void exec_newactivation();
};

// src: PC_PDB_2019 0x1420e8e80
void State::exec_newactivation() {
    pTracer->PushNewOpCode(Abc::Code::op_newactivation);
    VMFile* vmFile = pTracer->pFile->pFile;
    InstanceTraits::Traits& tr = vmFile->GetActivationInstanceTraits(pTracer->pFile->MbiIndVal);
    OpStack.PushBack(Value(&tr));
}

}
}
}
}
}   // namespace f4m_1420e8e80
