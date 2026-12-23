// src/f4staging/f4blk_142180000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142189050
namespace f4m_142189050 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d8b0)(double& result);

// src: PC_PDB_2019 0x142189050
template <>
void ThunkFunc0<Instances::fl::Date, 65, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d8b0)(args.r);
}
}   // namespace f4m_142189050

// @f4 0x1421890c0
namespace f4m_1421890c0 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d8d0)(double& result);

// src: PC_PDB_2019 0x1421890c0
template <>
void ThunkFunc0<Instances::fl::Date, 67, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d8d0)(args.r);
}
}   // namespace f4m_1421890c0

// @f4 0x1421891a0
namespace f4m_1421891a0 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d910)(double& result);

// src: PC_PDB_2019 0x1421891a0
template <>
void ThunkFunc0<Instances::fl::Date, 71, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d910)(args.r);
}
}   // namespace f4m_1421891a0

// @f4 0x142189210
namespace f4m_142189210 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d920)(double& result);

// src: PC_PDB_2019 0x142189210
template <>
void ThunkFunc0<Instances::fl::Date, 72, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d920)(args.r);
}
}   // namespace f4m_142189210

// @f4 0x142189280
namespace f4m_142189280 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d930)(double& result);

// src: PC_PDB_2019 0x142189280
template <>
void ThunkFunc0<Instances::fl::Date, 73, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d930)(args.r);
}
}   // namespace f4m_142189280

// @f4 0x1421892f0
namespace f4m_1421892f0 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d550)(double& result);

// src: PC_PDB_2019 0x1421892f0
template <>
void ThunkFunc0<Instances::fl::Date, 11, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d550)(args.r);
}
}   // namespace f4m_1421892f0

// @f4 0x142189360
namespace f4m_142189360 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d560)(double& result);

// src: PC_PDB_2019 0x142189360
template <>
void ThunkFunc0<Instances::fl::Date, 12, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d560)(args.r);
}
}   // namespace f4m_142189360

// @f4 0x1421893d0
namespace f4m_1421893d0 {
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
namespace Instances { namespace fl {
class Date { public: virtual ~Date(); };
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
extern "C" void (*DAT_14657d570)(void* self, double& result);   // Method (member pointer code)
extern "C" int DAT_14657d578;                                   // Method (this adjustment)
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

// src: PC_PDB_2019 0x1421893d0
template <>
void ThunkFunc0<Instances::fl::Date, 13, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    void* self = obj.GetObject();
    UnboxArgV0<double> args(vm, result);
    DAT_14657d570(static_cast<char*>(self) + DAT_14657d578, args.r);
}
}   // namespace f4m_1421893d0

// @f4 0x142189440
namespace f4m_142189440 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d580)(double& result);

// src: PC_PDB_2019 0x142189440
template <>
void ThunkFunc0<Instances::fl::Date, 14, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d580)(args.r);
}
}   // namespace f4m_142189440

// @f4 0x1421894b0
namespace f4m_1421894b0 {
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

namespace Instances { namespace fl { 
class Date : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::Date::*DAT_14657d590)(double& result);

// src: PC_PDB_2019 0x1421894b0
template <>
void ThunkFunc0<Instances::fl::Date, 15, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl::Date* obj = static_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657d590)(args.r);
}
}   // namespace f4m_1421894b0

// @f4 0x142189520
namespace f4m_142189520 {
struct VU_142189520 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142189520(uint32_t u) : VUInt(u) {}
};

struct Value_142189520 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142189520 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_142189520(u);
    }
};

struct VM_142189520 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142189520 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142189520 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142189520 DAT_14657e430;

struct UnboxResult_142189520 {
    VM_142189520* vm;
    Value_142189520* result;
    uint32_t val;
    UnboxResult_142189520(VM_142189520& v, Value_142189520& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142189520() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142189520
void FUN_142189520(
    const void*,
    VM_142189520& vm,
    const ThunkInfo_142189520& ti,
    Value_142189520& result
) {
    UnboxResult_142189520 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657e430.adj;
    DAT_14657e430.fn(self, ur.val);
}
}   // namespace f4m_142189520

// @f4 0x142189590
namespace f4m_142189590 {
struct VU_142189590 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142189590(uint32_t u) : VUInt(u) {}
};

struct Value_142189590 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142189590 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142189590(u);
    }
};

struct VM_142189590 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142189590 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142189590 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142189590 DAT_14657e3e0;

struct UnboxResult_142189590 {
    VM_142189590* vm;
    Value_142189590* result;
    uint32_t val;
    UnboxResult_142189590(VM_142189590& v, Value_142189590& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142189590() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142189590
void FUN_142189590(
    const void*,
    VM_142189590& vm,
    const ThunkInfo_142189590& ti,
    Value_142189590& result
) {
    UnboxResult_142189590 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657e3e0.adj;
    DAT_14657e3e0.fn(self, ur.val);
}
}   // namespace f4m_142189590

// @f4 0x142189600
namespace f4m_142189600 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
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
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class QName : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::QName::*DAT_14657e200)(ASString& result);

// src: PC_PDB_2019 0x142189600
template <>
void ThunkFunc0<Instances::fl::QName, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl::QName* obj = static_cast<Instances::fl::QName*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657e200)(args.r);
}
}   // namespace f4m_142189600

// @f4 0x142189670
namespace f4m_142189670 {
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
				void AddRef()
				{
					++RefCount;
					RefCount &= 0x8FBFFFFF;
				}
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				
			}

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
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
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
				void* GetObjectPtr() const { return pObject; }
				uint8_t unk00[0x10];
				void* pObject;  // 10
				void FUN_142081560(Instances::fl::Object* obj);  // AssignUnsafe
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }
				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r() {}
				~UnboxArgV0()
				{
					if (!vm.IsException()) {
						Value& res = result;
						R tmp(r);
						res.FUN_142081560(tmp.GetPtr());
					}
				}

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			struct ThunkInfo;
			namespace Classes { namespace fl { class XML; } }

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_14657df08;
extern void (*DAT_14657df00)(void* self, SPtr<Instances::fl::Object>* result);

// src: PC_PDB_2019 0x142189670
template <>
void ThunkFunc0<Classes::fl::XML, 1, SPtr<Instances::fl::Object> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.GetObjectPtr());
	UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
	DAT_14657df00(self + DAT_14657df08, &args.r);
}
}   // namespace f4m_142189670

// @f4 0x142189720
namespace f4m_142189720 {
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

namespace Classes { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl::XML::*DAT_14657df30)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x142189720
template <>
void ThunkFunc0<Classes::fl::XML, 4, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Classes::fl::XML* obj = static_cast<Classes::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*DAT_14657df30)(args.r);
}
}   // namespace f4m_142189720

// @f4 0x1421897d0
namespace f4m_1421897d0 {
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

namespace Classes { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl::XML::*DAT_14657df40)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x1421897d0
template <>
void ThunkFunc0<Classes::fl::XML, 5, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Classes::fl::XML* obj = static_cast<Classes::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*DAT_14657df40)(args.r);
}
}   // namespace f4m_1421897d0

// @f4 0x142189880
namespace f4m_142189880 {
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
class XMLList : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657dce0)(SPtr<Instances::fl::XMLList>& result);

// src: PC_PDB_2019 0x142189880
template <>
void ThunkFunc0<Instances::fl::XML, 8, SPtr<Instances::fl::XMLList> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::XMLList> args(vm, result);
    (obj->*DAT_14657dce0)(args.r);
}
}   // namespace f4m_142189880

// @f4 0x142189930
namespace f4m_142189930 {
struct VU_142189930 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142189930(uint32_t u) : VUInt(u) {}
};

struct Value_142189930 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142189930 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142189930(u);
    }
};

struct VM_142189930 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142189930 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142189930 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142189930 DAT_14657dd00;

struct UnboxResult_142189930 {
    VM_142189930* vm;
    Value_142189930* result;
    uint32_t val;
    UnboxResult_142189930(VM_142189930& v, Value_142189930& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142189930() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142189930
void FUN_142189930(
    const void*,
    VM_142189930& vm,
    const ThunkInfo_142189930& ti,
    Value_142189930& result
) {
    UnboxResult_142189930 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657dd00.adj;
    DAT_14657dd00.fn(self, ur.val);
}
}   // namespace f4m_142189930

// @f4 0x1421899a0
namespace f4m_1421899a0 {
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

namespace Instances { namespace fl {
class XML : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657dd70)(bool& result);

// src: PC_PDB_2019 0x1421899a0
template <>
void ThunkFunc0<Instances::fl::XML, 17, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl::XML*>(_this.GetObject())->*DAT_14657dd70)(args.r);
}
}   // namespace f4m_1421899a0

// @f4 0x142189a10
namespace f4m_142189a10 {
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

namespace Instances { namespace fl { 
class XML : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657dd80)(bool& result);

// src: PC_PDB_2019 0x142189a10
template <>
void ThunkFunc0<Instances::fl::XML, 18, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl::XML*>(_this.GetObject())->*DAT_14657dd80)(args.r);
}
}   // namespace f4m_142189a10

// @f4 0x142189a80
namespace f4m_142189a80 {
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

namespace Instances { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657dd90)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142189a80
template <>
void ThunkFunc0<Instances::fl::XML, 19, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*DAT_14657dd90)(args.r);
}
}   // namespace f4m_142189a80

// @f4 0x142189b30
namespace f4m_142189b30 {
struct VU_142189b30 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142189b30(uint32_t u) : VUInt(u) {}
};

struct Value_142189b30 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142189b30 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142189b30(u);
    }
};

struct VM_142189b30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142189b30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142189b30 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142189b30 DAT_14657ddc0;

struct UnboxResult_142189b30 {
    VM_142189b30* vm;
    Value_142189b30* result;
    uint32_t val;
    UnboxResult_142189b30(VM_142189b30& v, Value_142189b30& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142189b30() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142189b30
void FUN_142189b30(
    const void*,
    VM_142189b30& vm,
    const ThunkInfo_142189b30& ti,
    Value_142189b30& result
) {
    UnboxResult_142189b30 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657ddc0.adj;
    DAT_14657ddc0.fn(self, ur.val);
}
}   // namespace f4m_142189b30

// @f4 0x142189ba0
namespace f4m_142189ba0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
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
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class XML : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657ddd0)(ASString& result);

// src: PC_PDB_2019 0x142189ba0
template <>
void ThunkFunc0<Instances::fl::XML, 23, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657ddd0)(args.r);
}
}   // namespace f4m_142189ba0

// @f4 0x142189c10
namespace f4m_142189c10 {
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
class QName : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657dde0)(SPtr<Instances::fl::QName>& result);

// src: PC_PDB_2019 0x142189c10
template <>
void ThunkFunc0<Instances::fl::XML, 24, SPtr<Instances::fl::QName> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::QName> args(vm, result);
    (obj->*DAT_14657dde0)(args.r);
}
}   // namespace f4m_142189c10

// @f4 0x142189cc0
namespace f4m_142189cc0 {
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

namespace Instances { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657de00)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142189cc0
template <>
void ThunkFunc0<Instances::fl::XML, 26, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*DAT_14657de00)(args.r);
}
}   // namespace f4m_142189cc0

// @f4 0x142189d70
namespace f4m_142189d70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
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
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class XML : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657de10)(ASString& result);

// src: PC_PDB_2019 0x142189d70
template <>
void ThunkFunc0<Instances::fl::XML, 27, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657de10)(args.r);
}
}   // namespace f4m_142189d70

// @f4 0x142189de0
namespace f4m_142189de0 {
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
class XML : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657de20)(SPtr<Instances::fl::XML>& result);

// src: PC_PDB_2019 0x142189de0
template <>
void ThunkFunc0<Instances::fl::XML, 28, SPtr<Instances::fl::XML> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::XML> args(vm, result);
    (obj->*DAT_14657de20)(args.r);
}
}   // namespace f4m_142189de0

// @f4 0x142189eb0
namespace f4m_142189eb0 {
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
class XMLList : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl { 
class XML : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657dec0)(SPtr<Instances::fl::XMLList>& result);

// src: PC_PDB_2019 0x142189eb0
template <>
void ThunkFunc0<Instances::fl::XML, 38, SPtr<Instances::fl::XMLList> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::XMLList> args(vm, result);
    (obj->*DAT_14657dec0)(args.r);
}
}   // namespace f4m_142189eb0

// @f4 0x142189f60
namespace f4m_142189f60 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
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
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class XML : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::XML::*DAT_14657ded0)(ASString& result);

// src: PC_PDB_2019 0x142189f60
template <>
void ThunkFunc0<Instances::fl::XML, 39, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl::XML* obj = static_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657ded0)(args.r);
}
}   // namespace f4m_142189f60

// @f4 0x142189fd0
namespace f4m_142189fd0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { ++RefCount; RefCount &= 0x8fbfffff; }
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
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void FUN_142081560(Object* v);   // AssignUnsafe
    template <class U> void Assign(SPtr<U> v) { FUN_142081560(v.GetPtr()); }
    Object* GetObject() const { return pObj; }
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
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
namespace Instances { namespace fl { class XML : public Object {}; } }
struct ThunkInfo;
template <class T, int N, class R> struct ThunkFunc0 { static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv); };

template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) {}
    ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    template <class U> void Assign(SPtr<U> v) { result.FUN_142081560(v.GetPtr()); }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
}}}

using namespace Scaleform::GFx::AS3;
typedef SPtr<Instances::fl::XML> DOPtr;

// The bound method (Instances::fl::XML::*)(SPtr<XML>& result) is stored as a
// 16-byte multiple-inheritance member pointer: code address + this adjustment.
extern "C" void (*DAT_14657dee0)(void* self, DOPtr& result);
extern "C" int DAT_14657dee8;

// src: PC_PDB_2019 0x142189fd0
template <>
void ThunkFunc0<Instances::fl::XML, 40, DOPtr>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    UnboxArgV0<DOPtr> args(vm, result);
    DAT_14657dee0(reinterpret_cast<char*>(_this.GetObject()) + DAT_14657dee8, args.r);
}
}   // namespace f4m_142189fd0
