// src/f4staging/f4blk_1420e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420e51c0
namespace f4m_1420e51c0 {
namespace Scaleform
{
// src: reasoned names for the heap interface
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release() throw();
    virtual void* Alloc(size_t);
    virtual void* Alloc(size_t, size_t);
    virtual void* AllocAutoHeap(const void*, size_t);
    virtual void* AllocAutoHeap(const void*, size_t, size_t);
    virtual void* Realloc(void*, size_t);
    virtual void* AllocSysDirect(size_t);
    __declspec(nothrow) virtual void Free(void*) throw();
};

namespace GFx
{
// src: PC_PDB_2019 0x1421aca00; reasoned field names
struct ASStringNode
{
    const char* Data;
    void* Manager;
    ASStringNode* Lowercase;
    unsigned RefCount;

    __declspec(nothrow) void ReleaseNode() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: reasoned name for ownership of a string node
class ASString
{
    ASStringNode* Node;

public:
    ~ASString() throw()
    {
        Node->Release();
    }
};
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM;
class VMFile;
class Value;
class Multiname;
struct TypeInfo;

extern const TypeInfo DAT_142ebdf70;
extern const TypeInfo DAT_142ebdb48;

namespace Abc
{
class Multiname;
}

// src: reasoned name for the weak reference stored in a value
struct WeakRef
{
    unsigned RefCount;
};

__declspec(nothrow) void FUN_1420c6890(Value*) throw();

// src: PC_PDB_2019 0x1420b4580 and 0x1420b4f60; reasoned fields and kind names
class Value
{
public:
    enum KindType
    {
        Undefined = 0,
        Number = 4,
        LastNonRefCounted = 9,
        String = 10,
        FirstNullableObject = 12,
        LastNullableObject = 15,
        KindMask = 0x1f,
    };

    union Extra
    {
        size_t Bits;
        WeakRef* Weak;
    };

    class Owner
    {
        Value& Operand;
        const Extra Bonus;
        const unsigned Flags;

    public:
        Owner(Value& operand, Value& source) throw()
            : Operand(operand), Bonus(source.Bonus), Flags(source.Flags)
        {
            Operand.Payload.First = source.Payload.First;
            const size_t second = source.Payload.Second;
            source.Flags = Undefined;
            Operand.Payload.Second = second;
            Operand.Flags = Flags;
            Operand.Bonus = Bonus;
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & KindMask); }

        bool IsPrimitive() const
        {
            KindType kind = GetKind();
            return kind <= Number || kind == String;
        }

        ~Owner() throw()
        {
            if (GetKind() > LastNonRefCounted)
            {
                if (static_cast<unsigned char>(Flags >> 9) & 1)
                {
                    if (--Bonus.Weak->RefCount == 0)
                        DAT_146577eb0->Free(Bonus.Weak);
                }
                else
                    FUN_1420c6890(&Operand);
            }
        }
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & KindMask); }

    bool IsNull() const
    {
        KindType kind = GetKind();
        return ((kind >= FirstNullableObject && kind <= LastNullableObject) || kind == String) &&
               Payload.First == 0;
    }

    bool IsNullOrUndefined() const { return GetKind() == Undefined || IsNull(); }

    bool IsPrimitive() const
    {
        KindType kind = GetKind();
        return kind <= Number || kind == String;
    }

    bool IsRefCounted() const { return GetKind() > LastNonRefCounted; }

private:
    unsigned Flags;
    Extra Bonus;
    struct
    {
        size_t First;
        size_t Second;
    } Payload;
};

// src: PC_PDB_2019 0x1420614a0 and 0x14206ccf0; reasoned field names
class Multiname
{
public:
    __declspec(nothrow) Multiname(VMFile& file, const Abc::Multiname& mn) throw();
    __declspec(nothrow) ~Multiname() throw();

private:
    unsigned Flags;
    void* Namespace;
    Value Name;
};

// src: reasoned fields for the operand stack, register file and scope stack
class ValueStack
{
public:
    Value* Current;
    Value* Reserve;
    void* CurrentPage;
    void* FreePages;
};
class ValueRegisterFile
{
    Value* Registers;
    Value* Reserve;
    void* CurrentPage;
    void* FreePages;
    size_t Size;
};
struct ScopeStack
{
    Value* Data;
    size_t Size;
    size_t Capacity;
    MemoryHeap* Heap;
};

// src: PC_PDB_2019 0x1420e51c0
class VM
{
    virtual ~VM();
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    class StringManager& StringManagerRef;
    void* GC;
    class FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    class XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStack Scopes;
    bool HandleException;

    // src: reasoned names for the ActionScript runtime errors
    enum ErrorID
    {
        NullPointerError = 1009,
        UndefinedPointerError = 1010,
        ReadSealedError = 1069
    };

    class Error
    {
    public:
        __declspec(nothrow) Error(ErrorID id, VM& vm) throw();

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowErrorInternal(const Error& error, const TypeInfo& type) throw();

public:
    void exec_getproperty(VMFile& file, const Abc::Multiname& mn);

    ValueStack& GetOpStack() { return OpStack; }

    void ThrowTypeError(ErrorID id) throw() { ThrowErrorInternal(Error(id, *this), DAT_142ebdf70); }
    void ThrowReferenceError(const Error& error) throw() { ThrowErrorInternal(error, DAT_142ebdb48); }

    friend class StackReader;
};

// src: PC_PDB_2019 0x14206bfe0; reasoned fields for the collector links
class GASRefCountBase
{
protected:
    virtual ~GASRefCountBase();
    void* Collector;
    GASRefCountBase* Prev;
    GASRefCountBase* Next;
    unsigned RefCount;
};

// src: PC_PDB_2019 0x1420e51c0
class VMFile : public GASRefCountBase
{
    VM& VMRef;

public:
    VM& GetVM() const { return VMRef; }
};

// src: PC_PDB_2019 0x1420c38d0 and 0x1420835b0
class StackReader
{
protected:
    explicit StackReader(VM& vm) throw() : Vm(vm), OpStack(vm.GetOpStack()) {}
    __declspec(nothrow) void Read(Multiname& name) throw();

    Value& Top() const { return *OpStack.Current; }

public:
    void CheckObject(const Value& object) const throw()
    {
        if (object.IsNullOrUndefined())
            Vm.ThrowTypeError(object.IsNull() ? VM::NullPointerError : VM::UndefinedPointerError);
    }

private:
    VM& Vm;
    ValueStack& OpStack;
};

// src: reasoned name for the receiver and resolved multiname of a property operation
class ReadValueMN : public StackReader
{
public:
    Multiname Name;
    Value* Object;

    ReadValueMN(VMFile& file, const Abc::Multiname& mn) throw() : StackReader(file.GetVM()), Name(file, mn)
    {
        Read(Name);
        Object = &Top();
        CheckObject(*Object);
    }
};

// src: PC_PDB_2019 0x1420aa950; reasoned result field
class CheckResult
{
public:
    operator bool() const throw() { return Success; }

private:
    bool Success;
};

__declspec(nothrow) CheckResult GetPropertyUnsafe(VM& vm, const Value& object, const Multiname& name, Value& result) throw();

// src: PC_PDB_2019 0x1420e51c0
void VM::exec_getproperty(VMFile& file, const Abc::Multiname& mn)
{
    ReadValueMN args(file, mn);
    if (HandleException)
        return;

    Value _this;
    Value::Owner owner(_this, *args.Object);
    if (!GetPropertyUnsafe(*this, _this, args.Name, *args.Object))
    {
        if (HandleException)
            return;

        if (owner.IsPrimitive())
            return ThrowReferenceError(Error(ReadSealedError, *this));
    }
}
}
}
}
}   // namespace f4m_1420e51c0

// @f4 0x1420e53a0
namespace f4m_1420e53a0 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    const void* pHeap;

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;

    void PushBack(const T& val) {
        Data.PushBack(val);
    }

    T& Back() {
        return Data.Data[Data.Size - 1];
    }

    const T& operator[](size_t i) const {
        return Data.Data[i];
    }
};

namespace GFx {
namespace AS3 {

namespace Abc {
namespace Code {
enum OpCode {
    op_getscopeobject = 0x65
};
} // namespace Code
} // namespace Abc

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

namespace TR {
class State;
} // namespace TR

class Tracer {
    friend class TR::State;
    void PushNewOpCode(Abc::Code::OpCode opcode, size_t arg);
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

    void exec_getscopeobject(unsigned long scope_index);
};

// src: PC_PDB_2019 0x1420e53a0
void State::exec_getscopeobject(unsigned long scope_index) {
    pTracer->PushNewOpCode(Abc::Code::op_getscopeobject, scope_index);
    OpStack.PushBack(ScopeStack[scope_index]);
    OpStack.Back().Flags &= ~0x100u;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e53a0
