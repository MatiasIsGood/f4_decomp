// src/f4staging/f4blk_142080000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142085080
namespace f4m_142085080 {
struct Inner_142085080
{
    uint8_t unk000[0xa8];
    uint8_t flag;                  
};

struct Middle_142085080
{
    uint8_t unk00[0x28];
    Inner_142085080* inner;        
};

struct Outer_142085080
{
    uint8_t flag;                  
    uint8_t unk01[0x27];
    Middle_142085080* middle;      
    uint8_t unk30[0x20];
    void* target;                  
};

void FUN_1420bebb0(void* arg, void* target, uint8_t flag);

void FUN_142085080(Outer_142085080* outer)
{
    Inner_142085080* inner = outer->middle->inner;
    void* base = (uint8_t*)inner + 0x40;
    if (outer->flag == 0 && inner->flag == 0)
        return FUN_1420bebb0(base, outer->target, 1);
    return FUN_1420bebb0(base, outer->target, 0);
}
}   // namespace f4m_142085080

// @f4 0x1420850c0
namespace f4m_1420850c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template<class ArrayData>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayData Data;
    };

    template<class T, int SID, class SizePolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx { namespace AS3
    {
        class ValueRegisterFile;
        class VMAbcFile;
        class Traits;

        class Value
        {
        public:
            Value() : Flags(0), Bonus(0) {}

            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

        class CallFrame
        {
        public:
            void ClearScopeStack();

            bool                                          DiscardResult;
            bool                                          ACopy;
            UPInt                                         ScopeStackBaseInd;
            const UPInt*                                  CP;
            ValueRegisterFile*                            pRegisterFile;
            MemoryHeap*                                   pHeap;
            VMAbcFile*                                    pFile;
            UPInt                                         MBIIndex;
            const ArrayDH<Value, 2, ArrayDefaultPolicy>*  pSavedScope;
            const Traits*                                 OriginationTraits;
            ArrayDH<Value, 2, ArrayDefaultPolicy>*        pScopeStack;
        };

        // Drops the scopes this frame pushed.
        // src: PC_PDB_2019 0x1420850c0
        void CallFrame::ClearScopeStack()
        {
            pScopeStack->Resize(ScopeStackBaseInd);
        }
    } }
}
}   // namespace f4m_1420850c0

// @f4 0x142085130
namespace f4m_142085130 {
// Empty stub: returns immediately without touching any state.
void FUN_142085130() {
}
}   // namespace f4m_142085130

// @f4 0x142085140
namespace f4m_142085140 {
// Empty stub: returns immediately without touching any state.
void FUN_142085140() {
}
}   // namespace f4m_142085140

// @f4 0x142085150
namespace f4m_142085150 {
// Empty stub: returns immediately without touching any state.
void FUN_142085150() {
}
}   // namespace f4m_142085150

// @f4 0x142085160
namespace f4m_142085160 {
// Empty stub: returns immediately without touching any state.
void FUN_142085160() {
}
}   // namespace f4m_142085160

// @f4 0x142085180
namespace f4m_142085180 {
// Empty stub: returns immediately without touching any state.
void FUN_142085180() {
}
}   // namespace f4m_142085180

// @f4 0x142085190
namespace f4m_142085190 {
void FUN_1420b6320(void* object, float a, float b);

void FUN_142085190(void* object)
{
    float* f = (float*)object;
    float v54 = f[0x54 / 4];
    float v5c = f[0x5c / 4];
    if (v5c != v54 || f[0x60 / 4] != f[0x58 / 4])
    {
        FUN_1420b6320(object, v54, f[0x58 / 4]);
    }
}
}   // namespace f4m_142085190

// @f4 0x1420852b0
namespace f4m_1420852b0 {
void FUN_142085360();

void FUN_1420852b0(void)
{
    FUN_142085360();
    return;
}
}   // namespace f4m_1420852b0

// @f4 0x1420852c0
namespace f4m_1420852c0 {
typedef uint64_t code_t(...);

struct VM
{
    uint8_t pad0[0xf0];
    int64_t count;
    uint8_t padf8[0x10];
    int64_t** pages;
    uint8_t pad110[0x90];
    int64_t domain;
};

struct VMVolatile
{
    uint8_t pad0[0xf0];
    volatile int64_t count;
};

extern uint8_t DAT_143866608;
void FUN_142080fd0(int64_t, int64_t);
int64_t FUN_1420cc510(int64_t, int64_t, int64_t);

void FUN_1420852c0(VM* vm, int64_t ti, int64_t to, int64_t from)
{
    char ok;
    int64_t domain;

    if (vm->count != 0 && DAT_143866608 != 0) {
        uint64_t last = (uint64_t)(((VMVolatile*)vm)->count - 1);
        int64_t** pages = vm->pages;
        int64_t page = (int64_t)(pages[last >> 6]);
        int64_t elem = *(int64_t*)(page + (last & 0x3f) * 0x88 + 0x28);
        domain = *(int64_t*)(elem + 0x30);
    } else {
        domain = vm->domain;
    }
    int64_t* traits = (int64_t*)FUN_1420cc510((int64_t)vm, ti, domain);
    if (traits != 0 && (ok = (char)((**(code_t**)(*traits + 0x58))(traits, from, to)), ok != 0)) {
        return;
    }
    FUN_142080fd0(to, from);
}
}   // namespace f4m_1420852c0

// @f4 0x142085360
namespace f4m_142085360 {
// src: PC_PDB_2019 0x142085360 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class Class;
            class VM;
            class Value;

            // src: PDB 1.10.155 (enum values)
            enum BuiltinTraitsType
            {
                Traits_Unknown = 0,
                Traits_Boolean = 1,
                Traits_SInt = 2,
                Traits_UInt = 3,
                Traits_Number = 4,
                Traits_String = 5,
                Traits_Namespace = 6,
                Traits_Array = 7,
                Traits_Date = 8,
                Traits_Function = 9
            };

            // src: PDB 1.10.155 (members, GetTraitsType, GetVM)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x78];
                BuiltinTraitsType TraitsType;
                VM* pVM;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, IsParentTypeOf, CoerceValue)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                    bool CoerceValue(const Value& value, Value& result) const;
                };

                namespace fl
                {
                    class Object : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (layout, member)
            class Object
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }

                uint8_t unknown000[0x28];
                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (base, GetClassTraits)
            class Class : public Object
            {
            public:
                const ClassTraits::Traits& GetClassTraits() const
                {
                    return static_cast<const ClassTraits::Traits&>(GetTraits());
                }
            };

            // src: PDB 1.10.155 (members, kinds, accessors, SetNull, SetNumber, Assign, assignment)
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
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                union V1U
                {
                    long VInt;
                    unsigned long VUInt;
                    Object* VObj;
                    Class* VClass;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return (KindType)(Flags & 0x1f); }   // the kind bits
                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }
                Object* GetObject() const { return value.VS._1.VObj; }
                const Class& AsClass() const { return *value.VS._1.VClass; }

                void SetNull();
                void SetNumber(double number);
                void Assign(const Value& other);

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, GetClassTraits, GetClassTraitsObject, IsObject)
            class VM
            {
            public:
                const ClassTraits::Traits& GetClassTraits(const Value& value) const;
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
                bool IsObject(const ClassTraits::Traits& traits) const { return &traits == &GetClassTraitsObject(); }

                uint8_t unknown000[0x1d8];
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            namespace ClassTraits
            {
                bool Traits::CoerceValue(const Value& value, Value& result) const
                {
                    // primitives coerce to their own type and to Object; integers also to Number
                    VM& vm = GetVM();
                    const BuiltinTraitsType type = GetTraitsType();

                    switch (value.GetKind())
                    {
                    case Value::kUndefined:
                        result.SetNull();
                        break;
                    case Value::kInt:
                        if (!vm.IsObject(*this) && type != Traits_Number && type != Traits_SInt)
                        {
                            return false;
                        }
                        result.SetNumber(value.AsInt());
                        break;
                    case Value::kUInt:
                        if (!vm.IsObject(*this) && type != Traits_Number && type != Traits_UInt)
                        {
                            return false;
                        }
                        result.SetNumber(value.AsUInt());
                        break;
                    case Value::kThunk:
                    case Value::kVTableInd:
                        if (!vm.IsObject(*this) && type != Traits_Function)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kBoolean:
                        if (!vm.IsObject(*this) && type != Traits_Boolean)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kNumber:
                        if (!vm.IsObject(*this) && type != Traits_Number)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kString:
                        if (!vm.IsObject(*this) && type != Traits_String)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kNamespace:
                        if (!vm.IsObject(*this) && type != Traits_Namespace)
                        {
                            return false;
                        }
                        result = value;
                        break;
                    case Value::kFunction:
                    case Value::kObject:
                    case Value::kThunkFunction:
                        if (value.GetObject())
                        {
                            const Traits& other = vm.GetClassTraits(value);
                            if (IsParentTypeOf(other))
                            {
                                result = value;
                            }
                            else
                            {
                                return false;
                            }
                        }
                        else
                        {
                            result = value;
                        }
                        break;
                    case Value::kThunkClosure:
                    case Value::kVTableIndClosure:
                        result = value;
                        break;
                    case Value::kClass:
                        if (IsParentTypeOf(value.AsClass().GetClassTraits()))
                        {
                            result = value;
                        }
                        else
                        {
                            return false;
                        }
                        break;
                    default:
                        break;
                    }

                    return true;
                }
            }
        }
    }
}
}   // namespace f4m_142085360

// @f4 0x142085e10
namespace f4m_142085e10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    void* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0xac];
    int mac; // +0xac
    int mb0; // +0xb0
    uint8_t padb4[0x14];
    int mc8; // +0xc8
    uint8_t padcc[0x14];
    int me0; // +0xe0
    unsigned char me4; // +0xe4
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void* vf20();
};

void FUN_14209e170(void*, int, int);
void FUN_14226f730(void*, unsigned char);
void FUN_14226f800(void*, unsigned char);

void* FUN_142085e10(Object* apArg1, Object4* apArg2)
{
    if (apArg1->m10->m28 != 0)
    {
        FUN_14226f800(apArg1->m10->m28, 1);
        FUN_14226f730(apArg1->m10->m28, 1);
    }
    if (apArg1->m10->m20->me4 > 0)
    {
        apArg1->m10->m20->me0 = 0xa;
    }
    else
    {
        Object3* value5 = apArg1->m10->m20;
        FUN_14209e170(apArg1->m10->m20, 0, 0 + 2);
        int value7 = value5->mc8;
        value5->mb0 = 0;
        value5->mac = value7;
    }
    void* result4 = apArg2->vf20();
    apArg1->m20 = result4;
    return result4;
}
}   // namespace f4m_142085e10

// @f4 0x142085fd0
namespace f4m_142085fd0 {
struct CopyTarget_142085fd0
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct CopySource_142085fd0
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

void FUN_14210ebf0(void* ptr);

void FUN_142085fd0(CopyTarget_142085fd0* target, CopySource_142085fd0* source)
{
    if (target == 0)
        return;
    target->unk00 = source->unk00;
    if (source->unk08 != 0)
        FUN_14210ebf0(source->unk08);
    target->unk08 = source->unk08;
}
}   // namespace f4m_142085fd0
