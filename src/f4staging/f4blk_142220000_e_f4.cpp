// src/f4staging/f4blk_142220000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14222e000
namespace f4m_14222e000 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fb80)(double& result);

// src: PC_PDB_2019 0x14222e000
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 2, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fb80)(args.r);
}
}   // namespace f4m_14222e000

// @f4 0x14222e070
namespace f4m_14222e070 {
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
class BitmapData : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::BitmapData::*DAT_14657f940)(SPtr<Instances::fl_geom::Rectangle>& result);

// src: PC_PDB_2019 0x14222e070
template <>
void ThunkFunc0<Instances::fl_display::BitmapData, 1, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Rectangle> args(vm, result);
    (obj->*DAT_14657f940)(args.r);
}
}   // namespace f4m_14222e070

// @f4 0x14222e120
namespace f4m_14222e120 {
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
class Scene : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Scene::*DAT_146580630)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x14222e120
template <>
void ThunkFunc0<Instances::fl_display::Scene, 0, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Scene* obj = static_cast<Instances::fl_display::Scene*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*DAT_146580630)(args.r);
}
}   // namespace f4m_14222e120

// @f4 0x14222e1d0
namespace f4m_14222e1d0 {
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

extern void (Instances::fl_display::Stage::*DAT_146580890)(ASString& result);

// src: PC_PDB_2019 0x14222e1d0
template <>
void ThunkFunc0<Instances::fl_display::Stage, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580890)(args.r);
}
}   // namespace f4m_14222e1d0

// @f4 0x14222e240
namespace f4m_14222e240 {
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

extern void (Instances::fl_display::Stage::*DAT_146580b20)(bool& result);

// src: PC_PDB_2019 0x14222e240
template <>
void ThunkFunc0<Instances::fl_display::Stage, 45, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Stage*>(_this.GetObject())->*DAT_146580b20)(args.r);
}
}   // namespace f4m_14222e240

// @f4 0x14222e310
namespace f4m_14222e310 {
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
class DisplayObject : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fe20)(bool& result);

// src: PC_PDB_2019 0x14222e310
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 44, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject())->*DAT_14657fe20)(args.r);
}
}   // namespace f4m_14222e310

// @f4 0x14222e380
namespace f4m_14222e380 {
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
class DisplayObjectContainer : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObjectContainer::*DAT_14657ff40)(bool& result);

// src: PC_PDB_2019 0x14222e380
template <>
void ThunkFunc0<Instances::fl_display::DisplayObjectContainer, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::DisplayObjectContainer*>(_this.GetObject())->*DAT_14657ff40)(args.r);
}
}   // namespace f4m_14222e380

// @f4 0x14222e480
namespace f4m_14222e480 {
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
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class BitmapData : public ObjectBase, public ArrayBase {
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
extern void (Instances::fl_display::BitmapData::*DAT_14657f950)(bool& result);   // Method

// src: PC_PDB_2019 0x14222e480
template <>
void ThunkFunc0<Instances::fl_display::BitmapData, 2, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_display::BitmapData* self = static_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (self->*DAT_14657f950)(args.r);
}
}   // namespace f4m_14222e480

// @f4 0x14222e4f0
namespace f4m_14222e4f0 {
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
class Scene : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Scene::*DAT_146580640)(ASString& result);

// src: PC_PDB_2019 0x14222e4f0
template <>
void ThunkFunc0<Instances::fl_display::Scene, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Scene* obj = static_cast<Instances::fl_display::Scene*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580640)(args.r);
}
}   // namespace f4m_14222e4f0

// @f4 0x14222e560
namespace f4m_14222e560 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_14222e560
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

struct Machine_14222e560
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14222e560* heap;
};

struct ClassTraits_14222e560;
struct InstanceTraits_14222e560;
struct Class_14222e560;

extern const char DAT_142ed8710;
extern const char DAT_142edc500;
extern const char DAT_142edc480;
extern const char DAT_142edc560;

void FUN_142216d90(ClassTraits_14222e560* self, Machine_14222e560* machine, const void* info);
void FUN_142216df0(InstanceTraits_14222e560* self, Machine_14222e560* machine, const void* info);
void FUN_14205f840(Class_14222e560* self, ClassTraits_14222e560* classTraits);
void FUN_1420cfe40(ClassTraits_14222e560* self, InstanceTraits_14222e560* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14222e560
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14222e560(Machine_14222e560* machine)
    {
        FUN_142216d90(this, machine, &DAT_142ed8710);
        vtable = &DAT_142edc500;
    }

    static void* operator new(size_t size, Heap_14222e560* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14222e560*) {}
};

// Instance traits of this class.
struct InstanceTraits_14222e560
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14222e560(Machine_14222e560* machine)
    {
        FUN_142216df0(this, machine, &DAT_142ed8710);
        vtable = &DAT_142edc480;
    }

    static void* operator new(size_t size, Heap_14222e560* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14222e560*) {}
};

// The class object itself.
struct Class_14222e560
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14222e560(ClassTraits_14222e560* classTraits)
    {
        FUN_14205f840(this, classTraits);
        vtable = &DAT_142edc560;
    }

    static void* operator new(size_t size, Heap_14222e560* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14222e560*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14222e560
{
    ClassTraits_14222e560* pointer;

    explicit TraitsPointer_14222e560(ClassTraits_14222e560* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14222e560 FUN_14222e560(Machine_14222e560* machine)
{
    Heap_14222e560* heap = machine->heap;

    TraitsPointer_14222e560 classTraits(new (heap) ClassTraits_14222e560(machine));

    InstanceTraits_14222e560* instanceTraits = new (heap) InstanceTraits_14222e560(machine);
    FUN_1420cfe40(classTraits.pointer, instanceTraits);

    new (heap) Class_14222e560(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14222e560

// @f4 0x14222e650
namespace f4m_14222e650 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14222e650)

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

struct StringManager_14222e650 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14222e650 {
    uint64_t f0[65];
    StringManager_14222e650* StringMgr;
};
struct VM_14222e650 {
    uint64_t f0[2];
    VMInner_14222e650* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14222e650 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14222e650 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14222e650 DAT_1465808a0;

struct UnboxArg_14222e650 {
    VM_14222e650* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14222e650(VM_14222e650& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_14222e650 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14222e650(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14222e650() { pNode->Release(); }
};

void FUN_14222e650(
    const void*,
    VM_14222e650& vm,
    const ThunkInfo_14222e650& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14222e650 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14222e650 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465808a0.adj;
        DAT_1465808a0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14222e650

// @f4 0x14222e930
namespace f4m_14222e930 {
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
class DisplayObject : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fba0)(ASString& result);

// src: PC_PDB_2019 0x14222e930
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657fba0)(args.r);
}
}   // namespace f4m_14222e930

// @f4 0x14222e9a0
namespace f4m_14222e9a0 {
struct VU_14222e9a0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14222e9a0(uint32_t u) : VUInt(u) {}
};

struct Value_14222e9a0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14222e9a0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14222e9a0(u);
    }
};

struct VM_14222e9a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14222e9a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14222e9a0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14222e9a0 DAT_14657f960;

struct UnboxResult_14222e9a0 {
    VM_14222e9a0* vm;
    Value_14222e9a0* result;
    uint32_t val;
    UnboxResult_14222e9a0(VM_14222e9a0& v, Value_14222e9a0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14222e9a0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14222e9a0
void FUN_14222e9a0(
    const void*,
    VM_14222e9a0& vm,
    const ThunkInfo_14222e9a0& ti,
    Value_14222e9a0& result
) {
    UnboxResult_14222e9a0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657f960.adj;
    DAT_14657f960.fn(self, ur.val);
}
}   // namespace f4m_14222e9a0

// @f4 0x14222ea10
namespace f4m_14222ea10 {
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

extern void (Instances::fl_display::Sprite::*DAT_146580770)(bool& result);

// src: PC_PDB_2019 0x14222ea10
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Sprite*>(_this.GetObject())->*DAT_146580770)(args.r);
}
}   // namespace f4m_14222ea10

// @f4 0x14222ea80
namespace f4m_14222ea80 {
struct VU_14222ea80 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14222ea80(uint32_t u) : VUInt(u) {}
};

struct Value_14222ea80 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14222ea80 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14222ea80(u);
    }
};

struct VM_14222ea80 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14222ea80 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14222ea80 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14222ea80 DAT_146580650;

struct UnboxResult_14222ea80 {
    VM_14222ea80* vm;
    Value_14222ea80* result;
    uint32_t val;
    UnboxResult_14222ea80(VM_14222ea80& v, Value_14222ea80& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14222ea80() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14222ea80
void FUN_14222ea80(
    const void*,
    VM_14222ea80& vm,
    const ThunkInfo_14222ea80& ti,
    Value_14222ea80& result
) {
    UnboxResult_14222ea80 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580650.adj;
    DAT_146580650.fn(self, ur.val);
}
}   // namespace f4m_14222ea80

// @f4 0x14222eaf0
namespace f4m_14222eaf0 {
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

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_1465808b0)(SPtr<Instances::fl_display::InteractiveObject>& result);

// src: PC_PDB_2019 0x14222eaf0
template <>
void ThunkFunc0<Instances::fl_display::Stage, 6, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::InteractiveObject> args(vm, result);
    (obj->*DAT_1465808b0)(args.r);
}
}   // namespace f4m_14222eaf0

// @f4 0x14222eba0
namespace f4m_14222eba0 {
struct AS3Value_14222eba0;

extern "C" {
void FUN_14207db50(const AS3Value_14222eba0* v);
void FUN_14207dae0(const AS3Value_14222eba0* v);
void FUN_1420c6b30(AS3Value_14222eba0* v);
void FUN_1420c6890(AS3Value_14222eba0* v);
const AS3Value_14222eba0& FUN_1420ae1d0();
}

struct VU_14222eba0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14222eba0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14222eba0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14222eba0(const AS3Value_14222eba0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14222eba0();
};

AS3Value_14222eba0::~AS3Value_14222eba0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14222eba0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14222eba0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14222eba0 {
    void (*fn)(void*, AS3Value_14222eba0&, const AS3Value_14222eba0&);
    int32_t adj;
};

extern "C" MemberFnPtr_14222eba0 DAT_146580280;

static inline AS3Value_14222eba0 GetDef_14222eba0() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14222eba0& PassRef_14222eba0(const AS3Value_14222eba0& v) {
    return v;
}

struct UnboxArgV0_14222eba0 {
    VM_14222eba0* vm;
    AS3Value_14222eba0* result;

    UnboxArgV0_14222eba0(VM_14222eba0& v, AS3Value_14222eba0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14222eba0 : public UnboxArgV0_14222eba0 {
    const AS3Value_14222eba0* v1;

    UnboxArgV1_14222eba0(VM_14222eba0& vm, AS3Value_14222eba0& r, uint32_t argc, const AS3Value_14222eba0* argv, const AS3Value_14222eba0& def)
        : UnboxArgV0_14222eba0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14222eba0
void FUN_14222eba0(
    const void*,
    VM_14222eba0& vm,
    const ThunkInfo_14222eba0& ti,
    AS3Value_14222eba0& result,
    uint32_t argc,
    const AS3Value_14222eba0* argv
) {
    void* obj = ti.obj;
    AS3Value_14222eba0 defVal(PassRef_14222eba0(GetDef_14222eba0()));
    UnboxArgV1_14222eba0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580280.adj;
        DAT_146580280.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14222eba0

// @f4 0x14222ece0
namespace f4m_14222ece0 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fe40)(double& result);

// src: PC_PDB_2019 0x14222ece0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 46, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fe40)(args.r);
}
}   // namespace f4m_14222ece0

// @f4 0x14222ed50
namespace f4m_14222ed50 {
struct VU_14222ed50 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14222ed50(uint32_t u) : VUInt(u) {}
};

struct Value_14222ed50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14222ed50 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14222ed50(u);
    }
};

struct VM_14222ed50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14222ed50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14222ed50 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14222ed50 DAT_14657ff60;

struct UnboxResult_14222ed50 {
    VM_14222ed50* vm;
    Value_14222ed50* result;
    uint32_t val;
    UnboxResult_14222ed50(VM_14222ed50& v, Value_14222ed50& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14222ed50() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14222ed50
void FUN_14222ed50(
    const void*,
    VM_14222ed50& vm,
    const ThunkInfo_14222ed50& ti,
    Value_14222ed50& result
) {
    UnboxResult_14222ed50 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_14657ff60.adj;
    DAT_14657ff60.fn(self, ur.val);
}
}   // namespace f4m_14222ed50

// @f4 0x14222edc0
namespace f4m_14222edc0 {
struct ASStringNode_14222edc0;
extern void FUN_1421aca00(ASStringNode_14222edc0* node);
struct CheckResult_14222edc0 { bool result; };
struct Value_14222edc0;
struct VM_14222edc0;
struct ASString_14222edc0;
extern bool FUN_142086f10(const Value_14222edc0* val);
extern CheckResult_14222edc0* FUN_142087920(const Value_14222edc0* val, CheckResult_14222edc0* cr, ASString_14222edc0& out);
extern const Value_14222edc0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_14222edc0* v);
extern void FUN_14207dae0(const Value_14222edc0* v);
extern void FUN_1420c6b30(Value_14222edc0* val);
extern void FUN_1420c6890(Value_14222edc0* val);

struct ASStringManager_14222edc0;
struct ASStringNode_14222edc0 {
    uint64_t unk00;
    ASStringManager_14222edc0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14222edc0 {
    uint8_t unk00[0x40];
    ASStringNode_14222edc0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14222edc0 nullNode;
};

struct ASString_14222edc0 {
    ASStringNode_14222edc0* pNode;

    __forceinline ASString_14222edc0(ASStringNode_14222edc0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14222edc0(ASStringNode_14222edc0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14222edc0(const ASString_14222edc0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14222edc0() {
        ASStringNode_14222edc0* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14222edc0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14222edc0* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_14222edc0 {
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
    __forceinline VU_14222edc0() {}
};

struct Value_14222edc0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14222edc0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14222edc0(const Value_14222edc0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_14222edc0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_14222edc0 {
    uint8_t unk00[0x208];
    ASStringManager_14222edc0* stringMgr;
};
struct VM_14222edc0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14222edc0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_14222edc0 {
    ASString_14222edc0 d1;
    Value_14222edc0 d2;
    bool d3;
    __forceinline DefArgs_14222edc0(const ASString_14222edc0& p1, const Value_14222edc0& p2, bool p3) : d1(p1), d2(p2), d3(p3) {}
};

struct BaseA_14222edc0 { uint64_t a; };
struct BaseB_14222edc0 { uint64_t b; };
struct Target_14222edc0 : BaseA_14222edc0, BaseB_14222edc0 {};

typedef void (Target_14222edc0::*MethodPtr_14222edc0)(Value_14222edc0&, const ASString_14222edc0&, const Value_14222edc0&, bool);
extern MethodPtr_14222edc0 DAT_146580b40;

struct UnboxBase_14222edc0 {
    VM_14222edc0* vm;
    Value_14222edc0* result;
    __forceinline UnboxBase_14222edc0(VM_14222edc0& v, Value_14222edc0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14222edc0 : UnboxBase_14222edc0 {
    ASString_14222edc0 a1;

    __forceinline UnboxArgV1_14222edc0(VM_14222edc0& v, Value_14222edc0& res, uint32_t argc, const Value_14222edc0* argv, const DefArgs_14222edc0& defs)
        : UnboxBase_14222edc0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14222edc0 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14222edc0 : UnboxArgV1_14222edc0 {
    const Value_14222edc0* a2;

    __forceinline UnboxArgV2_14222edc0(VM_14222edc0& v, Value_14222edc0& res, uint32_t argc, const Value_14222edc0* argv, const DefArgs_14222edc0& defs)
        : UnboxArgV1_14222edc0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14222edc0 : UnboxArgV2_14222edc0 {
    bool a3;

    __forceinline UnboxArgV3_14222edc0(VM_14222edc0& v, Value_14222edc0& res, uint32_t argc, const Value_14222edc0* argv, const DefArgs_14222edc0& defs)
        : UnboxArgV2_14222edc0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};

struct ThunkInfo_14222edc0 {};

struct ThunkFunc3_14222edc0 {
    static void Func(const ThunkInfo_14222edc0& ti, VM_14222edc0& vm, const Value_14222edc0& _this, Value_14222edc0& result, uint32_t argc, const Value_14222edc0* argv);
};

// src: PC_PDB_2019 0x14222edc0
void ThunkFunc3_14222edc0::Func(const ThunkInfo_14222edc0& ti, VM_14222edc0& vm, const Value_14222edc0& _this, Value_14222edc0& result, uint32_t argc, const Value_14222edc0* argv) {
    Target_14222edc0* obj = (Target_14222edc0*)_this.value.vptr.p1;
    StringMgrHolder_14222edc0& sm = *vm.strHolder;
    DefArgs_14222edc0 defs(ASString_14222edc0(&sm.stringMgr->emptyNode, 0), Value_14222edc0(FUN_1420ae1d0()), false);
    UnboxArgV3_14222edc0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_146580b40)(*args.result, args.a1, *args.a2, args.a3);
    }
}
}   // namespace f4m_14222edc0

// @f4 0x14222efe0
namespace f4m_14222efe0 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14222efe0)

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

struct StringManager_14222efe0 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14222efe0 {
    uint64_t f0[65];
    StringManager_14222efe0* StringMgr;
};
struct VM_14222efe0 {
    uint64_t f0[2];
    VMInner_14222efe0* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14222efe0 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14222efe0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14222efe0 DAT_14657fbb0;

struct UnboxArg_14222efe0 {
    VM_14222efe0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14222efe0(VM_14222efe0& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_14222efe0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14222efe0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14222efe0() { pNode->Release(); }
};

void FUN_14222efe0(
    const void*,
    VM_14222efe0& vm,
    const ThunkInfo_14222efe0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14222efe0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14222efe0 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fbb0.adj;
        DAT_14657fbb0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14222efe0
