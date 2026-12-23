// src/f4staging/f4blk_142290000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14229e120
namespace f4m_14229e120 {
namespace Scaleform { namespace Alg { namespace ByteUtil {
double SwapOrder(double value);
} } }

// Stand-in for the byte-array object: the inherited portion occupies the
// first 64 bytes, and the endian bitfields sit at offset 64.
class ByteOrderHelper {
    unsigned int unk00, unk04, unk08, unk0C;
    unsigned int unk10, unk14, unk18, unk1C;
    unsigned int unk20, unk24, unk28, unk2C;
    unsigned int unk30, unk34, unk38, unk3C;
public:
    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    void FUN_14229e120(double& v) const;
};

// src: PC_PDB_2019 0x14229e120
void ByteOrderHelper::FUN_14229e120(double& v) const
{
    // Endian value 1 means native order; anything else needs a byte swap.
    if (Endian != 1)
        v = Scaleform::Alg::ByteUtil::SwapOrder(v);
}
}   // namespace f4m_14229e120

// @f4 0x14229e150
namespace f4m_14229e150 {
struct Value_14229dd30;

struct Variant_14229e150 {
    int32_t bits;      
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
};

struct Result_14229e150 {
    uint8_t flag;      
};
void FUN_14207db50(Value_14229dd30*);
void FUN_14207dae0(Value_14229dd30*);
void* FUN_142074ea0(Result_14229e150* result, Variant_14229e150* value);
void FUN_1420c6b30(void*);
void FUN_1420c6890(void*);

void* FUN_14229e150(Variant_14229e150* source)
{
    Variant_14229e150 local;
    local.unk08 = source->unk08;
    int bits = source->bits;
    local.bits = bits;
    local.unk10 = source->unk10;
    local.unk18 = source->unk18;

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            FUN_14207db50((Value_14229dd30*)source);
        else
            FUN_14207dae0((Value_14229dd30*)source);
    }

    Result_14229e150 result = {};
    void* ret = FUN_142074ea0(&result, &local);

    int localBits = local.bits;
    if ((localBits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)localBits >> 9) & 1)
            FUN_1420c6b30((void*)&local);
        else
            FUN_1420c6890((void*)&local);
    }

    return ret;
}
}   // namespace f4m_14229e150

// @f4 0x14229e1f0
namespace f4m_14229e1f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
} // namespace GFx
} // namespace Scaleform

// The hash functor for an AS3 value; it carries no state.
struct HashFunctor {
    unsigned char m_state;   // +0x00
};

unsigned __int64 FUN_142074ea0(const HashFunctor* pFunctor, const Scaleform::GFx::AS3::Value& data);

// src: PC_PDB_2019 0x14229e1f0
unsigned __int64 FUN_14229e1f0(const Scaleform::GFx::AS3::Value& data)
{
    HashFunctor h = HashFunctor();
    return FUN_142074ea0(&h, data);
}
}   // namespace f4m_14229e1f0

// @f4 0x14229e210
namespace f4m_14229e210 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    CheckResult(bool r);
    ~CheckResult()
    {
    }

private:
    bool Result;
};

namespace Instances
{
namespace fl
{
class XMLList : public Object
{
};
}
}

class VM
{
public:
    template <class C>
    CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14229e210
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl::XMLList>(SPtr<Instances::fl::XMLList>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace f4m_14229e210

// @f4 0x14229e250
namespace f4m_14229e250 {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;                // 0x00
    uint64_t HashValue;                 // 0x08
    C Value;                            // 0x10
};

namespace GFx { namespace AS3 {

class Value
{
public:
    struct HashFunctor
    {
        uint64_t FUN_142074ea0(const Value& key) const;
        uint64_t operator()(const Value& key) const { return FUN_142074ea0(key); }
    };

    uint32_t Flags;
    char pad04[0x1c];
};

} }

template <class K, class C, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const GFx::AS3::Value& key) const { return HashF()(key); }
    };

    K First;
    C Second;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    struct Iterator
    {
        Iterator(HashSetBase* pset, int64_t index) : pSet(pset), Index(index) {}
        HashSetBase* pSet;
        int64_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key);

private:
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<GFx::AS3::Value, 2>,
                    HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueHashSetBase;

// src: PC_PDB_2019 0x14229e250
template <>
template <>
ValueHashSetBase::Iterator ValueHashSetBase::FindAlt<GFx::AS3::Value>(const GFx::AS3::Value& key)
{
    if (pTable)
    {
        int64_t index = findIndexCore(key, ValueNode::NodeAltHashF()(key) & pTable->SizeMask);
        if (index >= 0)
            return Iterator(this, index);
    }
    return Iterator(0, 0);
}

} // namespace Scaleform
}   // namespace f4m_14229e250

// @f4 0x14229e440
namespace f4m_14229e440 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class ByteArray
{
};
}}

// src: PC_PDB_2019 0x14229e440
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::ByteArray, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e440

// @f4 0x14229e4e0
namespace f4m_14229e4e0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class ByteArray
{
};
}}

// src: PC_PDB_2019 0x14229e4e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::ByteArray, 40, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e4e0

// @f4 0x14229e590
namespace f4m_14229e590 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e590
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e590

// @f4 0x14229e5f0
namespace f4m_14229e5f0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e5f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 2, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e5f0

// @f4 0x14229e650
namespace f4m_14229e650 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e650
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 3, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e650

// @f4 0x14229e6b0
namespace f4m_14229e6b0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e6b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 4, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e6b0

// @f4 0x14229e710
namespace f4m_14229e710 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e710
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e710

// @f4 0x14229e7a0
namespace f4m_14229e7a0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e7a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e7a0

// @f4 0x14229e800
namespace f4m_14229e800 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e800
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e800

// @f4 0x14229e890
namespace f4m_14229e890 {
// src: PC_PDB_2019 0x14229e890

namespace Scaleform
{

template<class T>
class Pickable
{
public:
    T *pV;   // 0x00
};

namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object *pobject);

    template<class T>
    void Pick(Pickable<T> v);
};

namespace Instances
{
namespace fl_utils
{

class Proxy : public Object
{
};

}   // namespace fl_utils
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_utils::Proxy>(Pickable<Instances::fl_utils::Proxy>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14229e890

// @f4 0x14229e8a0
namespace f4m_14229e8a0 {
// src: PC_PDB_2019 0x14229e8a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_utils
{

class Dictionary : public Object
{
};

}   // namespace fl_utils
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(static_cast<Object*>(v.m_ptr));
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>);
}   // namespace f4m_14229e8a0

// @f4 0x14229e8b0
namespace f4m_14229e8b0 {
// src: REASONED: the 14-byte Value::Pick forwarder that every named neighbour in this
// unit instantiates; this address itself is unnamed in the symbol map.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);
};

} // namespace AS3
} // namespace GFx

// The handle the generated accessors pass the object in.
template <class T>
class Pickable
{
public:
    T* pObject;
};

} // namespace Scaleform

void FUN_14229e8b0(Scaleform::GFx::AS3::Value* self,
                   Scaleform::Pickable<Scaleform::GFx::AS3::Object> v)
{
    self->Pick(v.pObject);
}
}   // namespace f4m_14229e8b0

// @f4 0x14229e8c0
namespace f4m_14229e8c0 {
// src: PC_PDB_2019 0x14229e8c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Timer>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_utils {

class Timer : public Object
{
};

} } // namespace Instances::fl_utils

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_utils::Timer>(
    Pickable<GFx::AS3::Instances::fl_utils::Timer> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14229e8c0

// @f4 0x14229ed10
namespace f4m_14229ed10 {
// src: PC_PDB_2019 0x14229ed10
// Scaleform HashSetBase<HashNode<AS3::Value, AS3::Value>>::findIndexAlt<Value>: -1 for an empty table, otherwise
// hashes the value and searches its bucket chain.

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
        unsigned __int64 FUN_142074ea0(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return FUN_142074ea0(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashNode<AS3Value, AS3Value, AS3Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> NodeEntry;

template <>
template <>
__int64 HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<AS3Value, 2>, NodeEntry>::findIndexAlt<AS3Value>(
    const AS3Value& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = ValueNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_14229ed10

// @f4 0x14229ed70
namespace f4m_14229ed70 {
namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    struct HashFunctor
    {
        size_t operator()(const Value& value) const { return 0; }
    };

private:
    char storage[32];
};

bool StrictEqual(const Value& left, const Value& right);

}
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;
typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
                    AllocatorLH<GFx::AS3::Value, 2>, ValueEntry> ValueHashSet;

// src: PC_PDB_2019 0x14229ed70
template <>
template <>
intptr_t ValueHashSet::findIndexCore<GFx::AS3::Value>(const GFx::AS3::Value& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const ValueEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != ValueEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && GFx::AS3::StrictEqual(entry->Value.First, key))
                return index;

            index = entry->NextInChain;
            if (index == ValueEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return ValueEntry::EndOfChain;
}
}
}   // namespace f4m_14229ed70

// @f4 0x14229ee30
namespace f4m_14229ee30 {
struct Value_14229dd30;

struct Variant_14229ee30 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
    uint64_t extra2;

    inline void Release();
};

struct Object_14229ee30 {
    Variant_14229ee30 first;
    Variant_14229ee30 second;
};
void FUN_14207db50(Value_14229dd30*);
void FUN_14207dae0(Value_14229dd30*);

inline void Variant_14229ee30::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_14207db50((Value_14229dd30*)this);
        else
            FUN_14207dae0((Value_14229dd30*)this);
    }
}

Object_14229ee30* FUN_14229ee30(Object_14229ee30* self, Object_14229ee30* source)
{
    self->first.bits = source->first.bits;
    self->first.value = source->first.value;
    self->first.extra = source->first.extra;
    self->first.extra2 = source->first.extra2;
    source->first.Release();

    Variant_14229ee30* src2 = &source->second;
    self->second.bits = src2->bits;
    self->second.value = src2->value;
    self->second.extra = src2->extra;
    self->second.extra2 = src2->extra2;
    src2->Release();

    return self;
}
}   // namespace f4m_14229ee30

// @f4 0x14229eee0
namespace f4m_14229eee0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct HashFunctor {};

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

} } }

namespace Scaleform {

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

// src: PC_PDB_2019 0x14229eee0
template <class C, class U, class HashF>
HashNode<C, U, HashF>::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}

template struct HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor>;

}
}   // namespace f4m_14229eee0

// @f4 0x14229efb0
namespace f4m_14229efb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void FUN_14229ee30(void*, void*, void*);

void* FUN_14229efb0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    FUN_14229ee30(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_14229efb0

// @f4 0x14229efd0
namespace f4m_14229efd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void FUN_14229eee0(void*, void*, void*);

void* FUN_14229efd0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    FUN_14229eee0(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_14229efd0

// @f4 0x14229eff0
namespace f4m_14229eff0 {
// src: PC_PDB_2019 0x14229eff0
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    struct HashFunctor
    {
        unsigned int operator()(const Value &v) const;
    };
};

} // AS3
} // GFx

template<class K, class V, class H>
struct HashNode
{
    struct NodeHashF { };

    K Key;
    V Value;

    HashNode();
    HashNode(const HashNode &other);
};

template<class Node, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e);

    long long          NextInChain;
    unsigned long long HashValue;
    Node               Value;
};

typedef HashNode<Scaleform::GFx::AS3::Value,
                 Scaleform::GFx::AS3::Value,
                 Scaleform::GFx::AS3::Value::HashFunctor> AS3HashNode;
typedef HashsetCachedNodeEntry<AS3HashNode, AS3HashNode::NodeHashF> AS3CachedEntry;

template<class Node, class HashF>
HashsetCachedNodeEntry<Node, HashF>::HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e)
    : NextInChain(e.NextInChain)
    , HashValue(e.HashValue)
    , Value(e.Value)
{
}

template class HashsetCachedNodeEntry<AS3HashNode, AS3HashNode::NodeHashF>;

} // Scaleform
}   // namespace f4m_14229eff0
