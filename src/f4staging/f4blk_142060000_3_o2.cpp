// src/f4staging/f4blk_142060000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x142063290
namespace f4m_142063290 {
namespace Scaleform {
namespace GFx {
class Resource;
}
}
uint8_t * FUN_142063290(uint8_t *self,uint8_t *a1,uint64_t a2,uint64_t a3, uint32_t *a5);
namespace Scaleform {
namespace GFx {
class Resource {
public:
    void AddRef();
};
}
}

extern uint8_t* DAT_142eb0520;
extern uint8_t* DAT_142eb07c8;
extern uint8_t* DAT_142eb07e0;
uint8_t FUN_14205eac0(uint8_t *, uint8_t *);

uint8_t FUN_1421e3ba0(uint8_t *, uint8_t *, uint8_t *, uint8_t);

uint8_t * FUN_142063290(uint8_t *self,uint8_t *a1,uint64_t a2,uint64_t a3, uint32_t *a5)
{
    (*(uint32_t *)((uint8_t *)&a5 + 0)) = *a5;
    FUN_1421e3ba0((uint8_t *)self,(uint8_t *)(a2),(uint8_t *)(a3),(uint8_t)(&a5));
    FUN_14205eac0((uint8_t *)(self + 0x90),(uint8_t *)self);
    *(uint8_t ***)self = &DAT_142eb0520;
    *(uint8_t ***)(self + 0x18) = &DAT_142eb07c8;
    *(uint8_t ***)(self + 0x90) = &DAT_142eb07e0;
    if (a1 != (uint8_t *)0x0) {
        ((Scaleform::GFx::Resource *)(a1))->AddRef();
    }
    *(uint8_t **)(self + 200) = a1;
    *(uint64_t *)(self + 0xd0) = 0;
    return self;
}
}   // namespace f4m_142063290

// @f4 0x142063420
namespace f4m_142063420 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14207db60 (reference-count base)
template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & ~AddRefClearMask;
    }

protected:
    virtual void Finalize_GC();

private:
    // src: reasoned names for the collector, list links, and packed count
    RefCountCollector<Stat>* Collector;
    RefCountBaseGC* Prev;
    RefCountBaseGC* Next;
    mutable unsigned int RefCount;

    static const unsigned int AddRefClearMask = 0x70400000;
};

// src: PC_PDB_2019 0x142063420 (smart pointer and its pointee types)
namespace Instances {
namespace fl {
class Namespace : public RefCountBaseGC<0x148> {};
}
}

namespace ClassTraits {
class Traits : public RefCountBaseGC<0x148> {};
}

class VMAbcFile : public RefCountBaseGC<0x148> {};

namespace Abc {
class TraitInfo;
}

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }

    ~SPtr();

private:
    T* pObject; // src: reasoned name for the owned pointer
};

// src: PC_PDB_2019 0x142063420
class SlotInfo {
public:
    SlotInfo(const SlotInfo& other);

private:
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

// src: PC_PDB_2019 0x142063420
SlotInfo::SlotInfo(const SlotInfo& other)
    : ReadOnly(other.ReadOnly),
      DontEnum(other.DontEnum & 3L),
      DontDelete(other.DontDelete),
      Internal(other.Internal),
      CppBinding(other.CppBinding),
      BindType(other.BindType),
      ValueInd(other.ValueInd),
      Padding01(0),
      pNs(other.pNs),
      CTraits(other.CTraits),
      File(other.File),
      TI(other.TI)
{
}

}
}
}
}   // namespace f4m_142063420

// @f4 0x1420634f0
namespace f4m_1420634f0 {
struct Object;
struct Object2;

struct Object
{
    unsigned int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* FUN_1420634f0(Object* apArg1, void* apArg2, Object2* apArg3, int apArg4)
{
    apArg1->m0 = 0xffff8000;
    apArg1->m4 = 0;
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    if (apArg3 != 0)
    {
        apArg3->m20 = (apArg3->m20 + 1) & 0x8fbfffff;
    }
    (&apArg1->m18)[0] = 0;
    apArg1->m0 &= -0x400;
    apArg1->m20 = 0;
    apArg1->m0 |= ((((((((((unsigned int)apArg4 >> 4) & 1) * 4) | (((unsigned int)apArg4 >> 3) & 1)) * 4) | (((unsigned int)apArg4 >> 2) & 1)) * 4) | (((unsigned int)apArg4 >> 1) & 1)) * 4) | (apArg4 & 1);
    return apArg1;
}
}   // namespace f4m_1420634f0

// @f4 0x142063570
namespace f4m_142063570 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And4And8And10And18And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0xffff8000;
    *reinterpret_cast<uint32_t*>(fields + 4) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace f4m_142063570

// @f4 0x142063590
namespace f4m_142063590 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" TargetStruct* FUN_142063590(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;

    return self;
}
}   // namespace f4m_142063590

// @f4 0x1420635b0
namespace f4m_1420635b0 {
// A range over a 64-byte block: its start and its end.
struct BlockRange_1420635b0
{
	char* m_begin;  // 00
	char* m_end;    // 08

	BlockRange_1420635b0* FUN_1420635b0(char* a_block);
};

// Sets the range to the 64 bytes starting at the argument; returns this range.
BlockRange_1420635b0* BlockRange_1420635b0::FUN_1420635b0(char* a_block)
{
	m_begin = a_block;
	m_end = a_block + 0x40;
	return this;
}
}   // namespace f4m_1420635b0

// @f4 0x1420635c0
namespace f4m_1420635c0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};



Object* FUN_1420635c0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1420635c0

// @f4 0x1420635e0
namespace f4m_1420635e0 {
struct RefCounted_1420635e0
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object_1420635e0
{
    void* vtbl;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint8_t unk20[0x4a];
    uint16_t flags6a;
    uint8_t unk6c[0x1c];
    uint16_t flags88;
    uint8_t unk8a[0x86];
    uint64_t unk110;
    uint64_t unk118;
    RefCounted_1420635e0* ref;
    uint32_t unk128;
};

struct InitValue_1420635e0
{
    uint32_t value;
};

extern "C" {
extern uint8_t DAT_142eb1960;
extern uint8_t DAT_142eb1d48;
extern void FUN_142208760(Object_1420635e0* self, uint64_t arg2, uint64_t arg3, uint64_t arg4, const InitValue_1420635e0* init);
extern uint8_t* FUN_142204680(Object_1420635e0* self);
}

Object_1420635e0* FUN_1420635e0(Object_1420635e0* self, uint64_t arg2, uint64_t arg3, uint64_t arg4, const InitValue_1420635e0* init)
{
    InitValue_1420635e0 temp = *init;
    FUN_142208760(self, arg2, arg3, arg4, &temp);

    self->vtbl = &DAT_142eb1960;
    (&self->unk18)[0] = &DAT_142eb1d48;
    self->unk110 = 0;
    self->unk118 = 0;

    RefCounted_1420635e0* counted = reinterpret_cast<RefCounted_1420635e0*>(FUN_142204680(self) + 0x40);
    self->ref = counted;
    ++counted->refCount;

    self->unk128 = 0;
    self->flags6a |= 0x2000;
    self->flags88 |= 1;
    return self;
}
}   // namespace f4m_1420635e0

// @f4 0x142063670
#pragma push_macro("SF_INLINE")
namespace f4m_142063670 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// Scaleform::GFx::AS3::fl::VerifyErrorTI
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebe2d0;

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

    struct AllocInfo
    {
        AllocInfo(unsigned statId = 0) : StatId(statId) {}

        unsigned StatId;
    };

    // stand-in: only the slot reached here (Alloc at 0x50)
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
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <int SID>
    class FixedBitSetDH
    {
    public:
        FixedBitSetDH(unsigned bitsNum, MemoryHeap* heap) : Size(bitsNum)
        {
            const unsigned bytes = (bitsNum + 7) >> 3;
            const AllocInfo info(SID);
            Data = (unsigned char*)heap->Alloc(bytes, &info);
            memset(Data, 0, bytes);
        }

        unsigned char* Data;
        unsigned Size;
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
        ArrayDataBase() : Data(0), Size(0) {}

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
        explicit ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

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
        explicit ArrayDH(MemoryHeap* heap) : Data(heap) {}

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
            struct TypeInfo;

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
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
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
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
                        op_dxnslate = 0x07
                    };
                }

                class MethodInfo
                {
                public:
                    enum
                    {
                        SET_DXNS = 0x40
                    };

                    bool SetsDXNS() const { return (Flags & SET_DXNS) != 0; }

                    unsigned char Flags;
                };

                class MethodBodyInfo
                {
                public:
                    long GetMethodInfoInd() const { return MethodInfoInd; }
                    unsigned GetMaxLocalRegisterIndex() const { return LocalRegCount; }

                    char unk00[0x18];
                    long MethodInfoInd;
                    long MaxStackSize;
                    unsigned LocalRegCount;
                };

                // stand-in: only the tables reached here
                class File
                {
                public:
                    const MethodInfo& GetMethod(long ind) const { return *Methods[ind]; }
                    const MethodBodyInfo& GetMethodBody(UPInt ind) const { return *MethodBodies[ind]; }

                    char unk00[0xe0];
                    MethodInfo** Methods;
                    char unke8[0x70];
                    MethodBodyInfo** MethodBodies;
                };
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }
                const Abc::File& GetAbcFile() const { return *pFile; }

                char unk00[0x28];
                VM* pVM;
                char unk30[0x68];
                Abc::File* pFile;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                    long MBIIndex;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return pContext->pFile->GetAbcFile().GetMethodBody(pContext->MBIIndex); }

                void* unk00[3];
                MemoryHeap* pHeap;
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: the operand and register stacks of one traced method
                class State
                {
                public:
                    State(Tracer& tr, UPInt cp);

                    Tracer* pTracer;
                    UPInt BCP;
                    UPInt OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                    FixedBitSetDH<341> RegistersAlive;
                };

                // src: PC_PDB_2019 0x142063670
                State::State(Tracer& tr, UPInt cp)
                    : pTracer(&tr)
                    , BCP(cp)
                    , OpcodeCP(cp)
                    , Registers(tr.GetHeap())
                    , OpStack(tr.GetHeap())
                    , ScopeStack(tr.GetHeap())
                    , RegistersAlive(tr.GetMethodBodyInfo().GetMaxLocalRegisterIndex(), tr.GetHeap())
                {
                }
            }
        }
    }
}
}   // namespace f4m_142063670
#pragma pop_macro("SF_INLINE")

// @f4 0x142063730
namespace f4m_142063730 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x20];
};

struct Member38_Arg1
{
	char data[0x20];
};

struct Member58_Arg1
{
	char data[0x20];
};

struct Member78_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Arg1 k18;
	Member38_Arg1 k38;
	Member58_Arg1 k58;
	Member78_Arg1 k78;
};

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x20];
};

struct Member58_Object
{
	char data[0x20];
};

struct Member78_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member38_Object k38;
	Member58_Object k58;
	Member78_Object k78;
};

void FUN_14205a1e0(void*, void*);
void FUN_14205a990(void*, void*);

Object* FUN_142063730(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	FUN_14205a1e0(&apThis->k18, &apArg1->k18);
	FUN_14205a1e0(&apThis->k38, &apArg1->k38);
	FUN_14205a1e0(&apThis->k58, &apArg1->k58);
	FUN_14205a990(&apThis->k78, &apArg1->k78);
	return apThis;
}
}   // namespace f4m_142063730

// @f4 0x1420637c0
namespace f4m_1420637c0 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned __int64 uc;
	unsigned __int64 u14;
};
#pragma pack(pop)

void FUN_14210ebf0(unsigned __int64);

Object* FUN_1420637c0(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	apThis->u0 = auiArg1;
	apThis->u14 = 0;
	apThis->uc = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1420637c0

// @f4 0x142063830
namespace f4m_142063830 {
extern unsigned char DAT_142eb0e08[];
extern unsigned char DAT_142eb2008[];

uint64_t FUN_142063830(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint8_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0e08);
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value131;
    *reinterpret_cast<uint32_t*>(value131 + 0x18) = (*reinterpret_cast<const uint32_t*>(value131 + 0x18) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb2008);
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value451;
    const uint64_t value511 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value511;
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value591;
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value671;
    const uint32_t value751 = *reinterpret_cast<const uint32_t*>(arg3);
    if (!(static_cast<int32_t>((value751 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value751 >> 9)) & 1) == 0)) {
            const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
            *reinterpret_cast<uint32_t*>(value961) = (*reinterpret_cast<const uint32_t*>(value961) + 1);
        } else {
            if (!((value751 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value751 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value751 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value751 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
                            if (!(value1231 == 0)) {
                                const uint32_t value1381 = *reinterpret_cast<const uint32_t*>(value1231 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1231 + 0x20) = ((value1381 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1291 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
                        if (!(value1291 == 0)) {
                            const uint32_t value1381 = *reinterpret_cast<const uint32_t*>(value1291 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1291 + 0x20) = ((value1381 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1551 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
                *reinterpret_cast<uint32_t*>(value1551 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1551 + 0x18) + 1);
            }
        }
    }
    return arg1;
}
}   // namespace f4m_142063830

// @f4 0x1420638e0
namespace f4m_1420638e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_1420638e0(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1420638e0

// @f4 0x142063900
namespace f4m_142063900 {
uint64_t FUN_142063900(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = ((value1 & 0xfffffffffffffffcULL) + 12);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>((value3 & 0xfffffffffffffffcULL));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (value4 & 0x7fffffffffffffffULL);
    return arg1;
}
}   // namespace f4m_142063900

// @f4 0x142063930
namespace f4m_142063930 {
struct String
{
    const char* unknown000;
    size_t unknown008;
};

String* FUN_142063930(String* target, const char* text)
{
    target->unknown000 = text;
    if (text != NULL)
    {
        target->unknown008 = strlen(text);
    }
    else
    {
        target->unknown008 = 0;
    }
    return target;
}
}   // namespace f4m_142063930

// @f4 0x142063960
namespace f4m_142063960 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142063960(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142063960

// @f4 0x142063970
namespace f4m_142063970 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_142063970(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_142063970

// @f4 0x142063980
namespace f4m_142063980 {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

struct ASStringNodeHolder {
    ASStringNodeHolder() throw() : pNode(0) {}
    ASStringNode* pNode;
};

class ASStringManager {
public:
    void InitBuiltinArray(ASStringNodeHolder* holders, const char** names, unsigned int count);
};

extern const char* DAT_143866400[];

namespace AS3 {

class StringManager {
public:
    // src: PC_PDB_2019 0x142063980
    StringManager(ASStringManager* pstrMgr) throw();

    ASStringNodeHolder Builtins[65];
    ASStringManager* pStrMgr;
    const char** pBuiltinNames;
};

StringManager::StringManager(ASStringManager* pstrMgr) throw()
{
    pStrMgr = pstrMgr;
    pBuiltinNames = DAT_143866400;
    pstrMgr->InitBuiltinArray(Builtins, DAT_143866400, 65);
}

}
}
}
}   // namespace f4m_142063980
