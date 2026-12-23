// src/f4staging/f4blk_1420e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1420e6330
namespace f4m_1420e6330 {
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

        enum TraceNullType { NotNull, Null };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_hasnext = 0x1f };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Traits;

    namespace InstanceTraits {
        class Traits;
    }

    // Reasoned layouts: only the members this unit reads.
    namespace ClassTraits {
        class Traits {
        public:
            const AS3::Traits& GetInstanceTraits() const { return *pInstanceTraits; }
            InstanceTraits::Traits& GetITraits() const { return *pITraits; }

            char pad00[0xc8];
            union {
                AS3::Traits* pInstanceTraits;           // C8 (as the base class)
                InstanceTraits::Traits* pITraits;       // C8
            };
        };
    }

    class VM {
    public:
        const Traits& GetITraitsBoolean() const { return pTraitsBoolean->GetInstanceTraits(); }
        const Traits& GetITraitsNumber() const { return pTraitsNumber->GetInstanceTraits(); }
        const Traits& GetITraitsSInt() const { return pTraitsInt->GetInstanceTraits(); }
        InstanceTraits::Traits& GetITraitsSIntInstance() const { return pTraitsInt->GetITraits(); }
        const Traits& GetITraitsUInt() const { return pTraitsUInt->GetInstanceTraits(); }
        const Traits& GetITraitsNull() const { return *pITraitsNull; }
        const Traits& GetITraitsVoid() const { return *pITraitsVoid; }

        char pad00[0x1f0];
        ClassTraits::Traits* pTraitsBoolean;  // 1F0
        ClassTraits::Traits* pTraitsNumber;   // 1F8
        ClassTraits::Traits* pTraitsInt;      // 200
        ClassTraits::Traits* pTraitsUInt;     // 208
        char pad210[0x268 - 0x210];
        Traits* pITraitsNull;                 // 268
        Traits* pITraitsVoid;                 // 270
    };

    class VMAbcFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMAbcFile* pFile;  // 28
    };

    class Tracer {
    public:
        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_hasnext();
            void PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull);

            Tracer& GetTracer() const { return *pTracer; }

        private:
            const Traits* GetValueTraits(const Value& v) const;

        public:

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

// src: PC_PDB_2019 0x1420e6330
void TR::State::exec_hasnext()
{
    GetTracer().PushNewOpCode(Abc::Code::op_hasnext);
    OpStack.PopBack();
    OpStack.PopBack();
    PushOp(GetTracer().GetVM().GetITraitsSIntInstance(), Value::NotNull);
}
}   // namespace f4m_1420e6330

// @f4 0x1420e6520
namespace f4m_1420e6520 {
// src: PC_PDB_2019 0x1420e6520 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumeration, enumerator and parameter names, layouts, base
// classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) Element; }

        static void ConstructArray(void* place, unsigned __int64 elementCount)
        {
            Element* item = static_cast<Element*>(place);
            for (unsigned __int64 made = 0; made < elementCount; ++made, ++item)
            {
                Construct(item);
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, member, Resize): an array on the heap it names
    template <class Element, class Store, class Growth>
    struct ArrayDataDH : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount)
        {
            unsigned __int64 oldCount = this->Size;
            this->ResizeNoConstruct(pHeap, elementCount);
            if (elementCount > oldCount)
            {
                Store::ConstructArray(this->Data + oldCount, elementCount - oldCount);
            }
        }

        const MemoryHeap* pHeap;
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, At, operator[], Back, PopBack)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayDataDH<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& At(unsigned __int64 slot) { return Data.Data[slot]; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }
        Element& Back() { return At(Data.Size - 1); }

        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }

        ArrayDataDH<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayDH : public ArrayBase<ArrayDataDH<Element, AllocatorDH<Element, Id>, Growth> >
    {
    };

    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;
            class Tracer;

            namespace InstanceTraits
            {
                class Traits;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (member, the member access, the dereference, the conversion to a pointer): a counted
            // pointer to a collected object
            template <class Element>
            class SPtr
            {
            public:
                Element& operator*() const { return *pObject; }
                Element* operator->() const { return pObject; }
                operator Element*() const { return pObject; }

            private:
                Element* pObject;
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (class, enumeration, the enumerators used here)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_ifnlt = 0x0c,
                        op_ifnle = 0x0d,
                        op_ifngt = 0x0e,
                        op_ifnge = 0x0f,
                        op_ifeq = 0x13,
                        op_ifne = 0x14,
                        op_iflt = 0x15,
                        op_ifle = 0x16,
                        op_ifgt = 0x17,
                        op_ifge = 0x18,
                        op_ifstricteq = 0x19,
                        op_ifstrictne = 0x1a,
                        op_ifnlt_ti = 0x8a,
                        op_ifnle_ti = 0x8b,
                        op_ifngt_ti = 0x8c,
                        op_ifnge_ti = 0x8d,
                        op_ifeq_ti = 0x8e,
                        op_ifge_ti = 0x8f,
                        op_ifgt_ti = 0x9c,
                        op_ifle_ti = 0x9d,
                        op_iflt_ti = 0x9e,
                        op_ifne_ti = 0x9f,
                        op_ifgt_td = 0xbc,
                        op_ifle_td = 0xbd,
                        op_iflt_td = 0xbe,
                        op_ifne_td = 0xbf,
                        op_ifnlt_td = 0xc8,
                        op_ifnle_td = 0xc9,
                        op_ifngt_td = 0xca,
                        op_ifnge_td = 0xcb,
                        op_ifeq_td = 0xcc,
                        op_ifge_td = 0xcd
                    };
                };

                // src: PDB 1.10.155 (function name, template argument): a signed 24-bit operand of the byte code
                template <class T>
                int ReadS24(const T*, unsigned __int64&);

                template <>
                int ReadS24(const unsigned char*, unsigned __int64&);
            }

            // src: PDB 1.10.155 (class, member, GetParent): what the instances of a class or the class itself have
            class Traits
            {
            public:
                const Traits* GetParent() const { return pParent; }

            private:
                uint8_t unknown000[0x90];
                SPtr<const Traits> pParent;
                uint8_t unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (bases)
                class Traits : public AS3::Traits
                {
                };

                class CTraits : public Traits
                {
                };

                class Thunk : public CTraits
                {
                };

                class VTableInd : public CTraits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (base)
                class ClassClass : public Traits
                {
                };

                // src: PDB 1.10.155 (base, members, GetThunkTraits, GetVTableTraits)
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits; }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits; }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    uint8_t unknown0d8[0x10];
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (bases)
                    class Object : public Traits
                    {
                    };

                    class Namespace : public Object
                    {
                    };

                    class Boolean : public Object
                    {
                    };

                    class Number : public Object
                    {
                    };

                    class int_ : public Object
                    {
                    };

                    class uint : public Object
                    {
                    };

                    class String : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, GetTraits)
            class Object
            {
            public:
                Traits& GetTraits() { return *pTraits; }

            private:
                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (class, members, the kinds and the kind mask, Extra with its member and constructor, V1U
            // with the members used here, V2U, VStruct and VU with their members, the default constructor, GetKind,
            // IsString, IsObject, IsNull, GetObjectA, GetStringNode, GetInstanceTraits, GetClassTraits): an ActionScript
            // value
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
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    InstanceTraits::Traits* ITr;
                    ClassTraits::Traits* CTr;
                };

                union V2U
                {
                    Object* VObj;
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

                Value() : Flags(kUndefined) {}

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                static bool IsString(const KindType kind) { return kind == kString; }
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                // only an object or a string can be null
                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }
                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

            private:
                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (members, GetValueTraits and its parameter, the traits getters used here): the virtual
            // machine
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& v) const;

                const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
                const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace; }
                const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction; }
                const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean; }
                const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber; }
                const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt; }
                const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint; }
                const ClassTraits::fl::String& GetClassTraitsString() const { return *TraitsString; }

                InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid; }

            private:
                uint8_t unknown000[0x1d0];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                SPtr<ClassTraits::fl::Object> TraitsObject;
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;
                SPtr<ClassTraits::fl::String> TraitsString;
                uint8_t unknown218[0x58];
                SPtr<InstanceTraits::Traits> TraitsVoid;
            };

            // VM::GetValueTraits is defined here, written inline only so the checker accepts a second definition; the
            // original unit defined it beside this function, and the compiler keeps it out of line as in the game.
            // The traits of the value's kind; undefined values and method indices have the void traits.
            inline Traits& VM::GetValueTraits(const Value& v) const
            {
                switch (v.GetKind())
                {
                case Value::kUndefined:
                    break;
                case Value::kBoolean:
                    return GetClassTraitsBoolean().GetInstanceTraits();
                case Value::kInt:
                    return GetClassTraitsSInt().GetInstanceTraits();
                case Value::kUInt:
                    return GetClassTraitsUInt().GetInstanceTraits();
                case Value::kNumber:
                    return GetClassTraitsNumber().GetInstanceTraits();
                case Value::kString:
                    if (v.GetStringNode())
                    {
                        return GetClassTraitsString().GetInstanceTraits();
                    }
                    return GetClassTraitsObject().GetInstanceTraits();
                case Value::kNamespace:
                    return GetClassTraitsNamespace().GetInstanceTraits();
                case Value::kFunction:
                case Value::kObject:
                case Value::kClass:
                case Value::kThunkFunction:
                    if (v.IsNull())
                    {
                        return GetClassTraitsObject().GetInstanceTraits();
                    }
                    return v.GetObjectA()->GetTraits();
                case Value::kThunk:
                case Value::kThunkClosure:
                    return GetClassTraitsFunction().GetThunkTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return GetClassTraitsFunction().GetVTableTraits();
                case Value::kInstanceTraits:
                    return v.GetInstanceTraits();
                case Value::kClassTraits:
                    return v.GetClassTraits();
                case Value::kMethodInd:
                    break;
                }
                return GetITraitsVoid();
            }

            // src: PDB 1.10.155 (bases' name, members' names, GetFile, GetOriginationTraits)
            class VMFile
            {
            public:
                VM& GetVM() const { return VMRef; }

            private:
                uint8_t unknown000[0x28];
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base)
            class VMAbcFile : public VMFile
            {
            };

            // src: PDB 1.10.155 (members, GetFile, GetOriginationTraits)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }
                const Traits& GetOriginationTraits() const { return *OriginationTraits; }

            private:
                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
                uint8_t unknown030[0x10];
                const Traits* OriginationTraits;
            };

            namespace TR
            {
                // src: PDB 1.10.155 (base, members, GetTracer, BackOpValue, BackOp2ndValue, PopOp, exec_if): the
                // tracer's view of the registers and stacks at one point of the byte code
                class State : public NewOverrideBase<2>
                {
                public:
                    Tracer& GetTracer() const { return *pTracer; }

                    Value& BackOpValue() { return OpStack.Back(); }
                    Value& BackOp2ndValue() { return OpStack[OpStack.GetSize() - 2]; }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }

                    void exec_if(unsigned __int64& bcp, const Abc::Code::OpCode opcode);

                private:
                    Tracer* pTracer;
                    uint8_t unknown008[0x30];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };
            }

            // src: PDB 1.10.155 (class, members, GetFile, GetOriginationTraits, GetVM, GetValueTraits with its
            // parameters, GetNumberType, GetSIntType, GetVoidType, IsSIntType, IsNumberType and their parameter v,
            // PushNewOpCode, StoreOffset): the byte code's type tracer
            class Tracer
            {
                friend class TR::State;

            public:
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }
                VM& GetVM() const { return GetFile().GetVM(); }

                const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

                InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
                InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
                InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }

                bool IsSIntType(const Traits* traits) const { return traits == &GetSIntType(); }
                bool IsSIntType(const Value& v) const { return IsSIntType(GetValueTraits(v)); }
                bool IsNumberType(const Traits* traits) const { return traits == &GetNumberType(); }
                bool IsNumberType(const Value& v) const { return IsNumberType(GetValueTraits(v)); }

            private:
                void PushNewOpCode(Abc::Code::OpCode);
                void StoreOffset(unsigned __int64, const TR::State&, long, int);

                uint8_t unknown000[0x20];
                const CallFrame& CF;
                uint8_t unknown028[0x20];
                const unsigned char* pCode;
            };

            // Tracer::GetValueTraits is defined here, written inline only so the checker accepts a second definition;
            // the original unit defined it beside this function.
            // The traits the tracer gives a value: the traits of its kind, the class of classes counted as Object; with
            // super_tr, the parent of the traits the code runs in.
            inline const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
            {
                const Traits* found = 0;

                if (super_tr)
                {
                    found = &GetOriginationTraits();
                }

                if (found == 0)
                {
                    switch (v.GetKind())
                    {
                    case Value::kUndefined:
                        found = &GetVoidType();
                        break;
                    case Value::kInstanceTraits:
                        found = &v.GetInstanceTraits();
                        break;
                    case Value::kClassTraits:
                        found = &v.GetClassTraits();
                        break;
                    default:
                        found = &GetVM().GetValueTraits(v);
                    }

                    if (found && found == &GetVM().GetClassTraitsClassClass())
                    {
                        found = &GetVM().GetClassTraitsObject();
                    }
                }

                if (super_tr && found)
                {
                    found = found->GetParent();
                }

                return found;
            }

            namespace TR
            {
                // Traces a conditional branch: with both operands of the same known numeric type the opcode becomes
                // its typed form; then the two operands leave the stack and the branch target is recorded.
                void State::exec_if(unsigned __int64& bcp, const Abc::Code::OpCode opcode)
                {
                    Tracer& tracer = GetTracer();

                    if (tracer.IsSIntType(BackOpValue()) && tracer.IsSIntType(BackOp2ndValue()))
                    {
                        Abc::Code::OpCode typed = opcode;
                        switch (opcode)
                        {
                        case Abc::Code::op_ifnlt:
                            typed = Abc::Code::op_ifnlt_ti;
                            break;
                        case Abc::Code::op_ifnle:
                            typed = Abc::Code::op_ifnle_ti;
                            break;
                        case Abc::Code::op_ifngt:
                            typed = Abc::Code::op_ifngt_ti;
                            break;
                        case Abc::Code::op_ifnge:
                            typed = Abc::Code::op_ifnge_ti;
                            break;
                        case Abc::Code::op_ifeq:
                            typed = Abc::Code::op_ifeq_ti;
                            break;
                        case Abc::Code::op_ifge:
                            typed = Abc::Code::op_ifge_ti;
                            break;
                        case Abc::Code::op_ifgt:
                            typed = Abc::Code::op_ifgt_ti;
                            break;
                        case Abc::Code::op_ifle:
                            typed = Abc::Code::op_ifle_ti;
                            break;
                        case Abc::Code::op_iflt:
                            typed = Abc::Code::op_iflt_ti;
                            break;
                        case Abc::Code::op_ifne:
                            typed = Abc::Code::op_ifne_ti;
                            break;
                        case Abc::Code::op_ifstricteq:
                            typed = Abc::Code::op_ifeq_ti;
                            break;
                        case Abc::Code::op_ifstrictne:
                            typed = Abc::Code::op_ifne_ti;
                            break;
                        default:
                            break;
                        }
                        tracer.PushNewOpCode(typed);
                    }
                    else if (tracer.IsNumberType(BackOpValue()) && tracer.IsNumberType(BackOp2ndValue()))
                    {
                        Abc::Code::OpCode typed = opcode;
                        switch (opcode)
                        {
                        case Abc::Code::op_ifnlt:
                            typed = Abc::Code::op_ifnlt_td;
                            break;
                        case Abc::Code::op_ifnle:
                            typed = Abc::Code::op_ifnle_td;
                            break;
                        case Abc::Code::op_ifngt:
                            typed = Abc::Code::op_ifngt_td;
                            break;
                        case Abc::Code::op_ifnge:
                            typed = Abc::Code::op_ifnge_td;
                            break;
                        case Abc::Code::op_ifeq:
                            typed = Abc::Code::op_ifeq_td;
                            break;
                        case Abc::Code::op_ifge:
                            typed = Abc::Code::op_ifge_td;
                            break;
                        case Abc::Code::op_ifgt:
                            typed = Abc::Code::op_ifgt_td;
                            break;
                        case Abc::Code::op_ifle:
                            typed = Abc::Code::op_ifle_td;
                            break;
                        case Abc::Code::op_iflt:
                            typed = Abc::Code::op_iflt_td;
                            break;
                        case Abc::Code::op_ifne:
                            typed = Abc::Code::op_ifne_td;
                            break;
                        case Abc::Code::op_ifstricteq:
                            typed = Abc::Code::op_ifeq_td;
                            break;
                        case Abc::Code::op_ifstrictne:
                            typed = Abc::Code::op_ifne_td;
                            break;
                        default:
                            break;
                        }
                        tracer.PushNewOpCode(typed);
                    }
                    else
                    {
                        tracer.PushNewOpCode(opcode);
                    }

                    // the branch target, relative to the code after the operand
                    const int distance = Abc::ReadS24(tracer.pCode, bcp);

                    PopOp();
                    PopOp();
                    tracer.StoreOffset(bcp, *this, distance, -1);
                }
            }
        }
    }
}
}   // namespace f4m_1420e6520

// @f4 0x1420e67f0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e67f0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                void Assign(const ASString& v);
                void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_iftrue = 0x11,
                        op_iftrue_tr = 0x33,
                        op_iffalse_tr = 0x34
                    };
                }

                template <class T>
                int ReadS24(const T* code, UPInt& bcp);
            }

            namespace TR
            {
                class State;
            }

            class Tracer
            {
                friend class TR::State;

            public:
                bool IsBooleanType(const Value& v) const;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);
                void StoreOffset(UPInt bcp, const TR::State& st, long offset, int base);

            public:
                void* unk00[9];
                const unsigned char* pCode;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_if_boolean(UPInt& bcp, Abc::Code::OpCode opcode);

                    Tracer& GetTracer() const { return *pTracer; }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e67f0
                void State::exec_if_boolean(UPInt& bcp, Abc::Code::OpCode opcode)
                {
                    Tracer& tr = GetTracer();
                    if (tr.IsBooleanType(OpStack.Back()))
                        tr.PushNewOpCode(opcode == Abc::Code::op_iftrue ? Abc::Code::op_iftrue_tr : Abc::Code::op_iffalse_tr);
                    else
                        tr.PushNewOpCode(opcode);
                    const long offset = Abc::ReadS24(tr.pCode, bcp);
                    OpStack.PopBack();
                    tr.StoreOffset(bcp, *this, offset, -1);
                }
            }
        }
    }
}
}   // namespace f4m_1420e67f0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e68e0
namespace f4m_1420e68e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object3* m40;
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int m0;
};

struct Object5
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
    virtual void vf12(Object4*);
};

extern Object5* DAT_146577eb0;
Object2* FUN_142078590(void*, void*, void*, void*);
void FUN_1420c6890(Object3*);

unsigned int FUN_1420e68e0(Object* apArg1, uint32_t apArg2)
{
    int tmp2;
    unsigned char tmp;
    int value2;
    value2 = 0;
    if (((Object2*)(FUN_142078590(&tmp2, &tmp, (int8_t*)apArg1->m40 - 0x20, (apArg1->m40))))->m0)
    {
        value2 = (tmp ? apArg2 : 0);
    }
    int cur = 2;
    do
    {
        Object3* value12 = apArg1->m40;
        cur--;
        if (((int)(value12->m0 & 0x1f)) > 9)
        {
            if (0 != (((uint8_t)(value12->m0 >> 0x9) & 1)))
            {
                Object4* value7 = value12->m8;
                if (--value7->m0 == 0)
                {
                    DAT_146577eb0->vf12(value7);
                }
                value12->m0 &= 0xfffffde0;
                value12->m8 = 0;
                value12->m10 = 0;
                value12->m18 = 0;
            }
            else
            {
                FUN_1420c6890(value12);
            }
        }
        (*(__int64*)&apArg1->m40) += -0x20;
    } while (cur != 0);
    return value2;
}
}   // namespace f4m_1420e68e0

// @f4 0x1420e6a00
namespace f4m_1420e6a00 {
uint64_t FUN_142086f10(uint64_t);
uint64_t FUN_1420ce7d0(uint64_t, uint32_t);

uint32_t FUN_1420e6a00(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult1 = FUN_142086f10(value1);
    FUN_1420ce7d0(value1, static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x40) + 0xffffffffffffffe0ULL);
    return (static_cast<uint8_t>(static_cast<uint32_t>(value4)) == 0) ? arg2 : 0;
}
}   // namespace f4m_1420e6a00

// @f4 0x1420e6a70
namespace f4m_1420e6a70 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};
extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

enum Boolean3
{
    kUndefined = 0,
    kFalse = 1,
    kTrue = 2
};

CheckResult AbstractLessThan(Boolean3& result, const Value& a, const Value& b);

class Value
{
public:
    unsigned long Flags;
    unsigned long* counter;
    uint64_t words[2];

    enum { kLastPrimitive = 9 };

    __forceinline void Release()
    {
        const unsigned long flags = Flags;
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* ref = counter;
            if (--*ref == 0)
                DAT_146577eb0->Free(ref);
            Flags &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            FUN_1420c6890(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

class VM
{
public:
    int exec_ifge(long v);
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420e6a70
int VM::exec_ifge(long v)
{
    long branch = 0;
    Boolean3 result = kUndefined;
    if (AbstractLessThan(result, OpStack.Top1(), OpStack.Top0()).Result)
    {
        if (result == kTrue)
            branch = v;
    }
    unsigned int n = 2;
    while (n)
    {
        --n;
        OpStack.PopBack();
    }
    return branch;
}
}
}
}
}   // namespace f4m_1420e6a70

// @f4 0x1420e6b80
namespace f4m_1420e6b80 {
class Allocator_1420e6b80
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1420e6b80* DAT_146577eb0;

struct Value_1420e6b80
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
};

void FUN_1420c6890(Value_1420e6b80* value);


bool* FUN_142078dc0(uint8_t* out, int* kind, Value_1420e6b80* first, Value_1420e6b80* second);

struct Stack_1420e6b80
{
    char pad00[0x40];
    Value_1420e6b80* top;   // 0x40

    uint32_t FUN_1420e6b80(uint32_t param);
};

uint32_t Stack_1420e6b80::FUN_1420e6b80(uint32_t param)
{
    uint8_t tmp;
    uint32_t result = 0;
    Value_1420e6b80* last = top;
    int kind = 0;
    if (*FUN_142078dc0(&tmp, &kind, last, last - 1) != 0)
    {
        if (kind == 1)
            result = param;
    }
    int n = 2;
    do
    {
        Value_1420e6b80* v = top;
        --n;
        uint32_t f = v->flags;
        if (Value_1420e6b80::Kind(f) > 9)
        {
            if (Value_1420e6b80::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    DAT_146577eb0->Free(shared);
                v->shared = 0;
                v->second = 0;
                v->third = 0;
                v->flags &= 0xfffffde0;
            }
            else
            {
                FUN_1420c6890(v);
            }
        }
        --top;
    } while (n != 0);
    return result;
}
}   // namespace f4m_1420e6b80

// @f4 0x1420e6c90
namespace f4m_1420e6c90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object3* m40;
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int32_t m0;
};

struct Object5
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
    virtual void vf12(Object4*);
};

extern Object5* DAT_146577eb0;
Object2* FUN_142078dc0(void*, void*, void*, void*);
void FUN_1420c6890(Object3*);

int32_t FUN_1420e6c90(Object* apArg1, int32_t apArg2)
{
    int32_t tmp;
    uint8_t checkValue;
    int32_t result = 0;
    Object3* value = apArg1->m40;
    tmp = 0;
    Object2* check = FUN_142078dc0(&checkValue, &tmp, value, (uint8_t*)value - 0x20);
    if (check->m0 != 0)
    {
        if (tmp == 2)
        {
            result = apArg2;
        }
    }
    int32_t count = 2;
    do
    {
        Object3* stackValue = apArg1->m40;
        --count;
        uint32_t flags = stackValue->m0;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
            {
                Object4* ref = stackValue->m8;
                if (--ref->m0 == 0)
                {
                    DAT_146577eb0->vf12(ref);
                }
                stackValue->m0 &= 0xfffffde0;
                stackValue->m8 = 0;
                stackValue->m10 = 0;
                stackValue->m18 = 0;
            }
            else
            {
                FUN_1420c6890(stackValue);
            }
        }
        (*(int64_t*)&apArg1->m40) += -0x20;
    } while (count != 0);
    return result;
}
}   // namespace f4m_1420e6c90

// @f4 0x1420e6da0
namespace f4m_1420e6da0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object3* __restrict m40;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* __restrict m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int m0;
};

struct Object5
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
    virtual void vf12(Object4*);
};

extern Object5* DAT_146577eb0;
Object2* FUN_142078dc0(void*, void*, void*, void*);
void FUN_1420c6890(Object3*);

int FUN_1420e6da0(Object* apArg1, int apArg2)
{
    int tmp;
    char tmp2;
    Object3* value = apArg1->m40;
    int value4 = 0;
    tmp = 0;
    Object2* result = (Object2*)(FUN_142078dc0(&tmp2, &tmp, ((uint8_t*)apArg1->m40 - 0x20), apArg1->m40));
    if ((&result->m0)[0])
    {
        value4 = (tmp == 1 ? apArg2 : 0);
    }
    int32_t cur = 2;
    do
    {
        Object3* value12 = apArg1->m40;
        cur = cur - 1;
        if (((int)(value12->m0 & 0x1f)) > 9)
        {
            if (0 != (((uint8_t)(value12->m0 >> 9) & 1)))
            {
                Object4* value7 = value12->m8;
                if (--(&value7->m0)[0] == 0)
                {
                    DAT_146577eb0->vf12(value7);
                }
                value12->m0 &= 0xfffffde0;
                value12->m8 = 0;
                value12->m10 = 0;
                value12->m18 = 0;
            }
            else
            {
                FUN_1420c6890(value12);
            }
        }
        (*(__int64*)&apArg1->m40) += -0x20;
    } while (cur);
    return value4;
}
}   // namespace f4m_1420e6da0

// @f4 0x1420e6eb0
namespace f4m_1420e6eb0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};
extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

CheckResult AbstractEqual(bool& result, const Value& a, const Value& b);

class Value
{
public:
    unsigned long Flags;
    unsigned long* counter;
    uint64_t words[2];

    enum { kLastPrimitive = 9 };

    __forceinline void Release()
    {
        const unsigned long flags = Flags;
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* ref = counter;
            if (--*ref == 0)
                DAT_146577eb0->Free(ref);
            Flags &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            FUN_1420c6890(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

class VM
{
public:
    int exec_ifne(long v);
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420e6eb0
int VM::exec_ifne(long v)
{
    bool result;
    long branch = 0;
    if (AbstractEqual(result, OpStack.Top1(), OpStack.Top0()).Result)
    {
        if (!result)
            branch = v;
    }
    unsigned int n = 2;
    while (n)
    {
        --n;
        OpStack.PopBack();
    }
    return branch;
}
}
}
}
}   // namespace f4m_1420e6eb0

// @f4 0x1420e6fd0
namespace f4m_1420e6fd0 {
struct Value {
    uint32_t flags;
    enum Type { Managed = 10 };
    Type GetType() const { return static_cast<Type>(flags & 31); }
    uint32_t referenceCountPadding;
    uint32_t* referenceCount;
    uint64_t payload;
    uint64_t auxiliary;
};
struct ValueStack;
struct Allocator;
typedef void (*AllocatorMethod)(Allocator*, void*);
struct Allocator { AllocatorMethod* methods; };
extern Allocator* DAT_146577eb0;
extern bool* FUN_142078dc0(bool* result, uint32_t* comparison, Value* left, Value* right);
extern void FUN_1420c6890(Value* value);

// src: Reasoned from comparison of the top two values followed by their release.
uint32_t CompareAndPopValues(ValueStack* stack, uint32_t flags)
{
    Value*& top = *reinterpret_cast<Value**>(reinterpret_cast<char*>(stack) + 0x40);
    bool comparisonResult;
    uint32_t comparison;
    uint32_t result = 0;
    if (*FUN_142078dc0(&comparisonResult, &comparison, top - 1, top)) {
        if (comparison != 2)
            result = flags;
    }
    int count = 2;
    do {
        Value* value = top;
        --count;
        uint32_t type = value->flags;
        if (value->GetType() > 9) {
            if (static_cast<unsigned char>(type >> 9) & 1) {
                uint32_t* references = value->referenceCount;
                if (--*references == 0)
                    DAT_146577eb0->methods[12](DAT_146577eb0, references);
                value->flags &= 0xfffffde0;
                value->referenceCount = 0;
                value->payload = 0;
                value->auxiliary = 0;
            } else {
                FUN_1420c6890(value);
            }
        }
        --top;
    } while (count);
    return result;
}
}   // namespace f4m_1420e6fd0
