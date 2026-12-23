// src/f4staging/f4blk_142200000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14220c050
namespace f4m_14220c050 {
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

namespace Instances { namespace fl_events { 
class GeolocationEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::GeolocationEvent::*DAT_14657ef10)(ASString& result);

// src: PC_PDB_2019 0x14220c050
template <>
void ThunkFunc0<Instances::fl_events::GeolocationEvent, 17, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::GeolocationEvent* obj = static_cast<Instances::fl_events::GeolocationEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657ef10)(args.r);
}
}   // namespace f4m_14220c050

// @f4 0x14220c0c0
namespace f4m_14220c0c0 {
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

namespace Instances { namespace fl_events { 
class ProgressEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::ProgressEvent::*DAT_14657f2e0)(ASString& result);

// src: PC_PDB_2019 0x14220c0c0
template <>
void ThunkFunc0<Instances::fl_events::ProgressEvent, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::ProgressEvent* obj = static_cast<Instances::fl_events::ProgressEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657f2e0)(args.r);
}
}   // namespace f4m_14220c0c0

// @f4 0x14220c130
namespace f4m_14220c130 {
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
class Event : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*DAT_14657ec50)(bool& result);

// src: PC_PDB_2019 0x14220c130
template <>
void ThunkFunc0<Instances::fl_events::Event, 1, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_events::Event*>(_this.GetObject())->*DAT_14657ec50)(args.r);
}
}   // namespace f4m_14220c130

// @f4 0x14220c1a0
namespace f4m_14220c1a0 {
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

namespace Instances { namespace fl_events { 
class AppLifecycleEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AppLifecycleEvent::*DAT_14657f860)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x14220c1a0
template <>
void ThunkFunc0<Instances::fl_events::AppLifecycleEvent, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::AppLifecycleEvent* obj = static_cast<Instances::fl_events::AppLifecycleEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*DAT_14657f860)(args.r);
}
}   // namespace f4m_14220c1a0

// @f4 0x14220c2e0
namespace f4m_14220c2e0 {
struct VU_14220c2e0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14220c2e0(uint32_t u) : VUInt(u) {}
};

struct Value_14220c2e0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14220c2e0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14220c2e0(u);
    }
};

struct VM_14220c2e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14220c2e0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14220c2e0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14220c2e0 DAT_14657f040;

struct UnboxResult_14220c2e0 {
    VM_14220c2e0* vm;
    Value_14220c2e0* result;
    uint32_t val;
    UnboxResult_14220c2e0(VM_14220c2e0& v, Value_14220c2e0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14220c2e0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14220c2e0
void FUN_14220c2e0(
    const void*,
    VM_14220c2e0& vm,
    const ThunkInfo_14220c2e0& ti,
    Value_14220c2e0& result
) {
    UnboxResult_14220c2e0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657f040.adj;
    DAT_14657f040.fn(self, ur.val);
}
}   // namespace f4m_14220c2e0

// @f4 0x14220c350
namespace f4m_14220c350 {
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

extern void (Instances::fl_events::TouchEvent::*DAT_14657f7b0)(double& result);

// src: PC_PDB_2019 0x14220c350
template <>
void ThunkFunc0<Instances::fl_events::TouchEvent, 22, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f7b0)(args.r);
}
}   // namespace f4m_14220c350

// @f4 0x14220c420
namespace f4m_14220c420 {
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

extern void (Instances::fl_events::AccelerometerEvent::*DAT_14657ebd0)(double& result);

// src: PC_PDB_2019 0x14220c420
template <>
void ThunkFunc0<Instances::fl_events::AccelerometerEvent, 6, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::AccelerometerEvent* obj = static_cast<Instances::fl_events::AccelerometerEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657ebd0)(args.r);
}
}   // namespace f4m_14220c420

// @f4 0x14220c490
namespace f4m_14220c490 {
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
namespace Instances { namespace fl_events {
class Event : public Object {};
class FocusEvent : public Event {};
}}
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
extern "C" void (*DAT_14657ede0)(void* self, SPtr<Instances::fl_events::Event>& result);   // Method (member pointer code)
extern "C" int DAT_14657ede8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x14220c490
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 8, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_events::Event> > args(vm, result);
    DAT_14657ede0(static_cast<char*>(obj.GetObject()) + DAT_14657ede8, args.r);
}
}   // namespace f4m_14220c490

// @f4 0x14220c540
namespace f4m_14220c540 {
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

namespace Instances { namespace fl_events { 
class Event : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::Event::*DAT_14657ec60)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x14220c540
template <>
void ThunkFunc0<Instances::fl_events::Event, 2, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::Event* obj = static_cast<Instances::fl_events::Event*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*DAT_14657ec60)(args.r);
}
}   // namespace f4m_14220c540

// @f4 0x14220c5f0
namespace f4m_14220c5f0 {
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

namespace Instances { namespace fl_events { 
class Event : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_events { 
class AppLifecycleEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AppLifecycleEvent::*DAT_14657f870)(SPtr<Instances::fl_events::Event>& result);

// src: PC_PDB_2019 0x14220c5f0
template <>
void ThunkFunc0<Instances::fl_events::AppLifecycleEvent, 1, SPtr<Instances::fl_events::Event> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_events::AppLifecycleEvent* obj = static_cast<Instances::fl_events::AppLifecycleEvent*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::Event> args(vm, result);
    (obj->*DAT_14657f870)(args.r);
}
}   // namespace f4m_14220c5f0

// @f4 0x14220c6a0
namespace f4m_14220c6a0 {
struct ASStringNode_14220c6a0;
extern void FUN_1421aca00(ASStringNode_14220c6a0* node);
struct CheckResult_14220c6a0 { bool result; };
struct Value_14220c6a0;
struct VM_14220c6a0;
struct ASString_14220c6a0;
extern CheckResult_14220c6a0* FUN_142087060(const Value_14220c6a0* val, CheckResult_14220c6a0* cr, int32_t& out);
extern bool FUN_142086f10(const Value_14220c6a0* val);
extern CheckResult_14220c6a0* FUN_142087920(const Value_14220c6a0* val, CheckResult_14220c6a0* cr, ASString_14220c6a0& out);
extern const Value_14220c6a0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_14220c6a0* v);
extern void FUN_14207dae0(const Value_14220c6a0* v);
extern void FUN_1420c6b30(Value_14220c6a0* val);
extern void FUN_1420c6890(Value_14220c6a0* val);

struct ASStringManager_14220c6a0;
struct ASStringNode_14220c6a0 {
    uint64_t unk00;
    ASStringManager_14220c6a0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14220c6a0 {
    uint8_t unk00[0x40];
    ASStringNode_14220c6a0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14220c6a0 nullNode;
};

struct ASString_14220c6a0 {
    ASStringNode_14220c6a0* pNode;

    __forceinline ASString_14220c6a0(ASStringNode_14220c6a0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14220c6a0(ASStringNode_14220c6a0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14220c6a0(const ASString_14220c6a0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14220c6a0() {
        ASStringNode_14220c6a0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14220c6a0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14220c6a0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_14220c6a0 {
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
    __forceinline VU_14220c6a0() {}
};

struct Value_14220c6a0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14220c6a0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14220c6a0(const Value_14220c6a0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_14220c6a0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_14220c6a0 {
    uint8_t unk00[0x208];
    ASStringManager_14220c6a0* stringMgr;
};
struct VM_14220c6a0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14220c6a0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_14220c6a0 {
    ASString_14220c6a0 d1;
    __forceinline DefArgs1_14220c6a0(const ASString_14220c6a0& p1) : d1(p1) {}
};
struct DefArgs2_14220c6a0 : DefArgs1_14220c6a0 {
    Value_14220c6a0 d2;
    __forceinline DefArgs2_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2) : DefArgs1_14220c6a0(p1), d2(p2) {}
};
struct DefArgs3_14220c6a0 : DefArgs2_14220c6a0 {
    bool d3;
    __forceinline DefArgs3_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3) : DefArgs2_14220c6a0(p1, p2), d3(p3) {}
};
struct DefArgs4_14220c6a0 : DefArgs3_14220c6a0 {
    int32_t d4;
    __forceinline DefArgs4_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3, int32_t p4) : DefArgs3_14220c6a0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_14220c6a0 : DefArgs4_14220c6a0 {
    bool d5;
    __forceinline DefArgs5_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_14220c6a0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_14220c6a0 DefArgs_14220c6a0;

struct BaseA_14220c6a0 { uint64_t a; };
struct BaseB_14220c6a0 { uint64_t b; };
struct Target_14220c6a0 : BaseA_14220c6a0, BaseB_14220c6a0 {};

typedef void (Target_14220c6a0::*MethodPtr_14220c6a0)(Value_14220c6a0&, const ASString_14220c6a0&, const Value_14220c6a0&, bool, int32_t, bool);
extern MethodPtr_14220c6a0 DAT_14657ed10;

struct UnboxBase_14220c6a0 {
    VM_14220c6a0* vm;
    Value_14220c6a0* result;
    __forceinline UnboxBase_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14220c6a0 : UnboxBase_14220c6a0 {
    ASString_14220c6a0 a1;

    __forceinline UnboxArgV1_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxBase_14220c6a0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14220c6a0 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14220c6a0 : UnboxArgV1_14220c6a0 {
    const Value_14220c6a0* a2;

    __forceinline UnboxArgV2_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV1_14220c6a0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14220c6a0 : UnboxArgV2_14220c6a0 {
    bool a3;

    __forceinline UnboxArgV3_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV2_14220c6a0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};
struct UnboxArgV4_14220c6a0 : UnboxArgV3_14220c6a0 {
    int32_t a4;

    __forceinline UnboxArgV4_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV3_14220c6a0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_14220c6a0 cr; FUN_142087060(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_14220c6a0 : UnboxArgV4_14220c6a0 {
    bool a5;

    __forceinline UnboxArgV5_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV4_14220c6a0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = FUN_142086f10(&argv[4]);
        }
    }
};

struct ThunkInfo_14220c6a0 {};

struct ThunkFunc5_14220c6a0 {
    static void Func(const ThunkInfo_14220c6a0& ti, VM_14220c6a0& vm, const Value_14220c6a0& _this, Value_14220c6a0& result, uint32_t argc, const Value_14220c6a0* argv);
};

// src: PC_PDB_2019 0x14220c6a0
void ThunkFunc5_14220c6a0::Func(const ThunkInfo_14220c6a0& ti, VM_14220c6a0& vm, const Value_14220c6a0& _this, Value_14220c6a0& result, uint32_t argc, const Value_14220c6a0* argv) {
    Target_14220c6a0* obj = (Target_14220c6a0*)_this.value.vptr.p1;
    StringMgrHolder_14220c6a0& sm = *vm.strHolder;
    DefArgs_14220c6a0 defs(ASString_14220c6a0(&sm.stringMgr->emptyNode, 0), Value_14220c6a0(FUN_1420ae1d0()), false, 0, false);
    UnboxArgV5_14220c6a0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_14657ed10)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_14220c6a0

// @f4 0x14220c940
namespace f4m_14220c940 {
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

extern void (Instances::fl_events::PressAndTapGestureEvent::*DAT_14657f610)(double& result);

// src: PC_PDB_2019 0x14220c940
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 4, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f610)(args.r);
}
}   // namespace f4m_14220c940

// @f4 0x14220ca20
namespace f4m_14220ca20 {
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

extern void (Instances::fl_events::MouseEvent::*DAT_14657f200)(double& result);

// src: PC_PDB_2019 0x14220ca20
template <>
void ThunkFunc0<Instances::fl_events::MouseEvent, 21, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::MouseEvent* obj = static_cast<Instances::fl_events::MouseEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f200)(args.r);
}
}   // namespace f4m_14220ca20

// @f4 0x14220cd80
namespace f4m_14220cd80 {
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

namespace Instances { namespace fl_events { 
class FocusEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*DAT_14657edf0)(ASString& result);

// src: PC_PDB_2019 0x14220cd80
template <>
void ThunkFunc0<Instances::fl_events::FocusEvent, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657edf0)(args.r);
}
}   // namespace f4m_14220cd80

// @f4 0x14220cdf0
namespace f4m_14220cdf0 {
struct VU_14220cdf0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14220cdf0(uint32_t u) : VUInt(u) {}
};

struct Value_14220cdf0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14220cdf0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14220cdf0(u);
    }
};

struct VM_14220cdf0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14220cdf0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14220cdf0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14220cdf0 DAT_14657ec70;

struct UnboxResult_14220cdf0 {
    VM_14220cdf0* vm;
    Value_14220cdf0* result;
    uint32_t val;
    UnboxResult_14220cdf0(VM_14220cdf0& v, Value_14220cdf0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14220cdf0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14220cdf0
void FUN_14220cdf0(
    const void*,
    VM_14220cdf0& vm,
    const ThunkInfo_14220cdf0& ti,
    Value_14220cdf0& result
) {
    UnboxResult_14220cdf0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657ec70.adj;
    DAT_14657ec70.fn(self, ur.val);
}
}   // namespace f4m_14220cdf0

// @f4 0x14220ce60
namespace f4m_14220ce60 {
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

namespace Instances { namespace fl_events { 
class AppLifecycleEvent : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::AppLifecycleEvent::*DAT_14657f880)(ASString& result);

// src: PC_PDB_2019 0x14220ce60
template <>
void ThunkFunc0<Instances::fl_events::AppLifecycleEvent, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_events::AppLifecycleEvent* obj = static_cast<Instances::fl_events::AppLifecycleEvent*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657f880)(args.r);
}
}   // namespace f4m_14220ce60

// @f4 0x14220ced0
namespace f4m_14220ced0 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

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

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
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
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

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
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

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
    VU value2;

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

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double FUN_1421ae900();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return FUN_1421ae900(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_events { 
class Event;
}}

namespace Instances { namespace fl_events { 
class EventDispatcher : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ecedd8;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_events::Event>
{
    static const TypeInfo& Get() { return DAT_142ecedd8; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::EventDispatcher::*DAT_14657ed20)(bool& result, Instances::fl_events::Event* a0);

// src: PC_PDB_2019 0x14220ced0
template <>
void ThunkFunc1<Instances::fl_events::EventDispatcher, 1, bool, Instances::fl_events::Event*>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_events::EventDispatcher* obj = static_cast<Instances::fl_events::EventDispatcher*>(_this.GetObject());
    UnboxArgR1<bool, Instances::fl_events::Event*> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657ed20)(args.r, args.a0);
}
}   // namespace f4m_14220ced0

// @f4 0x14220cfc0
namespace f4m_14220cfc0 {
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

extern void (Instances::fl_events::PressAndTapGestureEvent::*DAT_14657f620)(double& result);

// src: PC_PDB_2019 0x14220cfc0
template <>
void ThunkFunc0<Instances::fl_events::PressAndTapGestureEvent, 5, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_events::PressAndTapGestureEvent* obj = static_cast<Instances::fl_events::PressAndTapGestureEvent*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657f620)(args.r);
}
}   // namespace f4m_14220cfc0
