// src/f4staging/f4blk_142210000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142213040
namespace f4m_142213040 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142213040)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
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

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager_142213040 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_142213040 {
    uint64_t f0[65];
    StringManager_142213040* StringMgr;
};
struct VM_142213040 {
    uint64_t f0[2];
    VMInner_142213040* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_142213040 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_142213040 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142213040 DAT_14657ed70;

struct UnboxArg_142213040 {
    VM_142213040* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_142213040(VM_142213040& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty_142213040 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142213040(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142213040() { pNode->Release(); }
};

void FUN_142213040(
    const void*,
    VM_142213040& vm,
    const ThunkInfo_142213040& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_142213040 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_142213040 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ed70.adj;
        DAT_14657ed70.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_142213040

// @f4 0x1422131d0
namespace f4m_1422131d0 {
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

namespace Instances { namespace fl_events { 
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*DAT_14657efe0)(bool& result);

// src: PC_PDB_2019 0x1422131d0
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 6, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject())->*DAT_14657efe0)(args.r);
}
}   // namespace f4m_1422131d0

// @f4 0x142213240
namespace f4m_142213240 {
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

namespace Instances { namespace fl_events { 
class TouchEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*DAT_14657f750)(double& result);

// src: PC_PDB_2019 0x142213240
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 16, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f750)(args.r);
}
}   // namespace f4m_142213240

// @f4 0x1422133a0
namespace f4m_1422133a0 {
struct VU_1422133a0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422133a0(uint32_t u) : VUInt(u) {}
};

struct Value_1422133a0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422133a0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422133a0(u);
    }
};

struct VM_1422133a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422133a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422133a0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422133a0 DAT_14657ed80;

struct UnboxResult_1422133a0 {
    VM_1422133a0* vm;
    Value_1422133a0* result;
    uint32_t val;
    UnboxResult_1422133a0(VM_1422133a0& v, Value_1422133a0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422133a0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422133a0
void FUN_1422133a0(
    const void*,
    VM_1422133a0& vm,
    const ThunkInfo_1422133a0& ti,
    Value_1422133a0& result
) {
    UnboxResult_1422133a0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657ed80.adj;
    DAT_14657ed80.fn(self, ur.val);
}
}   // namespace f4m_1422133a0

// @f4 0x142213410
namespace f4m_142213410 {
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

namespace Instances { namespace fl_events { 
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*DAT_14657eec0)(double& result);

// src: PC_PDB_2019 0x142213410
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 12, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657eec0)(args.r);
}
}   // namespace f4m_142213410

// @f4 0x142213480
namespace f4m_142213480 {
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

namespace Instances { namespace fl_events { 
class ProgressEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ProgressEvent::*DAT_14657f290)(double& result);

// src: PC_PDB_2019 0x142213480
template <>
void ThunkFunc0<Instances::fl_events::ProgressEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::ProgressEvent* obj = static_cast<Instances::fl_events::ProgressEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f290)(args.r);
}
}   // namespace f4m_142213480

// @f4 0x142213550
namespace f4m_142213550 {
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

namespace Instances { namespace fl_events { 
class MouseEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::MouseEvent::*DAT_14657f1a0)(double& result);

// src: PC_PDB_2019 0x142213550
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 15, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f1a0)(args.r);
}
}   // namespace f4m_142213550

// @f4 0x1422136e0
namespace f4m_1422136e0 {
extern char DAT_142ece758;
extern void* DAT_142ed2d90;
extern void* DAT_142ed2d10;
extern void* DAT_142ed2df0;

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void* Alloc(size_t size, void* allocInfo = 0);
};

template <class T>
class Pickable {
public:
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}

    T* pV;
};

namespace GFx {
namespace AS3 {

class VM {
public:
    virtual ~VM();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* MHeap;
};

namespace InstanceTraits {

class Traits {
public:
    void* vtable;
};

namespace fl_events {

class FocusEvent : public Traits {
public:
    FocusEvent(VM& vm, const void* ci);

    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8, fD0, fD8, fE0, fE8;
};

}  // namespace fl_events
}  // namespace InstanceTraits

namespace ClassTraits {

class Traits {
public:
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);

    void* vtable;
};

namespace fl_events {

class FocusEvent : public Traits {
public:
    FocusEvent(VM& vm, const void* ci);
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8;
};

}  // namespace fl_events
}  // namespace ClassTraits

class Class {
public:
    explicit Class(ClassTraits::Traits& t);

    void* vtable;
    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48;
};

namespace Classes {
namespace fl_events {

class FocusEvent : public Class {
public:
    explicit FocusEvent(ClassTraits::Traits& t)
        : Class(t) {
        vtable = &DAT_142ed2df0;
        FOCUS_IN = "focusIn";
        FOCUS_OUT = "focusOut";
        KEY_FOCUS_CHANGE = "keyFocusChange";
        MOUSE_FOCUS_CHANGE = "mouseFocusChange";
    }

    const char* FOCUS_IN;
    const char* FOCUS_OUT;
    const char* KEY_FOCUS_CHANGE;
    const char* MOUSE_FOCUS_CHANGE;
};

}  // namespace fl_events
}  // namespace Classes

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void FUN_142166e80(void* self, Scaleform::GFx::AS3::VM* vm, const void* ci);
void FUN_142166ee0(void* self, Scaleform::GFx::AS3::VM* vm, const void* ci);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline ClassTraits::fl_events::FocusEvent::FocusEvent(VM& vm, const void* ci) {
    FUN_142166e80(this, &vm, ci);
    vtable = &DAT_142ed2d90;
}

inline InstanceTraits::fl_events::FocusEvent::FocusEvent(VM& vm, const void* ci) {
    FUN_142166ee0(this, &vm, ci);
    vtable = &DAT_142ed2d10;
}

namespace ClassTraits {
namespace fl_events {

// src: PC_PDB_2019 0x1422136e0
Pickable<Traits> FocusEvent::MakeClassTraits(VM& vm) {
    MemoryHeap* m = vm.MHeap;
    Pickable<Traits> result(
        ::new (m->Alloc(sizeof(FocusEvent), 0)) FocusEvent(vm, &DAT_142ece758));
    Pickable<InstanceTraits::Traits> it(
        ::new (m->Alloc(sizeof(InstanceTraits::fl_events::FocusEvent), 0))
            InstanceTraits::fl_events::FocusEvent(vm, &DAT_142ece758));
    result.pV->SetInstanceTraits(it);
    ::new (m->Alloc(sizeof(Classes::fl_events::FocusEvent), 0))
        Classes::fl_events::FocusEvent(*result.pV);
    return result;
}

}  // namespace fl_events
}  // namespace ClassTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422136e0

// @f4 0x1422137f0
namespace f4m_1422137f0 {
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

namespace Instances { namespace fl_events { 
class GestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GestureEvent::*DAT_14657f4c0)(double& result);

// src: PC_PDB_2019 0x1422137f0
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 16, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GestureEvent* obj = static_cast<Instances::fl_events::GestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f4c0)(args.r);
}
}   // namespace f4m_1422137f0

// @f4 0x1422139f0
namespace f4m_1422139f0 {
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

namespace Instances { namespace fl_events { 
class KeyboardEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*DAT_14657f000)(bool& result);

// src: PC_PDB_2019 0x1422139f0
template <>
void ThunkFunc0<Instances::fl_events::KeyboardEvent, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject())->*DAT_14657f000)(args.r);
}
}   // namespace f4m_1422139f0

// @f4 0x142213b60
namespace f4m_142213b60 {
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
class InteractiveObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events { 
class TouchEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*DAT_14657f770)(SPtr<Instances::fl_display::InteractiveObject>& result);

// src: PC_PDB_2019 0x142213b60
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 18, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::InteractiveObject> args(vm, result);
    (obj->*DAT_14657f770)(args.r);
}
}   // namespace f4m_142213b60

// @f4 0x142213ca0
namespace f4m_142213ca0 {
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

namespace Instances { namespace fl_events { 
class AccelerometerEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AccelerometerEvent::*DAT_14657eb90)(double& result);

// src: PC_PDB_2019 0x142213ca0
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 2, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657eb90)(args.r);
}
}   // namespace f4m_142213ca0

// @f4 0x142213d10
namespace f4m_142213d10 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3, kNumber = 4 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(double v) { VNumber = v; }
        double VNumber;
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void SetNumber(double v) {
        Flags = (Flags & ~kKindMask) | kNumber;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
double FUN_1421ae900();   // NumberUtil::POSITIVE_INFINITY (folded)
namespace Instances { namespace fl_events {
class GestureEvent { public: virtual ~GestureEvent(); };
}}
namespace Instances { namespace fl_events {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class KeyboardEvent : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*DAT_14657f4d0)(void* self, double& result);   // Method (member pointer code)
extern "C" int DAT_14657f4d8;                                   // Method (this adjustment)
template <>
class UnboxArgV0<double> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(FUN_1421ae900()) {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetNumber(r);
    }
    VM& vm;
    Value& result;
    double r;
};

// src: PC_PDB_2019 0x142213d10
template <>
void ThunkFunc0<Instances::fl_events::GestureEvent, 17, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    void* self = obj.GetObject();
    UnboxArgV0<double> args(vm, result);
    DAT_14657f4d0(static_cast<char*>(self) + DAT_14657f4d8, args.r);
}
}   // namespace f4m_142213d10

// @f4 0x142213d80
namespace f4m_142213d80 {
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
class InteractiveObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events { 
class FocusEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*DAT_14657eda0)(SPtr<Instances::fl_display::InteractiveObject>& result);

// src: PC_PDB_2019 0x142213d80
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 4, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::InteractiveObject> args(vm, result);
    (obj->*DAT_14657eda0)(args.r);
}
}   // namespace f4m_142213d80

// @f4 0x142213e30
namespace f4m_142213e30 {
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

namespace Instances { namespace fl_events { 
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*DAT_14657eee0)(double& result);

// src: PC_PDB_2019 0x142213e30
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 14, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657eee0)(args.r);
}
}   // namespace f4m_142213e30

// @f4 0x142213ea0
namespace f4m_142213ea0 {
// The VM and the generated thunk support are not in the shared headers yet:
// only the pieces this function reaches are declared here.

double FUN_1421ae900();

// The interpreter's pending-exception byte, and the native method the thunk
// dispatches to (its address-adjusted entry and this-adjustment).
extern int DAT_14657f2b8;
extern void (*DAT_14657f2b0)(void*, double*);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class VM;

namespace Instances
{
namespace fl_events
{
class ProgressEvent : public Object
{
};
}
}

struct ThunkInfo
{
    void* Method;
    const void* ArgType;
    const char* Name;
    const char* NamespaceName;
    unsigned long long Flags;
    const void* DefArgValue;
};

class Value
{
public:
    typedef double Number;

    // The value-kind bits of Flags.
    enum
    {
        KindMask = 0x1B,
        NumberKind = 4
    };

    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }

    void SetNumberUnsafe(Number v)
    {
        Flags = (Flags & ~KindMask) | NumberKind;
        value = v;
    }

private:
    union Extra
    {
        void* pWeakProxy;
    };
    union V1U
    {
        Object* VObj;
    };
    union V2U
    {
        Object* VObj;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU()
        {
        }
        VU(Number v)
        {
            VNumber = v;
        }
        Number VNumber;
        VStruct VS;
    };

    unsigned Flags;
    Extra Bonus;
    VU value;
};

inline bool IsException(const VM& vm)
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(&vm) + 0xa8);
}

template <typename R>
class UnboxArgV0
{
public:
    UnboxArgV0(const VM& vm, Value& result)
        : Vm(vm), Result(result), r(FUN_1421ae900())
    {
    }
    ~UnboxArgV0()
    {
        if (IsException(Vm))
            return;
        Result.SetNumberUnsafe(r);
    }

private:
    const VM& Vm;
    Value& Result;

public:
    R r;
};

template <typename T, int N, typename R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x142213ea0
template <typename T, int N, typename R>
void ThunkFunc0<T, N, R>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* pthis = static_cast<T*>(obj.GetObject());
    UnboxArgV0<R> args(vm, result);
    DAT_14657f2b0(reinterpret_cast<char*>(pthis) + DAT_14657f2b8, &args.r);
}

template struct ThunkFunc0<Instances::fl_events::ProgressEvent, 2, double>;

}
}
}
}   // namespace f4m_142213ea0

// @f4 0x142213f10
namespace f4m_142213f10 {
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

namespace Instances { namespace fl_events { 
class PressAndTapGestureEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::PressAndTapGestureEvent::*DAT_14657f5d0)(double& result);

// src: PC_PDB_2019 0x142213f10
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f5d0)(args.r);
}
}   // namespace f4m_142213f10

// @f4 0x142213fe0
namespace f4m_142213fe0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void FUN_142081560(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { FUN_142081560(v.GetPtr()); }
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_display { class InteractiveObject : public Object {}; }
namespace fl_events { class MouseEvent : public Object {}; } }
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*DAT_14657f1c0)(void* self, SPtr<Instances::fl_display::InteractiveObject>& result);   // Method (member pointer code)
extern "C" int DAT_14657f1c8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x142213fe0
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 17, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_display::InteractiveObject> > args(vm, result);
    DAT_14657f1c0(static_cast<char*>(obj.GetObject()) + DAT_14657f1c8, args.r);
}
}   // namespace f4m_142213fe0
