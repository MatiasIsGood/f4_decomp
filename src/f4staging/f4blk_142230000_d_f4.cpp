// src/f4staging/f4blk_142230000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223d1d0
namespace f4m_14223d1d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_accessibility {
class AccessibilityProperties;
} // namespace fl_accessibility
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142f07e60;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a AccessibilityProperties object, coercing it to that type first.  src: PC_PDB_2019 0x14223d1d0
template <>
void Convert<Instances::fl_accessibility::AccessibilityProperties*, Value>(VM& vm, Instances::fl_accessibility::AccessibilityProperties*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142f07e60, v, from);
    to = static_cast<Instances::fl_accessibility::AccessibilityProperties*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d1d0

// @f4 0x14223d230
namespace f4m_14223d230 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class BitmapData;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ed9c30;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a BitmapData object, coercing it to that type first.  src: PC_PDB_2019 0x14223d230
template <>
void Convert<Instances::fl_display::BitmapData*, Value>(VM& vm, Instances::fl_display::BitmapData*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ed9c30, v, from);
    to = static_cast<Instances::fl_display::BitmapData*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d230

// @f4 0x14223d2f0
namespace f4m_14223d2f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class ColorTransform;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142f0a070;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a ColorTransform object, coercing it to that type first.  src: PC_PDB_2019 0x14223d2f0
template <>
void Convert<Instances::fl_geom::ColorTransform*, Value>(VM& vm, Instances::fl_geom::ColorTransform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142f0a070, v, from);
    to = static_cast<Instances::fl_geom::ColorTransform*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d2f0

// @f4 0x14223d350
namespace f4m_14223d350 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class DisplayObject;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ed8680;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a DisplayObject object, coercing it to that type first.  src: PC_PDB_2019 0x14223d350
template <>
void Convert<Instances::fl_display::DisplayObject*, Value>(VM& vm, Instances::fl_display::DisplayObject*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ed8680, v, from);
    to = static_cast<Instances::fl_display::DisplayObject*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d350

// @f4 0x14223d3b0
namespace f4m_14223d3b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_system {
class LoaderContext;
} // namespace fl_system
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee34d0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a LoaderContext object, coercing it to that type first.  src: PC_PDB_2019 0x14223d3b0
template <>
void Convert<Instances::fl_system::LoaderContext*, Value>(VM& vm, Instances::fl_system::LoaderContext*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ee34d0, v, from);
    to = static_cast<Instances::fl_system::LoaderContext*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d3b0

// @f4 0x14223d470
namespace f4m_14223d470 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void FUN_1420c6890(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    void* GetObject() const { return pObject; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

namespace Instances { namespace fl { class Object; } }

// src: Scaleform SDK (AS3 class traits; Coerce is virtual slot 11)
class Traits
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual bool Coerce(const Value& value, Value& result) const;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the member used here)
class VM
{
public:
    Traits& GetClassTraitsObject() const { return *TraitsObject; }

    char unk000[0x1d8];
    Traits* TraitsObject;   // 1d8
};

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d470
// Coerces an AS3 value to an Object instance pointer.
template <>
void Convert<Instances::fl::Object*, Value>(VM& vm, Instances::fl::Object*& to, const Value& from)
{
    Value result;
    if (vm.GetClassTraitsObject().Coerce(from, result))
        to = static_cast<Instances::fl::Object*>(result.GetObject());
}

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_14223d470

// @f4 0x14223d4e0
namespace f4m_14223d4e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class Point;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142f09120;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Point object, coercing it to that type first.  src: PC_PDB_2019 0x14223d4e0
template <>
void Convert<Instances::fl_geom::Point*, Value>(VM& vm, Instances::fl_geom::Point*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142f09120, v, from);
    to = static_cast<Instances::fl_geom::Point*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d4e0

// @f4 0x14223d5a0
namespace f4m_14223d5a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_media {
class SoundTransform;
} // namespace fl_media
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142f068c0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a SoundTransform object, coercing it to that type first.  src: PC_PDB_2019 0x14223d5a0
template <>
void Convert<Instances::fl_media::SoundTransform*, Value>(VM& vm, Instances::fl_media::SoundTransform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142f068c0, v, from);
    to = static_cast<Instances::fl_media::SoundTransform*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d5a0

// @f4 0x14223d600
namespace f4m_14223d600 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class Sprite;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ed7ff0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Sprite object, coercing it to that type first.  src: PC_PDB_2019 0x14223d600
template <>
void Convert<Instances::fl_display::Sprite*, Value>(VM& vm, Instances::fl_display::Sprite*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ed7ff0, v, from);
    to = static_cast<Instances::fl_display::Sprite*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d600

// @f4 0x14223d660
namespace f4m_14223d660 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class Transform;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142f090c0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Transform object, coercing it to that type first.  src: PC_PDB_2019 0x14223d660
template <>
void Convert<Instances::fl_geom::Transform*, Value>(VM& vm, Instances::fl_geom::Transform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142f090c0, v, from);
    to = static_cast<Instances::fl_geom::Transform*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d660

// @f4 0x14223d6c0
namespace f4m_14223d6c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class Vector3D;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142f08db8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Vector3D object, coercing it to that type first.  src: PC_PDB_2019 0x14223d6c0
template <>
void Convert<Instances::fl_geom::Vector3D*, Value>(VM& vm, Instances::fl_geom::Vector3D*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142f08db8, v, from);
    to = static_cast<Instances::fl_geom::Vector3D*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d6c0

// @f4 0x14223d780
namespace f4m_14223d780 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_vec {
class Vector_int;
} // namespace fl_vec
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee5440;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Vector_int object, coercing it to that type first.  src: PC_PDB_2019 0x14223d780
template <>
void Convert<Instances::fl_vec::Vector_int*, Value>(VM& vm, Instances::fl_vec::Vector_int*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ee5440, v, from);
    to = static_cast<Instances::fl_vec::Vector_int*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d780

// @f4 0x14223d7e0
namespace f4m_14223d7e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

struct TypeInfo;

namespace Instances {
namespace fl_vec {
class Vector_object;
}
}

class Value;

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kThunk = 9
    };

    unsigned long Flags;
    void* pWeakProxy;
    void* VObj;
    void* Pad;

    Value() : Flags(0), pWeakProxy(nullptr) {}

    ~Value() {
        if (GetKind() > kThunk) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsWeakRef() const {
        return ((Flags & 0x200) != 0);
    }

    void* GetObject() const {
        return VObj;
    }

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
}

extern const TypeInfo DAT_142ee5240;

template <typename To, typename From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d7e0
template <>
void Convert<Instances::fl_vec::Vector_object*, Value>(
    VM& vm, Instances::fl_vec::Vector_object*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, DAT_142ee5240, v, from);
    to = static_cast<Instances::fl_vec::Vector_object*>(v.GetObject());
}

}
}
}
}   // namespace f4m_14223d7e0

// @f4 0x14223d840
namespace f4m_14223d840 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_vec {
class Vector_uint;
} // namespace fl_vec
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee53e0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Vector_uint object, coercing it to that type first.  src: PC_PDB_2019 0x14223d840
template <>
void Convert<Instances::fl_vec::Vector_uint*, Value>(VM& vm, Instances::fl_vec::Vector_uint*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ee53e0, v, from);
    to = static_cast<Instances::fl_vec::Vector_uint*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d840
