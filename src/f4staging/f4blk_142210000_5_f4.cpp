// src/f4staging/f4blk_142210000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422156d0
namespace f4m_1422156d0 {
// src: PC_PDB_2019 0x1422156d0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM;
class Value;
struct TypeInfo;

namespace Instances
{
namespace fl_display
{
class InteractiveObject;
}
}

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& typeInfo, Value& value, const Value& v);
}

extern TypeInfo DAT_142ed5d90;
void FUN_1420c6890(Value* value);

class Value
{
public:
    Value()
        : Flags(0), Bonus(0)
    {
    }

    ~Value()
    {
        if ((Flags & 0x1F) > 9)
        {
            bool weakRef = ((unsigned)Flags >> 9) & 1;
            if (weakRef)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int Flags;
    unsigned __int64 Bonus;
    union
    {
        void* m_object;
        unsigned __int64 m_bits[2];
    } value;

private:
    void ReleaseWeakRef();
};

template <typename T>
void ReadArg(VM& vm, unsigned n, T& result, unsigned argc, const Value* argv)
{
    if (argc <= n)
        return;
    Value value;
    Impl::CoerceInternal(vm, DAT_142ed5d90, value, argv[n]);
    result = (T)value.value.m_object;
}

template void ReadArg<Instances::fl_display::InteractiveObject*>(
    VM& vm, unsigned n, Instances::fl_display::InteractiveObject*& result, unsigned argc, const Value* argv);
}
}
}
}   // namespace f4m_1422156d0

// @f4 0x142215c20
namespace f4m_142215c20 {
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

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ecedd8;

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

namespace Instances { namespace fl_events { 
class Event;
}}

// src: PC_PDB_2019 0x142215c20
template <>
Impl::Coerce<Value, Instances::fl_events::Event*>::Coerce(VM& vm, Instances::fl_events::Event*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ecedd8, v, from);
    to = static_cast<Instances::fl_events::Event*>(v.GetObject());
}

}}}
}   // namespace f4m_142215c20

// @f4 0x142215ca0
namespace f4m_142215ca0 {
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

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ed5d90;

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

namespace Instances { namespace fl_display { 
class InteractiveObject;
}}

// src: PC_PDB_2019 0x142215ca0
template <>
Impl::Coerce<Value, Instances::fl_display::InteractiveObject*>::Coerce(VM& vm, Instances::fl_display::InteractiveObject*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ed5d90, v, from);
    to = static_cast<Instances::fl_display::InteractiveObject*>(v.GetObject());
}

}}}
}   // namespace f4m_142215ca0

// @f4 0x142215d20
namespace f4m_142215d20 {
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

namespace Instances { namespace fl_events { 
class Event : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142215d20
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_events::Event>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_events::Event> from)
{
    to.FUN_142081560(from.GetPtr());
}

}}}
}   // namespace f4m_142215d20

// @f4 0x142215d90
namespace f4m_142215d90 {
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

namespace Instances { namespace fl_display { 
class InteractiveObject : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142215d90
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::InteractiveObject>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::InteractiveObject> from)
{
    to.FUN_142081560(from.GetPtr());
}

}}}
}   // namespace f4m_142215d90
