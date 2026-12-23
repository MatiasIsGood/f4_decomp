// src/f4staging/f4blk_142160000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142163080
namespace f4m_142163080 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

template <class A0, class A1>
struct DefArgs2
{
    DefArgs2(A0 a0, A1 a1);
    Value _0;
    Value _1;
};

// src: PC_PDB_2019 0x142163080
template <>
DefArgs2<const Value&, const Value&>::DefArgs2(const Value& a0, const Value& a1)
    : _0(a0), _1(a1)
{
}

}}}
}   // namespace f4m_142163080

// @f4 0x142163130
namespace f4m_142163130 {
struct Value_142162fb0;

struct Source_142163130 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result_142163130 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t value;      
};
void FUN_14207db50(Value_142162fb0*);
void FUN_14207dae0(Value_142162fb0*);

Result_142163130* FUN_142163130(Result_142163130* result, Source_142163130* source, uint32_t value)
{
    result->flags = source->flags;
    result->unk08 = source->unk08;
    result->unk10 = source->unk10;
    result->unk18 = source->unk18;

    uint32_t flags = source->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            FUN_14207db50((Value_142162fb0*)source);
        else
            FUN_14207dae0((Value_142162fb0*)source);
    }

    result->value = value;
    return result;
}
}   // namespace f4m_142163130

// @f4 0x142163260
namespace f4m_142163260 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

}}

template <class K>
struct FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    HashNode(const HashNode& src);
    C First;
    U Second;
};

// src: PC_PDB_2019 0x142163260
template <>
HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> >::HashNode(const HashNode& src)
    : First(src.First), Second(src.Second)
{
}

}
}   // namespace f4m_142163260

// @f4 0x1421632c0
namespace f4m_1421632c0 {
namespace Scaleform {

namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

}}

template <class T> struct FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src);

    C First;
    U Second;
};

// src: PC_PDB_2019 0x1421632c0
template <class C, class U, class HashF>
HashNode<C, U, HashF>::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}

template struct HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> >;

}
}   // namespace f4m_1421632c0

// @f4 0x1421633c0
namespace f4m_1421633c0 {
// src: PC_PDB_2019 0x1421633c0
// Scaleform HashsetCachedEntry<AS3::Value, Value::HashFunctor> copy constructor: copies the chain link, cached hash
// and value, adding a reference when the value is reference-counted.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
    };

    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* V1;
    void* V2;
};
}
}

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <>
HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::HashsetCachedEntry(const HashsetCachedEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421633c0

// @f4 0x142163430
namespace f4m_142163430 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
template <class C, class HashF>
class HashsetCachedEntry {
public:
    HashsetCachedEntry(const C& key, intptr_t next) : NextInChain(next), Value(key) {}
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
}

using namespace Scaleform;
typedef GFx::AS3::Value ASValue;

// src: PC_PDB_2019 0x142163430
template HashsetCachedEntry<ASValue, ASValue::HashFunctor>::HashsetCachedEntry(const ASValue& key, intptr_t next);
}   // namespace f4m_142163430

// @f4 0x142163500
namespace f4m_142163500 {
// src: PC_PDB_2019 0x142163500

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0;
    unsigned __int64 D1;
    unsigned __int64 D2;
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
public:
    void CallWeak() const { AddRefWeakRef(); }
    void CallInternal() const { AddRefInternal(); }
};
} }

template <class K> class FixedSizeHash { unsigned int dummy; };

template <class K, class V, class H> struct HashNode
{
    K Key;
    V Value_;
    struct NodeHashF { unsigned int dummy; };
};

template <class N, class HF> class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;

    HashsetCachedNodeEntry(N const& key, __int64 next);
};

static inline void CopyValue(GFx::AS3::Value& dst, GFx::AS3::Value const& src)
{
    dst.Flags = src.Flags;
    dst.D0 = src.D0;
    dst.D1 = src.D1;
    dst.D2 = src.D2;
}

template <class N, class HF>
HashsetCachedNodeEntry<N, HF>::HashsetCachedNodeEntry(N const& key, __int64 next)
{
    NextInChain = next;
    Value.Key = key.Key;
    CopyValue(Value.Value_, key.Value_);
    unsigned int flags = key.Value_.Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            key.Value_.CallWeak();
        else
            key.Value_.CallInternal();
    }
    NextInChain = NextInChain;
}

typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > Node_t;
template class HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF>;

} // namespace Scaleform
}   // namespace f4m_142163500

// @f4 0x142163570
namespace f4m_142163570 {
// src: PC_PDB_2019 0x142163570

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0;
    unsigned __int64 D1;
    unsigned __int64 D2;
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
public:
    void CallWeak() const { AddRefWeakRef(); }
    void CallInternal() const { AddRefInternal(); }
};
} }

template <class K> class FixedSizeHash { unsigned int dummy; };

template <class K, class V, class H> struct HashNode
{
    K Key;
    V Value_;
    struct NodeHashF { unsigned int dummy; };
    struct NodeRef
    {
        const K* pFirst;
        const V* pSecond;
    };
};

template <class N, class HF> class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;

    HashsetCachedNodeEntry(typename N::NodeRef const& keyRef, __int64 next);
};

template <class N, class HF>
HashsetCachedNodeEntry<N, HF>::HashsetCachedNodeEntry(typename N::NodeRef const& keyRef, __int64 next)
{
    NextInChain = next;
    Value.Key = *keyRef.pFirst;
    const GFx::AS3::Value* p = keyRef.pSecond;
    Value.Value_.Flags = p->Flags;
    Value.Value_.D0 = p->D0;
    Value.Value_.D1 = p->D1;
    Value.Value_.D2 = p->D2;
    unsigned int flags = p->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            p->CallWeak();
        else
            p->CallInternal();
    }
}

typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > Node_t;
template class HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF>;

} // namespace Scaleform
}   // namespace f4m_142163570

// @f4 0x1421635e0
namespace f4m_1421635e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

void FUN_14207dae0(Object3*, unsigned int);
void FUN_14207db50(Object3*, unsigned int);

void* FUN_1421635e0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    Object3* sub = (Object3*)&apArg2->m18;
    apArg1->m20 = sub->m8;
    apArg1->m28 = sub->m10;
    apArg1->m30 = sub->m18;
    unsigned int temp = *reinterpret_cast<int*>(sub);
    int masked = temp & 0x1f;
    if (masked > 9)
    {
        if ((temp >> 9) & 1)
        {
            FUN_14207db50(sub, temp >> 9);
            return apArg1;
        }
        FUN_14207dae0(sub, temp >> 9);
    }
    return apArg1;
}
}   // namespace f4m_1421635e0

// @f4 0x1421638c0
namespace f4m_1421638c0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421638c0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421638c0

// @f4 0x142163ce0
namespace f4m_142163ce0 {
// src: PC_PDB_2019 0x142163ce0

extern "C" double FUN_1421ae900();

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned long long Bonus;
    unsigned long long value[2];
};

class VM {
public:
    unsigned long long vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
};

template <class T>
class UnboxArgV0 {
public:
    VM& Vm;
    Value& Result;
    T r;

    UnboxArgV0(VM& vm, Value& result);
};

template <class T>
UnboxArgV0<T>::UnboxArgV0(VM& vm, Value& result)
    : Vm(vm), Result(result), r(FUN_1421ae900())
{
}

template class UnboxArgV0<double>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142163ce0

// @f4 0x142163ec0
namespace f4m_142163ec0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value {
public:
    CheckResult Convert2Int32(long& result) const;

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

template <class T>
struct DefArgs1 {
    T _0;
};

template <class R>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;          // 00
    Value& result;   // 08
};

template <class R, class A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da);

    A0 a0;  // 10
};

// src: PC_PDB_2019 0x142163ec0
template <>
UnboxArgV1<const Value, unsigned long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<unsigned long>& da)
    : UnboxArgV0<const Value>(vm, result), a0(da._0)
{
    if (argc > 0) {
        argv[0].Convert2Int32(reinterpret_cast<long&>(a0));
    }
}

}
}
}
}   // namespace f4m_142163ec0

// @f4 0x142163f00
namespace f4m_142163f00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj48
{
};

void FUN_142088350(void*, void*, Object3*, int);

Object* FUN_142163f00(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5, Object2* apArg6)
{
    StackObj48 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        FUN_142088350(apArg5, &tmp, sub, apArg4);
    }
    return apArg1;
}
}   // namespace f4m_142163f00

// @f4 0x142163f40
namespace f4m_142163f40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct StackObj48
{
};

void FUN_1420872e0(void*, void*, Object3*, int);

Object* FUN_142163f40(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5, Object2* apArg6)
{
    StackObj48 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        FUN_1420872e0(apArg5, &tmp, sub, apArg4);
    }
    return apArg1;
}
}   // namespace f4m_142163f40

// @f4 0x142163f80
namespace f4m_142163f80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ee1c10;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_utils { class ByteArray; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;


template <>
class UnboxArgV1<const Value, Instances::fl_utils::ByteArray*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_utils::ByteArray*>& da);
    VM& vm;
    Value& result;
    Instances::fl_utils::ByteArray* a0;
};

// src: PC_PDB_2019 0x142163f80
UnboxArgV1<const Value, Instances::fl_utils::ByteArray*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_utils::ByteArray*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142ee1c10, r, argv[0]);
        a0 = (Instances::fl_utils::ByteArray*)r.object;
    }
}

}}}
}   // namespace f4m_142163f80
