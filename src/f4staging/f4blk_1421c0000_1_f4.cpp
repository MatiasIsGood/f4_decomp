// src/f4staging/f4blk_1421c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1421c12b0
namespace f4m_1421c12b0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebd460;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl { 
class Array;
}}

// src: PC_PDB_2019 0x1421c12b0
template <>
Impl::Coerce<Value, Instances::fl::Array*>::Coerce(VM& vm, Instances::fl::Array*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ebd460, v, from);
    to = static_cast<Instances::fl::Array*>(v.GetObject());
}

}}}
}   // namespace f4m_1421c12b0

// @f4 0x1421c1330
namespace f4m_1421c1330 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ec4830;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_net { 
class NetConnection;
}}

// src: PC_PDB_2019 0x1421c1330
template <>
Impl::Coerce<Value, Instances::fl_net::NetConnection*>::Coerce(VM& vm, Instances::fl_net::NetConnection*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ec4830, v, from);
    to = static_cast<Instances::fl_net::NetConnection*>(v.GetObject());
}

}}}
}   // namespace f4m_1421c1330

// @f4 0x1421c13e0
namespace f4m_1421c13e0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_net { 
class SharedObject : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1421c13e0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_net::SharedObject>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_net::SharedObject> from)
{
    to.FUN_142081560(from.GetPtr());
}

}}}
}   // namespace f4m_1421c13e0

// @f4 0x1421c1dc0
namespace f4m_1421c1dc0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

struct ObjectTraits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool Coerce(const Value& src, Value& dst);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
    class SharedObject { uint64_t qF; };
}
}

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    SPtr<Class> res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x1421c1dc0
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<SPtr<Instances::fl_net::SharedObject>, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c1dc0
