// src/f4staging/f4blk_142230000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223c0b0
namespace f4m_14223c0b0 {
struct ASStringNode_14223c0b0;
extern void FUN_1421aca00(ASStringNode_14223c0b0* node);
struct CheckResult_14223c0b0 { bool result; };
struct Value_14223c0b0;
struct VM_14223c0b0;
struct ASString_14223c0b0;
extern CheckResult_14223c0b0* FUN_142087060(const Value_14223c0b0* val, CheckResult_14223c0b0* cr, int32_t& out);
extern bool FUN_142086f10(const Value_14223c0b0* val);
extern CheckResult_14223c0b0* FUN_142087920(const Value_14223c0b0* val, CheckResult_14223c0b0* cr, ASString_14223c0b0& out);
extern const Value_14223c0b0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_14223c0b0* v);
extern void FUN_14207dae0(const Value_14223c0b0* v);
extern void FUN_1420c6b30(Value_14223c0b0* val);
extern void FUN_1420c6890(Value_14223c0b0* val);

struct ASStringManager_14223c0b0;
struct ASStringNode_14223c0b0 {
    uint64_t unk00;
    ASStringManager_14223c0b0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14223c0b0 {
    uint8_t unk00[0x40];
    ASStringNode_14223c0b0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14223c0b0 nullNode;
};

struct ASString_14223c0b0 {
    ASStringNode_14223c0b0* pNode;

    __forceinline ASString_14223c0b0(ASStringNode_14223c0b0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14223c0b0(ASStringNode_14223c0b0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14223c0b0(const ASString_14223c0b0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14223c0b0() {
        ASStringNode_14223c0b0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14223c0b0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14223c0b0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_14223c0b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU_14223c0b0() {}
};

struct Value_14223c0b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14223c0b0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14223c0b0(const Value_14223c0b0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_14223c0b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_14223c0b0 {
    uint8_t unk00[0x208];
    ASStringManager_14223c0b0* stringMgr;
};
struct VM_14223c0b0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14223c0b0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_14223c0b0 {
    ASString_14223c0b0 d1;
    __forceinline DefArgs1_14223c0b0(const ASString_14223c0b0& p1) : d1(p1) {}
};
struct DefArgs2_14223c0b0 : DefArgs1_14223c0b0 {
    Value_14223c0b0 d2;
    __forceinline DefArgs2_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2) : DefArgs1_14223c0b0(p1), d2(p2) {}
};
struct DefArgs3_14223c0b0 : DefArgs2_14223c0b0 {
    bool d3;
    __forceinline DefArgs3_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2, bool p3) : DefArgs2_14223c0b0(p1, p2), d3(p3) {}
};
struct DefArgs4_14223c0b0 : DefArgs3_14223c0b0 {
    int32_t d4;
    __forceinline DefArgs4_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2, bool p3, int32_t p4) : DefArgs3_14223c0b0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_14223c0b0 : DefArgs4_14223c0b0 {
    bool d5;
    __forceinline DefArgs5_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_14223c0b0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_14223c0b0 DefArgs_14223c0b0;

struct BaseA_14223c0b0 { uint64_t a; };
struct BaseB_14223c0b0 { uint64_t b; };
struct Target_14223c0b0 : BaseA_14223c0b0, BaseB_14223c0b0 {};

typedef void (Target_14223c0b0::*MethodPtr_14223c0b0)(Value_14223c0b0&, const ASString_14223c0b0&, const Value_14223c0b0&, bool, int32_t, bool);
extern MethodPtr_14223c0b0 DAT_146580ad0;

struct UnboxBase_14223c0b0 {
    VM_14223c0b0* vm;
    Value_14223c0b0* result;
    __forceinline UnboxBase_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14223c0b0 : UnboxBase_14223c0b0 {
    ASString_14223c0b0 a1;

    __forceinline UnboxArgV1_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxBase_14223c0b0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14223c0b0 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14223c0b0 : UnboxArgV1_14223c0b0 {
    const Value_14223c0b0* a2;

    __forceinline UnboxArgV2_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV1_14223c0b0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14223c0b0 : UnboxArgV2_14223c0b0 {
    bool a3;

    __forceinline UnboxArgV3_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV2_14223c0b0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};
struct UnboxArgV4_14223c0b0 : UnboxArgV3_14223c0b0 {
    int32_t a4;

    __forceinline UnboxArgV4_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV3_14223c0b0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_14223c0b0 cr; FUN_142087060(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_14223c0b0 : UnboxArgV4_14223c0b0 {
    bool a5;

    __forceinline UnboxArgV5_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV4_14223c0b0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = FUN_142086f10(&argv[4]);
        }
    }
};

struct ThunkInfo_14223c0b0 {};

struct ThunkFunc5_14223c0b0 {
    static void Func(const ThunkInfo_14223c0b0& ti, VM_14223c0b0& vm, const Value_14223c0b0& _this, Value_14223c0b0& result, uint32_t argc, const Value_14223c0b0* argv);
};

// src: PC_PDB_2019 0x14223c0b0
void ThunkFunc5_14223c0b0::Func(const ThunkInfo_14223c0b0& ti, VM_14223c0b0& vm, const Value_14223c0b0& _this, Value_14223c0b0& result, uint32_t argc, const Value_14223c0b0* argv) {
    Target_14223c0b0* obj = (Target_14223c0b0*)_this.value.vptr.p1;
    StringMgrHolder_14223c0b0& sm = *vm.strHolder;
    DefArgs_14223c0b0 defs(ASString_14223c0b0(&sm.stringMgr->emptyNode, 0), Value_14223c0b0(FUN_1420ae1d0()), false, 0, false);
    UnboxArgV5_14223c0b0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_146580ad0)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_14223c0b0

// @f4 0x14223c470
namespace f4m_14223c470 {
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
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fdd0)(SPtr<Instances::fl_geom::Rectangle>& result);

// src: PC_PDB_2019 0x14223c470
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 39, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Rectangle> args(vm, result);
    (obj->*DAT_14657fdd0)(args.r);
}
}   // namespace f4m_14223c470

// @f4 0x14223c520
namespace f4m_14223c520 {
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

namespace Instances { namespace fl_display { 
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580850)(ASString& result);

// src: PC_PDB_2019 0x14223c520
template <>
void ThunkFunc0<Instances::fl_display::Stage, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580850)(args.r);
}
}   // namespace f4m_14223c520

// @f4 0x14223c6b0
namespace f4m_14223c6b0 {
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

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class BitmapData : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142f09060;
extern void (Instances::fl_display::BitmapData::*DAT_14657fb50)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x14223c6b0
template <>
void ThunkFunc1<Instances::fl_display::BitmapData, 34, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, DAT_142f09060> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657fb50)(args.Result, args.a0);
}
}   // namespace f4m_14223c6b0

// @f4 0x14223c840
namespace f4m_14223c840 {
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

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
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

extern const TypeInfo DAT_142f09060;
extern void (Instances::fl_display::DisplayObject::*DAT_14657fde0)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x14223c840
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 40, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, DAT_142f09060> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657fde0)(args.Result, args.a0);
}
}   // namespace f4m_14223c840

// @f4 0x14223c8f0
namespace f4m_14223c8f0 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14223c8f0)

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

struct StringManager_14223c8f0 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14223c8f0 {
    uint64_t f0[65];
    StringManager_14223c8f0* StringMgr;
};
struct VM_14223c8f0 {
    uint64_t f0[2];
    VMInner_14223c8f0* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14223c8f0 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14223c8f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14223c8f0 DAT_146580860;

struct UnboxArg_14223c8f0 {
    VM_14223c8f0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14223c8f0(VM_14223c8f0& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_14223c8f0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14223c8f0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14223c8f0() { pNode->Release(); }
};

void FUN_14223c8f0(
    const void*,
    VM_14223c8f0& vm,
    const ThunkInfo_14223c8f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14223c8f0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14223c8f0 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580860.adj;
        DAT_146580860.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14223c8f0

// @f4 0x14223c9f0
namespace f4m_14223c9f0 {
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
namespace Instances { namespace fl { class Object : public AS3::Object {}; }
namespace fl_display { class InteractiveObject : public AS3::Object {}; } }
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
extern "C" void (*DAT_146580230)(void* self, SPtr<Instances::fl::Object>& result);   // Method (member pointer code)
extern "C" int DAT_146580238;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x14223c9f0
template <>
void ThunkFunc0<Instances::fl_display::InteractiveObject, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    DAT_146580230(static_cast<char*>(obj.GetObject()) + DAT_146580238, args.r);
}
}   // namespace f4m_14223c9f0
