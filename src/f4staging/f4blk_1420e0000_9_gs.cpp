// src/f4staging/f4blk_1420e0000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420e9ba0
namespace f4m_1420e9ba0 {
namespace Scaleform {

class MemoryHeap;

// src: Scaleform SDK (ArrayDefaultPolicy: the capacity)
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

// src: Scaleform SDK (ArrayDataBase: Data, Size, Policy)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();

    T* Data;                // 00
    unsigned __int64 Size;  // 08
    SizePolicy Policy;      // 10
};

// src: Scaleform SDK (ArrayDataDH: ArrayDataBase + pHeap)
template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + this->Size - 1) T(val);
    }

    const void* pHeap;      // 18
};

namespace GFx { namespace AS3 {

class Traits;

namespace Abc { namespace Code {
    enum OpCode { op_newobject = 0x55 };
} }

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, bonus, two value slots)
class Value
{
public:
    enum KindType { kInstanceTraits = 8 };

    explicit Value(Traits& tr) : Flags(kInstanceTraits), pWeakProxy(0) { value.VTraits = &tr; }
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value) {}

    // src: Scaleform SDK (Value::V: the first slot holds the payload, the second its companion)
    struct V
    {
        Traits* VTraits;    // 00
        void* Extra;        // 08
    };

    unsigned Flags;         // 00
    void* pWeakProxy;       // 08
    V value;                // 10
};

// src: Scaleform SDK (ClassTraits::Traits: the instance traits pointer)
class ClassTraits
{
public:
    Traits& GetInstanceTraits() const { return *ITraits; }

    char Pad[0xC8];
    Traits* ITraits;        // C8
};

class VM
{
public:
    Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }

    char Pad[0x1D8];
    ClassTraits* TraitsObject;  // 1D8
};

class VMAbcFile
{
public:
    VM& GetVM() const { return *pVM; }

    char Pad[0x28];
    VM* pVM;                // 28
};

class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }

    char Pad[0x28];
    VMAbcFile* pFile;       // 28
};

namespace TR { class State; }

class Tracer
{
    friend class TR::State;
public:
    VM& GetVM() const { return CF->GetFile().GetVM(); }

private:
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg1) throw();

    char Pad[0x20];
    const CallFrame* CF;    // 20
};

namespace TR {

class ReadArgs
{
public:
    ReadArgs(VM& vm, State& s, unsigned long arg_count) throw();
    ~ReadArgs() throw();

    char Storage[0x140];
};

class State
{
public:
    void exec_newobject(unsigned long arg_count);

    Tracer& GetTracer() const { return *pTracer; }
    VM& GetVM() const { return pTracer->GetVM(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }

    Tracer* pTracer;                                    // 00
    unsigned __int64 BCP;                               // 08
    unsigned __int64 OpcodeCP;                          // 10
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;    // 18
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;      // 38
};

// src: PC_PDB_2019 0x1420e9ba0
void State::exec_newobject(unsigned long arg_count)
{
    GetTracer().PushNewOpCode(Abc::Code::op_newobject, arg_count);
    ReadArgs args(GetVM(), *this, arg_count * 2);
    PushOp(Value(GetVM().GetITraitsObject()));
}

}
}}
}
}   // namespace f4m_1420e9ba0
