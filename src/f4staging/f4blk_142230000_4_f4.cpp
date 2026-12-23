// src/f4staging/f4blk_142230000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142234120
namespace f4m_142234120 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fc70)(ASString& result);

// src: PC_PDB_2019 0x142234120
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 17, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657fc70)(args.r);
}
}   // namespace f4m_142234120

// @f4 0x142234190
namespace f4m_142234190 {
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
class LoaderInfo : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_146580400)(double& result);

// src: PC_PDB_2019 0x142234190
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 10, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_146580400)(args.r);
}
}   // namespace f4m_142234190

// @f4 0x1422342f0
namespace f4m_1422342f0 {
struct VU_1422342f0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422342f0(uint32_t u) : VUInt(u) {}
};

struct Value_1422342f0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422342f0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_1422342f0(u);
    }
};

struct VM_1422342f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422342f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422342f0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422342f0 DAT_146580980;

struct UnboxResult_1422342f0 {
    VM_1422342f0* vm;
    Value_1422342f0* result;
    uint32_t val;
    UnboxResult_1422342f0(VM_1422342f0& v, Value_1422342f0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422342f0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422342f0
void FUN_1422342f0(
    const void*,
    VM_1422342f0& vm,
    const ThunkInfo_1422342f0& ti,
    Value_1422342f0& result
) {
    UnboxResult_1422342f0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580980.adj;
    DAT_146580980.fn(self, ur.val);
}
}   // namespace f4m_1422342f0

// @f4 0x142234360
namespace f4m_142234360 {
extern void (*DAT_14657fa10)(void* self, void* out, void* a0, void* a1);
extern int DAT_14657fa18;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
        {
            pObject->RefCount = pObject->RefCount + 1;
            pObject->RefCount &= 0x8FBFFFFF;
        }
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p && !((uintptr_t)p & 1) && (p->RefCount & 0x3FFFFF))
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances {
namespace fl_geom {
class Rectangle : public RefCountBaseGC<328>
{
};
}
namespace fl_display {
class BitmapData
{
};
}
namespace fl_filters {
class BitmapFilter
{
};
}
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    void FUN_142081560(Instances::fl_geom::Rectangle* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class A, class B> struct DefArgs2
{
    A _0;
    B _1;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    VM* vm;
    Value* result;
    T0 r;
    T1 a0;
    T2 a1;
};

template <class Obj, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142234360
template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 14, SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*, Instances::fl_filters::BitmapFilter*>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_filters::BitmapFilter*> def_ags;
    def_ags._0 = 0;
    def_ags._1 = 0;
    UnboxArgV2<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*, Instances::fl_filters::BitmapFilter*> a(vm, result, argc, args, def_ags);
    if (!vm.HandleException)
        DAT_14657fa10((char*)self + DAT_14657fa18, &a.r, a.a0, a.a1);
    if (!a.vm->HandleException)
    {
        Value* res = a.result;
        SPtr<Instances::fl_geom::Rectangle> tmp(a.r);
        res->FUN_142081560(tmp.pObject);
    }
}
}   // namespace f4m_142234360

// @f4 0x142234460
namespace f4m_142234460 {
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
namespace Instances { namespace fl_display { class DisplayObject : public Object {}; class SimpleButton : public Object {}; } }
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
extern "C" void (*DAT_1465806d0)(void* self, SPtr<Instances::fl_display::DisplayObject>& result);   // Method (member pointer code)
extern "C" int DAT_1465806d8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x142234460
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 6, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_display::DisplayObject> > args(vm, result);
    DAT_1465806d0(static_cast<char*>(obj.GetObject()) + DAT_1465806d8, args.r);
}
}   // namespace f4m_142234460

// @f4 0x142234530
namespace f4m_142234530 {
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
class InteractiveObject;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed5dc0;
extern void* DAT_142edb890[];
extern void* DAT_142edb810[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of InteractiveObject.
class InteractiveObject : public InstanceTraits::fl_events::EventDispatcher {
public:
    InteractiveObject(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edb810;
        traitsType = 18;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of InteractiveObject.
class InteractiveObject : public Class {
public:
    InteractiveObject(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of InteractiveObject.
class InteractiveObject : public ClassTraits::fl_events::EventDispatcher {
public:
    InteractiveObject(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edb890;
        traitsType = 18;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of InteractiveObject.  src: PC_PDB_2019 0x142234530
Pickable<Traits> InteractiveObject::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) InteractiveObject(vm, DAT_142ed5dc0));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::InteractiveObject(vm, DAT_142ed5dc0));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::InteractiveObject(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142234530

// @f4 0x142234690
namespace f4m_142234690 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142234690)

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

struct StringManager_142234690 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_142234690 {
    uint64_t f0[65];
    StringManager_142234690* StringMgr;
};
struct VM_142234690 {
    uint64_t f0[2];
    VMInner_142234690* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_142234690 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_142234690 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142234690 DAT_14657fc80;

struct UnboxArg_142234690 {
    VM_142234690* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_142234690(VM_142234690& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_142234690 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142234690(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142234690() { pNode->Release(); }
};

void FUN_142234690(
    const void*,
    VM_142234690& vm,
    const ThunkInfo_142234690& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_142234690 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_142234690 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fc80.adj;
        DAT_14657fc80.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_142234690

// @f4 0x142234790
namespace f4m_142234790 {
struct VU_142234790 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142234790(uint32_t u) : VUInt(u) {}
};

struct Value_142234790 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142234790 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142234790(u);
    }
};

struct VM_142234790 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142234790 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142234790 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142234790 DAT_146580410;

struct UnboxResult_142234790 {
    VM_142234790* vm;
    Value_142234790* result;
    uint32_t val;
    UnboxResult_142234790(VM_142234790& v, Value_142234790& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142234790() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142234790
void FUN_142234790(
    const void*,
    VM_142234790& vm,
    const ThunkInfo_142234790& ti,
    Value_142234790& result
) {
    UnboxResult_142234790 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580410.adj;
    DAT_146580410.fn(self, ur.val);
}
}   // namespace f4m_142234790

// @f4 0x142234800
namespace f4m_142234800 {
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

extern void (Instances::fl_display::Stage::*DAT_146580990)(ASString& result);

// src: PC_PDB_2019 0x142234800
template <>
void ThunkFunc0<Instances::fl_display::Stage, 20, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580990)(args.r);
}
}   // namespace f4m_142234800

// @f4 0x142234870
namespace f4m_142234870 {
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
extern void (Instances::fl_display::SimpleButton::*DAT_1465806e0)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x142234870
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 7, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, DAT_142ed8680> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_1465806e0)(args.Result, args.a0);
}
}   // namespace f4m_142234870

// @f4 0x142234920
namespace f4m_142234920 {
extern void (*DAT_146580030)(void* self, void* out, long a0);
extern int DAT_146580038;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };

class SPtrBase;

template <int Stat>
class RefCountBaseGC
{
    friend class SPtrBase;
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    uint32_t RefCount;       // 0x20
};
typedef RefCountBaseGC<328> RefObject;

class SPtrBase
{
public:
    SPtrBase() throw() : pObject(0) {}
    ~SPtrBase() throw()
    {
        RefObject* p = pObject;
        if (p && !((uintptr_t)p & 1))
        {
            uint32_t bits = p->RefCount;
            if (bits & 0x3fffff)
            {
                p->RefCount = bits - 1;
                p->ReleaseInternal();
            }
        }
    }
    RefObject* pObject;
};

class CheckResult { public: bool b; };

class Value
{
public:
    void AssignUnsafe(const SPtrBase& s) throw();
    void FUN_142081560(RefObject* p) throw();
    CheckResult Convert2Int32(long& v) const throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

inline void Value::AssignUnsafe(const SPtrBase& s) throw()
{
    SPtrBase copy;
    copy.pObject = s.pObject;
    if (copy.pObject)
    {
        copy.pObject->RefCount++;
        copy.pObject->RefCount &= 0x8fbfffff;
    }
    FUN_142081560(copy.pObject);
}

class VM { public: char pad00[0xa8]; bool HandleException; };

namespace Instances { namespace fl_display { class DisplayObjectContainer; class DisplayObject; } }

template <class T> class SPtr : public SPtrBase {};

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

struct UnboxArgV1_SPtr_long
{
    UnboxArgV1_SPtr_long(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM* vm;
    Value* result;
    SPtrBase r;
    long a0;
};

// src: PC_PDB_2019 0x142234920
template <>
void ThunkFunc1<Instances::fl_display::DisplayObjectContainer, 15, SPtr<Instances::fl_display::DisplayObject>, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV1_SPtr_long a(vm, result, argc, argv);
    if (!vm.HandleException)
        DAT_146580030((char*)self + DAT_146580038, &a.r, a.a0);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}

}}}
}   // namespace f4m_142234920

// @f4 0x142234a20
namespace f4m_142234a20 {
extern double FUN_1421ae900();

struct CheckResult_142234a20 {
    bool result;
};

struct Value_142234a20;
extern CheckResult_142234a20* FUN_1420872e0(const Value_142234a20* val, CheckResult_142234a20* outRes, double& out);
extern bool FUN_142086f10(const Value_142234a20* val);

struct VU_142234a20 {
    union {
        bool vbool;
        int32_t vint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU_142234a20(bool v) : vbool(v) {}
};

struct Value_142234a20 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142234a20 value;

    __forceinline void AssignUnsafe(bool v) {
        flags = (flags & ~0x1Fu) | 1u;
        value = VU_142234a20(v);
    }
};

struct VM_142234a20 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_142234a20 { uint64_t a; };
struct BaseB_142234a20 { uint64_t b; };
struct Target_142234a20 : BaseA_142234a20, BaseB_142234a20 {};

typedef void (Target_142234a20::*MethodPtr_142234a20)(bool&, double, double, bool);
extern MethodPtr_142234a20 DAT_14657ff10;

struct UnboxBase_142234a20 {
    VM_142234a20* vm;
    Value_142234a20* result;
    bool r;

    __forceinline UnboxBase_142234a20(VM_142234a20& v, Value_142234a20& res)
        : vm(&v), result(&res), r(false) {}
    __forceinline ~UnboxBase_142234a20() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgV1_142234a20 : UnboxBase_142234a20 {
    double a1;

    __forceinline UnboxArgV1_142234a20(VM_142234a20& v, Value_142234a20& res, uint32_t argc, const Value_142234a20* argv, double def1)
        : UnboxBase_142234a20(v, res), a1(def1) {
        if (argc > 0) {
            CheckResult_142234a20 cr;
            FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2_142234a20 : UnboxArgV1_142234a20 {
    double a2;

    __forceinline UnboxArgV2_142234a20(VM_142234a20& v, Value_142234a20& res, uint32_t argc, const Value_142234a20* argv, double def1, double def2)
        : UnboxArgV1_142234a20(v, res, argc, argv, def1), a2(def2) {
        if (!v.handleException && argc > 1) {
            CheckResult_142234a20 cr;
            FUN_1420872e0(&argv[1], &cr, a2);
        }
    }
};

struct UnboxArgV3_142234a20 : UnboxArgV2_142234a20 {
    bool a3;

    __forceinline UnboxArgV3_142234a20(VM_142234a20& v, Value_142234a20& res, uint32_t argc, const Value_142234a20* argv, double def1, double def2, bool def3)
        : UnboxArgV2_142234a20(v, res, argc, argv, def1, def2), a3(def3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};

struct ThunkInfo_142234a20 {};

struct ThunkFunc3_142234a20 {
    static void Func(const ThunkInfo_142234a20& ti, VM_142234a20& vm, const Value_142234a20& _this, Value_142234a20& result, uint32_t argc, const Value_142234a20* argv);
};

// src: PC_PDB_2019 0x142234a20
void ThunkFunc3_142234a20::Func(const ThunkInfo_142234a20& ti, VM_142234a20& vm, const Value_142234a20& _this, Value_142234a20& result, uint32_t argc, const Value_142234a20* argv) {
    Target_142234a20* obj = (Target_142234a20*)_this.value.vptr.p1;
    UnboxArgV3_142234a20 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), false);
    if (!vm.handleException) {
        (obj->*DAT_14657ff10)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_142234a20

// @f4 0x142234b60
namespace f4m_142234b60 {
struct RefObj_142234b60;
extern void FUN_1420c6790(RefObj_142234b60* obj);
struct CheckResult_142234b60 { bool result; };
struct Value_142234b60;
struct VM_142234b60;
extern CheckResult_142234b60* FUN_142088350(const Value_142234b60* val, CheckResult_142234b60* cr, uint32_t& out);
extern bool FUN_142086f10(const Value_142234b60* val);
extern void FUN_142081560(Value_142234b60* val, RefObj_142234b60* obj);

struct RefObj_142234b60 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_142234b60 {
    RefObj_142234b60* pObject;

    __forceinline SPtr_142234b60(RefObj_142234b60* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_142234b60(const SPtr_142234b60& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_142234b60() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_142234b60* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_142234b60 {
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
    
};

struct Value_142234b60 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142234b60 value;
    __forceinline void AssignUnsafe(const SPtr_142234b60& v) {
        SPtr_142234b60 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_142234b60 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_142234b60 { uint64_t a; };
struct BaseB_142234b60 { uint64_t b; };
struct Target_142234b60 : BaseA_142234b60, BaseB_142234b60 {};

typedef void (Target_142234b60::*MethodPtr_142234b60)(SPtr_142234b60&, uint32_t, uint32_t, bool);
extern MethodPtr_142234b60 DAT_14657fa20;

struct UnboxBase_142234b60 {
    VM_142234b60* vm; Value_142234b60* result; SPtr_142234b60 r;
    __forceinline UnboxBase_142234b60(VM_142234b60& v, Value_142234b60& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_142234b60() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_142234b60 : UnboxBase_142234b60 {
    uint32_t a1;

    __forceinline UnboxArgV1_142234b60(VM_142234b60& v, Value_142234b60& res, uint32_t argc, const Value_142234b60* argv, uint32_t d1)
        : UnboxBase_142234b60(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_142234b60 cr; FUN_142088350(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_142234b60 : UnboxArgV1_142234b60 {
    uint32_t a2;

    __forceinline UnboxArgV2_142234b60(VM_142234b60& v, Value_142234b60& res, uint32_t argc, const Value_142234b60* argv, uint32_t d1, uint32_t d2)
        : UnboxArgV1_142234b60(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_142234b60 cr; FUN_142088350(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_142234b60 : UnboxArgV2_142234b60 {
    bool a3;

    __forceinline UnboxArgV3_142234b60(VM_142234b60& v, Value_142234b60& res, uint32_t argc, const Value_142234b60* argv, uint32_t d1, uint32_t d2, bool d3)
        : UnboxArgV2_142234b60(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};

struct ThunkInfo_142234b60 {};

struct ThunkFunc3_142234b60 {
    static void Func(const ThunkInfo_142234b60& ti, VM_142234b60& vm, const Value_142234b60& _this, Value_142234b60& result, uint32_t argc, const Value_142234b60* argv);
};

// src: PC_PDB_2019 0x142234b60
void ThunkFunc3_142234b60::Func(const ThunkInfo_142234b60& ti, VM_142234b60& vm, const Value_142234b60& _this, Value_142234b60& result, uint32_t argc, const Value_142234b60* argv) {
    Target_142234b60* obj = (Target_142234b60*)_this.value.vptr.p1;
    UnboxArgV3_142234b60 args(vm, result, argc, argv, 0u, 0u, true);
    if (!vm.handleException) {
        (obj->*DAT_14657fa20)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_142234b60

// @f4 0x142234cd0
namespace f4m_142234cd0 {
struct ClassTraits_142232750;
struct Class_142232750;
struct InstanceTraits_142232750;
struct Machine_142232750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142234cd0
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

struct Machine_142234cd0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142234cd0* heap;
};

struct ClassTraits_142234cd0;
struct InstanceTraits_142234cd0;
struct Class_142234cd0;

extern const char DAT_142ed9c90;
extern const char DAT_142edb570;
extern const char DAT_142edb4f0;
void FUN_142166e80(ClassTraits_142232750*, Machine_142232750*, const void*);
void FUN_142166ee0(InstanceTraits_142232750*, Machine_142232750*, const void*);
void FUN_14205f840(Class_142232750*, ClassTraits_142232750*);
void FUN_1420cfe40(ClassTraits_142232750*, InstanceTraits_142232750*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142234cd0
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142234cd0(Machine_142234cd0* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed9c90);
        vtable = &DAT_142edb570;
    }

    static void* operator new(size_t size, Heap_142234cd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142234cd0*) {}
};

// Instance traits of this class.
struct InstanceTraits_142234cd0
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142234cd0(Machine_142234cd0* machine)
    {
        FUN_142166ee0(reinterpret_cast<InstanceTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed9c90);
        vtable = &DAT_142edb4f0;
    }

    static void* operator new(size_t size, Heap_142234cd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142234cd0*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_142234cd0
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142234cd0(ClassTraits_142234cd0* classTraits) { FUN_14205f840(reinterpret_cast<Class_142232750*>(this), reinterpret_cast<ClassTraits_142232750*>(classTraits)); }

    static void* operator new(size_t size, Heap_142234cd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142234cd0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142234cd0
{
    ClassTraits_142234cd0* pointer;

    explicit TraitsPointer_142234cd0(ClassTraits_142234cd0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142234cd0 FUN_142234cd0(Machine_142234cd0* machine)
{
    Heap_142234cd0* heap = machine->heap;

    TraitsPointer_142234cd0 classTraits(new (heap) ClassTraits_142234cd0(machine));

    InstanceTraits_142234cd0* instanceTraits = new (heap) InstanceTraits_142234cd0(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142232750*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142232750*>(instanceTraits));

    new (heap) Class_142234cd0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142234cd0

// @f4 0x142234db0
namespace f4m_142234db0 {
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
				namespace fl_display { class DisplayObject; }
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

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_14657fc98;
extern void (*DAT_14657fc90)(void* self, SPtr<Instances::fl::Object>* result);

// src: PC_PDB_2019 0x142234db0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 19, SPtr<Instances::fl::Object> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.GetObjectPtr());
	UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
	DAT_14657fc90(self + DAT_14657fc98, &args.r);
}
}   // namespace f4m_142234db0

// @f4 0x142234e60
namespace f4m_142234e60 {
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
class Loader : public AS3::Instances::fl::Object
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

extern void (Instances::fl_display::LoaderInfo::*DAT_146580420)(SPtr<Instances::fl_display::Loader>& result);

// src: PC_PDB_2019 0x142234e60
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 12, SPtr<Instances::fl_display::Loader> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Loader> args(vm, result);
    (obj->*DAT_146580420)(args.r);
}
}   // namespace f4m_142234e60

// @f4 0x142234f10
namespace f4m_142234f10 {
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

extern void (Instances::fl_display::Stage::*DAT_1465809a0)(ASString& result);

// src: PC_PDB_2019 0x142234f10
template <>
void ThunkFunc0<Instances::fl_display::Stage, 21, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465809a0)(args.r);
}
}   // namespace f4m_142234f10

// @f4 0x142234f80
namespace f4m_142234f80 {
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

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Instances::fl::Object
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

extern void (Instances::fl_display::SimpleButton::*DAT_1465806f0)(SPtr<Instances::fl_media::SoundTransform>& result);

// src: PC_PDB_2019 0x142234f80
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 8, SPtr<Instances::fl_media::SoundTransform> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_media::SoundTransform> args(vm, result);
    (obj->*DAT_1465806f0)(args.r);
}
}   // namespace f4m_142234f80
