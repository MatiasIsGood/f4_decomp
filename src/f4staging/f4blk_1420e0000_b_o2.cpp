// src/f4staging/f4blk_1420e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1420eb4d0
namespace f4m_1420eb4d0 {
void FUN_1420c2b00(void*,int);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 Traits
class Traits;

struct ClassTraits_1420eb4d0 {
    char pad0[0xc8];
    const Traits* ITraits;
};

struct VM_1420eb4d0 {
    char pad0[0x1f0];
    ClassTraits_1420eb4d0* TraitsBoolean;
    ClassTraits_1420eb4d0* TraitsNumber;
    ClassTraits_1420eb4d0* TraitsInt;
    ClassTraits_1420eb4d0* TraitsUint;
    char pad210[0x268 - 0x210];
    const Traits* TraitsNull;
    const Traits* TraitsVoid;
};

struct Holder2_1420eb4d0 {
    char pad0[0x28];
    VM_1420eb4d0* VMRef;
};

struct Holder1_1420eb4d0 {
    char pad0[0x28];
    Holder2_1420eb4d0* pFile;
};

// src: PC_PDB_2019 Value
class Value {
public:
    Value() : Flags(0), Bonus(0) {}
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};

// src: PC_PDB_2019 Tracer
class Tracer {
public:
    char pad0[0x20];
    Holder1_1420eb4d0* CF;
    VM_1420eb4d0& GetVM() const { return *CF->pFile->VMRef; }
    // src: PC_PDB_2019 0x1420b4f90
    bool IsPrimitiveType(const Traits* tr) const
    {
        const VM_1420eb4d0& vm = GetVM();
        return tr == vm.TraitsBoolean->ITraits
            || tr == vm.TraitsVoid
            || tr == vm.TraitsNull
            || tr == vm.TraitsInt->ITraits
            || tr == vm.TraitsUint->ITraits
            || tr == vm.TraitsNumber->ITraits;
    }
};

}}}

namespace Scaleform {

// src: PC_PDB_2019 ArrayDefaultPolicy
struct ArrayDefaultPolicy { uint64_t Capacity; };

// src: PC_PDB_2019 AllocatorDH
template <class T, int SID> struct AllocatorDH {};

// src: PC_PDB_2019 ArrayDataBase
template <class T, class A, class P>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    P Policy;
    // src: PC_PDB_2019 0x1420cbf50
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
};

// src: PC_PDB_2019 ArrayDH
template <class T, int SID, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, SID>, P> {
public:
    const void* pHeap;
    void Resize(uint64_t newSize)
    {
        uint64_t oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = this->Data + oldSize;
            for (uint64_t n = newSize - oldSize; n != 0; --n, ++p)
                ::new (p) T();
        }
    }
};

}

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

// src: PC_PDB_2019 State
class State {
public:
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    void exec_pop();
private:
    // src: PC_PDB_2019 0x1420ae6b0
    const Traits* GetValueTraits(const Value& v) const;
};

// src: PC_PDB_2019 0x1420eb4d0
void State::exec_pop()
{
    Tracer& tracer = *pTracer;
    ArrayDH<Value, 2, ArrayDefaultPolicy>& stack = OpStack;
    const Traits* tr = GetValueTraits(stack.Data[stack.Size - 1]);
    if (tracer.IsPrimitiveType(tr))
        FUN_1420c2b00(&tracer, 0x6b);
    else
        FUN_1420c2b00(&tracer, 0x29);
    stack.Resize(stack.Size - 1);
}

}}}}
}   // namespace f4m_1420eb4d0

// @f4 0x1420eb5d0
namespace f4m_1420eb5d0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};

extern __int64 DAT_146577eb0;
__int64 FUN_1420c6890(__int64);

__int64 FUN_1420eb5d0(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr = *(__int64*)((char*)obj + 0x40);
    unsigned int value = *(int*)ptr;
    __int64 result = value & 31;
    if ((char)(unsigned char)result > 9) {
        if (((unsigned char)(value >> 9) & 1) != 0) {
            ptr2 = *(__int64*)((char*)ptr + 8);
            *(int*)ptr2 -= 1;
            if (*(int*)ptr2 == 0) {
                ((VObject*)DAT_146577eb0)->Unk_0C(ptr2);
            }
            *(int*)ptr &= -544;
            *(__int64*)((char*)ptr + 8) = 0;
            *(__int64*)((char*)ptr + 0x10) = 0;
            *(__int64*)((char*)ptr + 0x18) = 0;
            *(__int64*)((char*)obj + 0x40) += (__int64)-32;
            return (int)(__int64)(unsigned int)0;
        }
        result = FUN_1420c6890(ptr);
    }
    *(__int64*)((char*)obj + 0x40) += (__int64)-32;
    return result;
}
}   // namespace f4m_1420eb5d0

// @f4 0x1420eb660
namespace f4m_1420eb660 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_popscope = 0x1d };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_popscope();

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420eb660
void TR::State::exec_popscope()
{
    pTracer->PushNewOpCode(Abc::Code::op_popscope);
    ScopeStack.PopBack();
}
}   // namespace f4m_1420eb660

// @f4 0x1420eb6e0
namespace f4m_1420eb6e0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void const* Heap;

    void ResizeNoConstruct(void const* heap, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
};

template <class S>
class ArrayBase {
public:
    S Data;

    unsigned __int64 GetSize() const { return Data.Size; }

    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Data.Size;
        Data.ResizeNoConstruct(Data.Heap, newSize);
        if (newSize > oldSize) {
            typename S::ValueType* p = Data.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            for (unsigned __int64 i = 0; i < count; ++i) {
                ::new ((void*)&p[i]) typename S::ValueType();
            }
        }
    }

    void PopBack(unsigned __int64 count = 1) {
        Resize(Data.Size - count);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        void* pInstance;
        uint64_t v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}
};

class VM {
public:
    char pad_00[0x88];
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    // src: PC_PDB_2019 0x1420eb6e0
    void exec_popscope();
};

void VM::exec_popscope() {
    ScopeStack.PopBack();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420eb6e0

// @f4 0x1420eb7d0
namespace f4m_1420eb7d0 {
// Pushes a signed character onto an operand stack of 32-byte values as an integer value (kind 2).

union ValueUnion
{
    int32_t VInt;
    struct
    {
        void* p1;
        void* p2;
    } VS;
};

struct Value
{
    union
    {
        uint64_t Header;
        uint32_t Flags;    // kind in the low 5 bits
    };                     // 00
    void* Bonus;           // 08
    ValueUnion value;      // 10
};

class OperandStack
{
public:
    void FUN_1420eb7d0(char c);

    char pad[0x40];
    Value* pCurrent;       // 40
};

void OperandStack::FUN_1420eb7d0(char c)
{
    ++pCurrent;
    pCurrent->Header = 0;
    Value* top = pCurrent;
    top->Flags = (top->Flags & ~0x1Fu) | 2;
    ValueUnion v;
    v.VInt = c;
    top->value = v;
}
}   // namespace f4m_1420eb7d0

// @f4 0x1420eb8b0
namespace f4m_1420eb8b0 {
// Scaleform::GFx::AS3::VM::exec_pushdouble - 0x1420eb8b0, 55 bytes
// Vendor sources: Scaleform/GFx/AS3/AS3_CodeExecute.cpp (VM::exec_pushdouble),
// Scaleform/GFx/AS3/AS3_ValueStack.h (VSBase::Acquire1/Top0),
// Scaleform/GFx/AS3/AS3_Value.h (Value::SetNumberUnsafe/SetKind, Value layout).
// Stand-in Scaleform types (project debt, standards Q5).

typedef signed __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;
typedef int SInt32;
typedef double Number;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType { kUndefined = 0, kNull = 1, kInt = 2, kUInt = 3, kNumber = 4 };
    enum { kindMask = 0x1B };

    void SetNumberUnsafe(Number v)
    {
        SetKind(kNumber);
        value = v;
    }

private:
    void SetKind(KindType v)
    {
        // Four bits.
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    // Size: one word.
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(void* v) : pWeakProxy(v) {}
        void* pWeakProxy;
    };

    // Size: one word.
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        void* VStr;
        void* VObj;
    };

    // Size: one word.
    union V2U
    {
        void* VObj;
    };

    // Size: two words.
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    // Size: two words.
    // Both parts have to be initialized because they will be used to calculate a hash key.
    union VU
    {
    public:
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(Number v) { VNumber = v; }

        VStruct VS;
        double VNumber;
    };

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class ValueStack
{
public:
    typedef Value ValueType;

    ValueType& Top0() { return *pCurrent; }

    void Acquire1()
    {
        ++pCurrent;
        *(UPInt*)pCurrent = 0;
    }

protected:
    // Pointer to the current element.
    // In case of a stack initial value should point to an element previous
    // to a first valid pointer so we can safely increase it in Push().
    ValueType* pCurrent;
    ValueType* pStack;
};

class VM
{
public:
    void exec_pushdouble(Number v);

private:
    void* aVMReserved[8];
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420eb8b0
void VM::exec_pushdouble(Number v)
{
    OpStack.Acquire1();
    OpStack.Top0().SetNumberUnsafe(v);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420eb8b0

// @f4 0x1420eb8f0
namespace f4m_1420eb8f0 {
union ValueData { bool b; struct { void* a; void* c; } p; };
struct Value {
    unsigned int flags; unsigned int hi; void* bonus; ValueData data;
};
struct ValueStack {
    char pad[0x40]; Value* top;
    void FUN_1420eb8f0();
};
void ValueStack::FUN_1420eb8f0() {
    ++top;
    ValueData d;
    d.b = false;
    *(unsigned __int64*)top = 0;
    Value* v = top;
    v->flags = (v->flags & 0xffffffe1) | 1;
    v->data = d;
}
}   // namespace f4m_1420eb8f0

// @f4 0x1420eb930
namespace f4m_1420eb930 {
struct IndexMap
{
    uint8_t mapData[0x38];
    const int32_t* indices;
};

struct IndexCollection
{
    uint8_t collectionData[0x98];
    IndexMap* map;
};

struct CommandTable
{
    uint8_t tableData[0x28];
    IndexCollection* collection;
};

struct CommandStream
{
    uint8_t streamData[0x20];
    CommandTable* table;
};

union CommandPayload
{
    int32_t index;
    uint64_t words[2];
};

struct Command
{
    uint32_t kind;
    void* context;
    CommandPayload payload;

    explicit Command(int32_t index) : kind(2), context(0)
    {
        payload.index = index;
    }

    Command(const Command& other) : kind(other.kind), context(other.context), payload(other.payload) {}
};

struct CommandAllocator;
struct CommandArray
{
    Command* commands;
    size_t count;
    size_t capacity;
};

void FUN_1420c2d80(CommandStream* stream, uint32_t opcode, int64_t operand);
void FUN_1420cbf50(CommandArray* commands, CommandAllocator* allocator, size_t count);

struct CommandWriter
{
    CommandStream* stream;
    uint8_t writerData[0x30];
    CommandArray pending;
    CommandAllocator* allocator;

    void FUN_1420eb930(int32_t index);
};

void CommandWriter::FUN_1420eb930(int32_t index)
{
    int32_t mappedIndex = stream->table->collection->map->indices[index];
    FUN_1420c2d80(stream, 0x2d, mappedIndex);

    Command command(mappedIndex);
    FUN_1420cbf50(&pending, allocator, pending.count + 1);
    new (pending.commands + pending.count - 1) Command(command);
}
}   // namespace f4m_1420eb930

// @f4 0x1420eb9c0
namespace f4m_1420eb9c0 {
// Scaleform::GFx::AS3::VM::exec_pushint - 0x1420eb9c0, 61 bytes.


typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef signed long      SInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNull = 1, kInt = 2, kUInt = 3, kNumber = 4 };
    enum { kindMask = 0x1F };

    void SetSInt32Unsafe(SInt32 v)
    {
        SetKind(kInt);
        value = v;
    }

private:
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(void* v) : pWeakProxy(v) {}
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        void* VStr;
        void* VObj;
    };

    union V2U
    {
        void* VObj;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
    public:
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(double v) { VNumber = v; }
        VStruct VS;
        double VNumber;
    };

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class ValueStack
{
public:
    typedef Value ValueType;

    ValueType& Top0() { return *pCurrent; }

    void Acquire1()
    {
        ++pCurrent;
        *(UPInt*)pCurrent = 0;
    }

protected:
    // Pointer to the current element.
    ValueType* pCurrent;
    ValueType* pStack;
};

class VM
{
public:
    void exec_pushint(SInt32 v);

private:
    void* aVMReserved[8];
    ValueStack OpStack;
};

// Take the next operand-stack slot and fill it in place with the byte-code's
// 32-bit integer operand: kind kInt, value written straight over the cleared
// slot without touching the reference counts.
// src: PC_PDB_2019 0x1420eb9c0
void VM::exec_pushint(SInt32 v)
{
    OpStack.Acquire1();
    OpStack.Top0().SetSInt32Unsafe(v);
}

}}} // namespace Scaleform { GFx { AS3
}   // namespace f4m_1420eb9c0

// @f4 0x1420ebaf0
namespace f4m_1420ebaf0 {
// Returns the current global time value.  src: traced callee
extern "C" double FUN_1421ae900();

// The arena owner.  src: reasoned name
struct ArenaOwner {
    uint8_t m_pad000[0x40];
    uint8_t* m_pNext;   // +0x40
};

// The allocated record.  src: reasoned name
struct AllocatedRecord {
    uint32_t m_uFlags;    // +0x00
    uint8_t m_pad004[0x0c];
    double m_dField10;    // +0x10
    double m_dField18;    // +0x18
};

// The uninitialised local pair; only the second word is used.  src: reasoned name
struct LocalPair {
    double m_dField00;
    double m_dField08;
    LocalPair() {}
};

// Allocates and initialises a record from the arena.  src: reasoned name
void FUN_1420ebaf0(ArenaOwner* self)
{
    self->m_pNext += 0x20;
    *(uint64_t*)self->m_pNext = 0;
    AllocatedRecord* pRecord = (AllocatedRecord*)self->m_pNext;

    LocalPair local;
    double dNow = FUN_1421ae900();

    pRecord->m_uFlags = (pRecord->m_uFlags & 0xffffffe4) | 4;
    pRecord->m_dField10 = dNow;
    pRecord->m_dField18 = local.m_dField08;
}
}   // namespace f4m_1420ebaf0

// @f4 0x1420ebb30
namespace f4m_1420ebb30 {
// src: PC_PDB_2019 0x1420ebb30
struct Slot
{
    volatile uint32_t Flags;
    uint8_t pad04[4];
    uint64_t Bonus;
    uint64_t value0;
    volatile uint64_t value1;
};
struct VM
{
    uint8_t pad[0x40];
    uint8_t* volatile sp;
};
struct Uninitialized
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized() {}
};

void FUN_1420ebb30(VM* self)
{
    Uninitialized u;
    self->sp += 0x20;
    uint8_t* p = self->sp;
    *(uint64_t*)p = 0;
    uint8_t* q = self->sp;
    Slot* s = (Slot*)q;
    uint32_t f = s->Flags;
    s->value0 = 0;
    s->Flags = (f & 0xffffffec) | 0xc;
    s->value1 = u.x;
}
}   // namespace f4m_1420ebb30

// @f4 0x1420ebb70
namespace f4m_1420ebb70 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_pushscope = 0x30 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_pushscope();

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ebb70
void TR::State::exec_pushscope()
{
    pTracer->PushNewOpCode(Abc::Code::op_pushscope);
    ScopeStack.PushBack(OpStack.Back());
    OpStack.PopBack();
}
}   // namespace f4m_1420ebb70

// @f4 0x1420ebe60
namespace f4m_1420ebe60 {
struct Value_1420ebe60
{
    int32_t first;
    int64_t second;
};

struct Entry_1420ebe60
{
    Entry_1420ebe60() {}
    Entry_1420ebe60(const Entry_1420ebe60& o) : type(o.type), pointer(o.pointer), value(o.value) {}

    int32_t type;           // 0x00
    void* pointer;          // 0x08
    Value_1420ebe60 value;  // 0x10
};

struct Array_1420ebe60;
void FUN_1420cbf50(Array_1420ebe60* array, void* allocator, uint64_t newSize);

struct Array_1420ebe60
{
    Entry_1420ebe60* data;  // 0x00
    uint64_t size;          // 0x08
    char pad10[0x18 - 0x10];
    void* allocator;        // 0x18

    void push_back(const Entry_1420ebe60& entry)
    {
        FUN_1420cbf50(this, allocator, size + 1);
        Entry_1420ebe60* e = &data[size - 1];
        new (e) Entry_1420ebe60(entry);
    }
};

class Owner_1420ebe60
{
public:
    void FUN_1420ebe60(int index);

    void* context;          // 0x00
    char pad08[0x38 - 0x8];
    Array_1420ebe60 entries;    // 0x38
};

void FUN_1420c2d80(void* context, int type, int64_t index);

void Owner_1420ebe60::FUN_1420ebe60(int index)
{
    FUN_1420c2d80(context, 0x25, index);
    Entry_1420ebe60 entry;
    entry.type = 2;
    entry.pointer = 0;
    entry.value.first = index;
    entries.push_back(entry);
}
}   // namespace f4m_1420ebe60

// @f4 0x1420ebee0
namespace f4m_1420ebee0 {
// Scaleform::GFx::AS3::VM::exec_pushshort - 0x1420ebee0, 61 bytes.


typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef signed long      SInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNull = 1, kInt = 2, kUInt = 3, kNumber = 4 };
    enum { kindMask = 0x1F };

    void SetSInt32Unsafe(SInt32 v)
    {
        SetKind(kInt);
        value = v;
    }

private:
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(void* v) : pWeakProxy(v) {}
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        void* VStr;
        void* VObj;
    };

    union V2U
    {
        void* VObj;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
    public:
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(double v) { VNumber = v; }
        VStruct VS;
        double VNumber;
    };

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class ValueStack
{
public:
    typedef Value ValueType;

    ValueType& Top0() { return *pCurrent; }

    void Acquire1()
    {
        ++pCurrent;
        *(UPInt*)pCurrent = 0;
    }

protected:
    // Pointer to the current element.
    ValueType* pCurrent;
    ValueType* pStack;
};

class VM
{
public:
    void exec_pushshort(SInt32 v);

private:
    void* aVMReserved[8];
    ValueStack OpStack;
};

// Take the next operand-stack slot and fill it in place with the byte-code's
// short integer operand: kind kInt, value written straight over the cleared
// slot without touching the reference counts.
// src: PC_PDB_2019 0x1420ebee0
void VM::exec_pushshort(SInt32 v)
{
    OpStack.Acquire1();
    OpStack.Top0().SetSInt32Unsafe(v);
}

}}} // namespace Scaleform { GFx { AS3
}   // namespace f4m_1420ebee0
