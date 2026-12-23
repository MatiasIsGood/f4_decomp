// src/f4staging/f4blk_1420d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>

// @f4 0x1420d6030
namespace f4m_1420d6030 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH {
public:
    void* Data;
    UPInt Size;
    UPInt Capacity;
};

namespace Render {

    struct FillStyleType;
    struct StrokeStyleType;

    template <class ContainerType>
    class PathDataEncoder {
    public:
        PathDataEncoder(ContainerType& data) : pData(&data) {}

        unsigned WriteUInt30(unsigned v);

        ContainerType* pData;
    };

    class ShapeDataInterface {
    public:
        virtual ~ShapeDataInterface();

        int RefCount;
    };

    template <class ContainerType>
    class ShapeDataFloatTempl : public ShapeDataInterface {
    public:
        enum DataStatus {
            Status_Start,
            Status_Layer,
            Status_Path
        };

        void StartLayer();
        void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);

        DataStatus Status;
        ArrayLH<FillStyleType*> Fills;
        ArrayLH<StrokeStyleType*> Strokes;
        ContainerType* Data;
        unsigned StartingPos;
        float StartX;
        float StartY;
        float LastX;
        float LastY;
    };

    // src: PC_PDB_2019 0x1420d6030
    template <>
    void ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> >::StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle)
    {
        Array<unsigned char, 2, ArrayDefaultPolicy>& data = *Data;
        PathDataEncoder<Array<unsigned char, 2, ArrayDefaultPolicy> > encoder(data);
        if (Status == Status_Start)
            StartLayer();
        data.PushBack(1);
        encoder.WriteUInt30(leftStyle);
        encoder.WriteUInt30(rightStyle);
        encoder.WriteUInt30(strokeStyle);
        Status = Status_Path;
    }

}  // namespace Render

}  // namespace Scaleform
}   // namespace f4m_1420d6030

// @f4 0x1420d6100
namespace f4m_1420d6100 {
// Scaleform::GFx::AS3::Tracer::StoreOffset(UPInt bcp, const TR::State& st, SInt32 offset, int base)
// src: PC_PDB_2019 0x1420d6100 (Scaleform/GFx/AS3/AS3_All.cpp)
// Writes a jump offset into the new code: a backward jump is resolved at once from the position map; a forward
// jump starts a block at the target and leaves a placeholder that is recalculated later.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef int SInt32;

    class MemoryHeap;

    // src: Scaleform SDK (allocator and size-policy tags)
    template <class T, int SID>
    struct AllocatorDH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
    };

    // src: Scaleform SDK (ArrayDataBase, used here with a dynamic heap: Data, Size, Policy capacity, pHeap)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Capacity >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Capacity)
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(pHeap, Size + 1);
            Data[Size - 1] = val;
        }

        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;              // 00
        UPInt Size;           // 08
        UPInt Capacity;       // 10
        MemoryHeap* pHeap;    // 18
    };

namespace GFx { namespace AS3
{
    // src: Scaleform SDK (MethodInfo, reduced: the generated opcode array)
    class MethodInfo
    {
    public:
        UPInt GetCodeSize() const { return OpCodeSize; }

        void* OpCodeOwner;     // 00
        UPInt* OpCodeData;     // 08
        UPInt OpCodeSize;      // 10
    };

namespace TR
{
    class State;

    class Block
    {
    public:
        enum EType
        {
            tNormal = 0
        };
    };
}

    // src: PC_PDB_2019 (Tracer)
    class Tracer
    {
    public:
        // src: PC_PDB_2019 (Tracer::Recalculate)
        struct Recalculate
        {
            Recalculate(UPInt pos, SInt32 base) : Pos(pos), Base(base) {}

            UPInt Pos;
            SInt32 Base;
        };

        void StoreOffset(UPInt bcp, const TR::State& st, SInt32 offset, int base);

        UPInt GetNewCodePos() const { return MI.GetCodeSize(); }

    private:
        TR::Block* AddBlock(const TR::State& st, UPInt bcp, TR::Block::EType type, bool checkIfExists);
        void PushNewOpCodeArg0(UPInt arg);

    public:

        void* vtable;                              // 00
        void* pFlashUI;                            // 08
        bool Done;                                 // 10
        MemoryHeap* Heap;                          // 18
        const void* CF;                            // 20
        MethodInfo& MI;                            // 28
        UPInt CurrOffset;                          // 30
        const char* BCodeStr;                      // 38
        UPInt BCodeSize;                           // 40
        const unsigned char* pCode;                // 48
        const UPInt CodeEnd;                       // 50
        UPInt PrintOffset;                         // 58
        TR::Block* CurrBlock;                      // 60
        ArrayDataBase<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> OrigOpcodePos;          // 68
        ArrayDataBase<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> NewOpcodePos;           // 88
        ArrayDataBase<Recalculate, AllocatorDH_POD<Recalculate, 328>, ArrayDefaultPolicy> PosToRecalculate; // a8
        ArrayDataBase<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> Orig2newPosMap;         // c8
    };

    void Tracer::StoreOffset(UPInt bcp, const TR::State& st, SInt32 offset, int base)
    {
        const UPInt new_bcp = bcp + offset;

        if (offset < 0)
        {
            // A backward jump: the target is known already.
            return PushNewOpCodeArg0(Orig2newPosMap[new_bcp] - GetNewCodePos() + base);
        }

        AddBlock(st, new_bcp, TR::Block::tNormal, true);
        PushNewOpCodeArg0(new_bcp);
        PosToRecalculate.PushBack(Recalculate(GetNewCodePos() - 1, base));
    }
}}
}
}   // namespace f4m_1420d6100

// @f4 0x1420d61f0
namespace f4m_1420d61f0 {
namespace Scaleform {

typedef uint64_t UPInt;

template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    const void* pHeap;

    void Reserve(UPInt newCapacity)
    {
        if (newCapacity > this->Policy.GetCapacity()) {
            ArrayDataBase<T, Allocator, SizePolicy>::Reserve(pHeap, newCapacity);
        }
    }
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void Reserve(UPInt newCapacity) { Data.Reserve(newCapacity); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    ArrayData Data;
};

template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

struct WeakProxy {
    int RefCount;
};

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
};

struct RefCountBaseGC {
    void* vtable;
    void* pRCCNext;
    void* pRCCPrev;
    void* pNextToKill;
    unsigned RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};

class Value {
public:
    struct VU {
        void* V1;
        void* V2;
    };

    Value(const Value& other)
        : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.IsRefCounted()) {
            other.AddRefInternal();
        }
    }

    int GetKind() const { return (int)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > 9; }

    void AddRefInternal() const
    {
        if (IsWeakRef()) {
            ++pWeakProxy->RefCount;
            return;
        }
        switch (GetKind()) {
        case 10:
            ++((ASStringNode*)value.V1)->RefCount;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (value.V1) {
                ((RefCountBaseGC*)value.V1)->AddRef();
            }
            break;
        case 16:
        case 17:
            if (value.V2) {
                ((RefCountBaseGC*)value.V2)->AddRef();
            }
            break;
        }
    }

    unsigned Flags;
    WeakProxy* pWeakProxy;
    VU value;
};

class Traits {
private:
    void StoreScopeStack(UPInt baseSSInd, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss);

public:

    void* vtable;
    void* pRCCNext;
    void* pRCCPrev;
    void* pNextToKill;
    uint64_t RefCount;
    void* slotsVtable;
    void* slotsKeys;
    void* slotsValues;
    uint64_t slotsSize;
    uint64_t slotsCapacity;
    void* slotsParent;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t MemSize;
    int64_t Flags;
    uint64_t TraitsType;
    void* pVM;
    void* pConstructor;
    void* pParent;
    void* pVTable;
    void* pVTableOwner;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

// src: PC_PDB_2019 0x1420d61f0
void Traits::StoreScopeStack(UPInt baseSSInd, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss)
{
    UPInt size = ss.GetSize();
    InitScope.Reserve(InitScope.GetSize() + size);
    for (UPInt i = baseSSInd; i < size; ++i) {
        InitScope.PushBack(ss[i]);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420d61f0

// @f4 0x1420d6340
namespace f4m_1420d6340 {
// src: PC_PDB_2019 0x1420d6340 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;
            class ThunkInfo;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members, the kinds and mask, GetKind, the kind tests, the accessors): an
            // ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                enum
                {
                    kindMask = 0x1F
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    const ThunkInfo* VThunk;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                static bool IsNumeric(const KindType kind) { return kind >= kInt && kind <= kNumber; }
                bool IsNumeric() const { return IsNumeric(GetKind()); }
                // either integer kind
                static bool IsInt(const KindType kind) { return kind == kInt || kind == kUInt; }
                bool IsInt() const { return IsInt(GetKind()); }
                static bool IsUInt(const KindType kind) { return kind == kInt || kind == kUInt; }
                bool IsUInt() const { return IsUInt(GetKind()); }
                static bool IsNumber(const KindType kind) { return kind == kNumber; }
                bool IsNumber() const { return IsNumber(GetKind()); }

                bool AsBool() const { return value.VS._1.VBool; }
                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }
                double AsNumber() const { return value.VNumber; }
                ASStringNode* AsStringNode() const { return value.VS._1.VStr; }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }
                Object* GetObject() const { return value.VS._1.VObj; }
                Object* GetClosure() const { return value.VS._2.VObj; }
                const ThunkInfo& AsThunk() const { return *value.VS._1.VThunk; }
                long GetVTableInd() const { return value.VS._1.VInt; }
                const Traits& GetTraits() const { return *value.VS._2.pTraits; }

            private:
                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // ActionScript's strict equality (ECMA-262 11.9.6): values of different kinds are equal only as numbers of
            // equal value; otherwise equal kinds compare their values, strings by node, objects by identity, closures
            // by their object and their thunk or vtable index.
            bool StrictEqual(const Value& x, const Value& y)
            {
                if (x.GetKind() != y.GetKind())
                {
                    if (x.IsNumeric() && y.IsNumeric())
                    {
                        if (x.IsUInt())
                        {
                            switch (y.GetKind())
                            {
                            case Value::kInt:
                                if (y.AsInt() < 0)
                                    return false;

                                return x.AsUInt() == static_cast<unsigned long>(y.AsInt());
                            case Value::kNumber:
                                return x.AsUInt() == y.AsNumber();
                            default:
                                break;
                            }
                        }
                        else if (x.IsInt())
                        {
                            switch (y.GetKind())
                            {
                            case Value::kUInt:
                                if (x.AsInt() < 0)
                                    return false;

                                return static_cast<unsigned long>(x.AsInt()) == y.AsUInt();
                            case Value::kNumber:
                                return x.AsInt() == y.AsNumber();
                            default:
                                break;
                            }
                        }
                        else if (x.IsNumber())
                        {
                            switch (y.GetKind())
                            {
                            case Value::kInt:
                                return x.AsNumber() == y.AsInt();
                            case Value::kUInt:
                                return x.AsNumber() == y.AsUInt();
                            default:
                                break;
                            }
                        }
                    }
                    else
                        return false;
                }

                switch (x.GetKind())
                {
                case Value::kUndefined:
                    return true;
                case Value::kBoolean:
                    return x.AsBool() == y.AsBool();
                case Value::kInt:
                    return x.AsInt() == y.AsInt();
                case Value::kUInt:
                    return x.AsUInt() == y.AsUInt();
                case Value::kNumber:
                    return x.AsNumber() == y.AsNumber();
                case Value::kString:
                    return x.AsStringNode() == y.AsStringNode();
                case Value::kNamespace:
                    return &x.AsNamespace() == &y.AsNamespace();
                case Value::kFunction:
                case Value::kObject:
                case Value::kClass:
                case Value::kThunkFunction:
                    if (x.GetObject() == y.GetObject())
                        return true;

                    break;
                case Value::kThunkClosure:
                    if (x.GetClosure() == y.GetClosure())
                    {
                        if (&x.AsThunk() == &y.AsThunk())
                            return true;
                    }

                    break;
                case Value::kVTableIndClosure:
                    if (x.GetClosure() == y.GetClosure())
                    {
                        if (x.GetVTableInd() == y.GetVTableInd())
                            return true;
                    }

                    break;
                case Value::kVTableInd:
                    return x.GetVTableInd() == y.GetVTableInd() && &x.GetTraits() == &y.GetTraits();
                case Value::kThunk:
                    return &x.AsThunk() == &y.AsThunk();
                default:
                    break;
                }

                return false;
            }
        }
    }
}
}   // namespace f4m_1420d6340

// @f4 0x1420d6540
namespace f4m_1420d6540 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;
class MemoryHeap;

// src: reasoned layout of a string view
struct StringDataPtr
{
    const char* Data;
    UPInt Size;
};

// src: reasoned from the array capacity checks
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int Stat> struct AllocatorDH_POD;
template <class T, int Stat> struct AllocatorDH;

template <class T, class Allocator, class Policy> struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    Policy SizePolicy;

    void Reserve(const void* heap, UPInt capacity);

    void ResizeNoConstruct(const void* heap, UPInt size)
    {
        if (size < Size)
        {
            if (size < SizePolicy.Capacity / 2)
                Reserve(heap, size);
        }
        else if (size > SizePolicy.Capacity)
            Reserve(heap, size + size / 4);

        Size = size;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, Policy>
{
    MemoryHeap* pHeap;

    void Resize(UPInt size);

    void PushBack(const T& value)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = value;
    }
};

template <class T, int Stat, class Policy>
class ArrayDH
{
    ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> Data;

public:
    const T& operator[](UPInt index) const { return Data.Data[index]; }
};

template <class T, int Stat, class Policy>
class ArrayDH_POD
{
    ArrayDataDH<T, AllocatorDH_POD<T, Stat>, Policy> Data;

public:
    void PushBack(const T& value) { Data.PushBack(value); }
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt size) { Data.Resize(size); }
};

namespace GFx
{
namespace AS3
{
class Tracer;
class MethodInfo;
class Traits;
class VM;

namespace Abc
{
namespace Code
{
// src: public AVM2 opcode values and reasoned names for the register specializations
enum OpCode
{
    op_inclocal_i_optimized = 0x0a,
    op_declocal_i_optimized = 0x0b,
    op_inclocal_u_optimized = 0x37,
    op_declocal_u_optimized = 0x38,
    op_setlocal = 0x63,
    op_convert_i = 0x73,
    op_convert_u = 0x74,
    op_convert_d = 0x75,
    op_increment = 0x91,
    op_inclocal = 0x92,
    op_decrement = 0x93,
    op_declocal = 0x94,
    op_increment_i = 0xc0,
    op_decrement_i = 0xc1,
    op_inclocal_i = 0xc2,
    op_declocal_i = 0xc3,
    op_setlocal0 = 0xd4,
    op_setlocal1 = 0xd5,
    op_setlocal2 = 0xd6,
    op_setlocal3 = 0xd7
};
}

template <class T> int ReadU30(const T* code, UPInt& position);
}

// src: reasoned from the VM register conversions
enum BuiltinType
{
    Builtin_Int = 2,
    Builtin_UInt = 3,
    Builtin_Number = 4
};

// src: reasoned layout of the trait fields used during opcode substitution
class Traits
{
public:
    std::aligned_storage<0x70, 8>::type TraitData;
    unsigned char Flags;
    std::aligned_storage<4, 4>::type TraitAttributes;
    BuiltinType Type;

    bool IsInstanceTraits() const
    {
        const unsigned kind = Flags >> 5;
        return (~kind & 1) != 0;
    }
};

namespace ClassTraits
{
class Traits : public AS3::Traits {};
}

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
}

// src: reasoned from register indexing and value trait lookup
class Value
{
public:
    enum Kind
    {
        kUndefined = 0,
        kClassTraits = 8,
        kInstanceTraits = 9,
        kKindMask = 31
    };

    unsigned Flags;
    unsigned Bonus;
    const void* Extra;
    union
    {
        const ClassTraits::Traits* ClassTrait;
        const InstanceTraits::Traits* InstanceTrait;
    };
    const void* Closure;

    const ClassTraits::Traits* GetClassTraits() const { return ClassTrait; }
    const InstanceTraits::Traits* GetInstanceTraits() const { return InstanceTrait; }
    Kind GetKind() const { return static_cast<Kind>(Flags & kKindMask); }
};

// src: reasoned layout of the call frame's link to its virtual machine
class VMAbcFile
{
public:
    std::aligned_storage<0x28, 8>::type FileData;
    VM* pVM;
};

class CallFrame
{
public:
    std::aligned_storage<0x28, 8>::type FrameData;
    VMAbcFile* pFile;
};

// src: reasoned names for the virtual machine's special-case traits
class VM
{
public:
    std::aligned_storage<0x1d0, 8>::type RuntimeData;
    const Traits* ClassTraits;
    const Traits* ClassInstanceTraits;
    std::aligned_storage<0x90, 8>::type BuiltinTraits;
    const Traits* VoidTraits;

    Traits& GetValueTraits(const Value& value) const;
};

namespace TR
{
// src: PC_PDB_2019 0x1420d6540
class State
{
public:
    Tracer* pTracer;
    UPInt BCP;
    UPInt OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    const Value& GetRegister(unsigned index) const { return Registers[index]; }
    void exec_convert_reg_d(unsigned long index);
    void exec_convert_reg_i(unsigned long index);
    void exec_convert_reg_u(unsigned long index);
};

class Block;
}

// src: PC_PDB_2019 0x1420d6540
class FlashUI
{
public:
    virtual ~FlashUI();

private:
    bool CheckOpCode; // src: reasoned from NeedToCheckOpCode
};

// src: PC_PDB_2019 0x1420d6540
class Tracer : public FlashUI
{
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    UPInt CurrOffset;
    const StringDataPtr BCode;
    const unsigned char* pCode;
    const UPInt CodeEnd;
    UPInt PrintOffset;
    TR::Block* CurrBlock;
    ArrayDH_POD<UPInt, 328, ArrayDefaultPolicy> OrigOpcodePos;

    bool SubstituteGetlocal(UPInt& bcp, UPInt ccp, TR::State& st, int src_reg_num);
    void PushNewOpCode(Abc::Code::OpCode opcode, UPInt operand);
    void SkipOrigOpCode(UPInt& bcp, UPInt ccp);

    VM& GetVM() const { return *CF.pFile->pVM; }

public:
    const Traits* GetValueTraits(const Value& value, bool useInstanceTraits) const
    {
        const Traits* traits;
        switch (value.GetKind())
        {
        case Value::kUndefined:
            traits = GetVM().VoidTraits;
            break;
        case Value::kClassTraits:
            traits = value.GetClassTraits();
            break;
        case Value::kInstanceTraits:
            traits = value.GetInstanceTraits();
            break;
        default:
            traits = &GetVM().GetValueTraits(value);
            break;
        }

        if (useInstanceTraits && traits)
        {
            VM& vm = GetVM();
            if (traits == vm.ClassTraits)
                traits = vm.ClassInstanceTraits;
        }

        return traits;
    }
};

using namespace Abc::Code;

// src: PC_PDB_2019 0x1420d6540
bool Tracer::SubstituteGetlocal(UPInt& bcp, UPInt ccp, TR::State& st, int src_reg_num)
{
    const unsigned char* code = pCode;
    const Value& reg = st.GetRegister(src_reg_num);
    const OpCode op = static_cast<OpCode>(code[ccp++]);
    switch (op)
    {
    case op_increment:
    case op_decrement:
    case op_increment_i:
    case op_decrement_i:
    {
        OrigOpcodePos.PushBack(ccp);
        int skipped = 1;
        code = pCode;
        OpCode next = static_cast<OpCode>(code[ccp++]);
        BuiltinType type;
        switch (next)
        {
        case op_convert_i:
            type = Builtin_Int;
            goto skipConversion;
        case op_convert_u:
            type = Builtin_UInt;
            goto skipConversion;
        case op_convert_d:
            type = Builtin_Number;
        skipConversion:
            OrigOpcodePos.PushBack(ccp);
            code = pCode;
            next = static_cast<OpCode>(code[ccp++]);
            ++skipped;
            break;
        default:
            switch (op)
            {
            case op_increment_i:
            case op_decrement_i:
                type = Builtin_Int;
                break;
            default:
                type = Builtin_Number;
                break;
            }
            break;
        }

        int dst_reg_num;
        switch (next)
        {
        case op_setlocal:
            dst_reg_num = Abc::ReadU30(code, ccp);
            break;
        case op_setlocal0:
            dst_reg_num = 0;
            break;
        case op_setlocal1:
            dst_reg_num = 1;
            break;
        case op_setlocal2:
            dst_reg_num = 2;
            break;
        case op_setlocal3:
            dst_reg_num = 3;
            break;
        default:
            goto rollback;
        }

        if (dst_reg_num == src_reg_num)
        {
            const Traits* traits = GetValueTraits(reg, true);
            BuiltinType regType = Builtin_Number;
            if (traits && traits->IsInstanceTraits())
                regType = traits->Type;

            switch (op)
            {
            case op_increment:
            case op_increment_i:
                if (regType == type)
                {
                    switch (regType)
                    {
                    case Builtin_Int:
                        PushNewOpCode(op_inclocal_i_optimized, src_reg_num);
                        st.exec_convert_reg_i(src_reg_num);
                        break;
                    case Builtin_UInt:
                        PushNewOpCode(op_inclocal_u_optimized, src_reg_num);
                        st.exec_convert_reg_u(src_reg_num);
                        break;
                    case Builtin_Number:
                        PushNewOpCode(op_inclocal, src_reg_num);
                        st.exec_convert_reg_d(src_reg_num);
                        break;
                    }
                }
                else if (type == Builtin_Int)
                {
                    PushNewOpCode(op_inclocal_i, src_reg_num);
                    st.exec_convert_reg_i(src_reg_num);
                }
                else
                {
                    PushNewOpCode(op_inclocal, src_reg_num);
                    st.exec_convert_reg_d(src_reg_num);
                }
                SkipOrigOpCode(bcp, ccp);
                return true;

            case op_decrement:
            case op_decrement_i:
                if (regType == type)
                {
                    switch (regType)
                    {
                    case Builtin_Int:
                        PushNewOpCode(op_declocal_i_optimized, src_reg_num);
                        st.exec_convert_reg_i(src_reg_num);
                        break;
                    case Builtin_UInt:
                        PushNewOpCode(op_declocal_u_optimized, src_reg_num);
                        st.exec_convert_reg_u(src_reg_num);
                        break;
                    case Builtin_Number:
                        PushNewOpCode(op_declocal, src_reg_num);
                        st.exec_convert_reg_d(src_reg_num);
                        break;
                    }
                }
                else if (type == Builtin_Int)
                {
                    PushNewOpCode(op_declocal_i, src_reg_num);
                    st.exec_convert_reg_i(src_reg_num);
                }
                else
                {
                    PushNewOpCode(op_declocal, src_reg_num);
                    st.exec_convert_reg_d(src_reg_num);
                }
                SkipOrigOpCode(bcp, ccp);
                return true;

            default:
                return false;
            }

        }

    rollback:
        OrigOpcodePos.Resize(OrigOpcodePos.GetSize() - skipped);
        break;
    }
    default:
        break;
    }
    return false;
}
}
}
}
}   // namespace f4m_1420d6540
