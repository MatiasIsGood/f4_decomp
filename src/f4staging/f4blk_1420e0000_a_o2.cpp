// src/f4staging/f4blk_1420e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1420ea2f0
namespace f4m_1420ea2f0 {
// src: PC_PDB_2019 0x1420ea2f0 (function name, class names)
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

        // one more slot at the end, copy-built in place
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            new (this->Data + this->Size - 1) T(value);
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PopBack, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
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
                        op_nextvalue = 0x23
                    };
                };
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class WeakProxy;
            class VM;

            // src: PDB 1.10.155 (member)
            template <class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (layout up to ITraits)
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.pObject; }

                    uint8_t unknown000[0xc8];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (layout up to TraitsObject)
            class VM
            {
            public:
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.pObject; }

                uint8_t unknown000[0x1d8];
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            // src: PDB 1.10.155 (layout up to VMRef)
            class VMFile
            {
            public:
                VM& GetVM() const { return VMRef; }

                uint8_t unknown000[0x28];
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base)
            class VMAbcFile : public VMFile
            {
            };

            // src: PDB 1.10.155 (layout up to pFile)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
            };

            // src: PDB 1.10.155 (members, constructors)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInstanceTraits = 8
                };

                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
                };

                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (used member plus a gap at the union's size)
                union V1U
                {
                    InstanceTraits::Traits* ITr;
                    uint64_t unknown000[0x1];
                };

                // src: PDB 1.10.155 (_1; _2 unused, kept as an offset gap)
                struct VStruct
                {
                    V1U _1;
                    uint64_t unknown008[0x1];
                };

                // src: PDB 1.10.155 (used member plus a gap at the union's size)
                union VU
                {
                    VStruct VS;
                    uint64_t unknown000[0x2];
                };

                Value() : Flags(kUndefined) {}

                // a traced value of the given type; the null state sits in bits 5-6
                Value(InstanceTraits::Traits& traits, TraceNullType nullState)
                    : Flags(kInstanceTraits | (static_cast<unsigned long>(nullState) << 5))
                {
                    value.VS._1.ITr = &traits;
                }

                // member by member; the reference count step is left out (here only traits values are copied)
                Value(const Value& from) : Flags(from.Flags), Bonus(from.Bonus), value(from.value) {}

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (members up to CF, PushNewOpCode)
            class Tracer
            {
                friend class TR::State;

            public:
                VM& GetVM() const { return CF.GetFile().GetVM(); }
                InstanceTraits::Traits& GetObjectType() const { return GetVM().GetClassTraitsObject().GetInstanceTraits(); }

            private:
                void PushNewOpCode(Abc::Code::OpCode code);

                uint8_t unknown000[0x20];
                const CallFrame& CF;
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to OpStack, exec_nextvalue)
                class State
                {
                public:
                    void exec_nextvalue();

                    Tracer& GetTracer() const { return *pTracer; }
                    InstanceTraits::Traits& GetObjectType() const { return GetTracer().GetObjectType(); }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }
                    void PushOp(InstanceTraits::Traits& traits, Value::TraceNullType nullState)
                    {
                        OpStack.PushBack(Value(traits, nullState));
                    }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                void State::exec_nextvalue()
                {
                    // the index and the object come off the stack; the next value (an Object, never null) goes on
                    GetTracer().PushNewOpCode(Abc::Code::op_nextvalue);

                    PopOp();
                    PopOp();

                    PushOp(GetObjectType(), Value::NotNull);
                }
            }
        }
    }
}
}   // namespace f4m_1420ea2f0

// @f4 0x1420ea530
namespace f4m_1420ea530 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f0;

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
	char pad00[0x1f0];
	Type5_1f0* p1f0;
};

struct Type5_1f0
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c48f0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420ea530(Object* apThis)
{
	FUN_1420c48f0(apThis, 0x96, apThis->p0->p20->p28->p28->p1f0->uc8, 0x22);
}
}   // namespace f4m_1420ea530

// @f4 0x1420ea560
namespace f4m_1420ea560 {
uint64_t FUN_142086f10(uint64_t);
uint64_t FUN_1420ce7d0(uint64_t, uint32_t);

void FUN_1420ea560(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult1 = FUN_142086f10(value1);
    FUN_1420ce7d0(value1, static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x10);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = static_cast<uint8_t>(value4 == 0);
}
}   // namespace f4m_1420ea560
