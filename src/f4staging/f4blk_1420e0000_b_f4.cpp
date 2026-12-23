// src/f4staging/f4blk_1420e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420eb750
namespace f4m_1420eb750 {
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
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    // src: Scaleform SDK (class shape)
    class Value {
    public:
        enum KindType { kUndefined = 0, kInt = 2, kThunkClosure = 9 };

        Value() : Flags(kUndefined), Bonus(nullptr) {}
        Value(int v) : Flags(kInt), Bonus(nullptr) { value.VInt = v; }
        Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
        {
            if ((Flags & 0x1f) > kThunkClosure)
                AddRefInternal();
        }

        void AddRefInternal();

        union ValueData {
            int VInt;
            struct {
                void* p0;
                void* p1;
            } Pair;
        };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        ValueData value;     // 10
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_pushbyte = 0x24 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_pushbyte(long v);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;  // 38
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420eb750
void TR::State::exec_pushbyte(long v)
{
    pTracer->PushNewOpCode(Abc::Code::op_pushbyte, v);
    PushOp(Value(static_cast<int>(static_cast<signed char>(v))));
}
}   // namespace f4m_1420eb750

// @f4 0x1420eb810
namespace f4m_1420eb810 {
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
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    namespace InstanceTraits {
        class Traits;
    }

    // src: Scaleform SDK (class shape)
    class Value {
    public:
        enum KindType { kUndefined = 0, kNumber = 4, kInstanceTraits = 8, kThunkClosure = 9 };

        Value() : Flags(kUndefined), Bonus(nullptr) {}
        Value(double v) : Flags(kNumber), Bonus(nullptr) { value.VNumber = v; }
        Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
        {
            if ((Flags & 0x1f) > kThunkClosure)
                AddRefInternal();
        }

        void AddRefInternal();

        union ValueData {
            double VNumber;
            struct {
                void* p0;
                void* p1;
            } Pair;
        };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        ValueData value;     // 10
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_pushdouble = 0x2f };
        }
    }

    namespace TR {
        class State;
    }

    namespace InstanceTraits {
        class Traits;
    }

    // Reasoned layouts: only the members this unit reads.
    namespace ClassTraits {
        class Traits {
        public:
            InstanceTraits::Traits& GetInstanceTraits() const { return *pInstanceTraits; }

            char pad00[0xc8];
            InstanceTraits::Traits* pInstanceTraits;  // C8
        };
    }

    class VM {
    public:
        ClassTraits::Traits& GetClassTraitsBoolean() const { return *pTraitsBoolean; }

        char pad00[0x1f0];
        ClassTraits::Traits* pTraitsBoolean;  // 1F0
    };

    namespace Abc {
        // src: PC_PDB_2019 (class and member names)
        class ConstPool {
        public:
            double GetDouble(UPInt ind) const;
        };

        // Reasoned layout: the file's constant pool.
        class File {
        public:
            const ConstPool& GetConstPool() const { return Const_Pool; }

            char pad00[0x28];
            ConstPool Const_Pool;  // 28
        };
    }

    class VMAbcFile {
    public:
        const Abc::File& GetAbcFile() const { return *pFile; }

        char pad00[0x28];
        VM* pVM;           // 28
        char pad30[0x98 - 0x30];
        Abc::File* pFile;  // 98
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMAbcFile* pFile;  // 28
    };

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCodeNumber(Abc::Code::OpCode op, double arg);

        // Reasoned chain: the tracer's call frame -> its file -> the VM.
        VMAbcFile& GetFile() const { return *pCallFrame->pFile; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_pushdouble(long v);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;  // 38
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420eb810
void TR::State::exec_pushdouble(long v)
{
    const double d = pTracer->GetFile().GetAbcFile().GetConstPool().GetDouble(v);
    pTracer->PushNewOpCodeNumber(Abc::Code::op_pushdouble, d);
    PushOp(Value(d));
}
}   // namespace f4m_1420eb810

// @f4 0x1420eba00
namespace f4m_1420eba00 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name).  Free is vtable slot 12.
class MemoryHeap {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p);  // 60
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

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

    struct WeakProxy {
        int RefCount;
    };

    class Value {
    public:
        enum KindType { kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };

        ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        void Release()
        {
            if (IsRefCounted()) {
                if (IsWeakRef()) {
                    WeakProxy* pProxy = Bonus.pWeakProxy;
                    if (--pProxy->RefCount == 0)
                        DAT_146577eb0->Free(pProxy);
                } else {
                    FUN_1420c6890();
                }
            }
        }

        void FUN_1420c6890();  // Value::ReleaseInternal

        unsigned int Flags;  // 00
        union {
            WeakProxy* pWeakProxy;
        } Bonus;             // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Instances {
        namespace fl {
            class Namespace;
        }
    }

    // Value::Value(Instances::fl::Namespace&) (not bound in the shared symbol map); returns this.
    Value* FUN_142167f10(Value* apThis, Instances::fl::Namespace& ns);

    // src: PC_PDB_2019 (class and member names)
    class VMFile {
    public:
        Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMFile* pFile;  // 28
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_pushnamespace = 0x31 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);

        VMFile& GetFile() const { return *pCallFrame->pFile; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_pushnamespace(unsigned long v);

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

// src: PC_PDB_2019 0x1420eba00
void TR::State::exec_pushnamespace(unsigned long v)
{
    pTracer->PushNewOpCode(Abc::Code::op_pushnamespace, v);
    Value kNamespace;
    PushOp(*FUN_142167f10(&kNamespace, pTracer->GetFile().GetInternedNamespace(v)));
}
}   // namespace f4m_1420eba00

// @f4 0x1420ebf20
#pragma push_macro("SF_INLINE")
namespace f4m_1420ebf20 {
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

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        template <class CRef>
        __declspec(noalias) void Set(void* pmemAddr, const CRef& key);

        void* pTable;
    };

    template <class C, class HashF, class AltHashF = HashF, int SID = 2, class Entry = HashsetEntry<C, HashF> >
    class HashSetLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
    {
    public:
        typedef HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry> BaseType;

        template <class CRef>
        void Set(const CRef& key) { BaseType::Set(this, key); }
    };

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

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            char unk00[0x68];
            ASStringNode NullStringNode;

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
                InstanceTraits::Traits& GetITraitsNumber() const;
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

                explicit Value(const ASString& v) : Flags(kString), Bonus(0), value((RefCounted*)v.pNode)
                {
                    if (v.pNode == &v.pNode->pManager->NullStringNode)
                        SetNull();
                    else
                        v.pNode->AddRef();
                }
                void SetKind(KindType k) { Flags = (Flags & ~0x1Fu) | k; }
                void SetNull()
                {
                    value = VU((RefCounted*)0);
                    SetKind(kObject);
                }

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
                        op_pushstring = 0x2c
                    };
                }
            }

            namespace Abc
            {
                class StringView
                {
                public:
                    __declspec(noalias) StringDataPtr ToStringDataPtr() const;

                    const char* pData;
                };

                // stand-in: only the constant-pool strings are reached here
                class File
                {
                public:
                    const StringView& GetStringView(UInt32 ind) const { return Strings[ind]; }

                    char unk00[0x68];
                    StringView* Strings;
                };
            }

            class ASStringNodePtrHashFunc
            {
            };

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }
                const Abc::File& GetAbcFile() const { return *pAbcFile; }
                ASString GetInternedString(UInt32 ind)
                {
                    const StringDataPtr s = GetAbcFile().GetStringView(ind).ToStringDataPtr();
                    ASString str = GetVM().GetStringManager().CreateString(s.ToCStr(), s.GetSize());
                    IntStrings.Set(str.GetNode());
                    return str;
                }

                char unk00[0x28];
                VM* pVM;
                char unk30[0x60];
                HashSetLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, 340> IntStrings;
                Abc::File* pAbcFile;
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
                    void exec_pushstring(SInt32 v);

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420ebf20
                void State::exec_pushstring(SInt32 v)
                {
                    VMAbcFile& file = GetFile();
                    const StringDataPtr s = file.GetAbcFile().GetStringView(v).ToStringDataPtr();
                    const ASString str = GetVM().GetStringManager().CreateString(s.ToCStr(), s.GetSize());
                    file.IntStrings.Set(str.GetNode());
                    GetTracer().PushNewOpCode(Abc::Code::op_pushstring, (UPInt)str.GetNode());
                    PushOp(Value(str));
                }
            }
        }
    }
}
}   // namespace f4m_1420ebf20
#pragma pop_macro("SF_INLINE")
