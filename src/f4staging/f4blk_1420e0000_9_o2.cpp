// src/f4staging/f4blk_1420e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420e91a0
namespace f4m_1420e91a0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};
template <class T, class A, class P>
struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    unsigned __int64 Alloc;
public:
    void ResizeNoConstruct(const void* src, unsigned __int64 n);
};

namespace GFx {
namespace AS3 {

class Value
{
public:
    unsigned int Type;
    unsigned int Flags;
    unsigned __int64 A;
    unsigned __int64 B;
    unsigned __int64 C;
};

namespace Abc { namespace Code {
enum OpCode { OP_NewCatch = 90 };
} }

struct Level4;
struct Level3;
struct Level2;
struct Level1;

struct Level4 { unsigned char pad[0xc8]; unsigned __int64 field; };
struct Level3 { unsigned char pad[0x1d8]; Level4* next; };
struct Level2 { unsigned char pad[0x28]; Level3* next; };
struct Level1 { unsigned char pad[0x28]; Level2* next; };

namespace TR { class State; }

class Tracer
{
    friend class TR::State;
    unsigned char pad[0x20];
    Level1* level1;
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg);
};

template <class T, int N, class P>
struct ArrayDH
{
    ArrayDataBase<T, AllocatorDH<T, N>, P> Data;
};

namespace TR {

class State
{
public:
    void exec_newcatch(unsigned long v);
private:
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    unsigned __int64 RegistersAlive[2];
};

// src: PC_PDB_2019 0x1420e91a0
void State::exec_newcatch(unsigned long v)
{
    void* sourceValue;
    ArrayDH<Value, 2, ArrayDefaultPolicy>* self = (ArrayDH<Value, 2, ArrayDefaultPolicy>*)this;
    ((State*)self)->pTracer->PushNewOpCode(Abc::Code::OP_NewCatch, v);

    sourceValue = (void*)pTracer->level1->next->next->next->field;
    ArrayDataBase<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy>* data =
        &((State*)self)->OpStack.Data;
    unsigned __int64 count = data->Size + 1;
    unsigned __int64 alloc = data->Alloc;
    data->ResizeNoConstruct((const void*)alloc, count);

    Value* last = data->Data + data->Size - 1;
    if (last)
    {
        unsigned __int64 extra[4];
        last->B = (unsigned __int64)sourceValue;
        last->Type = 8;
        last->C = extra[3];
        last->A = 0;
    }
    (void)self;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e91a0

// @f4 0x1420e9950
namespace f4m_1420e9950 {
// A script value: kind 8 holds an object.  src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    explicit ScriptValue(void* object) : flags(8), bonus(0), object(object) {}
    ScriptValue(const ScriptValue& other) {
        object = other.object;
        flags = other.flags;
        extra = other.extra;
        bonus = other.bonus;
    }

    uint32_t flags;
    void* bonus;
    void* object;
    void* extra;
};

struct ValueArray;
void FUN_1420cbf50(ValueArray* array, void* heap, size_t size);

struct ValueArray {
    void PushBack(const ScriptValue& value) {
        FUN_1420cbf50(this, heap, size + 1);
        ScriptValue* slot = data + size - 1;
        if (slot) {
            new (slot) ScriptValue(value);
        }
    }

    ScriptValue* data;
    size_t size;
    size_t capacity;
    void* heap;
};

struct GlobalsHolder {
    uint8_t unk00[0xc8];
    void* globals;
};

struct DomainHolder {
    uint8_t unk00[0x1e8];
    GlobalsHolder* holder;
};

struct DomainLink {
    uint8_t unk00[0x28];
    DomainHolder* domain;
};

struct ScriptFile {
    uint8_t unk00[0x28];
    DomainLink* link;
};

struct VirtualMachine {
    uint8_t unk00[0x20];
    ScriptFile* file;
};

void FUN_1420c2d80(VirtualMachine* vm, uint32_t kind, uint32_t value);

struct CallFrame {
    VirtualMachine* vm;
    uint8_t unk08[0x30];
    ValueArray values;
};

// Records value with the machine, then pushes the domain's globals object.
void FUN_1420e9950(CallFrame* frame, uint32_t value) {
    FUN_1420c2d80(frame->vm, 0x40, value);
    frame->values.PushBack(ScriptValue(frame->vm->file->link->domain->holder->globals));
}
}   // namespace f4m_1420e9950

// @f4 0x1420e99e0
namespace f4m_1420e99e0 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* p) throw();
};

extern MemoryHeap* DAT_146577eb0;
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
struct ArrayDefaultPolicy { UPInt Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};
template<class T, int Stat, class Policy> class ArrayDH : public ArrayLH<T, Stat, Policy> {
    MemoryHeap* pHeap;
};
template<class T, int Stat> class AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat> class ArrayPagedCC {
public:
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    bool IsEmpty() const { return Size == 0; }
    const T& At(UPInt index) const
    {
        return Pages[index >> Shift][index & ((1 << Shift) - 1)];
    }
    const T& Back() const { return Pages[(Size - 1) >> Shift][(Size - 1) & ((1 << Shift) - 1)]; }
};
template<class T> class Pickable {
public:
    T* pV;
};

namespace GFx {

struct ASStringNode {
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

namespace AS3 {
template<int Stat> class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void AddRef_Unsafe()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
private:
    uintptr_t collectorAndFlags;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    unsigned RefCount;
};

namespace Instances {
class FunctionBase {};
class Function : public FunctionBase {};
namespace fl { class GlobalObjectScript; class GlobalObject; class Namespace; }
}

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }

    int RefCount;
};

class Value {
public:
    Value() : Flags(0) { Bonus = 0; }
    Value(const Value& source) throw()
        : Flags(source.Flags), Bonus(source.Bonus), value(source.value)
    {
        source.AddRef();
    }
    ~Value() throw()
    {
        if (static_cast<int>(Flags & 31) > 9) {
            if ((UByte)(Flags >> 9) & 1)
                Bonus->Release();
            else
                ReleaseInternal();
        }
    }
    Instances::fl::GlobalObjectScript* GlobalObjectPointer() const
    {
        return reinterpret_cast<Instances::fl::GlobalObjectScript*>(value.object);
    }
    enum KindType { kObject = 12, kClass, kFunction, kThunkFunction };
    KindType GetKind() const { return static_cast<KindType>(Flags & 31); }
    bool HoldsObject() const
    {
        switch (GetKind())
        {
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            return true;
        default:
            return false;
        }
    }
    void PickUnsafe(Instances::FunctionBase* function) throw();
private:
    void AddRef() const
    {
        if (static_cast<int>(Flags & 31) > 9) {
            if ((UByte)(Flags >> 9) & 1)
                ++Bonus->RefCount;
            else
                AddRefInternal();
        }
    }
    void AddRefInternal() const
    {
        switch (static_cast<int>(Flags & 31)) {
        case 10:
            ++value.stringNode->RefCount;
            break;
        case 11: case 12: case 13: case 14: case 15:
            if (value.object)
                value.object->AddRef_Unsafe();
            break;
        case 16: case 17:
            if (value.extra)
                value.extra->AddRef_Unsafe();
            break;
        }
    }
    void ReleaseWeakRef() throw();
    void ReleaseInternal() throw();
    unsigned long Flags;
    WeakProxy* Bonus;
    struct VU {
        union { ASStringNode* stringNode; RefCountBaseGC<328>* object; };
        RefCountBaseGC<328>* extra;
    } value;
};

class VMAbcFile;
template<class T> class SPtr { T* pObject; };
class ValueRegisterFile {
public:
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* Reserved;
};
typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeArray;

class CallFrame {
public:
    bool DiscardResult;
    bool ACopy;
    unsigned __int64 ScopeStackBaseInd;
    const unsigned __int64* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    int MBIIndex;
    const ScopeArray* pSavedScope;
    const class Traits* OriginationTraits;
    ScopeArray* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;

    Instances::fl::GlobalObjectScript* GetGlobalObject() const
    {
        if (pSavedScope->Size)
            return pSavedScope->Data[0].GlobalObjectPointer();
        const Value& receiver = pRegisterFile->Registers[0];
        return receiver.HoldsObject() ? receiver.GlobalObjectPointer() : 0;
    }
};

namespace Classes {
class Function;
}

namespace ClassTraits {
class Function
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void InitOfClass() throw();

    Classes::Function& GetInstanceClass() throw()
    {
        if (!pClass)
            InitOfClass();
        return *pClass;
    }

    UByte Pad08[0x80];
    Classes::Function* pClass;
};
}

struct TraitsProvider
{
    UByte Pad00[0xc8];
    ClassTraits::Function* pFunctionTraits;
};

namespace Classes {
class Function {
public:
    Pickable<Instances::Function> MakeInstance(VMAbcFile&, unsigned long,
        const ScopeArray&, Instances::fl::GlobalObjectScript&) const throw();
};
}

class VM {
public:
    void exec_newfunction(const CallFrame& cf, unsigned long method_ind) throw();
private:
    Instances::fl::GlobalObjectScript* GetGlobalObject() const
    {
        Instances::fl::GlobalObjectScript* global;
        if (!CallStack.IsEmpty())
            global = CallStack.Back().GetGlobalObject();
        else
            global = 0;
        return global;
    }
public:
    Classes::Function& GetClassFunction() const { return pTraits->pFunctionTraits->GetInstanceClass(); }
private:
    void PushResult(Value& value)
    {
        ++OpStack.pCurrent;
        new (OpStack.pCurrent) Value(value);
    }

    virtual ~VM();
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    class StringManager& StringManagerRef;
    struct GCGuard { class ASRefCountCollector* Collector; } GC;
    class FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<class XMLSupport> XMLSupport_;
    struct ValueStack {
        struct Page;
        Value* pCurrent;
        Value* pBase;
        Page* pCurrentPage;
        Page* pReserved;
    } OpStack;
    ValueRegisterFile RegisterFile;
    ScopeArray ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    UByte Pad110[0xd8];
    TraitsProvider* pTraits;
};

// src: PC_PDB_2019 0x1420e99e0
void VM::exec_newfunction(const CallFrame& cf, unsigned long method_ind) throw()
{
    Instances::fl::GlobalObjectScript* global = GetGlobalObject();
    const ScopeArray& scope = *cf.pSavedScope;
    VMAbcFile& file = *cf.pFile;
    Pickable<Instances::Function> funct =
        GetClassFunction().MakeInstance(file, method_ind, scope, *global);
    Value value;
    value.PickUnsafe(funct.pV);
    PushResult(value);
}

} } }
}   // namespace f4m_1420e99e0
