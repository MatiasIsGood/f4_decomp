// src/f4staging/f4blk_142240000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142243060
namespace f4m_142243060 {
// src: PC_PDB_2019 0x142243060 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142f09060[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_142243060(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142f09060), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142243060

// @f4 0x142243180
namespace f4m_142243180 {
// src: PC_PDB_2019 0x142243180 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142ed7ff0[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_142243180(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142ed7ff0), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142243180

// @f4 0x142243210
namespace f4m_142243210 {
// src: PC_PDB_2019 0x142243210 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142f090c0[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_142243210(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142f090c0), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142243210

// @f4 0x1422432a0
namespace f4m_1422432a0 {
// src: PC_PDB_2019 0x1422432a0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142ee5440[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_1422432a0(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142ee5440), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_1422432a0

// @f4 0x142243450
namespace f4m_142243450 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ed8680;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ed8680, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<long, Instances::fl_display::DisplayObject*>;
}
}
}

// src: PC_PDB_2019 0x142243450
}   // namespace f4m_142243450

// @f4 0x1422434e0
namespace f4m_1422434e0 {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    long _0;
};

struct UnboxArgV1 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult FUN_142087060(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x1422434e0
UnboxArgV1::UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        FUN_142087060(argv_, &check, &a0);
    }
}
}   // namespace f4m_1422434e0

// @f4 0x142243530
namespace f4m_142243530 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09120;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09120, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Array>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243530
}   // namespace f4m_142243530

// @f4 0x1422435c0
namespace f4m_1422435c0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09060;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09060, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x1422435c0
}   // namespace f4m_1422435c0

// @f4 0x142243700
namespace f4m_142243700 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VM;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
};
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    T* pObject;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R>
class UnboxArgV0
{
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}
    VM& vm;
    Value& result;
    R r;
};


template <class R, class T1>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);
    T1 a0;
};

// src: PC_PDB_2019 0x142243700
template <>
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<long>& da)
    : UnboxArgV0<SPtr<Instances::fl_display::DisplayObject>>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Int32(a0);
    }
}
}
}
}
}   // namespace f4m_142243700

// @f4 0x142243750
namespace f4m_142243750 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ed8680;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    SPtr<Instances::fl_display::DisplayObject> r;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142243750
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142ed8680, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace f4m_142243750

// @f4 0x142243810
namespace f4m_142243810 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09060;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Object
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09060, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Object>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243810
}   // namespace f4m_142243810

// @f4 0x1422438a0
namespace f4m_1422438a0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09120;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09120, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x1422438a0
}   // namespace f4m_1422438a0

// @f4 0x142243930
namespace f4m_142243930 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f08db8;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Vector3D*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f08db8, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Vector3D*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Vector3D*>;
}
}
}

// src: PC_PDB_2019 0x142243930
}   // namespace f4m_142243930

// @f4 0x1422439c0
namespace f4m_1422439c0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VM;
			namespace Instances { namespace fl_geom { class Rectangle; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class Value
			{
			public:
				CheckResult Convert2UInt32(unsigned long& result) const;
				uint8_t raw[0x20];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr() : pObject(0) {}
				T* pObject;
			};

			template <class T1>
			struct DefArgs1
			{
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A1>& da);

				VM& Vm;         // 00
				Value& Result;  // 08
				R r;            // 10
				A1 _1;          // 18
			};

			// src: PC_PDB_2019 0x1422439c0
			template <>
			UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, unsigned long>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<unsigned long>& da)
				: Vm(vm), Result(result), r(), _1(da._1)
			{
				if (argc > 0)
					argv[0].Convert2UInt32(_1);
			}
		}
	}
}
}   // namespace f4m_1422439c0

// @f4 0x142243aa0
namespace f4m_142243aa0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09060;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09060, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243aa0
}   // namespace f4m_142243aa0

// @f4 0x142243b30
namespace f4m_142243b30 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09120;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09120, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243b30
}   // namespace f4m_142243b30

// @f4 0x142243bc0
namespace f4m_142243bc0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09060;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09060, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_vec::Vector_uint>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243bc0
}   // namespace f4m_142243bc0

// @f4 0x142243c50
namespace f4m_142243c50 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ed9c30;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class BitmapData; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<Value, Instances::fl_display::BitmapData*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::BitmapData* a0;
};

// src: PC_PDB_2019 0x142243c50
UnboxArgV1<Value, Instances::fl_display::BitmapData*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142ed9c30, r, argv[0]);
        a0 = (Instances::fl_display::BitmapData*)r.object;
    }
}

}}}
}   // namespace f4m_142243c50

// @f4 0x142243ce0
namespace f4m_142243ce0 {
extern const unsigned char DAT_142ed8680[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct AS3Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<DisplayObject*>
struct DefArgs1_DisplayObjectPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<bool, DisplayObject*>
struct UnboxArgV1_bool_DisplayObjectPtr
{
    void* Vm;     // 0x0
    AS3Value* Result;  // 0x8
    bool r;       // 0x10
    void* a0;     // 0x18
};

extern "C" void* FUN_1420852c0(void* vm, const unsigned char* typeInfo, AS3Value* result, const AS3Value* from);
extern "C" void FUN_1420c6890(AS3Value* value);
extern "C" void FUN_1420c6b30(AS3Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_bool_DisplayObjectPtr* FUN_142243ce0(UnboxArgV1_bool_DisplayObjectPtr* this_ptr,
                                                 void* vm,
                                                 AS3Value* result,
                                                 unsigned int argc,
                                                 const AS3Value* argv,
                                                 const DefArgs1_DisplayObjectPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->Result = result;
    this_ptr->r = false;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        AS3Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        FUN_1420852c0(vm, DAT_142ed8680, &to, argv);
        int flags = to.Flags;
        this_ptr->a0 = to.value.VS.VStr;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                FUN_1420c6b30(&to);
            else
                FUN_1420c6890(&to);
        }
    }
    return this_ptr;
}
}   // namespace f4m_142243ce0

// @f4 0x142243d70
namespace f4m_142243d70 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142f09120;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Point; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<bool, Instances::fl_geom::Point*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da);
    VM& vm;
    Value& result;
    bool flag;
    Instances::fl_geom::Point* a0;
};

// src: PC_PDB_2019 0x142243d70
UnboxArgV1<bool, Instances::fl_geom::Point*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da)
    : vm(vm), result(result), flag(false), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142f09120, r, argv[0]);
        a0 = (Instances::fl_geom::Point*)r.object;
    }
}

}}}
}   // namespace f4m_142243d70

// @f4 0x142243e00
namespace f4m_142243e00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void FUN_142087060(void*, void*, void*);

Object* FUN_142243e00(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        FUN_142087060(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        FUN_142087060(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_142243e00

// @f4 0x142243f20
namespace f4m_142243f20 {
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool FUN_142086f10(const void* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            a1 = FUN_142086f10(&argv[1]);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, long, bool>;
}
}
}

// src: PC_PDB_2019 0x142243f20
}   // namespace f4m_142243f20

// @f4 0x142243fa0
namespace f4m_142243fa0 {
struct Object_142243fa0
{
    uint8_t unk00[0xa8];           
    uint8_t flagA8;                
};

struct Extra_142243fa0
{
    uint32_t value00;              
    uint32_t unk04;                
    uint64_t value08;              
};

struct Slot_142243fa0
{
    uint8_t unk00[0x20];           
};

struct Context_142243fa0
{
    uint8_t unk00[0x20];           
    Slot_142243fa0 slot;           
};

struct Result_142243fa0
{
    Object_142243fa0* object;      
    void* provider;                
    uint32_t value10;              
    uint64_t value18;              
};

void FUN_142088350(Context_142243fa0* context, uint32_t* scratch, uint32_t* value);
uint8_t* FUN_1420872e0(Slot_142243fa0* slot, uint32_t* scratch, uint64_t* value);

Result_142243fa0* FUN_142243fa0(Result_142243fa0* result, Object_142243fa0* object, void* provider, uint32_t count, Context_142243fa0* context, Extra_142243fa0* extra)
{
    uint32_t scratch;

    result->provider = provider;
    result->object = object;
    result->value10 = extra->value00;

    if (count != 0)
        FUN_142088350(context, &scratch, &result->value10);

    result->value18 = extra->value08;

    if (object->flagA8 == 0 && count > 1)
        FUN_1420872e0(&context->slot, &scratch, &result->value18);

    return result;
}
}   // namespace f4m_142243fa0
