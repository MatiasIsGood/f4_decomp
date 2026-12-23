// src/f4staging/f4blk_142160000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142162920
namespace f4m_142162920 {
struct Machine_142162920;
struct Target_142162920;

// A tagged value: the low five bits of flags hold the kind, bit 9 marks a weak reference.
struct Value_142162920
{
    uint32_t flags;
    void* bonus;
    Target_142162920* object;
    void* extra;

    Value_142162920() : flags(0), bonus(0) {}
    ~Value_142162920();
};

struct Coerce_142162920
{
    uint8_t unk00;
};

void FUN_1420852c0(Machine_142162920* machine, const void* typeInfo, Value_142162920* result, const Value_142162920* from);
void FUN_1420c6890(uint32_t*);
void FUN_1420c6b30(uint32_t*);
extern const char DAT_142ee1c10;

inline Value_142162920::~Value_142162920()
{
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30(&flags);
        else
            FUN_1420c6890(&flags);
    }
}

// Coerces a value to the wanted object type and stores the resulting object pointer.
Coerce_142162920* FUN_142162920(Coerce_142162920* self, Machine_142162920* machine, Target_142162920** to, const Value_142162920* from)
{
    Value_142162920 result;
    FUN_1420852c0(machine, &DAT_142ee1c10, &result, from);
    *to = result.object;
    return self;
}
}   // namespace f4m_142162920

// @f4 0x1421629a0
namespace f4m_1421629a0 {
// src: PC_PDB_2019 0x1421629a0

// The Scaleform AS3 value type, its type descriptor and the coercion helper this constructor uses
// are not part of the shared headers, so the few pieces this function needs are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class VM;

class Value;

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// Releases the reference a value of a managed type holds.
void FUN_1420c6890(Scaleform::GFx::AS3::Value* value);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// TypeInfo: the reflection descriptor that selects the target type of a coercion.
struct TypeInfo
{
    unsigned long m_typeTag;
};

// Extra: the weak-reference control block a managed value borrows.
struct Extra
{
    void* m_refCount;
};

// The payload of a value; only the object pointer matters for a pointer coercion.
union VU
{
    void* m_pointer;
    unsigned __int64 m_integer;
    double m_number;
};

class Value
{
public:
    Value() : Flags(0)
    {
        Bonus.m_refCount = 0;
    }

    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            bool weak = ((Flags >> 9) & 1) != 0;
            if (weak)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    unsigned long Flags;  // 0x00
    Extra Bonus;          // 0x08
    VU value;             // 0x10

private:
    void ReleaseWeakRef();
};

class Class;

extern TypeInfo DAT_142ebcd38;

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Impl
{

void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& from);

template <class T, class U>
class Coerce
{
public:
    Coerce(VM& vm, U& to, const Value& from);
};

template <class T, class U>
Coerce<T, U>::Coerce(VM& vm, U& to, const Value& from)
{
    Value r;
    CoerceInternal(vm, DAT_142ebcd38, r, from);
    to = static_cast<U>(r.value.m_pointer);
}

template class Coerce<Value, Class*>;

}  // namespace Impl
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421629a0

// @f4 0x142162a20
namespace f4m_142162a20 {
struct Machine_142162920;
struct Value_142162920;

struct Machine_142162a20;
struct Target_142162a20;

// A tagged value: the low five bits of flags hold the kind, bit 9 marks a weak reference.
struct Value_142162a20
{
    uint32_t flags;
    void* bonus;
    Target_142162a20* object;
    void* extra;

    Value_142162a20() : flags(0), bonus(0) {}
    ~Value_142162a20();
};

struct Coerce_142162a20
{
    uint8_t unk00;
};
void FUN_1420852c0(Machine_142162920*, const void*, Value_142162920*, const Value_142162920*);
void FUN_1420c6890(uint32_t*);
void FUN_1420c6b30(uint32_t*);
extern const char DAT_142ec5628;

inline Value_142162a20::~Value_142162a20()
{
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30(&flags);
        else
            FUN_1420c6890(&flags);
    }
}

// Coerces a value to the wanted object type and stores the resulting object pointer.
Coerce_142162a20* FUN_142162a20(Coerce_142162a20* self, Machine_142162a20* machine, Target_142162a20** to, const Value_142162a20* from)
{
    Value_142162a20 result;
    FUN_1420852c0(reinterpret_cast<Machine_142162920*>(machine), &DAT_142ec5628, reinterpret_cast<Value_142162920*>(&result), reinterpret_cast<const Value_142162920*>(from));
    *to = result.object;
    return self;
}
}   // namespace f4m_142162a20

// @f4 0x142162c60
namespace f4m_142162c60 {
// src: PC_PDB_2019 0x142162c60
// Scaleform AS3 ConvertUnsafe<SPtr<Array>, Value>: stores the object into the value, then drops the by-value
// pointer argument.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Array : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other);
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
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
    void AssignUnsafe(Object* v);
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

template <>
ConvertUnsafe<SPtr<Instances::fl::Array>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl::Array> from)
{
    to.AssignUnsafe(from.GetPtr());
}
}
}
}
}
}   // namespace f4m_142162c60

// @f4 0x142162d40
namespace f4m_142162d40 {
// src: PC_PDB_2019 0x142162d40
// Scaleform AS3 ConvertUnsafe<SPtr<Domain>, Value>: stores the object into the value, then drops the by-value
// pointer argument.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Domain : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other);
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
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
    void AssignUnsafe(Object* v);
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

template <>
ConvertUnsafe<SPtr<Instances::fl::Domain>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl::Domain> from)
{
    to.AssignUnsafe(from.GetPtr());
}
}
}
}
}
}   // namespace f4m_142162d40

// @f4 0x142162e20
namespace f4m_142162e20 {
// src: PC_PDB_2019 0x142162e20
// Scaleform AS3 ConvertUnsafe<SPtr<QName>, Value>: stores the object into the value, then drops the by-value
// pointer argument.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class QName : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other);
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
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
    void AssignUnsafe(Object* v);
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

template <>
ConvertUnsafe<SPtr<Instances::fl::QName>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl::QName> from)
{
    to.AssignUnsafe(from.GetPtr());
}
}
}
}
}
}   // namespace f4m_142162e20

// @f4 0x142162e90
namespace f4m_142162e90 {
// src: PC_PDB_2019 0x142162e90

namespace Scaleform { namespace GFx { namespace AS3 {

class GASObject;

template<class T> class SPtr;

// Base of the garbage-collected reference-counted objects: after the vtable
// and the base bookkeeping the reference count sits at 0x20.
template<int N> class RefCountBaseGC
{
    template<class T> friend class SPtr;

public:
    uint8_t  Reserved[0x20];  // 0x00 vtable, interfaces and flags
    uint32_t RefCount;        // 0x20 reference count, low 22 bits

private:
    void ReleaseInternal() const;
};

class Value
{
public:
    void AssignUnsafe(GASObject* o);
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328>
{
};

}}

// Smart pointer owning one reference to a garbage-collected object.
template<class T> class SPtr
{
    T* pObject;  // 0x00

public:
    SPtr(const SPtr& src) : pObject(src.pObject) {}

    T* GetPtr() const { return pObject; }

    ~SPtr()
    {
        T* pObjectRef = pObject;
        if (!pObjectRef)
            return;
        // A parked reference keeps the tag bit set in the stored pointer.
        if ((uintptr_t)pObjectRef & 1)
        {
            pObject = (T*)((uintptr_t)pObjectRef - 1);
            return;
        }
        if (!(pObjectRef->RefCount & 0x3FFFFF))
            return;
        --pObjectRef->RefCount;
        pObjectRef->ReleaseInternal();
    }
};

void FUN_142081560(Value* to, Instances::fl::XML* o);

namespace Impl {

// Stores a pointer to a garbage-collected object in a value without checking
// its type; the caller guarantees it belongs there.
template<class T, class U> class ConvertUnsafe
{
public:
    ConvertUnsafe(U& to, T from);
};

template<class T, class U> ConvertUnsafe<T, U>::ConvertUnsafe(U& to, T from)
{
    FUN_142081560(&to, from.GetPtr());
}

template class ConvertUnsafe<SPtr<Instances::fl::XML>, Value>;

}

}}}
}   // namespace f4m_142162e90

// @f4 0x142162f00
namespace f4m_142162f00 {
// src: PC_PDB_2019 0x142162f00
// Scaleform AS3 ConvertUnsafe<SPtr<XMLList>, Value>: stores the object into the value, then drops the by-value
// pointer argument.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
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

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other);
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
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
    void AssignUnsafe(Object* v);
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

template <>
ConvertUnsafe<SPtr<Instances::fl::XMLList>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl::XMLList> from)
{
    to.AssignUnsafe(from.GetPtr());
}
}
}
}
}
}   // namespace f4m_142162f00
