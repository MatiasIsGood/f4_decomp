// src/f4staging/f4blk_142230000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142232030
namespace f4m_142232030 {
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
class Sprite : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*DAT_1465807f0)(bool& result);

// src: PC_PDB_2019 0x142232030
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Sprite*>(_this.GetObject())->*DAT_1465807f0)(args.r);
}
}   // namespace f4m_142232030

// @f4 0x1422320a0
namespace f4m_1422320a0 {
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
class LoaderInfo : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_1465803b0)(bool& result);

// src: PC_PDB_2019 0x1422320a0
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject())->*DAT_1465803b0)(args.r);
}
}   // namespace f4m_1422320a0

// @f4 0x142232110
namespace f4m_142232110 {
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
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580930)(double& result);

// src: PC_PDB_2019 0x142232110
template <>
void ThunkFunc0<Instances::fl_display::Stage, 14, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_146580930)(args.r);
}
}   // namespace f4m_142232110

// @f4 0x142232180
namespace f4m_142232180 {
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

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142ed8680;
extern void (Instances::fl_display::SimpleButton::*DAT_146580680)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x142232180
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 1, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, DAT_142ed8680> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580680)(args.Result, args.a0);
}
}   // namespace f4m_142232180

// @f4 0x142232250
namespace f4m_142232250 {
struct AS3Value_142232250;
struct AS3Obj_142232250;

extern "C" {
void FUN_1420c6b30(AS3Value_142232250* v);
void FUN_1420c6890(AS3Value_142232250* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142232250* outVal, const AS3Value_142232250* srcVal);
void FUN_142081560(AS3Value_142232250* val, AS3Obj_142232250* obj);
void FUN_1420c6790(const AS3Obj_142232250* obj);
extern uint8_t DAT_142ed8680;
}

struct AS3Obj_142232250 {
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

struct SPtr_142232250 {
    AS3Obj_142232250* pObject;

    SPtr_142232250() : pObject(0) {}
    SPtr_142232250(const SPtr_142232250& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142232250() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142232250*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142232250 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142232250() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142232250();
};

AS3Value_142232250::~AS3Value_142232250() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142232250 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142232250 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142232250 {
    void (*fn)(void*, SPtr_142232250&, AS3Obj_142232250*);
    int32_t adj;
};

extern "C" MemberFnPtr_142232250 DAT_14657fec0;

static inline void AssignSPtr_142232250(AS3Value_142232250* result, SPtr_142232250 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142232250 {
    VM_142232250* vm;
    AS3Value_142232250* result;
    SPtr_142232250 arg;

    UnboxArgV0_142232250(VM_142232250& v, AS3Value_142232250& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142232250() {
        if (!vm->ExceptionThrown) {
            AS3Value_142232250* r = result;
            AssignSPtr_142232250(r, arg);
        }
    }
};

struct UnboxArgV1_142232250 : public UnboxArgV0_142232250 {
    AS3Obj_142232250* v1;

    UnboxArgV1_142232250(VM_142232250& vm, AS3Value_142232250& r, uint32_t argc, const AS3Value_142232250* argv)
        : UnboxArgV0_142232250(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142232250 conv;
            FUN_1420852c0(&vm, &DAT_142ed8680, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142232250*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142232250
void FUN_142232250(
    const void*,
    VM_142232250& vm,
    const ThunkInfo_142232250& ti,
    AS3Value_142232250& result,
    uint32_t argc,
    const AS3Value_142232250* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142232250 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fec0.adj;
        DAT_14657fec0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142232250

// @f4 0x142232390
namespace f4m_142232390 {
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
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fc30)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142232390
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 13, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*DAT_14657fc30)(args.r);
}
}   // namespace f4m_142232390

// @f4 0x142232440
namespace f4m_142232440 {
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
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_1465803c0)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x142232440
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 6, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*DAT_1465803c0)(args.r);
}
}   // namespace f4m_142232440

// @f4 0x142232650
namespace f4m_142232650 {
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
class SimpleButton : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*DAT_146580690)(bool& result);

// src: PC_PDB_2019 0x142232650
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 2, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject())->*DAT_146580690)(args.r);
}
}   // namespace f4m_142232650

// @f4 0x142232750
namespace f4m_142232750 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_142232750
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_142232750
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142232750* heap;
};

struct ClassTraits_142232750;
struct InstanceTraits_142232750;
struct Class_142232750;

extern const char DAT_142ed5090;
extern const char DAT_142edcd90;
extern const char DAT_142edcd10;

void FUN_142166e80(ClassTraits_142232750* self, Machine_142232750* machine, const void* classInfo);
void FUN_142166ee0(InstanceTraits_142232750* self, Machine_142232750* machine, const void* classInfo);
void FUN_14205f840(Class_142232750* self, ClassTraits_142232750* classTraits);
void FUN_1420cfe40(ClassTraits_142232750* self, InstanceTraits_142232750* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142232750
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142232750(Machine_142232750* machine)
    {
        FUN_142166e80(this, machine, &DAT_142ed5090);
        vtable = &DAT_142edcd90;
    }

    static void* operator new(size_t size, Heap_142232750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142232750*) {}
};

// Instance traits of this class.
struct InstanceTraits_142232750
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142232750(Machine_142232750* machine)
    {
        FUN_142166ee0(this, machine, &DAT_142ed5090);
        vtable = &DAT_142edcd10;
    }

    static void* operator new(size_t size, Heap_142232750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142232750*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_142232750
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142232750(ClassTraits_142232750* classTraits) { FUN_14205f840(this, classTraits); }

    static void* operator new(size_t size, Heap_142232750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142232750*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142232750
{
    ClassTraits_142232750* pointer;

    explicit TraitsPointer_142232750(ClassTraits_142232750* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142232750 FUN_142232750(Machine_142232750* machine)
{
    Heap_142232750* heap = machine->heap;

    TraitsPointer_142232750 classTraits(new (heap) ClassTraits_142232750(machine));

    InstanceTraits_142232750* instanceTraits = new (heap) InstanceTraits_142232750(machine);
    FUN_1420cfe40(classTraits.pointer, instanceTraits);

    new (heap) Class_142232750(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142232750

// @f4 0x142232830
namespace f4m_142232830 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInt = 2,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void SetKind(KindType k) { Flags = (Flags & ~0x1F) | k; }
                void SetSInt32Unsafe(long v)
                {
                    SetKind(kInt);
                    value = VU(v);
                }
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(long v) : VInt(v) {}

                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    long VInt;
                };

                VU value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }

            // stand-in for the instance traits (only the coercion slot is used)
            class Traits
            {
            public:
                virtual ~Traits();
                virtual void Unk01();
                virtual void Unk02();
                virtual void Unk03();
                virtual void Unk04();
                virtual void Unk05();
                virtual void Unk06();
                virtual void Unk07();
                virtual void Unk08();
                virtual void Unk09();
                virtual void Unk0A();
                virtual bool Coerce(const Value& value, Value& result) const;
            };

            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                Traits& GetITraitsObject() const { return *TraitsObject; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
                void* unkB0;
                void* unkB8;
                void* unkC0;
                void* unkC8;
                void* unkD0;
                void* unkD8;
                void* unkE0;
                void* unkE8;
                void* unkF0;
                void* unkF8;
                void* unk100;
                void* unk108;
                void* unk110;
                void* unk118;
                void* unk120;
                void* unk128;
                void* unk130;
                void* unk138;
                void* unk140;
                void* unk148;
                void* unk150;
                void* unk158;
                void* unk160;
                void* unk168;
                void* unk170;
                void* unk178;
                void* unk180;
                void* unk188;
                void* unk190;
                void* unk198;
                void* unk1A0;
                void* unk1A8;
                void* unk1B0;
                void* unk1B8;
                void* unk1C0;
                void* unk1C8;
                void* unk1D0;
                Traits* TraitsObject;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4>
            struct DefArgs5 : public DefArgs4<T0, T1, T2, T3>
            {
                DefArgs5(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4) : DefArgs4<T0, T1, T2, T3>(a0, a1, a2, a3), _4(a4) {}

                typename Clean<T4>::type _4;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
            {
                DefArgs6(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) : DefArgs5<T0, T1, T2, T3, T4>(a0, a1, a2, a3, a4), _5(a5) {}

                typename Clean<T5>::type _5;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class BitmapData;
                }

                namespace fl_geom
                {
                    class Matrix;
                    class ColorTransform;
                    class Rectangle;
                }
            }
        }
    }
}

// the argument classes' type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f0a010;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f0a070;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09060;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_geom::Matrix>
            {
                static const TypeInfo& Get() { return DAT_142f0a010; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_geom::ColorTransform>
            {
                static const TypeInfo& Get() { return DAT_142f0a070; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_geom::Rectangle>
            {
                static const TypeInfo& Get() { return DAT_142f09060; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, Instances::fl::Object*& to)
            {
                Value r;
                if (vm.GetITraitsObject().Coerce(v, r))
                    to = static_cast<Instances::fl::Object*>(r.GetObject());
            }

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            __forceinline void ReadArg(VM& vm, const Value& v, long& to)
            {
                v.Convert2Int32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<long>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r(0) {}
                ~UnboxArgV0()
                {
                    if (!vm.IsException())
                        Result.SetSInt32Unsafe(r);
                }

                VM& vm;
                Value& Result;
                long r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                template <typename DA>
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4>
            struct UnboxArgV5 : public UnboxArgV4<R, T0, T1, T2, T3>
            {
                template <typename DA>
                UnboxArgV5(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV4<R, T0, T1, T2, T3>(vm, result, argc, argv, da)
                    , _4(da._4)
                {
                    if (!vm.IsException() && argc > 4)
                        ReadArg(vm, argv[4], _4);
                }

                typename Clean<T4>::type _4;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct UnboxArgV6 : public UnboxArgV5<R, T0, T1, T2, T3, T4>
            {
                UnboxArgV6(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs6<T0, T1, T2, T3, T4, T5>& da)
                    : UnboxArgV5<R, T0, T1, T2, T3, T4>(vm, result, argc, argv, da)
                    , _5(da._5)
                {
                    if (!vm.IsException() && argc > 5)
                        ReadArg(vm, argv[5], _5);
                }

                typename Clean<T5>::type _5;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in for the second base (the bitmap drawable interface)
                    class BitmapDataBase2
                    {
                    public:
                        void* unk00;
                    };

                    class BitmapData : public Class, public BitmapDataBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5>
            struct ThunkFunc6
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3, A4, A5);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// BitmapData's method 11
extern "C" const Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::BitmapData, 11, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl::Object*, Scaleform::GFx::AS3::Instances::fl_geom::Matrix*, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform*, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, bool>::TMethod DAT_14657f9e0;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc6<Instances::fl_display::BitmapData, 11, const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>::TMethod& ThunkFunc6<Instances::fl_display::BitmapData, 11, const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>::GetMethod()
            {
                return DAT_14657f9e0;
            }

            // src: PC_PDB_2019 0x142232830
            template <>
            void ThunkFunc6<Instances::fl_display::BitmapData, 11, const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs6<Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool> da(0, 0, 0, sm.CreateConstString("null"), 0, false);
                UnboxArgV6<const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1, args._2, args._3, args._4, args._5);
            }
        }
    }
}
}   // namespace f4m_142232830

// @f4 0x142232a90
namespace f4m_142232a90 {
struct AS3Value_142232a90;
struct AS3Obj_142232a90;

extern "C" {
void FUN_1420c6b30(AS3Value_142232a90* v);
void FUN_1420c6890(AS3Value_142232a90* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142232a90* outVal, const AS3Value_142232a90* srcVal);
void FUN_142081560(AS3Value_142232a90* val, AS3Obj_142232a90* obj);
void FUN_1420c6790(const AS3Obj_142232a90* obj);
extern uint8_t DAT_142ed8680;
}

struct AS3Obj_142232a90 {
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

struct SPtr_142232a90 {
    AS3Obj_142232a90* pObject;

    SPtr_142232a90() : pObject(0) {}
    SPtr_142232a90(const SPtr_142232a90& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142232a90() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142232a90*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142232a90 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142232a90() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142232a90();
};

AS3Value_142232a90::~AS3Value_142232a90() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142232a90 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142232a90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142232a90 {
    void (*fn)(void*, SPtr_142232a90&, AS3Obj_142232a90*);
    int32_t adj;
};

extern "C" MemberFnPtr_142232a90 DAT_14657fed0;

static inline void AssignSPtr_142232a90(AS3Value_142232a90* result, SPtr_142232a90 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142232a90 {
    VM_142232a90* vm;
    AS3Value_142232a90* result;
    SPtr_142232a90 arg;

    UnboxArgV0_142232a90(VM_142232a90& v, AS3Value_142232a90& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142232a90() {
        if (!vm->ExceptionThrown) {
            AS3Value_142232a90* r = result;
            AssignSPtr_142232a90(r, arg);
        }
    }
};

struct UnboxArgV1_142232a90 : public UnboxArgV0_142232a90 {
    AS3Obj_142232a90* v1;

    UnboxArgV1_142232a90(VM_142232a90& vm, AS3Value_142232a90& r, uint32_t argc, const AS3Value_142232a90* argv)
        : UnboxArgV0_142232a90(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142232a90 conv;
            FUN_1420852c0(&vm, &DAT_142ed8680, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142232a90*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142232a90
void FUN_142232a90(
    const void*,
    VM_142232a90& vm,
    const ThunkInfo_142232a90& ti,
    AS3Value_142232a90& result,
    uint32_t argc,
    const AS3Value_142232a90* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142232a90 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fed0.adj;
        DAT_14657fed0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142232a90

// @f4 0x142232bd0
namespace f4m_142232bd0 {
// src: PC_PDB_2019 0x142232bd0
// Scaleform AS3 thunk for DisplayObject method 14 (one DisplayObject argument, result written straight into the result value):
// coerces the argument to a DisplayObject (null when missing), then, unless the VM is handling an exception, calls the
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
class __multiple_inheritance DisplayObject;
}
}
namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

extern const TypeInfo DAT_142ed8680;   // the DisplayObject class's type info

typedef void (Instances::fl_display::DisplayObject::*DisplayObjectMethod142232bd0)(const Value& result,
                                                             Instances::fl_display::DisplayObject* a0);
extern DisplayObjectMethod142232bd0 DAT_14657fc40;   // the thunk's method pointer (code, this adjustment)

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
            ReadArgObject(avm, DAT_142ed8680, argv[0], a0);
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
void ThunkFunc1<Instances::fl_display::DisplayObject, 14, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* self = reinterpret_cast<Instances::fl_display::DisplayObject*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_display::DisplayObject*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_display::DisplayObject*>(0));
    if (!vm.IsException())
        (self->*DAT_14657fc40)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142232bd0

// @f4 0x142232c80
namespace f4m_142232c80 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_display {
class SimpleButton;
} // namespace fl_display
} // namespace ClassTraits

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed5a90;
extern void* DAT_142ede4b0[];
extern void* DAT_142ede430[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of SimpleButton.
class SimpleButton : public InstanceTraits::fl_events::EventDispatcher {
public:
    SimpleButton(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ede430;
        traitsType = 23;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of SimpleButton.
class SimpleButton : public Class {
public:
    SimpleButton(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of SimpleButton.
class SimpleButton : public ClassTraits::fl_events::EventDispatcher {
public:
    SimpleButton(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ede4b0;
        traitsType = 23;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of SimpleButton.  src: PC_PDB_2019 0x142232c80
Pickable<Traits> SimpleButton::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) SimpleButton(vm, DAT_142ed5a90));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::SimpleButton(vm, DAT_142ed5a90));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::SimpleButton(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142232c80

// @f4 0x142232d70
namespace f4m_142232d70 {
struct AS3Value_142232d70;

extern "C" {
void FUN_14207db50(const AS3Value_142232d70* v);
void FUN_14207dae0(const AS3Value_142232d70* v);
void FUN_1420c6b30(AS3Value_142232d70* v);
void FUN_1420c6890(AS3Value_142232d70* v);
const AS3Value_142232d70& FUN_1420ae1d0();
}

struct VU_142232d70 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_142232d70 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142232d70 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_142232d70(const AS3Value_142232d70& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_142232d70();
};

AS3Value_142232d70::~AS3Value_142232d70() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142232d70 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142232d70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142232d70 {
    void (*fn)(void*, AS3Value_142232d70&, const AS3Value_142232d70&);
    int32_t adj;
};

extern "C" MemberFnPtr_142232d70 DAT_1465803d0;

static inline AS3Value_142232d70 GetDef_142232d70() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_142232d70& PassRef_142232d70(const AS3Value_142232d70& v) {
    return v;
}

struct UnboxArgV0_142232d70 {
    VM_142232d70* vm;
    AS3Value_142232d70* result;

    UnboxArgV0_142232d70(VM_142232d70& v, AS3Value_142232d70& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_142232d70 : public UnboxArgV0_142232d70 {
    const AS3Value_142232d70* v1;

    UnboxArgV1_142232d70(VM_142232d70& vm, AS3Value_142232d70& r, uint32_t argc, const AS3Value_142232d70* argv, const AS3Value_142232d70& def)
        : UnboxArgV0_142232d70(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x142232d70
void FUN_142232d70(
    const void*,
    VM_142232d70& vm,
    const ThunkInfo_142232d70& ti,
    AS3Value_142232d70& result,
    uint32_t argc,
    const AS3Value_142232d70* argv
) {
    void* obj = ti.obj;
    AS3Value_142232d70 defVal(PassRef_142232d70(GetDef_142232d70()));
    UnboxArgV1_142232d70 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465803d0.adj;
        DAT_1465803d0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_142232d70

// @f4 0x142232fc0
namespace f4m_142232fc0 {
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
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580950)(bool& result);

// src: PC_PDB_2019 0x142232fc0
template <>
void ThunkFunc0<Instances::fl_display::Stage, 16, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Stage*>(_this.GetObject())->*DAT_146580950)(args.r);
}
}   // namespace f4m_142232fc0
