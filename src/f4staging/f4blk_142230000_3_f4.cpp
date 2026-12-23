// src/f4staging/f4blk_142230000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142233030
namespace f4m_142233030 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };
struct TypeInfo { uint64_t qUnused; };

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
    extern const TypeInfo DAT_142f09060;
}

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    void* pObj;
    uint64_t Extra;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool Convert2Boolean() const;
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
    class Rectangle { uint64_t qFields; };
}
namespace fl_display {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class Sprite : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_display::Sprite::*SpriteMethod)(Value&, bool, Instances::fl_geom::Rectangle*);

extern "C" {
    extern SpriteMethod DAT_146580810;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    bool a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(false) {
        if (argc > 0) {
            a1 = argv[0].Convert2Boolean();
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    A2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            Value tmp;
            Impl::CoerceInternal(v, DAT_142f09060, tmp, argv[1]);
            a2 = static_cast<A2>(tmp.pObj);
        }
    }
};

template <class T, int N, class R, class A1, class A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142233030
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    bool a1 = false;
    if (argc > 0) {
        a1 = argv[0].Convert2Boolean();
    }
    A2 a2 = 0;
    if (!vm.IsException() && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(vm, DAT_142f09060, tmp, argv[1]);
        a2 = static_cast<A2>(tmp.pObj);
    }
    if (!vm.IsException()) {
        (pThis->*DAT_146580810)(result, a1, a2);
    }
}

template void ThunkFunc2<Instances::fl_display::Sprite, 10, const Value, bool, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142233030

// @f4 0x142233180
namespace f4m_142233180 {
struct ClassTraits_142232750;
struct Class_142232750;
struct InstanceTraits_142232750;
struct Machine_142232750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142233180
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

struct Machine_142233180
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142233180* heap;
};

struct ClassTraits_142233180;
struct InstanceTraits_142233180;
struct Class_142233180;

extern const char DAT_142ed9ab0;
extern const char DAT_142ede020;
extern const char DAT_142eddfa0;
void FUN_142166e80(ClassTraits_142232750*, Machine_142232750*, const void*);
void FUN_142166ee0(InstanceTraits_142232750*, Machine_142232750*, const void*);
void FUN_14205f840(Class_142232750*, ClassTraits_142232750*);
void FUN_1420cfe40(ClassTraits_142232750*, InstanceTraits_142232750*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142233180
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142233180(Machine_142233180* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed9ab0);
        vtable = &DAT_142ede020;
    }

    static void* operator new(size_t size, Heap_142233180* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142233180*) {}
};

// Instance traits of this class.
struct InstanceTraits_142233180
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142233180(Machine_142233180* machine)
    {
        FUN_142166ee0(reinterpret_cast<InstanceTraits_142232750*>(this), reinterpret_cast<Machine_142232750*>(machine), &DAT_142ed9ab0);
        vtable = &DAT_142eddfa0;
    }

    static void* operator new(size_t size, Heap_142233180* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142233180*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_142233180
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142233180(ClassTraits_142233180* classTraits) { FUN_14205f840(reinterpret_cast<Class_142232750*>(this), reinterpret_cast<ClassTraits_142232750*>(classTraits)); }

    static void* operator new(size_t size, Heap_142233180* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142233180*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142233180
{
    ClassTraits_142233180* pointer;

    explicit TraitsPointer_142233180(ClassTraits_142233180* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142233180 FUN_142233180(Machine_142233180* machine)
{
    Heap_142233180* heap = machine->heap;

    TraitsPointer_142233180 classTraits(new (heap) ClassTraits_142233180(machine));

    InstanceTraits_142233180* instanceTraits = new (heap) InstanceTraits_142233180(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142232750*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142232750*>(instanceTraits));

    new (heap) Class_142233180(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142233180

// @f4 0x142233260
namespace f4m_142233260 {
// src: PC_PDB_2019 0x142233260
// Scaleform AS3 thunk for BitmapData method 12 (a Rectangle and a uint argument, result written straight into the
// result value): coerces the first argument to a Rectangle (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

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
class __multiple_inheritance BitmapData;
}
namespace fl_geom
{
class Rectangle;
}
}

extern const TypeInfo DAT_142f09060;   // the Rectangle class's type info

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod142233260)(const Value& result,
                                                                             Instances::fl_geom::Rectangle* a0,
                                                                             unsigned long a1);
extern BitmapDataMethod142233260 DAT_14657f9f0;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
            ReadArgObject(avm, DAT_142f09060, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2UInt32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 12, const Value, Instances::fl_geom::Rectangle*,
                unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, unsigned long> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_geom::Rectangle*, unsigned long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_14657f9f0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142233260

// @f4 0x142233360
namespace f4m_142233360 {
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
class DisplayObject;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed86b0;
extern void* DAT_142edb260[];
extern void* DAT_142edb1e0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of DisplayObject.
class DisplayObject : public InstanceTraits::fl_events::EventDispatcher {
public:
    DisplayObject(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edb1e0;
        traitsType = 17;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of DisplayObject.
class DisplayObject : public Class {
public:
    DisplayObject(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of DisplayObject.
class DisplayObject : public ClassTraits::fl_events::EventDispatcher {
public:
    DisplayObject(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edb260;
        traitsType = 17;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of DisplayObject.  src: PC_PDB_2019 0x142233360
Pickable<Traits> DisplayObject::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) DisplayObject(vm, DAT_142ed86b0));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::DisplayObject(vm, DAT_142ed86b0));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::DisplayObject(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142233360

// @f4 0x142233450
namespace f4m_142233450 {
struct AS3Value_142233450;
struct AS3Obj_142233450;

extern "C" {
void FUN_1420c6b30(AS3Value_142233450* v);
void FUN_1420c6890(AS3Value_142233450* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142233450* outVal, const AS3Value_142233450* srcVal);
void FUN_142081560(AS3Value_142233450* val, AS3Obj_142233450* obj);
void FUN_1420c6790(const AS3Obj_142233450* obj);
extern uint8_t DAT_142f09120;
}

struct AS3Obj_142233450 {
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

struct SPtr_142233450 {
    AS3Obj_142233450* pObject;

    SPtr_142233450() : pObject(0) {}
    SPtr_142233450(const SPtr_142233450& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142233450() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142233450*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142233450 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142233450() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142233450();
};

AS3Value_142233450::~AS3Value_142233450() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142233450 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142233450 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142233450 {
    void (*fn)(void*, SPtr_142233450&, AS3Obj_142233450*);
    int32_t adj;
};

extern "C" MemberFnPtr_142233450 DAT_14657fee0;

static inline void AssignSPtr_142233450(AS3Value_142233450* result, SPtr_142233450 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142233450 {
    VM_142233450* vm;
    AS3Value_142233450* result;
    SPtr_142233450 arg;

    UnboxArgV0_142233450(VM_142233450& v, AS3Value_142233450& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142233450() {
        if (!vm->ExceptionThrown) {
            AS3Value_142233450* r = result;
            AssignSPtr_142233450(r, arg);
        }
    }
};

struct UnboxArgV1_142233450 : public UnboxArgV0_142233450 {
    AS3Obj_142233450* v1;

    UnboxArgV1_142233450(VM_142233450& vm, AS3Value_142233450& r, uint32_t argc, const AS3Value_142233450* argv)
        : UnboxArgV0_142233450(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142233450 conv;
            FUN_1420852c0(&vm, &DAT_142f09120, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142233450*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142233450
void FUN_142233450(
    const void*,
    VM_142233450& vm,
    const ThunkInfo_142233450& ti,
    AS3Value_142233450& result,
    uint32_t argc,
    const AS3Value_142233450* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142233450 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fee0.adj;
        DAT_14657fee0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142233450

// @f4 0x142233590
namespace f4m_142233590 {
namespace Scaleform
{
	namespace GFx
	{
		double FUN_1421ae900();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				union VU
				{
					VU() {}
					explicit VU(double v) : VNumber(v) {}
					double VNumber;
					struct { void* first; void* second; } VPair;
				};

				void SetNumber(double v)
				{
					Flags = (Flags & ~0x1Bu) | 4;
					value = VU(v);
				}

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r(FUN_1421ae900()) {}
				~UnboxArgV0()
				{
					if (!vm.IsException())
						result.SetNumber(r);
				}

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_14657fc58;
extern void (*DAT_14657fc50)(void* self, double* result);

// src: PC_PDB_2019 0x142233590
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 15, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.value.VPair.first);
	UnboxArgV0<double> args(vm, result);
	DAT_14657fc50(self + DAT_14657fc58, &args.r);
}
}   // namespace f4m_142233590

// @f4 0x142233600
namespace f4m_142233600 {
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

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_1465803e0)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142233600
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 8, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*DAT_1465803e0)(args.r);
}
}   // namespace f4m_142233600

// @f4 0x1422336b0
namespace f4m_1422336b0 {
// src: PC_PDB_2019 0x1422336b0
// Scaleform AS3 thunk for DisplayObjectContainer method 12 (a DisplayObject argument, returning a int): coerces the argument
// to a DisplayObject (null when missing), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception and, again unless it is, boxes the int into the result value.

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
        kResultKind = 2,
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    union V1U
    {
        long VInt;
        double VNumber;
    };

    struct VU
    {
        V1U V1;
        void* V2;
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return value.pObj; }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kResultKind);
        VU u;
        u.V1.VInt = v;
        value.vu = u;
    }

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
    union
    {
        VU vu;
        Object* pObj;
    } value;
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
class __multiple_inheritance DisplayObjectContainer;
}
}
namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

extern const TypeInfo DAT_142ed8680;   // the TextField class's type info

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod1422336b0)(long& result,
                                                                         Instances::fl_display::DisplayObject* a0);
extern DisplayObjectContainerMethod1422336b0 DAT_146580000;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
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
void ThunkFunc1<Instances::fl_display::DisplayObjectContainer, 12, long, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV1<long, Instances::fl_display::DisplayObject*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_display::DisplayObject*>(0));
    if (!vm.IsException())
        (self->*DAT_146580000)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1422336b0

// @f4 0x1422337c0
namespace f4m_1422337c0 {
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
namespace Instances { namespace fl_display { class DisplayObject : public Object {}; class SimpleButton; } }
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
typedef SPtr<Instances::fl_display::DisplayObject> DOPtr;

// The bound method (Instances::fl_display::SimpleButton::*)(SPtr<DisplayObject>& result) is stored as a
// 16-byte multiple-inheritance member pointer: code address + this adjustment.
extern "C" void (*DAT_1465806b0)(void* self, DOPtr& result);
extern "C" int DAT_1465806b8;

// src: PC_PDB_2019 0x1422337c0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 4, DOPtr>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    UnboxArgV0<DOPtr> args(vm, result);
    DAT_1465806b0(reinterpret_cast<char*>(_this.GetObject()) + DAT_1465806b8, args.r);
}
}   // namespace f4m_1422337c0

// @f4 0x142233a00
namespace f4m_142233a00 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fc60)(double& result);

// src: PC_PDB_2019 0x142233a00
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 16, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fc60)(args.r);
}
}   // namespace f4m_142233a00

// @f4 0x142233a70
namespace f4m_142233a70 {
struct AS3Value_142233a70;
struct AS3Obj_142233a70;

extern "C" {
void FUN_1420c6b30(AS3Value_142233a70* v);
void FUN_1420c6890(AS3Value_142233a70* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142233a70* outVal, const AS3Value_142233a70* srcVal);
void FUN_142081560(AS3Value_142233a70* val, AS3Obj_142233a70* obj);
void FUN_1420c6790(const AS3Obj_142233a70* obj);
extern uint8_t DAT_142f09120;
}

struct AS3Obj_142233a70 {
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

struct SPtr_142233a70 {
    AS3Obj_142233a70* pObject;

    SPtr_142233a70() : pObject(0) {}
    SPtr_142233a70(const SPtr_142233a70& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142233a70() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142233a70*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142233a70 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142233a70() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142233a70();
};

AS3Value_142233a70::~AS3Value_142233a70() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142233a70 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142233a70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142233a70 {
    void (*fn)(void*, SPtr_142233a70&, AS3Obj_142233a70*);
    int32_t adj;
};

extern "C" MemberFnPtr_142233a70 DAT_14657fef0;

static inline void AssignSPtr_142233a70(AS3Value_142233a70* result, SPtr_142233a70 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142233a70 {
    VM_142233a70* vm;
    AS3Value_142233a70* result;
    SPtr_142233a70 arg;

    UnboxArgV0_142233a70(VM_142233a70& v, AS3Value_142233a70& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142233a70() {
        if (!vm->ExceptionThrown) {
            AS3Value_142233a70* r = result;
            AssignSPtr_142233a70(r, arg);
        }
    }
};

struct UnboxArgV1_142233a70 : public UnboxArgV0_142233a70 {
    AS3Obj_142233a70* v1;

    UnboxArgV1_142233a70(VM_142233a70& vm, AS3Value_142233a70& r, uint32_t argc, const AS3Value_142233a70* argv)
        : UnboxArgV0_142233a70(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142233a70 conv;
            FUN_1420852c0(&vm, &DAT_142f09120, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142233a70*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142233a70
void FUN_142233a70(
    const void*,
    VM_142233a70& vm,
    const ThunkInfo_142233a70& ti,
    AS3Value_142233a70& result,
    uint32_t argc,
    const AS3Value_142233a70* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142233a70 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fef0.adj;
        DAT_14657fef0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142233a70

// @f4 0x142233bb0
namespace f4m_142233bb0 {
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
class LoaderInfo : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*DAT_1465803f0)(ASString& result);

// src: PC_PDB_2019 0x142233bb0
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465803f0)(args.r);
}
}   // namespace f4m_142233bb0

// @f4 0x142233d10
namespace f4m_142233d10 {
struct AS3Value_142233d10;
struct AS3Obj_142233d10;

extern "C" {
void FUN_1420c6b30(AS3Value_142233d10* v);
void FUN_1420c6890(AS3Value_142233d10* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142233d10* outVal, const AS3Value_142233d10* srcVal);
void FUN_142081560(AS3Value_142233d10* val, AS3Obj_142233d10* obj);
void FUN_1420c6790(const AS3Obj_142233d10* obj);
extern uint8_t DAT_142f09120;
}

struct AS3Obj_142233d10 {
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

struct SPtr_142233d10 {
    AS3Obj_142233d10* pObject;

    SPtr_142233d10() : pObject(0) {}
    SPtr_142233d10(const SPtr_142233d10& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142233d10() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142233d10*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142233d10 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142233d10() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142233d10();
};

AS3Value_142233d10::~AS3Value_142233d10() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142233d10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142233d10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142233d10 {
    void (*fn)(void*, SPtr_142233d10&, AS3Obj_142233d10*);
    int32_t adj;
};

extern "C" MemberFnPtr_142233d10 DAT_146580010;

static inline void AssignSPtr_142233d10(AS3Value_142233d10* result, SPtr_142233d10 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142233d10 {
    VM_142233d10* vm;
    AS3Value_142233d10* result;
    SPtr_142233d10 arg;

    UnboxArgV0_142233d10(VM_142233d10& v, AS3Value_142233d10& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142233d10() {
        if (!vm->ExceptionThrown) {
            AS3Value_142233d10* r = result;
            AssignSPtr_142233d10(r, arg);
        }
    }
};

struct UnboxArgV1_142233d10 : public UnboxArgV0_142233d10 {
    AS3Obj_142233d10* v1;

    UnboxArgV1_142233d10(VM_142233d10& vm, AS3Value_142233d10& r, uint32_t argc, const AS3Value_142233d10* argv)
        : UnboxArgV0_142233d10(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142233d10 conv;
            FUN_1420852c0(&vm, &DAT_142f09120, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142233d10*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142233d10
void FUN_142233d10(
    const void*,
    VM_142233d10& vm,
    const ThunkInfo_142233d10& ti,
    AS3Value_142233d10& result,
    uint32_t argc,
    const AS3Value_142233d10* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142233d10 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580010.adj;
        DAT_146580010.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142233d10

// @f4 0x142233e50
namespace f4m_142233e50 {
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
extern void (Instances::fl_display::SimpleButton::*DAT_1465806c0)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x142233e50
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 5, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, DAT_142ed8680> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_1465806c0)(args.Result, args.a0);
}
}   // namespace f4m_142233e50

// @f4 0x142233f00
namespace f4m_142233f00 {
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
class MorphShape;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed6640;
extern void* DAT_142eddb60[];
extern void* DAT_142eddae0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of MorphShape.
class MorphShape : public InstanceTraits::fl_events::EventDispatcher {
public:
    MorphShape(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142eddae0;
        traitsType = 20;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of MorphShape.
class MorphShape : public Class {
public:
    MorphShape(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of MorphShape.
class MorphShape : public ClassTraits::fl_events::EventDispatcher {
public:
    MorphShape(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142eddb60;
        traitsType = 20;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of MorphShape.  src: PC_PDB_2019 0x142233f00
Pickable<Traits> MorphShape::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) MorphShape(vm, DAT_142ed6640));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::MorphShape(vm, DAT_142ed6640));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::MorphShape(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142233f00

// @f4 0x142233ff0
namespace f4m_142233ff0 {
struct CheckResult_142233ff0 { bool result; };
struct Value_142233ff0;
struct VM_142233ff0;

extern CheckResult_142233ff0* FUN_142087060(const Value_142233ff0* val, CheckResult_142233ff0* cr, int32_t& out);
extern bool FUN_142086f10(const Value_142233ff0* val);
extern void FUN_1420852c0(VM_142233ff0* vm, const void* ti, Value_142233ff0* dst, const Value_142233ff0* src);
extern void FUN_1420c6b30(Value_142233ff0* val);
extern void FUN_1420c6890(Value_142233ff0* val);

extern uint8_t DAT_142f09060[];

struct VU_142233ff0 {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value_142233ff0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142233ff0 value;

    __forceinline Value_142233ff0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_142233ff0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct VM_142233ff0 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_142233ff0 { uint64_t a; };
struct BaseB_142233ff0 { uint64_t b; };
struct Target_142233ff0 : BaseA_142233ff0, BaseB_142233ff0 {};
typedef void (Target_142233ff0::*MethodPtr_142233ff0)(Value_142233ff0&, int32_t, bool, void*);
extern MethodPtr_142233ff0 DAT_146580830;

struct UnboxBase_142233ff0 {
    VM_142233ff0* vm; Value_142233ff0* result;
    __forceinline UnboxBase_142233ff0(VM_142233ff0& v, Value_142233ff0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_142233ff0 : UnboxBase_142233ff0 {
    int32_t a1;
    __forceinline UnboxArgV1_142233ff0(VM_142233ff0& v, Value_142233ff0& res, uint32_t argc, const Value_142233ff0* argv, int32_t d1) : UnboxBase_142233ff0(v, res), a1(d1) {
        if (argc > 0) { CheckResult_142233ff0 cr; FUN_142087060(&argv[0], &cr, a1); }
    }
};
struct UnboxArgV2_142233ff0 : UnboxArgV1_142233ff0 {
    bool a2;
    __forceinline UnboxArgV2_142233ff0(VM_142233ff0& v, Value_142233ff0& res, uint32_t argc, const Value_142233ff0* argv, int32_t d1, bool d2) : UnboxArgV1_142233ff0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) { a2 = FUN_142086f10(&argv[1]); }
    }
};
struct UnboxArgV3_142233ff0 : UnboxArgV2_142233ff0 {
    void* a3;
    __forceinline UnboxArgV3_142233ff0(VM_142233ff0& v, Value_142233ff0& res, uint32_t argc, const Value_142233ff0* argv, int32_t d1, bool d2, void* d3) : UnboxArgV2_142233ff0(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) { Value_142233ff0 tmp; FUN_1420852c0(&v, DAT_142f09060, &tmp, &argv[2]); a3 = tmp.value.p1; }
    }
};
struct ThunkInfo_142233ff0 {};
struct ThunkFunc3_142233ff0 {
    static void Func(const ThunkInfo_142233ff0& ti, VM_142233ff0& vm, const Value_142233ff0& _this, Value_142233ff0& result, uint32_t argc, const Value_142233ff0* argv);
};
// src: PC_PDB_2019 0x142233ff0
void ThunkFunc3_142233ff0::Func(const ThunkInfo_142233ff0& ti, VM_142233ff0& vm, const Value_142233ff0& _this, Value_142233ff0& result, uint32_t argc, const Value_142233ff0* argv) {
    Target_142233ff0* obj = (Target_142233ff0*)_this.value.p1;
    UnboxArgV3_142233ff0 args(vm, result, argc, argv, 0, false, 0);
    if (!vm.handleException) { (obj->*DAT_146580830)(*args.result, args.a1, args.a2, args.a3); }
}
}   // namespace f4m_142233ff0
