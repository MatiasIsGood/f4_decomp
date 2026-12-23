// src/f4staging/f4blk_1420e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1420e90b0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e90b0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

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

    struct AllocInfo
    {
        AllocInfo(unsigned statId = 0) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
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
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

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
        typedef T ValueType;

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

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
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

            namespace InstanceTraits
            {
                class Traits
                {
                };
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class Value;
            class Object;

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Array;
                }
            }

            class ValueStack;

            namespace Impl
            {
                class SparseArray
                {
                public:
                    void Pick(ValueStack& vs, UPInt num);

                    UPInt Length;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PushBack(const Value& v);

                Value* pCurrent;
            };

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
                InstanceTraits::Traits& GetITraitsNumber() const;
                void exec_newarray(unsigned long arr_size);
                InstanceTraits::fl::Array& GetITraitsArray() const;

                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                char unk18[0x18];
                MemoryHeap* pHeap;
                char unk38[8];
                ValueStack OpStack;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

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
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                enum PickValueType
                {
                    PickValue
                };

                // takes over other's reference without an AddRef
                Value(Value& other, PickValueType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
                Value(const Pickable<Object>& v) : Flags(kObject), Bonus(0) { value = VU((RefCounted*)v.GetPtr()); }
                Value(Object* v) : Flags(kObject), Bonus(0)
                {
                    value.VS.VObj1 = (RefCounted*)v;
                    if (v)
                        value.VS.VObj1->AddRef();
                }
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                Object* GetObject() const { return (Object*)value.VS.VObj1; }
                void SetBool(bool v);

                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(RefCounted* o) { VS.VObj1 = o; }

                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    // stand-in: only the allocation fields are reached here
                    class Array : public InstanceTraits::Traits
                    {
                    public:
                        void* Alloc() const
                        {
                            const AllocInfo info(337);
                            return pVM->pHeap->Alloc(MemSize, &info);
                        }

                        char unk00[0x68];
                        unsigned MemSize;
                        char unk6c[0x14];
                        VM* pVM;
                    };
                }
            }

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

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
    
                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

            }

            inline void ValueStack::PushBack(const Value& v)
            {
                ++pCurrent;
                new (pCurrent) Value(v);
            }

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the sparse array is reached here
                    class Array : public Object
                    {
                        friend class AS3::VM;

                    protected:
                        Array(InstanceTraits::Traits& t);

                    public:
                        char unk30[0x10];
                        Impl::SparseArray SA;
                    };
                }
            }

            // stand-in: the VM's builtin class traits reached here
            struct VMArrayTraitsTable
            {
                char unk00[0x218];
                ClassTraits::Traits* TraitsArray;
            };

            inline InstanceTraits::fl::Array& VM::GetITraitsArray() const
            {
                return static_cast<InstanceTraits::fl::Array&>(reinterpret_cast<const VMArrayTraitsTable*>(this)->TraitsArray->GetInstanceTraits());
            }

            // src: PC_PDB_2019 0x1420e90b0
            void VM::exec_newarray(unsigned long arr_size)
            {
                InstanceTraits::fl::Array& itr = GetITraitsArray();
                Instances::fl::Array* arr = new (itr.Alloc()) Instances::fl::Array(itr);
                arr->SA.Pick(OpStack, arr_size);
                OpStack.PushBack(Value(Pickable<Object>(arr)));
            }
        }
    }
}
}   // namespace f4m_1420e90b0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e9230
#pragma push_macro("SF_INLINE")
namespace f4m_1420e9230 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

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

    struct AllocInfo
    {
        AllocInfo(unsigned statId = 0) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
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
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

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
        typedef T ValueType;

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

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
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

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void vf00();

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                void* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            class Class;
            class VM;

            namespace InstanceTraits
            {
                // stand-in: the allocation fields and the lazily created class object
                class Traits : public RefCountBaseGC<328>
                {
                public:
                    virtual void vf08();
                    virtual void vf10();
                    virtual void vf18();
                    virtual void vf20();
                    virtual void vf28();
                    virtual void vf30();
                    virtual void vf38();
                    virtual void vf40();
                    virtual void vf48();
                    virtual void InitConstructor();

                    Class& GetConstructor() const
                    {
                        if (!pConstructor)
                            const_cast<Traits*>(this)->InitConstructor();
                        return *pConstructor;
                    }
                    void* Alloc() const;

                    char unk28[0x40];
                    unsigned MemSize;
                    char unk6c[0x14];
                    VM* pVM;
                    Class* pConstructor;
                };
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class Value;
            class Object;

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Catch;
                }
            }

            class ValueStack;
            class VMAbcFile;

            namespace Abc
            {
                class MethodBodyInfo
                {
                public:
                    class ExceptionInfo;
                };
            }

            namespace Classes
            {
                namespace fl
                {
                    class Catch;
                }
            }

            namespace Impl
            {
                class SparseArray
                {
                public:
                    void Pick(ValueStack& vs, UPInt num);

                    UPInt Length;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PushBack(const Value& v);

                Value* pCurrent;
            };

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
                InstanceTraits::Traits& GetITraitsNumber() const;
                void exec_newcatch(VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e);
                Classes::fl::Catch& GetClassCatch() const;

                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                char unk18[0x18];
                MemoryHeap* pHeap;
                char unk38[8];
                ValueStack OpStack;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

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
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                enum PickValueType
                {
                    PickValue
                };

                // takes over other's reference without an AddRef
                Value(Value& other, PickValueType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
                Value(const Pickable<Object>& v) : Flags(kObject), Bonus(0) { value = VU((RefCounted*)v.GetPtr()); }
                Value(Object* v) : Flags(kObject), Bonus(0)
                {
                    value.VS.VObj1 = (RefCounted*)v;
                    if (v)
                        value.VS.VObj1->AddRef();
                }
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                Object* GetObject() const { return (Object*)value.VS.VObj1; }
                void SetBool(bool v);

                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(RefCounted* o) { VS.VObj1 = o; }

                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Catch : public InstanceTraits::Traits
                    {
                    };
                }
            }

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

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
    
                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

            }

            inline void ValueStack::PushBack(const Value& v)
            {
                ++pCurrent;
                new (pCurrent) Value(v);
            }

            inline void* InstanceTraits::Traits::Alloc() const
            {
                const AllocInfo info(337);
                return pVM->pHeap->Alloc(MemSize, &info);
            }

            class Class
            {
            };

            namespace Classes
            {
                namespace fl
                {
                    class Catch : public Class
                    {
                    public:
                        SPtr<InstanceTraits::fl::Catch> MakeInstanceTraits(VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e);
                    };
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    class Catch : public Object
                    {
                        friend class AS3::VM;

                    protected:
                        Catch(InstanceTraits::Traits& t);
                    };
                }
            }

            // stand-in: the VM's builtin class traits reached here
            struct VMCatchTraitsTable
            {
                char unk00[0x228];
                ClassTraits::Traits* TraitsCatch;
            };

            inline Classes::fl::Catch& VM::GetClassCatch() const
            {
                return static_cast<Classes::fl::Catch&>(reinterpret_cast<const VMCatchTraitsTable*>(this)->TraitsCatch->GetInstanceTraits().GetConstructor());
            }

            // src: PC_PDB_2019 0x1420e9230
            void VM::exec_newcatch(VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e)
            {
                Instances::fl::Catch* obj;
                {
                    SPtr<InstanceTraits::fl::Catch> itr = GetClassCatch().MakeInstanceTraits(file, e);
                    InstanceTraits::fl::Catch& tr = *itr;
                    obj = new (tr.Alloc()) Instances::fl::Catch(tr);
                }
                OpStack.PushBack(Value(Pickable<Object>(obj)));
            }
        }
    }
}
}   // namespace f4m_1420e9230
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e9350
namespace f4m_1420e9350 {
namespace Scaleform { template <class T> struct ArrayDataDH; namespace GFx { namespace AS3 {
class Value; class VMFile; class VM; class Tracer; struct Multiname; struct InstanceInfo;
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
namespace Code { enum OpCode; }
} } }
__declspec(noalias) void FUN_1420cbf50(void* array, const void* pheapAddr, unsigned __int64 newSize);
__declspec(noalias) void FUN_1420c6890(Scaleform::GFx::AS3::Value* v);
Scaleform::GFx::AS3::Instances::fl::Namespace* FUN_1420a78f0(Scaleform::GFx::AS3::VMFile* file, unsigned __int64 nsIndex);
const Scaleform::GFx::AS3::ClassTraits::Traits* FUN_1420cc3a0(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VMFile& file, const Scaleform::GFx::AS3::Multiname& mn);
const Scaleform::GFx::AS3::ClassTraits::Traits* FUN_1420ae2b0(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VMFile& file, const Scaleform::GFx::AS3::InstanceInfo& ii);
bool FUN_1420b52e0(const Scaleform::GFx::AS3::Instances::fl::Namespace& ns);
void FUN_1420c2d80(Scaleform::GFx::AS3::Tracer* tracer, int op, unsigned __int64 v);

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* p);
};

class NewOverrideBase2 {};
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T>
struct ArrayDataDH
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    MemoryHeap* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) { FUN_1420cbf50(this, pheapAddr, newSize); }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = Size;
        ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
            T* p = Data + oldSize;
            for (unsigned __int64 count = newSize - oldSize; count; --count, ++p)
                ::new (p) T();
        }
    }

    void PopBack(unsigned __int64 count) { Resize(Size - count); }
    void PopBack() { Resize(Size - 1); }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(pHeap, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }

namespace ClassTraits { class Traits; }
namespace InstanceTraits { class Traits; }

class RefCountBaseGC
{
public:
    void* vtbl;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int RefCount;

    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};

struct StringNode
{
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    unsigned int RefCount;
};

struct WeakProxy
{
    int RefCount;
};


class Value
{
public:
    enum KindType { kUndefined = 0, kClassTraits = 9, kString = 10 };

    Value() : Flags(0), pWeakProxy(0) {}
    Value(const ClassTraits::Traits* ctr, unsigned int nullType) : Flags(((nullType & 0xfffffff7) << 5) | kClassTraits), pWeakProxy(0)
    {
        value.VS._1 = (void*)ctr;
    }
    Value(const Value& other)
    {
        value.VS._1 = other.value.VS._1;
        Flags = other.Flags;
        pWeakProxy = other.pWeakProxy;
        value.VS._2 = other.value.VS._2;
        int kind = other.Flags & 0x1f;
        if (kind > 9)
        {
            bool weak = ((other.Flags >> 9) & 1) != 0;
            if (weak)
                ++other.pWeakProxy->RefCount;
            else
            {
                switch (kind)
                {
                case kString:
                    ++((StringNode*)value.VS._1)->RefCount;
                    break;
                case 11: case 12: case 13: case 14: case 15:
                    ((RefCountBaseGC*)value.VS._1)->AddRef();
                    break;
                case 16: case 17:
                    if (value.VS._2)
                        ((RefCountBaseGC*)value.VS._2)->AddRef();
                    break;
                }
            }
        }
    }
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            bool weak = ((Flags >> 9) & 1) != 0;
            if (weak)
            {
                if (--pWeakProxy->RefCount == 0)
                    DAT_146577eb0->Free(pWeakProxy);
            }
            else
                ReleaseInternal();
        }
    }
    void ReleaseInternal() { FUN_1420c6890(this); }

    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        struct { void* _1; void* _2; } VS;
    } value;
};

struct NamespaceInfo { int Ind; int unk04; unsigned __int64 unk08; };
struct Multiname { int NamespaceInd; int unk04; unsigned __int64 unk08; };

struct InstanceInfo
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    int NameInd;
};

struct AbcFile
{
    char unk00[0xb0];
    Multiname* Multinames;
    char unkb8[0x128 - 0xb8];
    InstanceInfo** Instances;
};

class VM;

class VMFile
{
public:
    Instances::fl::Namespace& GetInternedNamespace(unsigned __int64 nsIndex) { return *FUN_1420a78f0(this, nsIndex); }

    char unk00[0x28];
    VM* pVM;
    char unk30[0x98 - 0x30];
    AbcFile* pAbc;
};

class ClassTraits::Traits
{
public:
    char unk00[0xc8];
    InstanceTraits::Traits* pInstanceTraits;
};

class VM
{
public:
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Multiname& mn) { return FUN_1420cc3a0(this, file, mn); }
    const ClassTraits::Traits* GetUserDefinedTraits(VMFile& file, const InstanceInfo& ii) { return FUN_1420ae2b0(this, file, ii); }

    char unk00[0x1d8];
    ClassTraits::Traits* TraitsClassClass;
    char unk1e0[0x10];
    ClassTraits::Traits* TraitsNumber;
    ClassTraits::Traits* TraitsBoolean;
    ClassTraits::Traits* TraitsInt;
    ClassTraits::Traits* TraitsUint;
};

inline bool IsScaleformGFx(const Instances::fl::Namespace& ns) { return FUN_1420b52e0(ns); }

struct CallFrame
{
    char unk00[0x28];
    VMFile* pFile;
};

namespace Code { enum OpCode { op_newclass = 0x58 }; }

class Tracer
{
public:
    void PushNewOpCode(Code::OpCode op, unsigned __int64 v) { FUN_1420c2d80(this, op, v); }

    char unk00[0x20];
    CallFrame* pCF;

    VMFile& GetFile() const { return *pCF->pFile; }
    VM& GetVM() const { return *pCF->pFile->pVM; }
};

namespace TR {

inline bool IsNotNullable(VM& vm, const ClassTraits::Traits* ctr)
{
    InstanceTraits::Traits* itr = ctr->pInstanceTraits;
    return itr == vm.TraitsInt->pInstanceTraits || itr == vm.TraitsUint->pInstanceTraits ||
           itr == vm.TraitsBoolean->pInstanceTraits || itr == vm.TraitsNumber->pInstanceTraits;
}

class State : public NewOverrideBase2
{
public:
    void exec_newclass(unsigned long v);

    Tracer& GetTracer() const { return *pTracer; }
    VMFile& GetFile() const { return pTracer->GetFile(); }
    VM& GetVM() const { return pTracer->GetVM(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }

    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDataDH<Value> Registers;
    ArrayDataDH<Value> OpStack;
    ArrayDataDH<Value> ScopeStack;
};

// src: PC_PDB_2019 0x1420e9350
void State::exec_newclass(unsigned long v)
{
    GetTracer().PushNewOpCode(Code::op_newclass, v);
    OpStack.PopBack(1);

    VMFile& file = GetFile();
    const InstanceInfo& ii = *file.pAbc->Instances[v];
    const Multiname& mn = file.pAbc->Multinames[ii.NameInd];
    const ClassTraits::Traits* ctr = IsScaleformGFx(file.GetInternedNamespace(mn.NamespaceInd))
        ? GetVM().Resolve2ClassTraits(file, mn)
        : GetVM().GetUserDefinedTraits(file, ii);
    if (!ctr)
        ctr = GetVM().TraitsClassClass;

    VM& vm = GetVM();
    PushOp(Value(ctr, IsNotNullable(vm, ctr) ? 0 : 2));
}

} } } }
}   // namespace f4m_1420e9350

// @f4 0x1420e9c90
namespace f4m_1420e9c90 {
// src: PC_PDB_2019 0x1420e9c90 (function name, parameter name, the locals name and value)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* where, int lineOffset)
                {
                    _mm_prefetch(static_cast<const char*>(where) + lineOffset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class Item>
                static void PrefetchObj(const Item* object)
                {
                    switch ((sizeof(Item) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(object, 7 * 32);
                    case 6:
                        Prefetch(object, 6 * 32);
                    case 5:
                        Prefetch(object, 5 * 32);
                    case 4:
                        Prefetch(object, 4 * 32);
                    case 3:
                        Prefetch(object, 3 * 32);
                    case 2:
                        Prefetch(object, 2 * 32);
                    case 1:
                        Prefetch(object, 1 * 32);
                    case 0:
                        Prefetch(object, 0);
                    }
                }
            };
        }

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Elem, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        Elem& operator[](unsigned __int64 at) { return Data[at]; }
        const Elem& operator[](unsigned __int64 at) const { return Data[at]; }

        Elem* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (class template, member pV, the constructor from a pointer, GetPtr)
    template <class Held>
    class Pickable
    {
    public:
        explicit Pickable(Held* object) : pV(object) {}

        Held* GetPtr() const { return pV; }
        Held* operator->() const { return pV; }

        Held* pV;
    };

    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: PDB 1.10.155 (members, the node with its manager)
    template <class Elem, int Id>
    struct AllocatorLH;

    // src: PDB 1.10.155 (struct template of the hash node: members First and Second, the nested reference with its
    // constructors, GetHash and the conversion to the key, the node's constructors, assignment from a reference,
    // comparison, CalcHash, GetHash and the hash functors)
    template <class Elem, class Mapped, class HashFn>
    struct HashNode
    {
        Elem First;
        Mapped Second;

        struct NodeRef
        {
            const Elem* pFirst;
            const Mapped* pSecond;

            NodeRef(const Elem& first, const Mapped& second) : pFirst(&first), pSecond(&second) {}
            NodeRef(const NodeRef& from) : pFirst(from.pFirst), pSecond(from.pSecond) {}

            UPInt GetHash() const { return HashFn()(*pFirst); }
            operator const Elem&() const { return *pFirst; }
        };

        HashNode(const HashNode& from) : First(from.First), Second(from.Second) {}
        HashNode(const NodeRef& from) : First(*from.pFirst), Second(*from.pSecond) {}

        void operator=(const NodeRef& from)
        {
            First = *from.pFirst;
            Second = *from.pSecond;
        }

        template <class Query>
        bool operator==(const Query& query) const { return First == query; }

        template <class Query>
        static UPInt CalcHash(const Query& query) { return HashFn()(query); }
        UPInt GetHash() const { return HashFn()(First); }

        struct NodeHashF
        {
            template <class Query>
            UPInt operator()(const Query& query) const { return query.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class Query>
            UPInt operator()(const Query& query) const { return HashNode<Elem, Mapped, HashFn>::CalcHash(query); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash: members, the copy constructor,
    // the constructor from a node reference, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Elem, class HashFn>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        Elem Value;

        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& from) : NextInChain(from.NextInChain), HashValue(from.HashValue), Value(from.Value) {}
        HashsetCachedNodeEntry(const typename Elem::NodeRef& nodeRef, SPInt chainNext) : NextInChain(chainNext), Value(nodeRef) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt) const { return HashValue; }
        void SetCachedHash(UPInt hash) { HashValue = hash; }
    };

    // src: PDB 1.10.155 (class template: Set, CheckExpand, findIndexCore, add, E, setRawCapacity, the table header type
    // and the member pTable)
    template <class Elem, class HashFn, class AltHashFn, class Alloc, class EntryT>
    class HashSetBase
    {
    public:
        template <class NodeRefT>
        void Set(void* pmemAddr, const NodeRefT& key)
        {
            UPInt keyHash = HashFn()(key);
            SPInt found = (SPInt)-1;

            if (pTable != 0)
                found = findIndexCore(key, keyHash & pTable->SizeMask);

            if (found >= 0)
            {
                E(found).Value = key;
            }
            else
            {
                add(pmemAddr, key, keyHash);
            }
        }

        void CheckExpand(void* pmemAddr)
        {
            if (pTable == 0)
            {
                setRawCapacity(pmemAddr, 8);
            }
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            {
                setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
            }
        }

    private:
        template <class Query>
        SPInt findIndexCore(const Query& wanted, UPInt homePos) const
        {
            UPInt pos = homePos;
            const EntryT* entry = &E(pos);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != pos))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == homePos && entry->Value == wanted)
                    return pos;

                pos = entry->NextInChain;
                if (pos == (UPInt)-1)
                    break;

                entry = &E(pos);
            }

            return -1;
        }

        template <class NodeRefT>
        void add(void* pmemAddr, const NodeRefT& key, UPInt hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            SPInt home = hashValue;
            EntryT* homeEntry = &(E(home));

            if (homeEntry->IsEmpty())
            {
                new (homeEntry) EntryT(key, -1);
            }
            else
            {
                SPInt vacant = home;
                do
                {
                    vacant = (vacant + 1) & pTable->SizeMask;
                } while (!E(vacant).IsEmpty());

                EntryT* vacantEntry = &E(vacant);

                if (homeEntry->GetCachedHash(pTable->SizeMask) == (UPInt)home)
                {
                    // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                    new (vacantEntry) EntryT(*homeEntry);

                    homeEntry->Value = key;
                    homeEntry->NextInChain = vacant;
                }
                else
                {
                    // The occupant belongs to another chain: the link to it is moved to the vacant entry
                    SPInt walk = homeEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* link = &E(walk);
                        if (link->NextInChain == home)
                        {
                            new (vacantEntry) EntryT(*homeEntry);
                            link->NextInChain = vacant;
                            break;
                        }
                        walk = link->NextInChain;
                    }

                    homeEntry->Value = key;
                    homeEntry->NextInChain = -1;
                }
            }

            homeEntry->SetCachedHash(hashValue);
        }

        EntryT& E(UPInt pos)
        {
            return *(((EntryT*)(pTable + 1)) + pos);
        }
        const EntryT& E(UPInt pos) const
        {
            return *(((EntryT*)(pTable + 1)) + pos);
        }

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        TableType* pTable;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class EntryT>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, EntryT>
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, EntryT> BaseType;

        template <class NodeRefT>
        void Set(const NodeRefT& ref)
        {
            BaseType::Set(this, ref);
        }
    };

    // src: PDB 1.10.155 (member, Set)
    template <class Elem, class Mapped, class HashFn, class Alloc, class HashNodeType, class EntryT, class ContainerT>
    class Hash
    {
    public:
        void Set(const Elem& item, const Mapped& mapped)
        {
            typename HashNodeType::NodeRef entry(item, mapped);

            mHash.Set(entry);
        }

        ContainerT mHash;
    };

    template <class Elem, class Mapped, class HashFn, int Id, class HashNodeType, class EntryT>
    class HashLH
        : public Hash<Elem, Mapped, HashFn, AllocatorLH<Elem, Id>, HashNodeType, EntryT,
                      HashSet<HashNodeType, typename HashNodeType::NodeHashF, typename HashNodeType::NodeAltHashF,
                              AllocatorLH<Elem, Id>, EntryT> >
    {
    };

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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty,
        // GetHashFlags, GetHash); the hash is the low 24 bits of the node's flags (a literal, the PDB lacks the enumerator)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            unsigned GetHashFlags() const { return pNode->HashFlags; }
            unsigned GetHash() const { return GetHashFlags() & 0xffffff; }

        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, operator==, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& from) : ASConstString(from.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& from) { AssignNode(from.pNode); }
            bool operator==(const ASString& with) const { return pNode == with.pNode; }

            // the library forces this member inline
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class Multiname;
            class AbsoluteIndex;
            class VMAbcFile;
            struct TypeInfo;

            namespace Abc
            {
                struct TraitInfo;
            }

            class Class;
            class VSBase;
            namespace ClassTraits
            {
                class Traits;
            }
            namespace InstanceTraits
            {
                class Traits;
            }

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class Value;
                template <typename Pointee> friend class SPtr;

            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
                SPtr(Pickable<Pointee> pick) : pObject(pick.GetPtr()) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(Pointee* object);

                SPtr& operator=(Pointee* object) { return SetPtr(object); }

                Pointee* GetPtr() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                    else if (pObject)
                        pObject->Release();
                }

            public:
                Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool succeeded) : Result(succeeded) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
            // weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
            // AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef, GetUndefined)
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

                __forceinline Value() : Flags(0), Bonus() {}

                static const Value& GetUndefined();
                __forceinline Value(const Value& source)
                    : Flags(source.Flags)
                    , Bonus(source.Bonus)
                    , value(source.value)
                {
                    source.AddRef();
                }
                Value(VSBase& stack);
                explicit Value(Object* object);
                // the object of a pickable pointer taken over without a new reference
                template <class Owned>
                Value(Pickable<Owned> owned) : Flags(0) { PickUnsafe(owned); }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType kind) { return kind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const Value& other);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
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
                    VU() {}
                    VU(ASStringNode* node) { VS._1.VStr = node; }
                    VU(Object* object) { VS._1.VObj = object; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                template <class Owned>
                void PickUnsafe(Pickable<Owned> owned) { PickUnsafe(owned.GetPtr()); }
                void PickUnsafe(Object* object);
                __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 at) : Index(at) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the attribute enumeration, the bit fields and members)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 0x10
                };

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair)
            class Slots
            {
            public:
            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (enumeration and the enumerator of the qualified-name traits)
            enum BuiltinTraitsType
            {
                Traits_QName = 12
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd, Flags, TraitsType and pVM, GetVM, Alloc);
            // the members between are gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:

                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[8];
                unsigned int MemSize;
                unsigned char unknown06c[4];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM, the nested
            // DynAttrsKey, AddDynamicSlotValuePair, members DynAttrs and pUserDataHolder)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }


                // src: PDB 1.10.155 (struct, members Flags and Name, the constructor, GetName)
                struct DynAttrsKey
                {
                    DynAttrsKey(const ASString& attrName, unsigned long attrFlags) : Flags(attrFlags), Name(attrName) {}

                    struct HashFunctor
                    {
                        UPInt operator()(const DynAttrsKey& attr) const { return attr.Name.GetHash(); }
                    };

                    bool operator==(const DynAttrsKey& with) const { return Name == with.Name; }

                    const ASString& GetName() const { return Name; }

                    unsigned long Flags;
                    ASString Name;
                };

                typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2,
                               HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                                                      HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>::NodeHashF> >
                    DynAttrsType;

                virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                void AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone);

                struct UserDataHolder;

                SPtr<Traits> pTraits;
                DynAttrsType DynAttrs;
                UserDataHolder* pUserDataHolder;
            };

            // src: PDB 1.10.155 (class, base, the placement new and its delete)
            class Instance : public Object
            {
            public:
                static void* operator new(size_t, void* ptr) { return ptr; }
                static void operator delete(void*, void*) {}
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, the constructor from the traits)
                    class Object : public Instance
                    {
                        friend class AS3::VM;

                    protected:
                        Object(InstanceTraits::Traits& traits);
                    };
                }
            }

            namespace Instances
            {
                namespace fl
                {
                }
            }

            // The object a value holds, with a reference taken
            // src: PC_PDB_2019 0x14207db20 (function name)
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            // src: PC_PDB_2019 0x14207dac0 (function name)
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }


            // src: PC_PDB_2019 0x14207dae0 (function name)
            // @f4-second-body 0x14207dae0
            // A reference taken on whatever the value's kind holds
            void Value::AddRefInternal() const
            {
                switch (GetKind())
                {
                case kString:
                    AddRefString();
                    break;
                case kNamespace:
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    AddRefObject();
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    AddRefClosure();
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go and the value cleared to undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Release0, PushBack)
            class VSBase
            {
                friend class Value;

            public:
                void Release0() { --pCurrent; }
                __forceinline void PushBack(const Value& item)
                {
                    ++pCurrent;
                    new(pCurrent) Value(item);
                }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // the top value of the stack moves into the new value, and the stack drops it
            __forceinline Value::Value(VSBase& stack)
                : Flags(stack.pCurrent->Flags)
                , Bonus(stack.pCurrent->Bonus)
                , value(stack.pCurrent->value)
            {
                stack.Release0();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members MHeap, OpStack and TraitsObject, GetITraitsObject, GetClassTraitsObject,
            // MakeObject, exec_newobject); the members between are gaps
            class VM
            {
            public:
                InstanceTraits::Traits& GetITraitsObject() const { return GetClassTraitsObject().GetInstanceTraits(); }
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
                Pickable<Instances::fl::Object> MakeObject() const;

                void exec_newobject(unsigned long arg_count);

                unsigned char unknown000[0x30];
                MemoryHeap* const MHeap;
                unsigned char unknown038[8];
                ValueStack OpStack;
                unsigned char unknown060[0x178];
                SPtr<ClassTraits::fl::Object> TraitsObject;
                unsigned char unknown1e0[0xf0];
            };

            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
            // @f4-second-body 0x142080fd0
            // written after the Scaleform GFx 4.3 source
            // The other value copied in, the old one let go first
            void Value::Assign(const Value& other)
            {
                if (&other != this)
                {
                    Release();
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x142080150 (function name)
            // @f4-second-body 0x142080150
            // Memory for an instance of these traits, from the machine's heap (statistics id 337, a literal: the PDB lacks
            // the enumerator)
            void* Traits::Alloc() const
            {
                const AllocInfo allocId(337, 0, 0);

                return GetVM().MHeap->Alloc(MemSize, &allocId);
            }

            // src: PC_PDB_2019 0x1420b78a0 (function name)
            // @f4-second-body 0x1420b78a0
            // written after the Scaleform GFx 4.3 source
            Pickable<Instances::fl::Object> VM::MakeObject() const
            {
                InstanceTraits::Traits& traits = GetITraitsObject();

                return Pickable<Instances::fl::Object>(new(traits.Alloc()) Instances::fl::Object(traits));
            }

            // src: PC_PDB_2019 0x14207c120 (function name, parameter names)
            // @f4-second-body 0x14207c120
            // A dynamic property added or set; a property that must not be enumerated carries the key's first flag bit (0x1, a
            // literal: the PDB lacks the enumerator)
            void Object::AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a)
            {
                unsigned int keyFlags = a == SlotInfo::aDontEnum ? 0x1 : 0;

                DynAttrs.Set(DynAttrsKey(prop_name, keyFlags), v);
            }

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420be410
            // The object taken over as the value's object, with no reference added
            void Value::PickUnsafe(Object* object)
            {
                SetKind(kObject);
                value = object;
            }

            // src: PC_PDB_2019 0x1420e9c90 (function name, parameter name, the locals name and value)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_newobject(unsigned long arg_count)
            {
                Pickable<Instances::fl::Object> created = MakeObject();

                for (unsigned long done = 0; done < arg_count; ++done)
                {
                    Value value(OpStack);
                    Value name(OpStack);

                    created->AddDynamicSlotValuePair(name.AsString(), value);
                }

                OpStack.PushBack(created);
            }
        }
    }
}
}   // namespace f4m_1420e9c90

// @f4 0x1420e9fd0
namespace f4m_1420e9fd0 {
namespace Scaleform {

struct MemoryHeap
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Free(void* memory);
};

template <int Stat>
class NewOverrideBase {};

struct ArrayDefaultPolicy;
template <class T, int Stat>
struct AllocatorDH;

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;

    __declspec(noalias) void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
};

template <class T, class Allocator, class Policy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, Policy>
{
    typedef T ValueType;
    MemoryHeap* pHeap;

    __forceinline void Resize(unsigned __int64 newSize)
    {
        const unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
            T* entry = this->Data + oldSize;
            for (unsigned __int64 count = newSize - oldSize; count; --count, ++entry)
                ::new (entry) T();
        }
    }
};

template <class DataType>
class ArrayBase
{
public:
    typedef typename DataType::ValueType ValueType;

    __declspec(noalias) ValueType Pop();
    __forceinline void PopBack() { Data.Resize(Data.Size - 1); }

    template<class Source>
    __forceinline void PushBack(const Source& value)
    {
        Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
        ::new (Data.Data + Data.Size - 1) ValueType(value);
    }

private:
    DataType Data;
};

namespace GFx { namespace AS3 { class VM; } }

}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

class Traits;
namespace ClassTraits { class Traits; }
namespace InstanceTraits { class Traits; }
namespace TR { class State; }

struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    unsigned int RefCount;
};

class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    unsigned char RefCountBase[0x20];
    unsigned int RefCount;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum KindType { kUndefined = 0, kInstanceTraits = 8, kClassTraits = 9, kString = 10 };
    enum { KindMask = 0x1f, WeakShift = 9, TraceNullShift = 5, TraceNullMask = 0x3e0 };
    enum { FirstDirectRefKind = 11, LastDirectRefKind = 15, FirstClosureKind = 16, LastClosureKind = 17 };
    enum TraceNullType { NotNull = 0, Null = 1, MaybeNull = 2 };

    Value() : Flags(kUndefined), pWeakProxy(0) {}
    Value(const InstanceTraits::Traits* traits, TraceNullType nullType)
        : Flags(((nullType & ~8u) << TraceNullShift) | kInstanceTraits), pWeakProxy(0)
    {
        Payload.First = traits;
    }
    Value(const ClassTraits::Traits* traits, TraceNullType nullType)
        : Flags(((nullType & ~8u) << TraceNullShift) | kClassTraits), pWeakProxy(0)
    {
        Payload.First = traits;
    }

    // Q14: Non-null trace results use the copy order of the traced operand stack.
    struct TraceCopy
    {
        explicit TraceCopy(const Value& other) : Source(other) {}
        const Value& Source;
    };

    __forceinline explicit Value(const TraceCopy& copy)
    {
        const Value& other = copy.Source;
        memcpy(&Payload.First, &other.Payload.First, sizeof(Payload.First));
        Flags = other.Flags;
        memcpy(&Payload.Second, &other.Payload.Second, sizeof(Payload.Second));
        pWeakProxy = other.pWeakProxy;
        other.AddRef();
    }

    __forceinline Value(const Value& other)
    {
        Flags = other.Flags;
        pWeakProxy = other.pWeakProxy;
        memcpy(&Payload.Second, &other.Payload.Second, sizeof(Payload.Second));
        memcpy(&Payload.First, &other.Payload.First, sizeof(Payload.First));
        other.AddRef();
    }

    __forceinline void AddRef() const
    {
        const int kind = GetKind();
        if (kind > kClassTraits)
        {
            if (IsWeak())
                ++pWeakProxy->RefCount;
            else
            {
                switch (kind)
                {
                case kString:
                    ++((ASStringNode*)Payload.First)->RefCount;
                    break;
                case FirstDirectRefKind:
                case FirstDirectRefKind + 1:
                case FirstDirectRefKind + 2:
                case FirstDirectRefKind + 3:
                case LastDirectRefKind:
                    if (Payload.First)
                        ((RefCountBaseGC*)Payload.First)->AddRef();
                    break;
                case FirstClosureKind:
                case LastClosureKind:
                    if (Payload.Second)
                        ((RefCountBaseGC*)Payload.Second)->AddRef();
                    break;
                }
            }
        }
    }

    ~Value()
    {
        if (GetKind() > kClassTraits)
        {
            if (IsWeak())
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
            }
            else
                ReleaseInternal();
        }
    }

    __forceinline void ReleaseOperand(unsigned int flags, KindType kind)
    {
        if (kind > kClassTraits)
        {
            if (static_cast<unsigned char>(flags >> WeakShift) & 1)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
            }
            else
                ReleaseInternal();
        }
    }

    unsigned int GetFlags() const { return Flags; }
    static KindType DecodeKind(unsigned int flags) { return static_cast<KindType>(flags & KindMask); }

    void SetTraceNullType(TraceNullType type)
    {
        Flags = (Flags & ~static_cast<unsigned int>(TraceNullMask)) | ((type & ~8u) << TraceNullShift);
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & KindMask); }
    bool IsWeak() const { return ((Flags >> WeakShift) & 1) != 0; }
    Traits* GetTraits() const { return (Traits*)Payload.First; }

private:
    __declspec(noalias) void ReleaseInternal();

    unsigned int Flags;
    WeakProxy* pWeakProxy;
    struct ValuePayload
    {
        const void* First;
        const void* Second;
    } Payload;
};

class Traits
{
public:
    enum TraitsType { Traits_Array = 10 };

    TraitsType GetTraitsType() const { return Type; }
    bool IsInstanceTraits() const { return !(Flags & 0x20); }
    bool IsDynamic() const { return (Flags & 1) != 0; }

private:
    unsigned char TraitsState[0x70];
    unsigned char Flags;
    unsigned char TypeState[7];
    TraitsType Type;
};

class ClassTraits::Traits : public AS3::Traits
{
public:
    unsigned char ClassState[0xc8 - sizeof(AS3::Traits)];
    InstanceTraits::Traits* pInstanceTraits;

    const InstanceTraits::Traits* GetInstanceTraits() const { return pInstanceTraits; }
};

class VM
{
public:
    __declspec(noalias) Traits& GetValueTraits(const Value& value) const;

    unsigned char VMState[0x1d0];
    ClassTraits::Traits* TraitsClass;
    ClassTraits::Traits* TraitsClassClass;
    unsigned char BuiltinTraits[0x208 - 0x1e0];
    ClassTraits::Traits* TraitsUInt;
    ClassTraits::Traits* TraitsString;
    unsigned char RemainingTraits[0x270 - 0x218];
    Traits* TraitsVoid;
};

class VMFile
{
public:
    unsigned char FileState[0x28];
    VM* pVM;
};

struct CallFrame
{
    unsigned char FrameState[0x28];
    VMFile* pFile;
};

namespace Abc { namespace Code { enum OpCode { op_nextname = 0x1e }; } }

class Tracer
{
public:
    VM& GetVM() const { return *pCF->pFile->pVM; }
    const VMFile& GetFile() const { return *pCF->pFile; }

private:
    friend class TR::State;
    __declspec(noalias) void PushNewOpCode(Abc::Code::OpCode op);

    unsigned char TracerState[0x20];
    CallFrame* pCF;
};

namespace TR {

class State : public NewOverrideBase<2>
{
public:
    void exec_nextname();

private:
    typedef ArrayBase<ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> > ValueArray;

    Tracer& GetTracer() const { return *pTracer; }
    VM& GetVM() const { return pTracer->GetVM(); }

    __forceinline static Traits* GetValueTraits(Tracer& tracer, const Value& object, Value::KindType kind)
    {
        Traits* traits;
        switch (kind)
        {
        case Value::kUndefined:
            traits = tracer.GetVM().TraitsVoid;
            break;
        case Value::kInstanceTraits:
            traits = object.GetTraits();
            break;
        case Value::kClassTraits:
            traits = object.GetTraits();
            break;
        default:
            traits = &tracer.GetVM().GetValueTraits(object);
            break;
        }
        if (traits)
        {
            const VMFile& file = tracer.GetFile();
            const VM* vm = file.pVM;
            if (traits == vm->TraitsClass)
                traits = vm->TraitsClassClass;
        }
        return traits;
    }

    template<class Source>
    __forceinline void PushOp(const Source& value) { OpStack.PushBack(value); }

    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ValueArray Registers;
    ValueArray OpStack;
    ValueArray ScopeStack;
    unsigned __int64 RegistersAlive[2];
};

static_assert(sizeof(Value) == 0x20, "Value layout");
static_assert(sizeof(State) == 0x88, "Trace state layout");

// src: PC_PDB_2019 0x1420e9fd0
void State::exec_nextname()
{
    OpStack.PopBack();
    // Q14: Keep the popped kind and flags available for the final release.
    __declspec(align(8)) unsigned char storage[sizeof(Value)];
    ::new (storage) Value(OpStack.Pop());
    Value& obj = *reinterpret_cast<Value*>(storage);
    const unsigned int flags = obj.GetFlags();
    const Value::KindType kind = Value::DecodeKind(flags);
    Tracer& tracer = GetTracer();
    const Traits* traits = GetValueTraits(tracer, obj, kind);
    tracer.PushNewOpCode(Abc::Code::op_nextname);

    if (traits->GetTraitsType() == Traits::Traits_Array && traits->IsInstanceTraits())
        PushOp(Value(GetVM().TraitsClassClass->GetInstanceTraits(), Value::MaybeNull));
    else if (traits->IsDynamic())
        PushOp(Value::TraceCopy(Value(GetVM().TraitsUInt->GetInstanceTraits(), Value::NotNull)));
    else
        PushOp(Value(GetVM().TraitsString->GetInstanceTraits(), Value::MaybeNull));

    obj.ReleaseOperand(flags, kind);
}

} } } }
}   // namespace f4m_1420e9fd0
