// src/f4staging/f4blk_1420e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x1420ec110
#pragma push_macro("SF_INLINE")
namespace f4m_1420ec110 {
// src: PC_PDB_2019 0x1420ec110
// Scaleform/GFx/AS3/AS3_All.cpp

#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char*   pData;      // 0x00
    char*         pManager;   // 0x08 (null string node lives at +0x68)
    ASStringNode* pNextAlloc; // 0x10
    unsigned int  RefCount;   // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool IsNull() const
    {
        return pNode == reinterpret_cast<ASStringNode*>(pNode->pManager + 0x68);
    }

    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum { kKindMask = 0x1F };
    union V1 { void* pData; ASStringNode* pStr; };
    union V2 { void* pData; };
    struct VStruct
    {
        VStruct(void* p) { _1.pData = p; }
        V1 _1;
        V2 _2;
    };

    SF_INLINE void Construct(const ASString& s)
    {
        if (s.IsNull())
        {
            Flags = (Flags & ~0x13u) | 0xC;
            VS = VStruct(nullptr);
        }
        else
        {
            Flags = (Flags & ~0x15u) | 0xA;
            VS = VStruct(s.pNode);
            VS._1.pStr->AddRef();
        }
    }

    unsigned int Flags;    // 0x00
    unsigned int Bonus;    // 0x04
    void* pWeakProxy;      // 0x08
    VStruct VS;            // 0x10
};

class ValueStack
{
public:
    SF_INLINE void PushBackUndefined()
    {
        ++pCurrent;
        Value& v = *pCurrent;
        v.Flags = 0;
        v.Bonus = 0;
    }
    Value& Top0() { return *pCurrent; }

    Value* pCurrent;  // 0x00
};

class VMFile;

class VM
{
public:
    void exec_pushstring(VMFile& file, unsigned __int64 ind);

    void*      pVTable;            // 0x00
    bool       Initialized;        // 0x08
    bool       InDestructor;       // 0x09
    bool       LoadingAbcFile;     // 0x0A
    void*      pStringManagerRef;  // 0x10
    void*      pGC;                // 0x18
    void*      pUI;                // 0x20
    int        InInitializer;      // 0x28
    void*      MHeap;              // 0x30
    void*      pXMLSupport;        // 0x38
    ValueStack OpStack;            // 0x40
};

void VM::exec_pushstring(VMFile&, unsigned __int64 ind)
{
    // The interned string node arrives in the index slot of the folded body.
    OpStack.PushBackUndefined();
    ASString str(reinterpret_cast<ASStringNode*>(ind));
    OpStack.Top0().Construct(str);
}

}}}
}   // namespace f4m_1420ec110
#pragma pop_macro("SF_INLINE")

// @f4 0x1420ec180
namespace f4m_1420ec180 {
struct EntryDesc
{
    bool enabled;
    uint64_t value;
};

struct Entry
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    EntryDesc desc;
};

struct Arena
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t next40;
};

// Allocates the next 0x20-byte arena entry, clears its header, sets state bit
// 0 and copies a default descriptor into it.
void FUN_1420ec180(Arena* arena)
{
    arena->next40 += 0x20;

    uint64_t* header = reinterpret_cast<uint64_t*>(arena->next40);
    *header = 0;

    Entry* entry = reinterpret_cast<Entry*>(arena->next40);
    entry->flags = (entry->flags & ~0x1Eu) | 1;

    EntryDesc desc;
    desc.enabled = true;
    entry->desc = desc;
}
}   // namespace f4m_1420ec180

// @f4 0x1420ec1c0
namespace f4m_1420ec1c0 {
namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(T* p, const T& src) { ::new (p) T(src); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;          // 00
    size_t Size;      // 08
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;      // 18
};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    void PushBack(const T& val) { Data.PushBack(val); }
    ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
};
namespace GFx { namespace AS3 {
class Value {
public:
    enum { kUInt = 3 };
    explicit Value(uint32_t v) : Flags(kUInt), Bonus(0) { value.VU.UIntValue = v; }
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus) { value.VS = o.value.VS; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    union {
        union { uint32_t UIntValue; } VU;
        struct { void* p1; void* p2; } VS;
    } value;          // 10
};
namespace Abc {
struct ConstPool {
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
    uint32_t* UInts;   // 50
    uint32_t GetUInt(int ind) const { return UInts[ind]; }
};
struct File {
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    ConstPool* pConstPool;   // 98
    const ConstPool& GetConstPool() const { return *pConstPool; }
};
namespace Code { enum OpCode { op_pushuint = 0x2e }; }
}
struct VMAbcFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Abc::File* pFile;   // 28
    const Abc::File& GetAbcFile() const { return *pFile; }
};
struct MethodInfoOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VMAbcFile* pFile;   // 20
};
namespace TR { class State; }
class Tracer {
    friend class TR::State;
private:
    void PushNewOpCode(Abc::Code::OpCode op, uintptr_t arg);
public:
    const VMAbcFile& GetFile() const { return *reinterpret_cast<const MethodInfoOwner*>(this)->pFile; }
};
namespace TR {
class State {
public:
    void exec_pushuint(long v);
    Tracer& GetTracer() const { return *pTracer; }
    void PushOp(const Value& v) { OpStack.PushBack(v); }
    Tracer* pTracer;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;   // 38
};
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ec1c0
void TR::State::exec_pushuint(long v) {
    const uint32_t value = GetTracer().GetFile().GetAbcFile().GetConstPool().GetUInt(v);
    GetTracer().PushNewOpCode(Abc::Code::op_pushuint, value);
    PushOp(Value(value));
}
}   // namespace f4m_1420ec1c0

// @f4 0x1420ec250
namespace f4m_1420ec250 {
struct EntryDesc
{
    uint32_t first;
    uint32_t pad;
    uint64_t second;
};

struct Entry
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    EntryDesc desc;
};

struct Arena
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t next40;
};

// Allocates the next 0x20-byte arena entry, clears its header, sets state bits
// 0-1 and copies a descriptor whose first value comes from the caller.
void FUN_1420ec250(Arena* arena, uint32_t value)
{
    arena->next40 += 0x20;

    uint64_t* header = reinterpret_cast<uint64_t*>(arena->next40);
    *header = 0;

    Entry* entry = reinterpret_cast<Entry*>(arena->next40);
    entry->flags = (entry->flags & ~0x1Cu) | 3;

    EntryDesc desc;
    desc.first = value;
    entry->desc = desc;
}
}   // namespace f4m_1420ec250

// @f4 0x1420ec290
#pragma push_macro("SF_INLINE")
namespace f4m_1420ec290 {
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
            class Value;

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

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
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
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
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
                        op_pushundefined = 0x21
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
                    void exec_pushundefined();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420ec290
                void State::exec_pushundefined()
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_pushundefined);
                    PushOp(Value::GetUndefined());
                }
            }
        }
    }
}
}   // namespace f4m_1420ec290
#pragma pop_macro("SF_INLINE")

// @f4 0x1420ec710
namespace f4m_1420ec710 {
class Allocator_1420ec710
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1420ec710* DAT_146577eb0;

struct Value_1420ec710
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
};

struct Frame_1420ec710
{
    bool flag;
    char pad01[0x87];
};

void FUN_1420c6890(Value_1420ec710* value);

struct Machine_1420ec710
{
    char pad00[0x40];
    Value_1420ec710* top;           // 0x40
    char pad48[0xf0 - 0x48];
    uint64_t frameCount;            // 0xf0
    char padf8[0x108 - 0xf8];
    Frame_1420ec710** frameBlocks;  // 0x108

    void FUN_1420ec710();
};

void FUN_1420851c0(Machine_1420ec710* machine, Value_1420ec710* a, Value_1420ec710* b);

void Machine_1420ec710::FUN_1420ec710()
{
    uint64_t index = frameCount - 1;
    if (frameBlocks[index >> 6][index & 0x3f].flag)
    {
        Value_1420ec710* v = top;
        uint32_t f = v->flags;
        if (Value_1420ec710::Kind(f) > 9)
        {
            if (Value_1420ec710::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    DAT_146577eb0->Free(shared);
                v->flags &= 0xfffffde0;
                v->shared = 0;
                v->second = 0;
                v->third = 0;
            }
            else
            {
                FUN_1420c6890(v);
            }
        }
        --top;
    }
    else
    {
        FUN_1420851c0(this, top, top);
    }
}
}   // namespace f4m_1420ec710

// @f4 0x1420ec7d0
namespace f4m_1420ec7d0 {
// src: PC_PDB_2019 0x1420ec7d0

namespace Scaleform { namespace GFx { namespace AS3 {

class CounterHolder
{
public:
    char     Pad00[0x18];
    volatile unsigned C18;      // 0x18
    unsigned Pad1c;
    volatile unsigned C20;      // 0x20
};

class Value
{
public:
    unsigned Raw;      // 0x00
    unsigned Pad04;
    void*    P08;      // 0x08
    void*    P10;      // 0x10
    void*    P18;      // 0x18
};

class SlotEntry
{
public:
    bool     Occupied; // 0x00
    char     Pad01[0x87];
};

class VM
{
public:
    void*           Pad000[0x40 / 8];
    Value*          pCurrent_;    // 0x40
    char            Pad048[0xf0 - 0x48];
    unsigned __int64 OpCount_;    // 0xf0
    char            Pad0f8[0x108 - 0xf8];
    SlotEntry**     Pages_;       // 0x108

    void exec_returnvoid();
};

}}} // Scaleform::GFx::AS3

extern "C" unsigned DAT_146577d08;
extern "C" void*    DAT_146577d10;
extern "C" void*    DAT_146577d18;
extern "C" void*    DAT_146577d20;
extern "C" unsigned DAT_146577d28;

extern "C" void FUN_142936bcc(void (*fn)());
extern "C" void FUN_142c01110();

void Scaleform::GFx::AS3::VM::exec_returnvoid()
{
    unsigned __int64 i = OpCount_ - 1;
    if (Pages_[i >> 6][i & 0x3f].Occupied)
        return;

    if ((DAT_146577d28 & 1) == 0)
    {
        DAT_146577d28 |= 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(&FUN_142c01110);
    }

    Value* pv = ++pCurrent_;
    if (!pv)
        return;

    pv->Raw = DAT_146577d08;
    pv->P08 = DAT_146577d10;
    pv->P10 = DAT_146577d18;
    pv->P18 = DAT_146577d20;

    unsigned v = DAT_146577d08;
    int kind = (int)(v & 0x1f);
    if (kind <= 9)
        return;

    if ((unsigned char)(v >> 9) & 1)
    {
        ++*(unsigned*)DAT_146577d10;
        return;
    }

    CounterHolder* pc;
    switch (kind)
    {
    case 10:
    {
        CounterHolder* p = (CounterHolder*)DAT_146577d18;
        ++p->C18;
        return;
    }
    case 11: case 12: case 13: case 14: case 15:
        pc = (CounterHolder*)DAT_146577d18;
        break;
    case 16: case 17:
        pc = (CounterHolder*)DAT_146577d20;
        break;
    default:
        return;
    }
    if (pc)
    {
        ++pc->C20;
        pc->C20 &= 0x8fbfffff;
    }
}
}   // namespace f4m_1420ec7d0

// @f4 0x1420ec8e0
namespace f4m_1420ec8e0 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;
extern "C" unsigned long DAT_146577ccc;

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
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    __declspec(noalias) void SetSInt32(long number);
    __declspec(noalias) void SetUInt32(unsigned long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        unsigned long VUInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_rshift();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertShiftCount(Value& right)
{
    unsigned long converted;
    if (right.Convert2UInt32(converted))
    {
        right.SetUInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    ConversionStatus status = ConversionSucceeded;
    if (IsConversionSuccessful(passed) && left.Convert2Int32(converted))
        left.SetSInt32(converted);
    else
        status = ConversionFailed;
    return status;
}

template <class T>
struct OperandView
{
    T& Reference;
    const bool Passed;
    OperandView(T& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    T& Get() const { return Reference; }
};

template <class T>
__forceinline OperandView<T> SelectOperand(T& normal, T& fallback, bool flag)
{
    const OperandView<T> operand(normal, flag);
    if (operand.Succeeded())
        return OperandView<T>(operand.Get(), flag);
    return OperandView<T>(fallback, flag);
}

// src: PC_PDB_2019 0x1420ec8e0
void VM::exec_rshift()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertShiftCount(right);
    const unsigned long shift =
        SelectOperand(right.value.VUInt, DAT_146577ccc, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long& operand =
        SelectOperand(left.value.VInt, DAT_146577cc8, IsConversionSuccessful(passed)).Get();
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        operand >>= shift & 0x1f;
}

} } }
}   // namespace f4m_1420ec8e0

// @f4 0x1420ecb90
namespace f4m_1420ecb90 {
void FUN_1420c2d80(void *arg0, uint32_t arg1, uint32_t arg2);
void FUN_1420cbf50(void *array, void *allocator, uint64_t newSize);

struct Elem1420ecb90 {
    uint32_t field0;
    uint32_t pad4;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
};

struct Array1420ecb90 {
    Elem1420ecb90 *data; // 0x00
    uint64_t size;       // 0x08
    uint64_t capacity;   // 0x10
    void *allocator;     // 0x18
};

struct Obj1420ecb90 {
    void *field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    Array1420ecb90 array38;
};

void FUN_1420ecb90(Obj1420ecb90 *obj, uint32_t arg1)
{
    Array1420ecb90 *arr;
    uint64_t oldSize;
    uint64_t newSize;

    FUN_1420c2d80(obj->field00, 0x6f, arg1);
    arr = &obj->array38;
    oldSize = arr->size;
    newSize = oldSize - 1;
    FUN_1420cbf50(arr, arr->allocator, newSize);
    if (newSize > oldSize) {
        Elem1420ecb90 *ptr = arr->data + oldSize;
        newSize = newSize - oldSize;
        if (newSize != 0) {
            do {
                if (ptr != 0) {
                    ptr->field0 = 0;
                    ptr->field8 = 0;
                }
                ++ptr;
                --newSize;
            } while (newSize != 0);
        }
    }
}
}   // namespace f4m_1420ecb90

// @f4 0x1420ecc10
namespace f4m_1420ecc10 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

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
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class VM;
class Object;
class Value;

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    enum Kind : unsigned int
    {
        FirstObjectKind = 12,
        LastObjectKind = 15
    };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsObject() const
    {
        switch (GetKind())
        {
        case FirstObjectKind:
        case FirstObjectKind + 1:
        case FirstObjectKind + 2:
        case LastObjectKind:
            return true;
        default:
            return false;
        }
    }
    Object* GetObject() const { return value.VObj; }

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        Object* VObj;
        struct { void* _1; void* _2; } VS;
    } value;
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 index) : Index(index) {}
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }

private:
    __int64 Index;
};

class SlotInfo
{
public:
    CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;
};

class Slots
{
public:
    struct SlotEntry
    {
        void* Name[2];
        SlotInfo Info;
        unsigned char InfoData[0x28 - sizeof(SlotInfo)];
    };

    class EntryView
    {
    public:
        explicit EntryView(const SlotEntry* entries) : Entries(entries) {}
        const SlotEntry& operator[](unsigned __int64 index) const { return Entries[index]; }

    private:
        const SlotEntry* Entries;
    };

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;

    __forceinline const SlotInfo& GetSlotInfoInline(AbsoluteIndex ind) const
    {
        if (ind.IsValid() && static_cast<unsigned __int64>(ind.Get()) >= FirstOwnSlotInd)
        {
            const EntryView& entries = EntryView(VArray);
            return entries[static_cast<unsigned int>(ind.Get()) - FirstOwnSlotInd].Info;
        }
        return Parent->GetSlotInfo(ind);
    }

    unsigned __int64 FirstOwnSlotInd;
    const Slots* Parent;
    SlotEntry* VArray;
};

class Traits
{
public:
    unsigned char unk00[0x28];
    Slots SlotTable;
    unsigned char unk40[0x18];
    unsigned int FirstOwnSlotNum;
    unsigned char unk5c[0x24];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

class Object
{
public:
    unsigned char unk00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
};

struct ScopeStackType
{
    Value* Data;
    unsigned __int64 Size;
};

struct GlobalHolder
{
    void* unk00;
    Value* pGlobal;
};

struct CallFrame
{
    unsigned char unk00[0x18];
    GlobalHolder* pFile;
    unsigned char unk20[0x18];
    ScopeStackType* pSavedScope;
    unsigned char unk40[0x48];

    Object* GetGlobalObject() const
    {
        if (pSavedScope->Size != 0)
            return pSavedScope->Data[0].GetObject();
        const Value& global = *pFile->pGlobal;
        return global.IsObject() ? global.GetObject() : 0;
    }
};

struct CallStackType
{
    unsigned __int64 Size;
    unsigned __int64 MaxPages;
    unsigned __int64 NumPages;
    CallFrame** Pages;

    CallFrame& Back() const
    {
        const unsigned __int64 index = Size - 1;
        return Pages[index >> 6][index & 0x3f];
    }
};

struct CallStackView
{
    unsigned __int64 Size;
    const CallStackType& Stack;

    bool IsEmpty() const { return Size == 0; }
    CallFrame& Back() const { return Stack.Back(); }
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_setglobalslot(unsigned long slot_index);

    Object* GetGlobalObject()
    {
        const CallStackView stack = { CallStack.Size, CallStack };
        if (!stack.IsEmpty())
            return stack.Back().GetGlobalObject();
        return 0;
    }

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
    unsigned char unk48[0xa8];
    CallStackType CallStack;
};

// src: PC_PDB_2019 0x1420ecc10
void VM::exec_setglobalslot(unsigned long slot_index)
{
    Object* global = GetGlobalObject();
    Traits& traits = global->GetTraits();
    const AbsoluteIndex index((__int64)((unsigned __int64)slot_index - 1 + traits.FirstOwnSlotNum));
    VM& vm = traits.GetVM();
    const SlotInfo& info = traits.SlotTable.GetSlotInfoInline(index);
    info.SetSlotValue(vm, OpStack.Top0(), global);
    OpStack.PopBack();
}

} } }
}   // namespace f4m_1420ecc10

// @f4 0x1420ecd50
namespace f4m_1420ecd50 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void const* Heap;

    void ResizeNoConstruct(void const* heap, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
};

template <class S>
class ArrayBase {
public:
    S Data;

    unsigned __int64 GetSize() const { return Data.Size; }

    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Data.Size;
        Data.ResizeNoConstruct(Data.Heap, newSize);
        if (newSize > oldSize) {
            typename S::ValueType* p = Data.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            for (unsigned __int64 i = 0; i < count; ++i) {
                ::new ((void*)&p[i]) typename S::ValueType();
            }
        }
    }

    void PopBack(unsigned __int64 count = 1) {
        Resize(Data.Size - count);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned __int64 Bonus;
    struct VU {
        void* pInstance;
        unsigned __int64 v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}

    void Assign(Value const& other);
};

namespace Abc { namespace Code {
enum OpCode { OP_setlocal0 = 212 };
} }

namespace TR { class State; }

class Tracer {
    friend class TR::State;
private:
    void PushNewOpCode(Abc::Code::OpCode op);
};

struct FixedBitSetDH {
    unsigned char* Bits;
    unsigned __int64 WordCount;
};

namespace TR {

class State {
public:
    // src: PC_PDB_2019 0x1420ecd50
    void exec_setlocal0();
private:
    Tracer* pTracer;                                     // +0x00
    unsigned __int64 BCP;                                // +0x08
    unsigned __int64 OpcodeCP;                           // +0x10
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;     // +0x18
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;       // +0x38
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;    // +0x58
    FixedBitSetDH RegistersAlive;                        // +0x78
};

void State::exec_setlocal0()
{
    Value* top = OpStack.Data.Data + OpStack.Data.Size;
    pTracer->PushNewOpCode(Abc::Code::OP_setlocal0);
    Registers.Data.Data[0].Assign(top[-1]);
    RegistersAlive.Bits[0] |= 1;
    OpStack.PopBack();
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ecd50

// @f4 0x1420ecdf0
namespace f4m_1420ecdf0 {
extern void FUN_1420bdf30(void* owner, void* entry);

// src: reasoned name; releases the current entry and rewinds a thirty-two-byte cursor.
void ReleaseAndRewindEntryCursor(void* state)
{
    char** cursor = reinterpret_cast<char**>(static_cast<char*>(state) + 0x40);
    void* owner = *reinterpret_cast<void**>(static_cast<char*>(state) + 0x68);
    FUN_1420bdf30(owner, *cursor);
    *cursor -= 32;
}
}   // namespace f4m_1420ecdf0

// @f4 0x1420ece20
namespace f4m_1420ece20 {
// src: PC_PDB_2019 0x1420ece20

namespace Scaleform {
template<class T, int N> class AllocatorDH;
class ArrayDefaultPolicy;

template<class T, class A, class P>
class ArrayDataBase {
public:
    void* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template<class T, int N, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, N>, P> {
public:
    const void* pHeap;
};

template<int N>
class FixedBitSetDH {
public:
    uint8_t* pData;
};

namespace GFx {
namespace AS3 {
namespace Abc {
namespace Code {
enum OpCode { OpCodeDummy };
}
}

class Value {
};

class Tracer {
};

namespace TR {
class State {
public:
    void exec_setlocal1();

    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    FixedBitSetDH<341> RegistersAlive;
};
}
}
}
}

void FUN_1420c2b00(void* tracer, unsigned int op);
void FUN_142080fd0(void* obj, const void* value);
void FUN_1420cbf50(void* array, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x1420ece20
void Scaleform::GFx::AS3::TR::State::exec_setlocal1()
{
    ArrayDH<Value, 2, ArrayDefaultPolicy>* opStack = &OpStack;
    Scaleform::GFx::AS3::Value* top = (Scaleform::GFx::AS3::Value*)((uint8_t*)opStack->Data + (opStack->Size - 1) * 0x20);
    FUN_1420c2b00(pTracer, 0xd5);
    FUN_142080fd0((uint8_t*)Registers.Data + 0x20, top);
    *(uint8_t*)RegistersAlive.pData |= (uint8_t)2;
    unsigned __int64 oldSize = opStack->Size;
    unsigned __int64 newSize = oldSize - 1;
    FUN_1420cbf50(opStack, opStack->pHeap, newSize);
    if (newSize > oldSize)
    {
        Scaleform::GFx::AS3::Value* dest = (Scaleform::GFx::AS3::Value*)((uint8_t*)opStack->Data + oldSize * 0x20);
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    *(uint32_t*)dest = 0;
                    *(uint64_t*)((uint64_t*)dest + 1) = 0;
                }
                dest = (Scaleform::GFx::AS3::Value*)((uint64_t*)dest + 4);
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_1420ece20

// @f4 0x1420ecec0
namespace f4m_1420ecec0 {
struct Object;
struct Type1_68;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	char pad48[0x20];
	Type1_68* p68;
};

struct Member20_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x20];
	Member20_Type1_68 k20;
};

unsigned __int64 FUN_1420bdf30(void*, unsigned __int64);

void FUN_1420ecec0(Object* apThis)
{
	unsigned __int64 r0 = FUN_1420bdf30(&apThis->p68->k20, apThis->u40);
	unsigned __int64 v0 = r0;
	apThis->u40 = apThis->u40 + 0xffffffffffffffe0;
}
}   // namespace f4m_1420ecec0

// @f4 0x1420ecef0
namespace f4m_1420ecef0 {
// Reports the node event that accompanies moving an entry out of the list.
// src: reasoned name
extern "C" void FUN_1420c2b00(void* node, int32_t id);

// Assigns one tagged value over another.  src: reasoned name
extern "C" void FUN_142080fd0(void* dest, const void* source);

// Sets a value array's element count, growing or shrinking its block as needed.
// src: reasoned name
extern "C" void FUN_1420cbf50(void* array, void* extra, uint64_t count);

// A tagged value: an empty value is a zero type and a null reference.
// src: reasoned name
typedef struct
{
    int32_t type;    // 0x00
    int32_t pad04;   // 0x04
    void* ref;       // 0x08
    void* data10;    // 0x10
    void* data18;    // 0x18
} Value;

// The engine's dynamic array of values.  src: reasoned name
typedef struct
{
    Value* items;       // 0x00
    uint64_t size;      // 0x08
    uint64_t capacity;  // 0x10
    void* extra;        // 0x18

    // Changes the element count; elements the new count exposes start empty.
    void SetSize(uint64_t count)
    {
        uint64_t prev = size;
        FUN_1420cbf50(this, extra, count);
        if (count > prev)
        {
            Value* p = items + prev;
            for (uint64_t n = count - prev; n != 0; --n, ++p)
            {
                if (p)
                {
                    p->type = 0;
                    p->ref = 0;
                }
            }
        }
    }
} ValueArray;

// The object holding the list being drained.  src: reasoned name
typedef struct
{
    void* node;          // 0x00
    char pad08[0x10];    // 0x08
    char* out;           // 0x18
    char pad20[0x18];    // 0x20
    ValueArray values;   // 0x38
    char pad58[0x20];    // 0x58
    uint8_t* flags;      // 0x78
} Owner;

// Copies the last value of the list into the output slot, flags the object and
// drops that value from the list.  src: reasoned name
void MoveLastToOutput(Owner* self)
{
    ValueArray& a = self->values;
    Value* last = &a.items[a.size - 1];
    FUN_1420c2b00(self->node, 0xd6);
    FUN_142080fd0((char*)self->out + 0x40, last);
    *self->flags |= 4;
    uint64_t old = a.size;
    a.SetSize(old - 1);
}
}   // namespace f4m_1420ecef0

// @f4 0x1420ecf90
namespace f4m_1420ecf90 {
struct Object;
struct Type1_68;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	char pad48[0x20];
	Type1_68* p68;
};

struct Member40_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x40];
	Member40_Type1_68 k40;
};

unsigned __int64 FUN_1420bdf30(void*, unsigned __int64);

void FUN_1420ecf90(Object* apThis)
{
	unsigned __int64 r0 = FUN_1420bdf30(&apThis->p68->k40, apThis->u40);
	unsigned __int64 v0 = r0;
	apThis->u40 = apThis->u40 + 0xffffffffffffffe0;
}
}   // namespace f4m_1420ecf90

// @f4 0x1420ecfc0
namespace f4m_1420ecfc0 {
// src: reasoned name unknown; kept as the placeholder.

struct Entry1420ecfc0 {
    int unk00;
    void* unk08;
    uint8_t unk10[0x20 - 0x10];
    Entry1420ecfc0() : unk00(0), unk08(0) {}
};

void FUN_1420c2b00(void* owner, int code);
void FUN_142080fd0(void* list, Entry1420ecfc0* entry);

struct EntryArray1420ecfc0;
void FUN_1420cbf50(EntryArray1420ecfc0* array, void* allocator, size_t count);

struct EntryArray1420ecfc0 {
    Entry1420ecfc0* data;
    size_t size;
    size_t capacity;
    void* allocator;

    void resize(size_t count) {
        size_t oldSize = size;
        FUN_1420cbf50(this, allocator, count);
        if (count > oldSize) {
            Entry1420ecfc0* p = data + oldSize;
            for (size_t n = count - oldSize; n != 0; --n, ++p)
                new (p) Entry1420ecfc0();
        }
    }
};

struct Owner1420ecfc0 {
    void* unk00;
    uint8_t unk08[0x18 - 0x08];
    uint8_t* unk18;
    uint8_t unk20[0x38 - 0x20];
    EntryArray1420ecfc0 entries;
    uint8_t unk58[0x78 - 0x58];
    uint8_t* unk78;

    void FUN_1420ecfc0();
};

void Owner1420ecfc0::FUN_1420ecfc0() {
    EntryArray1420ecfc0& list = entries;
    Entry1420ecfc0* last = list.data + list.size;
    FUN_1420c2b00(unk00, 0xd7);
    FUN_142080fd0(unk18 + 0x60, last - 1);
    *unk78 |= 8;
    list.resize(list.size - 1);
}
}   // namespace f4m_1420ecfc0
