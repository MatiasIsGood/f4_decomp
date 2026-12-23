// src/f4staging/f4blk_142240000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1422430f0
namespace f4m_1422430f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

// A script value: the kind in the low five bits of Flags, bit 9 marks a weak reference.
class Value {
public:
    enum KindType { kUndefined, kLastPlainKind = 9 };
    enum { kKindMask = 0x1f };

    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return VObj; }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

private:
    void ReleaseWeakRef();
    void FUN_1420c6890();    // releases a strong reference

public:
    unsigned long Flags;
    void* Bonus;
    Object* VObj;
    void* unk18;
};

struct TypeInfo;
class VM;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances { namespace fl_media { class SoundTransform; } }

// The class type of flash.media.SoundTransform.
extern const TypeInfo DAT_142f068c0;

// Default values of the arguments of a thunked call.
template <typename T1>
struct DefArgs1 {
    T1 d0;
};

// Holds the VM and the result slot of a thunked call.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, R& result) : vm(vm), Result(result) {}

    VM& vm;
    R& Result;
};

// Reads the first argument of a thunked call as an instance pointer, or keeps its default when it is missing.
template <typename R, typename T1>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgV0<R>(vm, result)
        , a0(da.d0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, DAT_142f068c0, v, argv[0]);
            a0 = (T1)v.GetObject();
        }
    }

    T1 a0;
};

// src: PC_PDB_2019 0x1422430f0
template UnboxArgV1<const Value, Instances::fl_media::SoundTransform*>::UnboxArgV1(VM&, Value&, unsigned, const Value*, const DefArgs1<Instances::fl_media::SoundTransform*>&);

} } }
}   // namespace f4m_1422430f0

// @f4 0x142243330
namespace f4m_142243330 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Object;
struct TypeInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value); }
}}}
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee5240;   // fl_vec::Vector_objectTI
namespace Scaleform { namespace GFx { namespace AS3 {
inline void ConvertVecObj(VM& vm, Instances::fl_vec::Vector_object*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, DAT_142ee5240, v, from);
    to = reinterpret_cast<Instances::fl_vec::Vector_object*>(v.GetObject());
}
template <class T> struct DefArgs1 { T d0; };
template <class T> class UnboxArgV0;
template <>
class UnboxArgV0<const Value> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) {}
    VM& vm;          // 00
    Value& result;   // 08
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da) : UnboxArgV0<T>(vm, result), a0(da.d0) {
        if (argc > 0)
            ConvertVecObj(vm, a0, argv[0]);
    }
    A0 a0;   // 10
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142243330
template UnboxArgV1<const Value, Instances::fl_vec::Vector_object*>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<Instances::fl_vec::Vector_object*>& da);
}   // namespace f4m_142243330

// @f4 0x1422433c0
namespace f4m_1422433c0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Object;
struct TypeInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
namespace Instances { namespace fl_display { class BitmapData; } }
namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value); }
}}}
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ed9c30;   // fl_display::BitmapDataTI
namespace Scaleform { namespace GFx { namespace AS3 {
inline void ConvertBmpData(VM& vm, Instances::fl_display::BitmapData*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, DAT_142ed9c30, v, from);
    to = reinterpret_cast<Instances::fl_display::BitmapData*>(v.GetObject());
}
template <class T> struct DefArgs1 { T d0; };
template <class T> class UnboxArgV0;
template <>
class UnboxArgV0<long> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(0) {}
    VM& vm;          // 00
    Value& result;   // 08
    long r;          // 10
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da) : UnboxArgV0<T>(vm, result), a0(da.d0) {
        if (argc > 0)
            ConvertBmpData(vm, a0, argv[0]);
    }
    A0 a0;   // 18
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422433c0
template UnboxArgV1<long, Instances::fl_display::BitmapData*>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da);
}   // namespace f4m_1422433c0

// @f4 0x142243650
namespace f4m_142243650 {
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
    SPtr<Instances::fl_display::DisplayObject> res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x142243650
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

template UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142243650

// @f4 0x142243a10
namespace f4m_142243a10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo {};
class Value;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
}
namespace fl_display {
class DisplayObject;
}
}

template <typename T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

template <typename T1>
struct DefArgs1 {
    T1 v1;
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void FUN_1420c6890(Scaleform::GFx::AS3::Value* v);
extern Scaleform::GFx::AS3::TypeInfo DAT_142ed8680;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
    void* VObj2;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        int kind = static_cast<int>(Flags & 0x1f);
        if (kind > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return ((Flags & 0x200) >> 9) != 0;
    }

private:
    void ReleaseWeakRef();
};

template <typename R, typename A1>
class UnboxArgV1 {
public:
    VM* vm;
    Value* result;
    R res;
    A1 v1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A1>& da);
};

// src: PC_PDB_2019 0x142243a10
template <>
UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_display::DisplayObject*>::UnboxArgV1(
    VM& vm,
    Value& result,
    unsigned int argc,
    const Value* argv,
    const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(&vm), result(&result), res(), v1(da.v1) {
    if (argc != 0) {
        Value coerced;
        Impl::CoerceInternal(vm, DAT_142ed8680, coerced, argv[0]);
        v1 = static_cast<Instances::fl_display::DisplayObject*>(coerced.VObj);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142243a10
