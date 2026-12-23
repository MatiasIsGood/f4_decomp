// src/f4staging/f4blk_1420d0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420dcdf0
namespace f4m_1420dcdf0 {
extern "C" {
void FUN_1420c2d80(void* tracer, unsigned int opcode, unsigned int argCount);
void FUN_142062330(void* args, void* vm, void* state, unsigned int argCount);
void FUN_1420be580(void* opStack, void* out);
void* FUN_1420a38e0(void* vm);
void* FUN_1422ce0b0(void* vectorClass, const void* pObject);
void FUN_1420cbf50(void* data, void* pHeap, unsigned __int64 newSize);
void FUN_1420c6890(void* value);
void FUN_14206d100(void* args);
}
extern void* DAT_146577eb0;

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char gap0[0x28];
    void* pData;
};

namespace AS3 {

class VM;
class Object;

class WeakProxy {
public:
    int RefCount;
};

class MemoryHeap;
struct MemoryHeapVtbl {
    void* Unknown[12];
    void(__fastcall* Free)(MemoryHeap* pthis, void* p);
};
class MemoryHeap {
public:
    MemoryHeapVtbl* pVtbl;
};

namespace ClassTraits {
class Traits;
}

class ArrayDefaultPolicy {
public:
    unsigned __int64 Capacity;
};

union ValueExtra {
    WeakProxy* pWeakProxy;
};

union ValueV1 {
    bool VBool;
    int VInt;
    unsigned int VUInt;
    Scaleform::GFx::ASStringNode* VStr;
    Object* VObj;
    ClassTraits::Traits* CTr;
};

union ValueV2 {
    Object* VObj;
    const ClassTraits::Traits* pTraits;
};

struct ValueVStruct {
    ValueV1 _1;
    ValueV2 _2;
};

union ValueVU {
    long double VNumber;
    ValueVStruct VS;
};

struct Value {
    int Flags;              // type in the low 5 bits, ref-counted bit 9  (src: PDB 1.10.155)
    ValueExtra Bonus;
    ValueVU value;

    Value() {}
    Value(const ClassTraits::Traits* ptraits) {
        Flags = 9;          // V_Object
        Bonus.pWeakProxy = nullptr;
        value.VS._1.CTr = (ClassTraits::Traits*)ptraits;
    }
    // Field-by-field copy, the way the value is pushed onto an array.
    void CopyFrom(const Value& v) {
        value.VS._1.CTr = v.value.VS._1.CTr;
        Flags = v.Flags;
        value.VS._2.pTraits = v.value.VS._2.pTraits;
        Bonus.pWeakProxy = v.Bonus.pWeakProxy;
    }
};

template <class T>
struct ArrayDataDH {
    T* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
    void* pHeap;
};

template <class T>
struct ArrayDH {
    ArrayDataDH<T> Data;
    void PushBack(const T& v) {
        FUN_1420cbf50(&Data, Data.pHeap, Data.Size + 1);
        T* p = &Data.Data[Data.Size - 1];
        if (p != nullptr)
            p->CopyFrom(v);
    }
};

struct AbcFile {
    unsigned char gap0[0x28];
    VM* VMRef;
};

struct CallFrame {
    unsigned char gap0[0x28];
    AbcFile* pFile;
};

namespace TR {

class State;

class Tracer {
public:
    unsigned char gap0[0x20];
    CallFrame* CF;
};

struct StackReader {
    VM* VMRef;
    State* StateRef;
    int Num;
};

struct ReadArgs : StackReader {
    unsigned int ArgNum;
    ArrayDH<Value> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsObject : ReadArgs {
    Value ArgObject;
};

class State {
public:
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value> Registers;
    ArrayDH<Value> OpStack;
    ArrayDH<Value> ScopeStack;
    unsigned char RegistersAlive[0x10];

    void exec_applytype(unsigned long arg_count);
};

} // namespace TR

class VM {
public:
    unsigned char gap0[0x1d8];
    const ClassTraits::Traits* TraitsObject;
    unsigned char gap1[0x1f8 - 0x1e0];
    const ClassTraits::Traits* TraitsNumber;
    const ClassTraits::Traits* TraitsInt;
    const ClassTraits::Traits* TraitsUint;
    const ClassTraits::Traits* TraitsString;
    unsigned char gap2[0x238 - 0x218];
    const ClassTraits::Traits* TraitsVector_int;
    const ClassTraits::Traits* TraitsVector_uint;
    const ClassTraits::Traits* TraitsVector_Number;
    const ClassTraits::Traits* TraitsVector_String;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420dcdf0
void Scaleform::GFx::AS3::TR::State::exec_applytype(unsigned long arg_count)
{
    FUN_1420c2d80(pTracer, 0x53, arg_count);

    VM* vm = pTracer->CF->pFile->VMRef;

    ReadArgsObject args;
    FUN_142062330(&args, vm, this, arg_count);

    FUN_1420be580(&OpStack.Data, &args.ArgObject);
    ++args.Num;

    Value* pFixedArr = args.FixedArr;
    if (args.ArgNum <= args.CallArgs.Data.Size)
        pFixedArr = args.CallArgs.Data.Data;

    const ClassTraits::Traits* pObject = nullptr;
    switch (pFixedArr->Flags & 0x1F) {
    case 0:
        pObject = vm->TraitsObject;
        break;
    case 9:
        pObject = pFixedArr->value.VS._1.CTr;
        break;
    case 12:
        if (pFixedArr->value.VS._1.VStr == nullptr)
            pObject = vm->TraitsObject;
        break;
    case 13:
        pObject = (const ClassTraits::Traits*)pFixedArr->value.VS._1.VStr->pData;
        break;
    }

    const ClassTraits::Traits* pVectorTraits = vm->TraitsObject;
    if (pObject != nullptr) {
        if (pObject == vm->TraitsInt)
            pVectorTraits = vm->TraitsVector_int;
        else if (pObject == vm->TraitsUint)
            pVectorTraits = vm->TraitsVector_uint;
        else if (pObject == vm->TraitsNumber)
            pVectorTraits = vm->TraitsVector_Number;
        else if (pObject == vm->TraitsString)
            pVectorTraits = vm->TraitsVector_String;
        else {
            void* vectorClass = FUN_1420a38e0(vm);
            pVectorTraits = (const ClassTraits::Traits*)FUN_1422ce0b0(vectorClass, pObject);
        }
    }

    OpStack.PushBack(Value(pVectorTraits));

    unsigned int flags = args.ArgObject.Flags;
    if ((int)(flags & 0x1F) > 9) {
        unsigned char refCounted = (unsigned char)(flags >> 9);
        if (refCounted & 1) {
            WeakProxy* pProxy = args.ArgObject.Bonus.pWeakProxy;
            if (--pProxy->RefCount == 0) {
                MemoryHeap* heap = (MemoryHeap*)DAT_146577eb0;
                heap->pVtbl->Free(heap, pProxy);
            }
            args.ArgObject.Bonus.pWeakProxy = nullptr;
            args.ArgObject.Flags = flags & 0xFFFFFDE0;
            args.ArgObject.value.VS._1.VObj = nullptr;
            args.ArgObject.value.VS._2.pTraits = nullptr;
        } else {
            FUN_1420c6890(&args.ArgObject);
        }
    }
    FUN_14206d100(&args);
}
}   // namespace f4m_1420dcdf0
