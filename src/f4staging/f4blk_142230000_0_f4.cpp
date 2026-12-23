// src/f4staging/f4blk_142230000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422300c0
namespace f4m_1422300c0 {
struct VU_1422300c0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422300c0(uint32_t u) : VUInt(u) {}
};

struct Value_1422300c0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422300c0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422300c0(u);
    }
};

struct VM_1422300c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422300c0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422300c0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422300c0 DAT_146580360;

struct UnboxResult_1422300c0 {
    VM_1422300c0* vm;
    Value_1422300c0* result;
    uint32_t val;
    UnboxResult_1422300c0(VM_1422300c0& v, Value_1422300c0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422300c0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422300c0
void FUN_1422300c0(
    const void*,
    VM_1422300c0& vm,
    const ThunkInfo_1422300c0& ti,
    Value_1422300c0& result
) {
    UnboxResult_1422300c0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580360.adj;
    DAT_146580360.fn(self, ur.val);
}
}   // namespace f4m_1422300c0

// @f4 0x1422301b0
namespace f4m_1422301b0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class InteractiveObject : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::InteractiveObject::*DAT_1465802b0)(bool& result);

// src: PC_PDB_2019 0x1422301b0
template <>
void ThunkFunc0<Instances::fl_display::InteractiveObject, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::InteractiveObject*>(_this.GetObject())->*DAT_1465802b0)(args.r);
}
}   // namespace f4m_1422301b0

// @f4 0x142230220
namespace f4m_142230220 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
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

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_text { 
class TextSnapshot : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObjectContainer : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObjectContainer::*DAT_14657ff90)(SPtr<Instances::fl_text::TextSnapshot>& result);

// src: PC_PDB_2019 0x142230220
template <>
void ThunkFunc0<Instances::fl_display::DisplayObjectContainer, 5, SPtr<Instances::fl_text::TextSnapshot> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* obj = static_cast<Instances::fl_display::DisplayObjectContainer*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_text::TextSnapshot> args(vm, result);
    (obj->*DAT_14657ff90)(args.r);
}
}   // namespace f4m_142230220

// @f4 0x142230360
namespace f4m_142230360 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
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

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fbe0)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142230360
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 8, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*DAT_14657fbe0)(args.r);
}
}   // namespace f4m_142230360

// @f4 0x142230410
namespace f4m_142230410 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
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

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*DAT_1465807b0)(SPtr<Instances::fl_display::Sprite>& result);

// src: PC_PDB_2019 0x142230410
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 4, SPtr<Instances::fl_display::Sprite> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Sprite> args(vm, result);
    (obj->*DAT_1465807b0)(args.r);
}
}   // namespace f4m_142230410

// @f4 0x1422304c0
namespace f4m_1422304c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj_1422304c0 : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422304c0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422304c0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422304c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422304c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422304c0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422304c0 DAT_1465804d0;

static inline void AssignSPtr_1422304c0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422304c0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422304c0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422304c0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422304c0 {
    VM_1422304c0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422304c0> arg;

    UnboxArgV0_1422304c0(VM_1422304c0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422304c0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422304c0(r, arg);
        }
    }
};

struct UnboxArgV1_1422304c0 : public UnboxArgV0_1422304c0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422304c0(VM_1422304c0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422304c0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422304c0
void FUN_1422304c0(
    const void*,
    VM_1422304c0& vm,
    const ThunkInfo_1422304c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422304c0(GetDef_1422304c0()));
    UnboxArgV1_1422304c0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465804d0.adj;
        DAT_1465804d0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422304c0

// @f4 0x142230750
namespace f4m_142230750 {
struct VU_142230750 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142230750(uint32_t u) : VUInt(u) {}
};

struct Value_142230750 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142230750 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_142230750(u);
    }
};

struct VM_142230750 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142230750 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142230750 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142230750 DAT_1465808f0;

struct UnboxResult_142230750 {
    VM_142230750* vm;
    Value_142230750* result;
    uint32_t val;
    UnboxResult_142230750(VM_142230750& v, Value_142230750& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142230750() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142230750
void FUN_142230750(
    const void*,
    VM_142230750& vm,
    const ThunkInfo_142230750& ti,
    Value_142230750& result
) {
    UnboxResult_142230750 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465808f0.adj;
    DAT_1465808f0.fn(self, ur.val);
}
}   // namespace f4m_142230750

// @f4 0x1422307c0
namespace f4m_1422307c0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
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

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_system { 
class ApplicationDomain : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580370)(SPtr<Instances::fl_system::ApplicationDomain>& result);

// src: PC_PDB_2019 0x1422307c0
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 1, SPtr<Instances::fl_system::ApplicationDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::ApplicationDomain> args(vm, result);
    (obj->*DAT_146580370)(args.r);
}
}   // namespace f4m_1422307c0

// @f4 0x142230a90
namespace f4m_142230a90 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double FUN_1421ae900();

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(FUN_1421ae900()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fe80)(double& result);

// src: PC_PDB_2019 0x142230a90
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 50, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fe80)(args.r);
}
}   // namespace f4m_142230a90

// @f4 0x142230b00
namespace f4m_142230b00 {
struct AS3Value_142230b00;
struct AS3Obj_142230b00;

extern "C" {
void FUN_1420c6b30(AS3Value_142230b00* v);
void FUN_1420c6890(AS3Value_142230b00* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142230b00* outVal, const AS3Value_142230b00* srcVal);
void FUN_142081560(AS3Value_142230b00* val, AS3Obj_142230b00* obj);
void FUN_1420c6790(const AS3Obj_142230b00* obj);
extern uint8_t DAT_142ed8680;
}

struct AS3Obj_142230b00 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            FUN_1420c6790(this);
        }
    }
};

struct SPtr_142230b00 {
    AS3Obj_142230b00* pObject;

    SPtr_142230b00() : pObject(0) {}
    SPtr_142230b00(const SPtr_142230b00& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142230b00() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142230b00*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142230b00 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142230b00() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142230b00();
};

AS3Value_142230b00::~AS3Value_142230b00() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142230b00 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142230b00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142230b00 {
    void (*fn)(void*, SPtr_142230b00&, AS3Obj_142230b00*);
    int32_t adj;
};

extern "C" MemberFnPtr_142230b00 DAT_14657ffa0;

static inline void AssignSPtr_142230b00(AS3Value_142230b00* result, SPtr_142230b00 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142230b00 {
    VM_142230b00* vm;
    AS3Value_142230b00* result;
    SPtr_142230b00 arg;

    UnboxArgV0_142230b00(VM_142230b00& v, AS3Value_142230b00& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142230b00() {
        if (!vm->ExceptionThrown) {
            AS3Value_142230b00* r = result;
            AssignSPtr_142230b00(r, arg);
        }
    }
};

struct UnboxArgV1_142230b00 : public UnboxArgV0_142230b00 {
    AS3Obj_142230b00* v1;

    UnboxArgV1_142230b00(VM_142230b00& vm, AS3Value_142230b00& r, uint32_t argc, const AS3Value_142230b00* argv)
        : UnboxArgV0_142230b00(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142230b00 conv;
            FUN_1420852c0(&vm, &DAT_142ed8680, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142230b00*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142230b00
void FUN_142230b00(
    const void*,
    VM_142230b00& vm,
    const ThunkInfo_142230b00& ti,
    AS3Value_142230b00& result,
    uint32_t argc,
    const AS3Value_142230b00* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142230b00 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ffa0.adj;
        DAT_14657ffa0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142230b00

// @f4 0x142230c40
namespace f4m_142230c40 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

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

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142ebd460;
extern void (Instances::fl_display::DisplayObject::*DAT_14657fbf0)(Value& result, Instances::fl::Array* a0);

// src: PC_PDB_2019 0x142230c40
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 9, const Value, Instances::fl::Array*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl::Array, DAT_142ebd460> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657fbf0)(args.Result, args.a0);
}
}   // namespace f4m_142230c40

// @f4 0x142230cf0
namespace f4m_142230cf0 {
// src: PC_PDB_2019 0x142230cf0
// Scaleform AS3 thunk for Sprite method 5 (one Sprite argument, result written straight into the result value):
// coerces the argument to a Sprite (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_display
{
class __multiple_inheritance Sprite;
}
}
namespace Instances
{
namespace fl_display
{
class Sprite;
}
}

extern const TypeInfo DAT_142ed7ff0;   // the Sprite class's type info

typedef void (Instances::fl_display::Sprite::*SpriteMethod142230cf0)(const Value& result,
                                                             Instances::fl_display::Sprite* a0);
extern SpriteMethod142230cf0 DAT_1465807c0;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, DAT_142ed7ff0, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_display::Sprite, 5, const Value, Instances::fl_display::Sprite*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_display::Sprite* self = reinterpret_cast<Instances::fl_display::Sprite*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_display::Sprite*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_display::Sprite*>(0));
    if (!vm.IsException())
        (self->*DAT_1465807c0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142230cf0

// @f4 0x142230da0
namespace f4m_142230da0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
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

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580900)(SPtr<Instances::fl_geom::Rectangle>& result);

// src: PC_PDB_2019 0x142230da0
template <>
void ThunkFunc0<Instances::fl_display::Stage, 11, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Rectangle> args(vm, result);
    (obj->*DAT_146580900)(args.r);
}
}   // namespace f4m_142230da0

// @f4 0x142230e50
namespace f4m_142230e50 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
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

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580380)(SPtr<Instances::fl_utils::ByteArray>& result);

// src: PC_PDB_2019 0x142230e50
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 2, SPtr<Instances::fl_utils::ByteArray> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_utils::ByteArray> args(vm, result);
    (obj->*DAT_146580380)(args.r);
}
}   // namespace f4m_142230e50

// @f4 0x142230f00
namespace f4m_142230f00 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

struct VU_142230f00 {
    union {
        bool VBool;
        uint64_t ValLo;
    };
    uint64_t ValHi;
    VU_142230f00() {}
    explicit VU_142230f00(bool b) : VBool(b) {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142230f00 value;

    CheckResult Convert2String(ASString& result) const;
    void SetBoolUnsafe(bool b) {
        Flags = (Flags & ~0x1eU) | 1U;
        value = VU_142230f00(b);
    }
};

struct StringManager_142230f00 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_142230f00 {
    uint8_t unk00[0x208];
    StringManager_142230f00* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_142230f00* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Instances {
namespace fl_display {
class Stage;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_142230f00 {
    void (*fn)(void*, bool&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142230f00 DAT_146580b80;

struct ASStringEmpty_142230f00 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142230f00(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142230f00() { pNode->Release(); }
};

struct BoxArgRetStr_142230f00 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool r;

    BoxArgRetStr_142230f00(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(false) {}
    ~BoxArgRetStr_142230f00() {
        if (!vm->ExceptionThrown) {
            result->SetBoolUnsafe(r);
        }
    }
};

struct UnboxArgStr_142230f00 : BoxArgRetStr_142230f00 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_142230f00(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_142230f00(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].value.ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x142230f00
template <>
void ThunkFunc1<Instances::fl_display::Stage, 51, bool, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.value.ValLo);
    ASStringEmpty_142230f00 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_142230f00 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_146580b80.adj;
        DAT_146580b80.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142230f00
