// src/f4staging/f4blk_142150000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215e020
namespace f4m_14215e020 {
// src: PC_PDB_2019 0x14215e020 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215e020()
{
    return Value(Value::GetNull());
}
}   // namespace f4m_14215e020

// @f4 0x14215e080
namespace f4m_14215e080 {
// src: PC_PDB_2019 0x14215e080 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215e080()
{
    return Value(Value::GetUndefined());
}
}   // namespace f4m_14215e080

// @f4 0x14215e0e0
namespace f4m_14215e0e0 {
// src: PC_PDB_2019 0x14215e0e0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215e0e0()
{
    return Value(Value::GetNull());
}
}   // namespace f4m_14215e0e0

// @f4 0x14215e140
namespace f4m_14215e140 {
// src: PC_PDB_2019 0x14215e140 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215e140()
{
    return Value(Value::GetUndefined());
}
}   // namespace f4m_14215e140

// @f4 0x14215e1b0
namespace f4m_14215e1b0 {
// src: PC_PDB_2019 0x14215e1b0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value FUN_14215e1b0()
{
    return Value(Value::GetUndefined());
}
}   // namespace f4m_14215e1b0

// @f4 0x14215e220
namespace f4m_14215e220 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 14 of Array: undefined.  src: PC_PDB_2019 0x14215e220
template <>
Value GetMethodDefArg<Instances::fl::Array, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e220

// @f4 0x14215e280
namespace f4m_14215e280 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 15 of Array: null.  src: PC_PDB_2019 0x14215e280
template <>
Value GetMethodDefArg<Instances::fl::Array, 15, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e280

// @f4 0x14215e2e0
namespace f4m_14215e2e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 15 of Array: undefined.  src: PC_PDB_2019 0x14215e2e0
template <>
Value GetMethodDefArg<Instances::fl::Array, 15, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e2e0

// @f4 0x14215e340
namespace f4m_14215e340 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Classes {
namespace fl {
class Date;
} // namespace fl
} // namespace Classes

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 0 of Date: undefined.  src: PC_PDB_2019 0x14215e340
template <>
Value GetMethodDefArg<Classes::fl::Date, 0, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e340

// @f4 0x14215e5c0
namespace f4m_14215e5c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class GlobalObjectCPP;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 56 of GlobalObjectCPP: undefined.  src: PC_PDB_2019 0x14215e5c0
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 56, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e5c0

// @f4 0x14215e6c0
namespace f4m_14215e6c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class GlobalObjectCPP;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 85 of GlobalObjectCPP: undefined.  src: PC_PDB_2019 0x14215e6c0
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 85, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e6c0

// @f4 0x14215e760
namespace f4m_14215e760 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class GlobalObjectCPP;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 88 of GlobalObjectCPP: undefined.  src: PC_PDB_2019 0x14215e760
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 88, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e760

// @f4 0x14215e7c0
namespace f4m_14215e7c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kFunction = 9
    };

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    static const Value& GetUndefined();

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    void AddRef() const {
        if (static_cast<int>(Flags & 0x1F) > kFunction) {
            if ((static_cast<uint8_t>(Flags >> 9) & 1) != 0) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    uint32_t Flags;
    void* Bonus;
    struct V {
        uint64_t a;
        uint64_t b;
    } value;
};

namespace Impl {

template <typename T, int M, int N, typename ArgType>
Value GetMethodDefArg(StringManager& sm);

// src: PC_PDB_2019 0x14215e7c0
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 89, 0, const Value&>(StringManager& sm) {
    (void)sm;
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e7c0

// @f4 0x14215e9a0
namespace f4m_14215e9a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Classes {
namespace fl {
class XML;
} // namespace fl
} // namespace Classes

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 2 of XML: null.  src: PC_PDB_2019 0x14215e9a0
template <>
Value GetMethodDefArg<Classes::fl::XML, 2, 0, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215e9a0

// @f4 0x14215ea00
namespace f4m_14215ea00 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

// A script value: kind flags, a weak-reference proxy and a 16-byte payload.
class Value {
public:
    enum KindType {
        kUndefined, kBoolean, kInt, kUInt, kNumber, kString,
        kFunction, kObject, kClass, kNamespace, kThunk, kVTableInd,
        kMethodInd, kThunkClosure, kVTableIndClosure, kInstanceTraits, kClassTraits
    };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    struct VU {
        uint64_t lo;
        uint64_t hi;
    };

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    uint32_t Flags;
    void* Bonus;
    VU value;
};

namespace Classes { namespace fl { class XML; } }

namespace Impl {

// The default value of an optional method argument: null.
template <class T, int N, int M, class V>
Value GetMethodDefArg(StringManager&)
{
    return Value::GetNull();
}

// src: PC_PDB_2019 0x14215ea00
template Value GetMethodDefArg<Classes::fl::XML, 3, 0, const Value&>(StringManager&);

}

}}}
}   // namespace f4m_14215ea00

// @f4 0x14215ea60
namespace f4m_14215ea60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 1 of XML: undefined.  src: PC_PDB_2019 0x14215ea60
template <>
Value GetMethodDefArg<Instances::fl::XML, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ea60

// @f4 0x14215eae0
namespace f4m_14215eae0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 5 of XML: undefined.  src: PC_PDB_2019 0x14215eae0
template <>
Value GetMethodDefArg<Instances::fl::XML, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215eae0

// @f4 0x14215eb40
namespace f4m_14215eb40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 6 of XML: undefined.  src: PC_PDB_2019 0x14215eb40
template <>
Value GetMethodDefArg<Instances::fl::XML, 6, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215eb40

// @f4 0x14215eba0
namespace f4m_14215eba0 {
// Scaleform::GFx::AS3::Value layout: 32 bytes. // src: PDB 1.10.155
struct AS3Value
{
    unsigned int Flags;       // 0x00
    unsigned char pad0[4];    // 0x04
    void* pWeakProxy;         // 0x08  Bonus.pWeakProxy
    __int64 value1;           // 0x10  value.VS._1
    void* pVObj;              // 0x18  value.VS._2.VObj
};

struct StringManager;  // src: PC_PDB_2019 0x14215eba0

extern "C" const AS3Value* FUN_1420ae1d0();          // GetUndefined
extern "C" void FUN_14207db50(const AS3Value*);       // AddRefWeakRef
extern "C" void FUN_14207dae0(const AS3Value*);       // AddRefInternal

// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl::XML,7,0,Scaleform::GFx::AS3::Value const&>  // src: PC_PDB_2019 0x14215eba0
AS3Value FUN_14215eba0(StringManager&)  // src: PC_PDB_2019 0x14215eba0
{
    const AS3Value* undefValue = FUN_1420ae1d0();
    unsigned int flags = undefValue->Flags;

    AS3Value result;
    result.pWeakProxy = undefValue->pWeakProxy;
    result.Flags = flags;
    result.value1 = undefValue->value1;
    result.pVObj = undefValue->pVObj;

    if ((int)(flags & 0x1Fu) > 9)
    {
        unsigned char refKind = (unsigned char)(flags >> 9);
        if ((refKind & 1u) != 0u)
        {
            FUN_14207db50(undefValue);
            return result;
        }
        FUN_14207dae0(undefValue);
    }
    return result;
}
}   // namespace f4m_14215eba0

// @f4 0x14215ec00
namespace f4m_14215ec00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 9 of XML: undefined.  src: PC_PDB_2019 0x14215ec00
template <>
Value GetMethodDefArg<Instances::fl::XML, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ec00

// @f4 0x14215ec60
namespace f4m_14215ec60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 20 of XML: undefined.  src: PC_PDB_2019 0x14215ec60
template <>
Value GetMethodDefArg<Instances::fl::XML, 20, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ec60

// @f4 0x14215ecc0
namespace f4m_14215ecc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 20 of XML: undefined.  src: PC_PDB_2019 0x14215ecc0
template <>
Value GetMethodDefArg<Instances::fl::XML, 20, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ecc0

// @f4 0x14215ed20
namespace f4m_14215ed20 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 21 of XML: undefined.  src: PC_PDB_2019 0x14215ed20
template <>
Value GetMethodDefArg<Instances::fl::XML, 21, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ed20

// @f4 0x14215ed80
namespace f4m_14215ed80 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 21 of XML: undefined.  src: PC_PDB_2019 0x14215ed80
template <>
Value GetMethodDefArg<Instances::fl::XML, 21, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ed80

// @f4 0x14215ede0
namespace f4m_14215ede0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 31 of XML: undefined.  src: PC_PDB_2019 0x14215ede0
template <>
Value GetMethodDefArg<Instances::fl::XML, 31, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ede0

// @f4 0x14215ee40
namespace f4m_14215ee40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 32 of XML: undefined.  src: PC_PDB_2019 0x14215ee40
template <>
Value GetMethodDefArg<Instances::fl::XML, 32, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ee40

// @f4 0x14215eea0
namespace f4m_14215eea0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 33 of XML: undefined.  src: PC_PDB_2019 0x14215eea0
template <>
Value GetMethodDefArg<Instances::fl::XML, 33, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215eea0

// @f4 0x14215ef00
namespace f4m_14215ef00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 33 of XML: undefined.  src: PC_PDB_2019 0x14215ef00
template <>
Value GetMethodDefArg<Instances::fl::XML, 33, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ef00

// @f4 0x14215ef60
namespace f4m_14215ef60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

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

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 34 of XML: undefined.  src: PC_PDB_2019 0x14215ef60
template <>
Value GetMethodDefArg<Instances::fl::XML, 34, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215ef60

// @f4 0x14215efc0
namespace f4m_14215efc0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class StringManager;
class Value {
public:
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), VObj(other.VObj), VObj2(other.VObj2) {
        if (other.IsRefCounted()) {
            if (other.IsWeakRef())
                other.AddRefWeakRef();
            else
                other.AddRefInternal();
        }
    }
    static const Value& GetUndefined();
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    void* VObj;       // 10
    void* VObj2;      // 18
};
namespace Instances { namespace fl { class XML; } }
namespace Impl {
template <class T, int N, int M, class A>
Value GetMethodDefArg(StringManager& sm);
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14215efc0
template <>
Value Impl::GetMethodDefArg<Instances::fl::XML, 35, 0, const Value&>(StringManager& sm) {
    return Value::GetUndefined();
}
}   // namespace f4m_14215efc0
