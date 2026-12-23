// src/f4staging/f4blk_1422a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422a25a0
namespace f4m_1422a25a0 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class Proxy : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Proxy::*DAT_146580f00)(Value& result, long a0);

// src: PC_PDB_2019 0x1422a25a0
template <>
void ThunkFunc1<Instances::fl_utils::Proxy, 8, Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Proxy* obj = static_cast<Instances::fl_utils::Proxy*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580f00)(args.Result, args.a0);
}
}   // namespace f4m_1422a25a0

// @f4 0x1422a2820
namespace f4m_1422a2820 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Copies the first size bytes, independent of the read position.
            // src: PC_PDB_2019 0x1422a2820
            void ByteArray::Get(void* dst, UPInt size)
            {
                Position = 0;
                Read(dst, static_cast<UInt32>(size));
                Position = 0;
            }
        }
    } } }
}
}   // namespace f4m_1422a2820

// @f4 0x1422a2880
namespace f4m_1422a2880 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a2880
{
    uint8_t unk00[0x18];           
    uint32_t refCount;             
};

struct StackObject_1422a2880
{
    void* unk00;                   
    RefCounted_1422a2880* obj;     
};

struct Outer_1422a2880
{
    uint8_t unk00[0x80];           
    void* unk80;                   
};

struct Container_1422a2880
{
    uint8_t unk00[0x28];           
    Outer_1422a2880* outer;        
    uint8_t unk30[0x18];           
    uint32_t count;                
    uint32_t unk4c;                
    uint8_t* data;                 
};
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d83e0(void* obj, void* value);
void FUN_1421aca00(RefObject_1422a5590*);

uint8_t FUN_1422a2880(Container_1422a2880* container, uint32_t index)
{
    if (index < container->count)
        return container->data[index];

    StackObject_1422a2880 stack;
    Outer_1422a2880* outer = container->outer;
    void* obj = outer->unk80;
    void* value = FUN_14205fb80((FindResult_1422a5590*)&stack, 0x5e4, obj);
    FUN_1420d83e0(obj, value);
    RefCounted_1422a2880* ref = stack.obj;
    if (--ref->refCount == 0)
        FUN_1421aca00((RefObject_1422a5590*)ref);
    return 0;
}
}   // namespace f4m_1422a2880

// @f4 0x1422a2bb0
namespace f4m_1422a2bb0 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char pad[0x18];
    unsigned int RefCount;
};

namespace AS3 {

struct AbsoluteIndex
{
    __int64 Index;
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    struct VU
    {
        __int64 _0;
        __int64 _1;
    };

    unsigned int Flags;
    unsigned int pad04;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    struct Error
    {
        int ID;
        unsigned int pad04;
        struct
        {
            ASStringNode* pNode;
        } Message;
    };
};

template <typename T>
struct SPtr
{
    T* pObject;
};

struct Traits
{
    unsigned char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_utils {

struct ByteArrayData
{
    unsigned char* Data;
};

class ByteArray
{
public:
    unsigned char pad08[0x20];   // 0x08 (vptr at 0x00)
    SPtr<Traits> pTraits;        // 0x28
    unsigned char pad30[0x10];   // 0x30
    unsigned int EncodingEndian; // 0x40
    unsigned int Position;       // 0x44
    unsigned int Length;         // 0x48
    unsigned int pad4C;          // 0x4C
    ByteArrayData Data;          // 0x50

    // src: PC_PDB_2019 0x1422a2bb0
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

}} // Instances::fl_utils

}}} // Scaleform::GFx::AS3

extern "C" Scaleform::GFx::AS3::VM::Error* FUN_14205fb80(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* value);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* value);
extern "C" void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
extern "C" void FUN_1421aca00(Scaleform::GFx::ASStringNode* node);

// src: PC_PDB_2019 0x1422a2bb0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    signed char v4;
    Scaleform::GFx::AS3::VM* pVM;
    Scaleform::GFx::AS3::VM::Error v9;

    if ((unsigned int)ind.Index < this->Length)
    {
        v4 = (signed char)this->Data.Data[(unsigned int)ind.Index];
    }
    else
    {
        pVM = this->pTraits.pObject->pVM;
        FUN_1420d83e0(pVM, FUN_14205fb80(&v9, 1508, pVM));
        Scaleform::GFx::ASStringNode* pNode = v9.Message.pNode;
        if (--pNode->RefCount == 0)
            FUN_1421aca00(pNode);
        v4 = 0;
    }

    if ((int)(value.Flags & 0x1Fu) > 9)
    {
        unsigned char weakFlags = (unsigned char)(value.Flags >> 9);
        if ((weakFlags & 1) != 0)
            FUN_1420c6b30(&value);
        else
            FUN_1420c6890(&value);
    }

    value.Flags &= 0xFFFFFFE2u;
    value.Flags |= 2u;
    v9.ID = (signed char)v4;
    value.value = *(Scaleform::GFx::AS3::Value::VU*)&v9;
}
}   // namespace f4m_1422a2bb0

// @f4 0x1422a2c60
namespace f4m_1422a2c60 {
struct Tag {};

struct Object_1422a2c60;
struct Object2_1422a2c60;
struct Object3_1422a2c60;
struct Object4_1422a2c60;

struct Object_1422a2c60
{
    uint8_t pad0[0x48];
    unsigned char m48; 
};

struct Object2_1422a2c60
{
    Object3_1422a2c60* m0; 
};

struct Object3_1422a2c60
{
    uint8_t pad0[0x8];
    void* m8; 
    unsigned char m10; 
};

struct Object4_1422a2c60
{
    void* m0; 
};

void FUN_142080fd0(void*, void*, void*, Object2_1422a2c60*);

void FUN_1422a2c60(Object_1422a2c60* apArg1, int apArg2, void* apArg3, Tag)
{
    Object2_1422a2c60* sub;
    Object2_1422a2c60* value7;
    void* value2;
    void* value3 = apArg3;
    __int64 cur;
    Object4_1422a2c60* cur2;
    sub = (Object2_1422a2c60*)&apArg1->m48;
    value7 = 0;
    if (sub->m0 != 0)
    {
        value2 = &sub->m0->m10;
        value3 = sub->m0->m8;
        cur = 0;
        cur2 = (Object4_1422a2c60*)value2;
        do
        {
            if ((unsigned __int64)cur2->m0 != -2)
            {
                goto L_32;
            }
            cur = cur + 1;
            cur2 = (Object4_1422a2c60*)((uint8_t*)cur2 + 0x50);
        } while (((unsigned __int64)(cur)) <= (unsigned __int64)value3);
        L_32: ;
        value7 = sub;
    }
    FUN_142080fd0(apArg3, (uint8_t*)value7->m0 + (((((unsigned __int64)(unsigned int)apArg2) * 5) << 4) + 0x40), value3, sub);
}
}   // namespace f4m_1422a2c60

// @f4 0x1422a2cd0
namespace f4m_1422a2cd0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The AS3 runtime value; only its size matters to the node's key slot.
class Value {
public:
    unsigned long Flags;        // +0x00
    unsigned __int64 Bonus;     // +0x08
    unsigned char m_value[16];  // +0x10
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The hash functor for an AS3 value; it carries no state.
struct HashFunctor {
    unsigned char m_state;   // +0x00
};

unsigned __int64 FUN_142074ea0(const HashFunctor* pFunctor, const void* pData);

// One node of the value hash table: its key comes first.
class NodeRef {
public:
    unsigned __int64 FUN_1422a2cd0() const;

    Scaleform::GFx::AS3::Value m_value;   // +0x00
};

// src: PC_PDB_2019 0x1422a2cd0
unsigned __int64 NodeRef::FUN_1422a2cd0() const
{
    HashFunctor h = HashFunctor();
    return FUN_142074ea0(&h, &m_value);
}
}   // namespace f4m_1422a2cd0

// @f4 0x1422a2cf0
namespace f4m_1422a2cf0 {
struct NodeRef
{
    void* m_p;
};

unsigned __int64 FUN_142074ea0(void* pThis, const void* pData);

unsigned __int64 FUN_1422a2cf0(const NodeRef* pThis)
{
    char temp[1] = {};
    return FUN_142074ea0(&temp, pThis->m_p);
}
}   // namespace f4m_1422a2cf0

// @f4 0x1422a2e00
namespace f4m_1422a2e00 {
// src: PC_PDB_2019 0x1422a2e00 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        T First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    struct HashsetCachedNodeEntry
    {
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (members, TableType, ConstIterator, Iterator, both Begin, E)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashSetBase* hash, __int64 index) : pHash(hash), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    ++Index;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        ++Index;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            const HashSetBase* GetContainer() const { return pHash; }
            __int64 GetIndex() const { return Index; }

        protected:
            const HashSetBase* pHash;
            __int64 Index;
        };

        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashSetBase* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && E(index).IsEmpty())
            {
                ++index;
            }
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, Element>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class T, class Mapped, class Hasher, class Allocation, class Node, class Element, class Storage>
    class Hash
    {
    public:
        typedef typename Storage::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

        Storage mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Mapped, class Hasher, int Id, class Node, class Element>
    class HashLH
        : public Hash<T, Mapped, Hasher, AllocatorLH<T, Id>, Node, Element,
                      HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF,
                              AllocatorLH<T, Id>, Element> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class GlobalSlotIndex;

            // src: PDB 1.10.155 (member, constructors, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 index) : Index(index) {}
                explicit AbsoluteIndex(GlobalSlotIndex index);

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

                __int64 Index;
            };

            // src: PDB 1.10.155 (member, constructors, IsValid, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long index) : Index(index) {}
                explicit GlobalSlotIndex(AbsoluteIndex index) : Index(index.Get() + 1) {}

                bool IsValid() const { return Index != 0; }
                unsigned long Get() const { return Index; }

                unsigned long Index;
            };

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex index) : Index(index.Get() - 1) {}

            // src: PDB 1.10.155 (size, IsValidWeakRef)
            class Value
            {
            public:
                struct HashFunctor;

                bool IsValidWeakRef() const;

                uint8_t unknown000[0x20];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (size; the AS3::Object virtual this class overrides)
                    class Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        uint8_t unknown008[0x38];
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members)
                    class Dictionary : public fl::Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        bool WeakKeys;
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >
                            ValueH;
                    };

                    GlobalSlotIndex Dictionary::GetNextDynPropIndex(GlobalSlotIndex ind) const
                    {
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator first = ValueH.Begin();
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator it(first.GetContainer(),
                                             ind.IsValid() ? static_cast<__int64>(AbsoluteIndex(ind).Get()) : -1);

                        if (!it.IsEnd())
                        {
                            for (++it; !it.IsEnd(); ++it)
                            {
                                if (!WeakKeys || it->First.IsValidWeakRef())
                                {
                                    return GlobalSlotIndex(AbsoluteIndex(it.GetIndex()));
                                }
                            }
                        }

                        return GlobalSlotIndex(0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a2e00
