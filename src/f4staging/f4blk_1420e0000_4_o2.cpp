// src/f4staging/f4blk_1420e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420e4830
namespace f4m_1420e4830 {
// The AS3 object model, cut down to the members this opcode handler walks through.
// src: PDB 1.10.155
struct AS3Traits;
struct AS3VM;
struct AS3File;
struct AS3CallFrame;
struct Tracer;

// The pointer half of an AS3 value that holds a class or instance traits object.
struct AS3TraitsPtr {
    AS3Traits* pObject;
};

// A traits object, reached through the file the tracer is running.  src: PDB 1.10.155
struct AS3Traits {
    char pad00[0xC8];
    AS3TraitsPtr ITraits;
};

// The traits of the object currently executing; 0x1D8 is TraitsObject.pObject.  src: PDB 1.10.155
struct AS3VM {
    char pad00[0x1D8];
    AS3TraitsPtr TraitsObject;
};

// A compiled script file; keeps the VM it belongs to.  src: PDB 1.10.155
struct AS3File {
    char pad00[0x28];
    AS3VM* VMRef;
};

// The call frame being traced.  src: PDB 1.10.155
struct AS3CallFrame {
    char pad00[0x28];
    AS3File* pFile;
};

// The tracer that records the translated opcodes.  src: PDB 1.10.155
struct Tracer {
    char pad00[0x20];
    AS3CallFrame* CF;
};

// The low half of an AS3 value.  src: PDB 1.10.155
union AS3Value1 {
    int VInt;
    AS3VM* VObj;
    AS3Traits* ITr;
};

// The high half of a struct-shaped AS3 value.  src: PDB 1.10.155
union AS3Value2 {
    AS3VM* VObj;
    const AS3Traits* pTraits;
};

// The struct view of an AS3 value.  src: PDB 1.10.155
struct AS3ValueStruct {
    AS3Value1 _1;
    AS3Value2 _2;
};

// A 32-byte tagged AS3 value as kept on the operand stack.  src: PDB 1.10.155
struct AS3Value {
    unsigned int Flags;
    void* pWeakProxy;
    AS3ValueStruct VS;
};

// The dynamic array of AS3 values; 0x18 holds the heap the block came from.  src: PDB 1.10.155
struct AS3ValueArray {
    AS3Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* pHeap;
};

// One translated opcode being traced; only the tracer and the operand stack are read here.
// src: PDB 1.10.155
struct AS3State {
    Tracer* pTracer;
    char pad08[0x30];
    AS3ValueArray OpStack;
};

// Tracer::PushNewOpCode records the opcode and its operand size.  src: PDB 1.10.155
void FUN_1420c2d80(Tracer* pTracer, unsigned opcode, unsigned mn_index);

// Grows the value array without constructing the new tail element.
// src: PDB 1.10.155
void FUN_1420cbf50(AS3ValueArray* pArray, void* pHeap, uint64_t newSize);

// Scaleform::GFx::AS3::TR::State::exec_getlex: traces a getlex instruction and pushes the
// traits object it looks up.  src: PDB 1.10.155
void FUN_1420e4830(AS3State* pState, unsigned mn_index)
{
    FUN_1420c2d80(pState->pTracer, 0x60, mn_index);

    AS3Traits* pObject = pState->pTracer->CF->pFile->VMRef->TraitsObject.pObject->ITraits.pObject;

    AS3ValueArray* pOpStack = &pState->OpStack;
    FUN_1420cbf50(pOpStack, pOpStack->pHeap, pOpStack->Size + 1);

    AS3Value v;
    AS3Value* pScratch = &v;

    AS3Value* pValue = &pOpStack->Data[pOpStack->Size - 1];
    if (pValue != nullptr)
    {
        pValue->VS._1.ITr = pObject;
        pValue->Flags = 8;
        pValue->VS._2 = pScratch->VS._2;
        pValue->pWeakProxy = nullptr;
    }
}
}   // namespace f4m_1420e4830

// @f4 0x1420e4c60
namespace f4m_1420e4c60 {
// 32-byte script value.
struct ScriptValue
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void FUN_142086300(const ScriptValue& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    ScriptValue* data;
    size_t size;
    size_t capacity;
    void* heap;

    void FUN_1420cbf50(void* arrayHeap, size_t newSize);
    void PushBack(const ScriptValue& value)
    {
        FUN_1420cbf50(heap, size + 1);
        data[size - 1].FUN_142086300(value);
    }
};

void FUN_1420c2b00(void* vm, uint32_t code);

struct ScriptFrame
{
    void* vm;
    void* unk08;
    void* unk10;
    ScriptValue* registers;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void FUN_1420e4c60();
};

// Pushes a copy of register 0 onto the value array (opcode 0xd0).
void ScriptFrame::FUN_1420e4c60()
{
    FUN_1420c2b00(vm, 0xd0);
    values.PushBack(registers[0]);
}
}   // namespace f4m_1420e4c60

// @f4 0x1420e4d40
namespace f4m_1420e4d40 {
// 32-byte script value.
struct ScriptValue
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void FUN_142086300(const ScriptValue& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    ScriptValue* data;
    size_t size;
    size_t capacity;
    void* heap;

    void FUN_1420cbf50(void* arrayHeap, size_t newSize);
    void PushBack(const ScriptValue& value)
    {
        FUN_1420cbf50(heap, size + 1);
        data[size - 1].FUN_142086300(value);
    }
};

void FUN_1420c2b00(void* vm, uint32_t code);

struct ScriptFrame
{
    void* vm;
    void* unk08;
    void* unk10;
    ScriptValue* registers;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void FUN_1420e4d40();
};

// Pushes a copy of register 1 onto the value array (opcode 0xd1).
void ScriptFrame::FUN_1420e4d40()
{
    FUN_1420c2b00(vm, 0xd1);
    values.PushBack(registers[1]);
}
}   // namespace f4m_1420e4d40

// @f4 0x1420e4e20
namespace f4m_1420e4e20 {
// 32-byte script value.
struct ScriptValue
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void FUN_142086300(const ScriptValue& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    ScriptValue* data;
    size_t size;
    size_t capacity;
    void* heap;

    void FUN_1420cbf50(void* arrayHeap, size_t newSize);
    void PushBack(const ScriptValue& value)
    {
        FUN_1420cbf50(heap, size + 1);
        data[size - 1].FUN_142086300(value);
    }
};

void FUN_1420c2b00(void* vm, uint32_t code);

struct ScriptFrame
{
    void* vm;
    void* unk08;
    void* unk10;
    ScriptValue* registers;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void FUN_1420e4e20();
};

// Pushes a copy of register 2 onto the value array (opcode 0xd2).
void ScriptFrame::FUN_1420e4e20()
{
    FUN_1420c2b00(vm, 0xd2);
    values.PushBack(registers[2]);
}
}   // namespace f4m_1420e4e20

// @f4 0x1420e4f00
namespace f4m_1420e4f00 {
// 32-byte script value.
struct ScriptValue
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void FUN_142086300(const ScriptValue& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    ScriptValue* data;
    size_t size;
    size_t capacity;
    void* heap;

    void FUN_1420cbf50(void* arrayHeap, size_t newSize);
    void PushBack(const ScriptValue& value)
    {
        FUN_1420cbf50(heap, size + 1);
        data[size - 1].FUN_142086300(value);
    }
};

struct ScriptValueSource
{
    const ScriptValue& GetValue() const { return *reinterpret_cast<const ScriptValue*>(reinterpret_cast<const uint8_t*>(this) + 0x60); }
};

void FUN_1420c2b00(void* vm, uint32_t code);

struct ScriptFrame
{
    void* vm;
    void* unk08;
    void* unk10;
    ScriptValueSource* source;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void FUN_1420e4f00();
};

// Pushes a copy of the source's value onto the value array.
void ScriptFrame::FUN_1420e4f00()
{
    FUN_1420c2b00(vm, 0xd3);
    values.PushBack(source->GetValue());
}
}   // namespace f4m_1420e4f00

// @f4 0x1420e4fe0
namespace f4m_1420e4fe0 {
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
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        char pad[0x20];
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_getlocal = 0x62 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_getlocal(unsigned long reg_ind);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;  // 38
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e4fe0
void TR::State::exec_getlocal(unsigned long reg_ind)
{
    pTracer->PushNewOpCode(Abc::Code::op_getlocal, reg_ind);
    PushOp(GetRegister(reg_ind));
}
}   // namespace f4m_1420e4fe0
