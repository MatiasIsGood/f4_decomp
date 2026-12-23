// src/f4staging/f4blk_142240000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422440c0
namespace f4m_1422440c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed9c30;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f0a010;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_display {
class BitmapData;
}
namespace fl_geom {
class Matrix;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x1422440c0
template <>
UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ed9c30, tmp, argv[0]);
        a1 = static_cast<Instances::fl_display::BitmapData*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142f0a010, tmp, argv[1]);
        a2 = static_cast<Instances::fl_geom::Matrix*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422440c0

// @f4 0x1422441e0
namespace f4m_1422441e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed9c30;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09060;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_display {
class BitmapData;
}
namespace fl_geom {
class Rectangle;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x1422441e0
template <>
UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ed9c30, tmp, argv[0]);
        a1 = static_cast<Instances::fl_display::BitmapData*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142f09060, tmp, argv[1]);
        a2 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422441e0

// @f4 0x142244300
namespace f4m_142244300 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee1c10;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee34d0;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_utils {
class ByteArray;
}
namespace fl_system {
class LoaderContext;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244300
template <>
UnboxArgV2<const Value, Instances::fl_utils::ByteArray*, Instances::fl_system::LoaderContext*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_utils::ByteArray*, Instances::fl_system::LoaderContext*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee1c10, tmp, argv[0]);
        a1 = static_cast<Instances::fl_utils::ByteArray*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee34d0, tmp, argv[1]);
        a2 = static_cast<Instances::fl_system::LoaderContext*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244300

// @f4 0x1422444f0
namespace f4m_1422444f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed8680;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed8680;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x1422444f0
template <>
UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, Instances::fl_display::DisplayObject*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_display::DisplayObject*, Instances::fl_display::DisplayObject*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ed8680, tmp, argv[0]);
        a1 = static_cast<Instances::fl_display::DisplayObject*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ed8680, tmp, argv[1]);
        a2 = static_cast<Instances::fl_display::DisplayObject*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422444f0

// @f4 0x142244920
namespace f4m_142244920 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09060;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee1c10;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
}
namespace fl_utils {
class ByteArray;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244920
template <>
UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, Instances::fl_utils::ByteArray*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_utils::ByteArray*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142f09060, tmp, argv[0]);
        a1 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee1c10, tmp, argv[1]);
        a2 = static_cast<Instances::fl_utils::ByteArray*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244920

// @f4 0x142244a40
namespace f4m_142244a40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09060;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f0a070;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
class ColorTransform;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244a40
template <>
UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, Instances::fl_geom::ColorTransform*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_geom::ColorTransform*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142f09060, tmp, argv[0]);
        a1 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142f0a070, tmp, argv[1]);
        a2 = static_cast<Instances::fl_geom::ColorTransform*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244a40

// @f4 0x142244b60
namespace f4m_142244b60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09060;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee53e0;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
}
namespace fl_vec {
class Vector_uint;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244b60
template <>
UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, Instances::fl_vec::Vector_uint*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_vec::Vector_uint*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142f09060, tmp, argv[0]);
        a1 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee53e0, tmp, argv[1]);
        a2 = static_cast<Instances::fl_vec::Vector_uint*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244b60

// @f4 0x142244c80
namespace f4m_142244c80 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ec5628;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee34d0;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_net {
class URLRequest;
}
namespace fl_system {
class LoaderContext;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244c80
template <>
UnboxArgV2<const Value, Instances::fl_net::URLRequest*, Instances::fl_system::LoaderContext*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_net::URLRequest*, Instances::fl_system::LoaderContext*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ec5628, tmp, argv[0]);
        a1 = static_cast<Instances::fl_net::URLRequest*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee34d0, tmp, argv[1]);
        a2 = static_cast<Instances::fl_system::LoaderContext*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244c80

// @f4 0x142244da0
namespace f4m_142244da0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee5440;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee5380;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_vec {
class Vector_int;
class Vector_double;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244da0
template <>
UnboxArgV2<const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee5440, tmp, argv[0]);
        a1 = static_cast<Instances::fl_vec::Vector_int*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, DAT_142ee5380, tmp, argv[1]);
        a2 = static_cast<Instances::fl_vec::Vector_double*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244da0
