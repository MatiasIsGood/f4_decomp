// src/f4staging/f4blk_1422b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422bf010
namespace f4m_1422bf010 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bf010(const ArrayDH<T>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Append_1422bf010(
    const Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>& other)
{
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < other.Data.Size; ++i) {
        V.PushBack(other.Data.Data[i]);
    }
}
}   // namespace f4m_1422bf010

// @f4 0x1422bf0d0
namespace f4m_1422bf0d0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void AddRefWeakRef() const;
public:
    
    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    void AddRefInternal() const;
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
};
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bf0d0(const VectorBase<Value>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Append_1422bf0d0(const VectorBase<Value>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace f4m_1422bf0d0

// @f4 0x1422bf1e0
namespace f4m_1422bf1e0 {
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

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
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

                void Assign(const ASString& v);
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

            // stand-in: only the fields reached here
            class ArrayBase
            {
            public:
                virtual void vf00();

                // ThrowRangeError is folded into ThrowSecurityError in the symbol map
                bool CheckFixed() const
                {
                    if (Fixed)
                    {
                        VM& vm = VMRef;
                        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
                    }
                    return !Fixed;
                }

                bool Fixed;
                VM& VMRef;
            };

            template <class T>
            class VectorBase : public ArrayBase
            {
            public:
                void Append(const ArrayDH<T, 2, ArrayDefaultPolicy>& arr);

                ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
            };

            // src: PC_PDB_2019 0x1422bf1e0
            template <>
            void VectorBase<Value>::Append(const ArrayDH<Value, 2, ArrayDefaultPolicy>& arr)
            {
                if (!CheckFixed())
                    return;
                for (UPInt i = 0; i < arr.GetSize(); ++i)
                    ValueA.PushBack(arr[i]);
            }
        }
    }
}
}   // namespace f4m_1422bf1e0

// @f4 0x1422bf2f0
namespace f4m_1422bf2f0 {
// src: PC_PDB_2019 0x1422bf2f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, IsParentTypeOf)
                class Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };
            }

            // src: PDB 1.10.155 (class, the error record, the error identifiers, the throw methods, GetClassTraits); the
            // members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the type check and fixed vector errors)
                enum ErrorID
                {
                    eCheckTypeFailedError = 0x40a,
                    eVectorFixedError = 0x466
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                // the map names these two calls ThrowSecurityError and ThrowUninitializedError (the PDB: ThrowRangeError and
                // ThrowTypeError); the shared map's names are what the checker binds
                void ThrowSecurityError(const Error& e);
                void ThrowUninitializedError(const Error& e);

                const ClassTraits::Traits& GetClassTraits(const Value& v) const;

            private:
                unsigned char unknown000[0x2d0];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (class, members Length and ValueA, GetSize, At); the members are gaps
                class SparseArray
                {
                public:
                    unsigned __int64 GetSize() const { return Length; }
                    const Value& At(unsigned __int64 index) const;

                private:
                    unsigned __int64 Length;
                    unsigned char unknown008[0x60];
                };
            }

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountCollector;

            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x18];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (class, base, member SA, GetSize, At)
                    class Array : public Object
                    {
                    public:
                        unsigned __int64 GetSize() const { return SA.GetSize(); }
                        const Value& At(unsigned __int64 index) const { return SA.At(index); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (class, members Fixed and VMRef, the virtual slots, the check and append methods)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }
                bool GetFixed() const { return Fixed; }

                // Check data type compatibility.
                CheckResult OfCorrectType(const Value& v, const ClassTraits::Traits& tr) const
                {
                    return tr.IsParentTypeOf(GetVM().GetClassTraits(v));
                }

                CheckResult OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;
                CheckResult CheckFixed() const;
                CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

                virtual unsigned long GetArraySize() const = 0;
                virtual void GetValue(unsigned long, Value&) const = 0;
                virtual void GetValueUnsafe(unsigned long, Value&) const = 0;

                void Append(const Instances::fl::Array& arr, const ClassTraits::Traits& tr);

            protected:
                virtual void PushBackValueUnsafe(const Value& v) = 0;

            private:
                bool Fixed;
                VM& VMRef;
            };

            // src: PC_PDB_2019 0x1422cb150 (function name, parameter names)
            // @f4-second-body 0x1422cb150
            // every element of the array has to be of a type the given class traits are a parent of
            CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
            {
                for (unsigned position = 0; position < arr.GetSize(); ++position)
                {
                    const Value& item = arr.At(position);

                    if (!OfCorrectType(item, tr))
                        return false;
                }

                return true;
            }

            // src: PC_PDB_2019 0x1422c07e0 (function name)
            // @f4-second-body 0x1422c07e0
            // a fixed-length vector cannot grow: the range error is raised and the check fails
            CheckResult ArrayBase::CheckFixed() const
            {
                if (GetFixed())
                    GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));

                return !GetFixed();
            }

            // src: PC_PDB_2019 0x1422c0660 (function name, parameter names)
            // @f4-second-body 0x1422c0660
            // a wrong element type raises the type error and fails the check
            CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
            {
                bool passed = true;

                if (!OfCorrectType(arr, tr))
                {
                    VM& machine = GetVM();

                    machine.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, machine));

                    passed = false;
                }

                return passed;
            }

            // written after the Scaleform GFx 4.3 source's structure: every element of the array is appended once the vector is
            // not fixed and every element has the right type
            void ArrayBase::Append(const Instances::fl::Array& arr, const ClassTraits::Traits& tr)
            {
                if (!CheckFixed() || !CheckCorrectType(arr, tr))
                    return;

                for (unsigned __int64 position = 0; position < arr.GetSize(); ++position)
                    PushBackValueUnsafe(arr.At(position));
            }
        }
    }
}
}   // namespace f4m_1422bf2f0

// @f4 0x1422bf7d0
namespace f4m_1422bf7d0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VM
            {
            public:
                enum ErrorID
                {
                    eCheckTypeFailedError = 1034,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                void ThrowSecurityError(const Error& e);
                void ThrowUninitializedError(const Error& e);
            };

            class Value
            {
            public:
                Value() : Flags(0), Bonus(0) {}
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned long Flags;
                void* Bonus;
                void* value[2];
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt GetSize() const { return Length; }
                    const Value& At(UPInt ind) const;

                    UPInt Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[7];
                    };

                    class Array : public Object
                    {
                    public:
                        UPInt GetSize() const { return SA.GetSize(); }
                        const Value& At(UPInt ind) const { return SA.At(ind); }

                        Impl::SparseArray SA;
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    virtual void vf00();
                    virtual void vf08();
                    virtual void vf10();
                    virtual void vf18();
                    virtual void vf20();
                    virtual void vf28();
                    virtual void vf30();
                    virtual void vf38();
                    virtual void vf40();
                    virtual void vf48();
                    virtual void vf50();
                    virtual bool Coerce(const Value& value, Value& result) const;
                };
            }

            class ArrayBase
            {
            public:
                virtual ~ArrayBase();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void PushBack(const Value& v);

                VM& GetVM() const { return VMRef; }
                bool CheckFixed() const
                {
                    if (Fixed)
                    {
                        VM& vm = GetVM();
                        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
                    }
                    return !Fixed;
                }

                void AppendCoerce(const Instances::fl::Array& arr, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PC_PDB_2019 0x1422bf7d0
            void ArrayBase::AppendCoerce(const Instances::fl::Array& arr, const ClassTraits::Traits& tr)
            {
                if (!CheckFixed())
                    return;
                const UPInt size = arr.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    Value r;
                    if (!tr.Coerce(arr.At(i), r))
                        return GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                    PushBack(r);
                }
            }
        }
    }
}
}   // namespace f4m_1422bf7d0

// @f4 0x1422bfde0
namespace f4m_1422bfde0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x210];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422bfde0 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422bfde0 {
    VecInst_1422bfde0* pObject;
    VecSPtr_1422bfde0(VecInst_1422bfde0* p) : pObject(p) {}
    ~VecSPtr_1422bfde0() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422bfde0>* FUN_1422cab60(Scaleform::Pickable<VecInst_1422bfde0>* out, void* instTraits);

struct VecClass_1422bfde0 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422bfde0
void VecClass_1422bfde0::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422bfde0> pk;
                VecSPtr_1422bfde0 v(FUN_1422cab60(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422bfde0

// @f4 0x1422bff60
namespace f4m_1422bff60 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x1f8];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422bff60 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422bff60 {
    VecInst_1422bff60* pObject;
    VecSPtr_1422bff60(VecInst_1422bff60* p) : pObject(p) {}
    ~VecSPtr_1422bff60() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422bff60>* FUN_1422cac00(Scaleform::Pickable<VecInst_1422bff60>* out, void* instTraits);

struct VecClass_1422bff60 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422bff60
void VecClass_1422bff60::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422bff60> pk;
                VecSPtr_1422bff60 v(FUN_1422cac00(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422bff60
