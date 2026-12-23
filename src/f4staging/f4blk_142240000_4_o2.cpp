// src/f4staging/f4blk_142240000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142244030
namespace f4m_142244030 {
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
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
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

void FUN_1420872e0(void*, void*, void*);

Object* FUN_142244030(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        FUN_1420872e0(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = apArg6->m8;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        FUN_1420872e0(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_142244030

// @f4 0x142244420
namespace f4m_142244420 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ed8680;
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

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
        long lValue;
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

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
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
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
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
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, long>;
}
}
}

// src: PC_PDB_2019 0x142244420
}   // namespace f4m_142244420

// @f4 0x142244610
namespace f4m_142244610 {
struct AS3Value_142244610;
struct ASStringNode_142244610;
struct ASString_142244610;

extern "C" {
void FUN_1420c6b30(AS3Value_142244610* v);
void FUN_1420c6890(AS3Value_142244610* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142244610* outVal, const AS3Value_142244610* srcVal);
void FUN_1421aca00(ASStringNode_142244610* node);
struct CheckResult_142244610 { bool ok; };
CheckResult_142244610* FUN_142087920(const AS3Value_142244610* self, CheckResult_142244610* out, ASString_142244610& res);
extern uint8_t DAT_142ed5d90;
}

struct ASStringManager_142244610 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_142244610 {
    uint8_t unk00[0x08];
    ASStringManager_142244610* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_142244610 {
    ASStringNode_142244610* pNode;

    ASString_142244610(ASStringNode_142244610* n) : pNode(n) {}
    ASString_142244610(const ASString_142244610& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_142244610* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_142244610 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142244610() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_142244610();
};

AS3Value_142244610::~AS3Value_142244610() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct VM_142244610 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_142244610 {
    void* d1;
    ASString_142244610 d2;
};

struct UnboxArgV2_142244610 {
    VM_142244610* vm;
    AS3Value_142244610* result;
    void* v1;
    ASString_142244610 v2;

    UnboxArgV2_142244610() : v2(static_cast<ASStringNode_142244610*>(0)) {}
};

// src: PC_PDB_2019 0x142244610
UnboxArgV2_142244610* FUN_142244610(UnboxArgV2_142244610* self, VM_142244610& vm_, AS3Value_142244610& r_, uint32_t argc, const AS3Value_142244610* argv, const DefPair_142244610& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_142244610 conv;
        FUN_1420852c0(&vm_, &DAT_142ed5d90, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_142244610* nn = reinterpret_cast<ASStringNode_142244610*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_142244610 cr;
            FUN_142087920(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_142244610

// @f4 0x142244730
namespace f4m_142244730 {
// FUN_142244730: 284 bytes.
// Real name (PC_PDB_2019):
//   Scaleform::GFx::AS3::UnboxArgV2<Value const, Instances::fl::Object*,
//                                   Instances::fl_geom::Matrix*>::UnboxArgV2
// Defined under its FUN_ name (accepted, flagged Q9).
// src: PC_PDB_2019 0x142244730

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

// ---------------------------------------------------------------- Value (32B)
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned char pad04[4];     // +0x04
    unsigned long long Bonus;   // +0x08
    struct VU { unsigned long long v[2]; } value;   // +0x10

    Value() : Flags(0), Bonus(0) {}

    ~Value()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseObj();
        }
    }

    int  GetKind()   const { return (int)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void* GetObj()   const { return (void*)value.v[0]; }

private:
    void ReleaseWeakRef();
    void ReleaseObj();
};

// ------------------------------------------------------------ traits / types
class Traits
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual bool Coerce(Value const& from, Value& to);   // vtable +0x58
};

// --------------------------------------------------------------- VM (720 B)
class VM
{
public:
    unsigned char pad000[0xa8];     // 0x000
    bool HandleException;           // 0x0a8
    unsigned char pad0a9[0x1d8 - 0xa9];
    Traits* TraitsObject;           // 0x1d8
};

// ------------------------------------------------------------------ DefArgs2
struct DefArgs2
{
    void* _0;   // +0x00  Object*
    void* _1;   // +0x08  Matrix*
};

// -------------------------------------------------------------------- target
struct Unbox
{
    VM*    pVm;      // +0x00
    Value* pResult;  // +0x08
    void*  a0;       // +0x10
    void*  a1;       // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_1420c6890(Value* self);
extern "C" void FUN_1420852c0(VM& vm, void const* ti, Value& to, Value const& from);
extern "C" unsigned char DAT_142f0a010[];

inline void Value::ReleaseObj() { FUN_1420c6890(this); }

extern "C" Unbox* FUN_142244730(Unbox* self, VM& vm, Value& result,
                                unsigned argc, Value const* argv,
                                DefArgs2 const& da)
{
    self->pVm     = &vm;
    self->pResult = &result;
    self->a0      = da._0;
    if (argc)
    {
        Value v;
        if (vm.TraitsObject->Coerce(*argv, v))
            self->a0 = v.GetObj();
    }

    self->a1 = da._1;

    if (!vm.HandleException && argc > 1)
    {
        Value v;
        FUN_1420852c0(vm, DAT_142f0a010, v, argv[1]);
        self->a1 = v.GetObj();
    }
    return self;
}
}   // namespace f4m_142244730

// @f4 0x142244850
namespace f4m_142244850 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09060;
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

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

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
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
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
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
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142244850
}   // namespace f4m_142244850

// @f4 0x142244ec0
namespace f4m_142244ec0 {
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
    bool Convert2Boolean() const;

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

struct TypeInfo;
class VM;

namespace Impl {
// src: Scaleform SDK (Impl::CoerceInternal)
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

// src: Scaleform SDK (fl_geom::RectangleTI)
extern const TypeInfo DAT_142f09060;

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the member used here)
class VM
{
public:
    bool IsException() const { return HandleException; }

    char unk000[0xa8];
    bool HandleException;   // a8
};

// src: Scaleform SDK (DefArgs1<T1> / DefArgs2<T1, T2>: default argument values)
template <class T1>
struct DefArgs1
{
    T1 _1;   // 00
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 _2;   // 08
};

// src: Scaleform SDK (UnboxArgV1<R, T1>: reads the first native argument, keeping the default when it is missing)
template <class R, class T1>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da) :
        vm(vm),
        Result(result),
        _1(da._1)
    {
        if (argc > 0)
            _1 = argv[0].Convert2Boolean();
    }

    VM& vm;           // 00
    Value& Result;    // 08
    T1 _1;            // 10
};

// src: Scaleform SDK (UnboxArgV2<R, T1, T2>: also reads the second argument)
template <class R, class T1, class T2>
struct UnboxArgV2 : public UnboxArgV1<R, T1>
{
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 _2;            // 18
};

// src: PC_PDB_2019 0x142244ec0
template <>
UnboxArgV2<const Value, bool, Instances::fl_geom::Rectangle*>::UnboxArgV2(
    VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<bool, Instances::fl_geom::Rectangle*>& da) :
    UnboxArgV1<const Value, bool>(vm, result, argc, argv, da),
    _2(da._2)
{
    if (!vm.IsException() && argc > 1) {
        Value v;
        Impl::CoerceInternal(vm, DAT_142f09060, v, argv[1]);
        _2 = static_cast<Instances::fl_geom::Rectangle*>(v.GetObject());
    }
}

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_142244ec0

// @f4 0x142244fa0
namespace f4m_142244fa0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ed9c30;
extern "C" char DAT_142f09060;
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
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

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ed9c30, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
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
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(0), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142244fa0
}   // namespace f4m_142244fa0
