// src/f4staging/f4blk_1422b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b0040
namespace f4m_1422b0040 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b0040
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 22, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0040

// @f4 0x1422b00a0
namespace f4m_1422b00a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b00a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b00a0

// @f4 0x1422b0100
namespace f4m_1422b0100 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b0100
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0100

// @f4 0x1422b0160
namespace f4m_1422b0160 {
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
    static const Value& GetNull();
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
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b0160
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace f4m_1422b0160

// @f4 0x1422b01c0
namespace f4m_1422b01c0 {
// src: PC_PDB_2019 0x1422b01c0

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetUndefined();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_object
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} } } }
}   // namespace f4m_1422b01c0

// @f4 0x1422b0240
namespace f4m_1422b0240 {
extern "C" char DAT_142c5aa80;

extern "C" void* FUN_1421abe60(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;                  
};

struct ResultHolder
{
    void* result;
};

ResultHolder* FUN_1422b0240(ResultHolder* self, SourceHolder* source)
{
    void* provider = source->provider;
    void* result = FUN_1421abe60(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422b0240

// @f4 0x1422b0280
namespace f4m_1422b0280 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0280
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0280

// @f4 0x1422b02e0
namespace f4m_1422b02e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b02e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b02e0

// @f4 0x1422b0340
namespace f4m_1422b0340 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_vec {
class Vector_uint;
}
}

class StringManager;

class Value {
public:
    uint32_t Flags;
    uint64_t Bonus;
    uint64_t V0;
    uint64_t V1;

    static const Value& GetNull();

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V0(other.V0)
        , V1(other.V1)
    {
        other.AddRef();
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    void AddRef() const {
        if ((int32_t)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }
};

namespace Impl {

template <typename T, int N, int M, typename A>
Value GetMethodDefArg(StringManager&);

// src: PC_PDB_2019 0x1422b0340
template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422b0340

// @f4 0x1422b03a0
namespace f4m_1422b03a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b03a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b03a0

// @f4 0x1422b0400
namespace f4m_1422b0400 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0400
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0400

// @f4 0x1422b0460
namespace f4m_1422b0460 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0460
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0460

// @f4 0x1422b04c0
namespace f4m_1422b04c0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b04c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b04c0

// @f4 0x1422b0560
namespace f4m_1422b0560 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0560
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0560

// @f4 0x1422b05c0
namespace f4m_1422b05c0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b05c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b05c0

// @f4 0x1422b0620
namespace f4m_1422b0620 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0620
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0620

// @f4 0x1422b0680
namespace f4m_1422b0680 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0680
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0680
