// src/f4staging/f4blk_1422a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422aee80
namespace f4m_1422aee80 {
extern "C" char DAT_142c5aa80;

extern "C" void* FUN_1421abe60(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder_1422aee80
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

struct ResultHolder_1422aee80
{
    void* result;
};

ResultHolder_1422aee80* FUN_1422aee80(ResultHolder_1422aee80* self, SourceHolder_1422aee80* source)
{
    void* provider = source->provider;
    void* result = FUN_1421abe60(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422aee80

// @f4 0x1422aeec0
namespace f4m_1422aeec0 {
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
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aeec0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422aeec0

// @f4 0x1422aef20
namespace f4m_1422aef20 {
// src: PC_PDB_2019 0x1422aef20

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class StringManager;

// The three machine words a Value carries behind its type word.
union ValueUnion
{
    uint64_t mWord[3];
};

class Value
{
public:
    Value() : mType(0) {}

    Value(const Value& v) : mType(v.mType), mValue(v.mValue)
    {
        v.AddRef();
    }

    static const Value& GetUndefined();

    static const unsigned int kTypeMask = 0x1f;
    static const unsigned int kManagedFlag = 9;

    void AddRef() const
    {
        if ((int)(mType & kTypeMask) > (int)kManagedFlag)
        {
            if ((unsigned char)(mType >> kManagedFlag) & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    unsigned int mType;     // 0x00
    ValueUnion mValue;      // 0x08
};

namespace Instances
{
namespace fl_vec
{
class Vector_String;
}
}

namespace Impl
{

template <class T, int N, int M, class A>
Value GetMethodDefArg(StringManager&)
{
    return Value::GetUndefined();
}

template Value GetMethodDefArg<Instances::fl_vec::Vector_String, 6, 10, const Value&>(StringManager&);

}
}
}
}
}   // namespace f4m_1422aef20

// @f4 0x1422aef80
namespace f4m_1422aef80 {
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
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aef80
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422aef80

// @f4 0x1422aefe0
namespace f4m_1422aefe0 {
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
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aefe0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422aefe0
