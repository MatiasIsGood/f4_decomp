// src/f4staging/f4blk_1420e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1420e80b0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e80b0 {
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
        virtual void vf50();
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
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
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
                class Traits;
            }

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
                InstanceTraits::Traits& GetITraitsBoolean() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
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

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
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

            // stand-in: only the Boolean class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f0];
                ClassTraits::Traits* TraitsBoolean;
            };

            inline InstanceTraits::Traits& VM::GetITraitsBoolean() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsBoolean->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_istype = 0xb2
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
                void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg);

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
                    void exec_istype(unsigned long mn_index);

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    UPInt BCP;
                    UPInt OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e80b0
                void State::exec_istype(unsigned long mn_index)
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_istype, mn_index);
                    OpStack.Back().Assign(Value(GetVM().GetITraitsBoolean()));
                }
            }
        }
    }
}
}   // namespace f4m_1420e80b0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e8160
namespace f4m_1420e8160 {
// src: PC_PDB_2019 0x1420e8160 (Scaleform/GFx/AS3/AS3_All.cpp)
// VM::exec_istype: the istype opcode. Run-time multinames are refused; otherwise the class named by the multiname
// is resolved and the value on top of the operand stack is replaced by whether it is of that type.

namespace Scaleform {
namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct TypeInfo;

extern const TypeInfo DAT_142ebdf70;   // the AS3 error class thrown here

namespace Abc {

enum MultinameKind
{
};

// src: PC_PDB_2019 (Abc::Multiname)
class Multiname
{
public:
    int GetKind() const { return Kind & 3; }
    bool IsNameLate() const { return ((unsigned)Kind >> 2) & 1; }
    bool IsRunTime() const { return GetKind() == 1 && !IsNameLate(); }

    long Ind;              // 00
    long NextIndex;        // 04
    long NameIndex;        // 08
    MultinameKind Kind;    // 0c
};

} // namespace Abc

namespace ClassTraits {
class Traits;
}

class VMFile;

// src: Scaleform SDK (AS3::Value, the member used here)
class Value
{
public:
    void SetBool(bool v);
};

// src: Scaleform SDK (AS3::ValueStack, the top pointer)
class ValueStack
{
public:
    Value& Top0() { return *pCurrent; }

    Value* pCurrent;   // 00
};

// src: PC_PDB_2019 (AS3::VM, the members used here)
class VM
{
public:
    enum ErrorID
    {
        eClassNotFoundError = 1014,
        eIllegalOpMultinameError = 1078
    };

    // src: Scaleform SDK (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;              // 00
        ASString Message;    // 08
    };

    virtual ~VM();

    void exec_istype(VMFile& file, const Abc::Multiname& mn);

    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    bool Initialized;        // 08
    bool InDestructor;       // 09
    bool LoadingAbcFile;     // 0a
    void* StringManagerRef;  // 10
    void* GC;                // 18
    void* UI;                // 20
    int InInitializer;       // 28
    void* MHeap;             // 30
    void* XMLSupport_;       // 38
    ValueStack OpStack;      // 40
};

// src: PC_PDB_2019 0x1420e8160
void VM::exec_istype(VMFile& file, const Abc::Multiname& mn)
{
    if (mn.IsRunTime())
        return ThrowErrorInternal(Error(eIllegalOpMultinameError, *this), DAT_142ebdf70);

    Value& value = OpStack.Top0();
    const ClassTraits::Traits* ctr = Resolve2ClassTraits(file, mn);
    if (ctr == 0)
        return ThrowErrorInternal(Error(eClassNotFoundError, *this), DAT_142ebdf70);

    value.SetBool(IsOfType(value, *ctr));
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e8160

// @f4 0x1420e8230
namespace f4m_1420e8230 {
namespace Scaleform {

class MemoryHeap {
public:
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
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;
};

namespace AS3 {

struct TypeInfo {
    uint8_t unk00;
};

}
}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace ClassTraits {
class Traits;
}

class VM;

struct WeakProxy {
    int32_t RefCount;
};

class Class {
public:
    const ClassTraits::Traits& GetClassTraits() const { return *pTraits; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ClassTraits::Traits* pTraits;
};

class Value {
public:
    void SetBool(bool v);

private:
    friend class VM;
    void ReleaseInternal();

public:
    uint32_t Flags;
    uint32_t Pad04;
    WeakProxy* Bonus;
    Class* VClass;
    void* Value2;
};

struct StackRead1 {
    Value Arg1;
    Value* Top;
};

class ValueStack {
public:
    Value* pCurrent;
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x411
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {
            ASStringNode* node = Message;
            if (--node->RefCount == 0) {
                node->ReleaseNode();
            }
        }

        uint64_t ID;
        ASStringNode* Message;
    };

    virtual ~VM();
    void exec_istypelate();
    bool IsOfType(const Value& v, const ClassTraits::Traits& c) const;

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    void ThrowTypeError(const Error& e) {
        ThrowErrorInternal(e, DAT_142ebdf70);
    }

    uint64_t pad08[7];
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420e8230
void VM::exec_istypelate()
{
    Value* cur = OpStack.pCurrent;
    uint32_t flags = cur->Flags;
    WeakProxy* bonus = cur->Bonus;
    Class* cls = cur->VClass;
    void* value2 = cur->Value2;

    StackRead1 stack;
    stack.Arg1.Flags = flags;
    Value* top = cur - 1;
    stack.Arg1.Bonus = bonus;
    stack.Arg1.VClass = cls;
    stack.Arg1.Value2 = value2;
    OpStack.pCurrent = top;
    stack.Top = top;

    if ((flags & 0x1f) == 13) {
        const ClassTraits::Traits& tr = cls->GetClassTraits();
        top->SetBool(IsOfType(*top, tr));
    } else {
        ThrowTypeError(Error(eCheckTypeFailedError, *this));
    }

    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            if (--bonus->RefCount == 0) {
                DAT_146577eb0->Free(bonus);
            }
        } else {
            stack.Arg1.ReleaseInternal();
        }
    }
}

}}}
}   // namespace f4m_1420e8230

// @f4 0x1420e8410
#pragma push_macro("SF_INLINE")
namespace f4m_1420e8410 {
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
        virtual void vf50();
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
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pReserved;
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
                void exec_lessequals();
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                char unk18[0x20];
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
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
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
                void SetBool(bool v);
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

            enum Boolean3
            {
                undefined3,
                true3,
                false3
            };

            __declspec(noalias) CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);
            __declspec(noalias) CheckResult Add(StringManager& sm, Value& result, const Value& l, const Value& r);

            // the two topmost operands: the top one is moved out, the result goes into the one below
            struct ReadValueRef
            {
                ReadValueRef(VM& vm) : ArgValue(vm.OpStack.Top0(), Value::PickValue), ArgRef(*--vm.OpStack.pCurrent) {}

                Value ArgValue;
                Value& ArgRef;
            };

            // src: PC_PDB_2019 0x1420e8410
            void VM::exec_lessequals()
            {
                ReadValueRef args(*this);
                Boolean3 result = undefined3;
                if (AbstractLessThan(result, args.ArgValue, args.ArgRef))
                    args.ArgRef.SetBool(result == false3);
            }
        }
    }
}
}   // namespace f4m_1420e8410
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e84c0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e84c0 {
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
        virtual void vf50();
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
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pReserved;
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
                void exec_lessthan();
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                char unk18[0x20];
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
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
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
                void SetBool(bool v);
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

            enum Boolean3
            {
                undefined3,
                true3,
                false3
            };

            __declspec(noalias) CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);
            __declspec(noalias) CheckResult Add(StringManager& sm, Value& result, const Value& l, const Value& r);

            // the two topmost operands: the top one is moved out, the result goes into the one below
            struct ReadValueRef
            {
                ReadValueRef(VM& vm) : ArgValue(vm.OpStack.Top0(), Value::PickValue), ArgRef(*--vm.OpStack.pCurrent) {}

                Value ArgValue;
                Value& ArgRef;
            };

            // src: PC_PDB_2019 0x1420e84c0
            void VM::exec_lessthan()
            {
                ReadValueRef args(*this);
                Boolean3 result = undefined3;
                if (AbstractLessThan(result, args.ArgRef, args.ArgValue))
                    args.ArgRef.SetBool(result == true3);
            }
        }
    }
}
}   // namespace f4m_1420e84c0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e8a20
namespace f4m_1420e8a20 {
// src: PC_PDB_2019 0x1420e8a20

namespace Scaleform
{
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
    virtual void vf50();
    virtual void vf58();
    virtual void Free(void* ptr);
};

class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
};

namespace UTF8Util
{
    __int64 GetByteIndex(__int64 index, const char* putf8str, __int64 length);
}

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        long RefCount;
        char Data[1];

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::pGlobalHeap->Free(this);
        }
    };

    unsigned __int64 HeapTypeBits;

    String(const char* pdata);
    ~String()
    {
        DataDesc* pdata = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        pdata->Release();
    }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace ASUtils
{
    unsigned long SkipWhiteSpace(const String& str);
}

namespace NumberUtil
{
    double POSITIVE_INFINITY();
    double POSITIVE_ZERO();
    double StringToDouble(const char* str, unsigned long strLen, unsigned long* offset);
    double StringToInt(const char* str, unsigned long strLen, long radix, unsigned long* offset);
}

namespace AS3
{
class StringManager;
class FlashUI;
class XMLSupport;
class Value;
class Object;
class Namespace;

template <int Stat>
class RefCountBaseGC
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int RefCount;

    void AddRef() const
    {
        const_cast<RefCountBaseGC*>(this)->RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }

    void Release() const
    {
        if ((RefCount & 0x3FFFFFu) != 0)
        {
            const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Memory::pGlobalHeap->Free(this);
    }

    int RefCount;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    void Release0();
};

class ValueStack : public VSBase
{
};

class Value
{
public:
    typedef double Number;

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction2 = 15,
        kMethodIndClosure = 16,
        kVTableIndClosure2 = 17
    };

    union V1U
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        GFx::ASStringNode* VStr;
        Object* VObj;
        Namespace* VNs;
        RefCountBaseGC<328>* VGC;
        void* VPtr;
    };

    union V2U
    {
        RefCountBaseGC<328>* VGC;
        void* VPtr;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VStruct VS;
        Number VNumber;
    };

    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    unsigned int Flags;
    Extra Bonus;
    VU value;

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    Value(VSBase& s);

    ~Value()
    {
        Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1Fu); }
    bool IsRefCounted() const { return GetKind() > kVTableIndClosure; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
            {
                Bonus.pWeakProxy->Release();
                Flags &= ~0x21Fu;
                Bonus.pWeakProxy = 0;
                value.VS._1.VPtr = 0;
                value.VS._2.VPtr = 0;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

    void AddRef() const
    {
        const KindType kind = GetKind();
        if (kind > kVTableIndClosure)
        {
            if (IsWeakRef())
            {
                ++Bonus.pWeakProxy->RefCount;
            }
            else if (kind == kString)
            {
                ++value.VS._1.VStr->RefCount;
            }
            else if (kind > kString)
            {
                if (kind <= kThunkFunction2)
                {
                    if (value.VS._1.VGC)
                        value.VS._1.VGC->AddRef();
                }
                else if (kind <= kVTableIndClosure2)
                {
                    if (value.VS._2.VGC)
                        value.VS._2.VGC->AddRef();
                }
            }
        }
    }

    void Assign(const Value& other);
    void Assign(const GFx::ASString& v);

    inline CheckResult Convert2NumberInline(Number& result) const;

    void SetNumber(Number v);

private:
    CheckResult Convert2NumberInternal(Number& result, KindType kind) const;
    void ReleaseInternal();
};

class Object : public RefCountBaseGC<328>
{
public:
    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
};

class Namespace : public RefCountBaseGC<328>
{
public:
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    GFx::ASString Uri;
};

inline void VSBase::Release0() { --pCurrent; }

inline Value::Value(VSBase& s)
    : Flags(s.pCurrent->Flags)
    , Bonus(s.pCurrent->Bonus)
    , value(s.pCurrent->value)
{
    s.Release0();
}

// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        if (--value.VS._1.VStr->RefCount == 0)
            value.VS._1.VStr->ReleaseNode();
        break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction2:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VPtr) & 1)
            value.VS._1.VPtr = reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(value.VS._1.VPtr) - 1);
        else if (value.VS._1.VGC)
            value.VS._1.VGC->Release();
        break;
    case kMethodIndClosure:
    case kVTableIndClosure2:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VPtr) & 1)
            value.VS._2.VPtr = reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(value.VS._2.VPtr) - 1);
        else if (value.VS._2.VGC)
            value.VS._2.VGC->Release();
        break;
    default:
        break;
    }
}

// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

// @f4-second-body 0x1420873d0
CheckResult Value::Convert2NumberInternal(Number& result, KindType kind) const
{
    if (kind == kString)
    {
        GFx::ASStringNode* pnode = value.VS._1.VStr;
        if (!pnode || pnode->Size == 0)
        {
            result = NumberUtil::POSITIVE_ZERO();
            return true;
        }

        unsigned long offset = 0;
        const unsigned long len = pnode->Size;
        const char* pstr = pnode->pData;
        double d = NumberUtil::StringToDouble(pstr, len, &offset);

        union { double d; unsigned __int64 u; } bits;
        bits.d = d;
        bool isNaN = ((bits.u & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL) && ((bits.u & 0x000FFFFFFFFFFFFFULL) != 0);

        if (isNaN || d == 0.0)
        {
            if (offset == len)
            {
                result = NumberUtil::POSITIVE_ZERO();
                return true;
            }
            if (d == 0.0)
            {
                String tail(pstr + offset);
                unsigned long ws = ASUtils::SkipWhiteSpace(tail);
                __int64 byteIdx = UTF8Util::GetByteIndex(ws, pstr + offset, len - offset);
                if (static_cast<unsigned long>(offset + byteIdx) >= len)
                {
                    result = d;
                    return true;
                }
            }
            d = NumberUtil::StringToInt(pstr, len, 0, &offset);
        }

        String tail(pstr + offset);
        unsigned long ws = ASUtils::SkipWhiteSpace(tail);
        __int64 byteIdx = UTF8Util::GetByteIndex(ws, pstr + offset, len - offset);
        if (static_cast<unsigned long>(offset + byteIdx) < len)
            result = NumberUtil::POSITIVE_INFINITY();
        else
            result = d;
        return true;
    }

    const KindType k = GetKind();
    if (((k >= kObject && k <= kThunkFunction2) || k == kString) && value.VS._1.VPtr == 0)
    {
        result = NumberUtil::POSITIVE_ZERO();
        return true;
    }

    Value v;
    if (k <= kNumber || k == kString)
    {
        v.Assign(*this);
    }
    else if (k == kNamespace)
    {
        v.Assign(value.VS._1.VNs->Uri);
    }
    else if (k == kThunk || k == kThunkClosure || k == kMethodIndClosure || k == kVTableIndClosure2 || value.VS._1.VObj == 0)
    {
        v.Flags = kNumber;
        v.value.VNumber = 0.0;
    }
    else
    {
        if (!value.VS._1.VObj->GetDefaultValueUnsafe(v, Value::hintNumber))
            return false;
    }

    if (!v.Convert2NumberInline(result))
        return false;

    return true;
}

inline CheckResult Value::Convert2NumberInline(Number& result) const
{
    const KindType kind = GetKind();

    switch (kind)
    {
    case kUndefined:
        result = NumberUtil::POSITIVE_INFINITY();
        break;
    case kBoolean:
        result = value.VS._1.VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
        break;
    case kInt:
        result = static_cast<Number>(value.VS._1.VInt);
        break;
    case kUInt:
        result = static_cast<Number>(value.VS._1.VUInt);
        break;
    case kNumber:
        result = value.VNumber;
        break;
    default:
        return Convert2NumberInternal(result, kind);
    }

    return true;
}

template <int N, typename T1, typename T2>
struct SH2;

template <>
struct SH2<1, Value, Value>
{
    SH2(VSBase& s)
        : _2(s)
        , _1(s.pCurrent)
    {
    }

    Value _2;
    Value* _1;
};

class VM
{
public:
    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;

    void exec_multiply();
};

void VM::exec_multiply()
{
    Value::Number right = 0.0;
    Value::Number left;
    SH2<1, Value, Value> stack(OpStack);

    if (stack._1->Convert2NumberInline(left) && stack._2.Convert2NumberInline(right))
        stack._1->SetNumber(left * right);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e8a20

// @f4 0x1420e8f00
namespace f4m_1420e8f00 {
namespace Scaleform {

struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
};

namespace GFx {
namespace AS3 {

namespace Abc {
class MbiInd {
public:
    int32_t Index;
};
}

class VM;

namespace InstanceTraits {
class Traits {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t MemSize;
    uint32_t unk6C;
    uint64_t unk70;
    uint64_t unk78;
    VM* pVM;
};
}

class Instance {
public:
    Instance(InstanceTraits::Traits& t);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class VMFile {
public:
    InstanceTraits::Traits& GetActivationInstanceTraits(Abc::MbiInd mbi_ind);
};

class CallFrame {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    VMFile* pFile;
    Abc::MbiInd MBIIndex;
};

struct Value {
    struct VU {
        Instance* VObject;
        void* V2;
        VU() {}
        VU(Instance* v) : VObject(v) {}
    };
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;

        Value(Instance* v) : Flags(12), Bonus(0) {
        VU tmp(v);
        value = tmp;
    }
    Value(const Value& other) {
        uint32_t f = other.Flags;
        void* b = other.Bonus;
        VU val = other.value;
        value.VObject = val.VObject;
        Flags = f;
        Bonus = b;
        value.V2 = val.V2;
        if (val.VObject) {
            val.VObject->AddRef();
        }
    }
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void FUN_1420c6890(Scaleform::GFx::AS3::Value* v);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ValueStack {
    Value* pCurrent;

    void PushBack(const Value& v) {
        ++pCurrent;
        new (pCurrent) Value(v);
    }
};

class VM {
public:
    virtual ~VM();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* MHeap;
    uint64_t unk38;
    ValueStack OpStack;

    void exec_newactivation(const CallFrame& cf);
};

// src: PC_PDB_2019 0x1420e8f00
void VM::exec_newactivation(const CallFrame& cf) {
    InstanceTraits::Traits& tr = cf.pFile->GetActivationInstanceTraits(cf.MBIIndex);
    AllocInfo info;
    info.StatId = 0x151;
    void* mem = tr.pVM->MHeap->Alloc(tr.MemSize, &info);
    Instance* inst = mem ? new (mem) Instance(tr) : 0;
    Value v(inst);
    OpStack.PushBack(v);
    FUN_1420c6890(&v);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e8f00
