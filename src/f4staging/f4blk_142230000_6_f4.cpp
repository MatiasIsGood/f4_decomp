// src/f4staging/f4blk_142230000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422361a0
namespace f4m_1422361a0 {
struct AS3Value_1422361a0;
struct AS3Obj_1422361a0;

extern "C" {
void FUN_1420c6b30(AS3Value_1422361a0* v);
void FUN_1420c6890(AS3Value_1422361a0* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_1422361a0* outVal, const AS3Value_1422361a0* srcVal);
void FUN_142081560(AS3Value_1422361a0* val, AS3Obj_1422361a0* obj);
void FUN_1420c6790(const AS3Obj_1422361a0* obj);
extern uint8_t DAT_142f09060;
}

struct AS3Obj_1422361a0 {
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

struct SPtr_1422361a0 {
    AS3Obj_1422361a0* pObject;

    SPtr_1422361a0() : pObject(0) {}
    SPtr_1422361a0(const SPtr_1422361a0& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_1422361a0() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_1422361a0*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_1422361a0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1422361a0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_1422361a0();
};

AS3Value_1422361a0::~AS3Value_1422361a0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422361a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422361a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422361a0 {
    void (*fn)(void*, SPtr_1422361a0&, AS3Obj_1422361a0*);
    int32_t adj;
};

extern "C" MemberFnPtr_1422361a0 DAT_14657fa50;

static inline void AssignSPtr_1422361a0(AS3Value_1422361a0* result, SPtr_1422361a0 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_1422361a0 {
    VM_1422361a0* vm;
    AS3Value_1422361a0* result;
    SPtr_1422361a0 arg;

    UnboxArgV0_1422361a0(VM_1422361a0& v, AS3Value_1422361a0& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422361a0() {
        if (!vm->ExceptionThrown) {
            AS3Value_1422361a0* r = result;
            AssignSPtr_1422361a0(r, arg);
        }
    }
};

struct UnboxArgV1_1422361a0 : public UnboxArgV0_1422361a0 {
    AS3Obj_1422361a0* v1;

    UnboxArgV1_1422361a0(VM_1422361a0& vm, AS3Value_1422361a0& r, uint32_t argc, const AS3Value_1422361a0* argv)
        : UnboxArgV0_1422361a0(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_1422361a0 conv;
            FUN_1420852c0(&vm, &DAT_142f09060, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_1422361a0*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x1422361a0
void FUN_1422361a0(
    const void*,
    VM_1422361a0& vm,
    const ThunkInfo_1422361a0& ti,
    AS3Value_1422361a0& result,
    uint32_t argc,
    const AS3Value_1422361a0* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_1422361a0 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fa50.adj;
        DAT_14657fa50.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422361a0

// @f4 0x1422362e0
namespace f4m_1422362e0 {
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
class AVM1Movie;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed7750;
extern void* DAT_142edb3f0[];
extern void* DAT_142edb370[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of AVM1Movie.
class AVM1Movie : public InstanceTraits::fl_events::EventDispatcher {
public:
    AVM1Movie(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edb370;
        traitsType = 21;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of AVM1Movie.
class AVM1Movie : public Class {
public:
    AVM1Movie(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of AVM1Movie.
class AVM1Movie : public ClassTraits::fl_events::EventDispatcher {
public:
    AVM1Movie(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edb3f0;
        traitsType = 21;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of AVM1Movie.  src: PC_PDB_2019 0x1422362e0
Pickable<Traits> AVM1Movie::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) AVM1Movie(vm, DAT_142ed7750));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::AVM1Movie(vm, DAT_142ed7750));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::AVM1Movie(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422362e0

// @f4 0x1422363d0
namespace f4m_1422363d0 {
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
class MovieClip : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*DAT_146580500)(ASString& result);

// src: PC_PDB_2019 0x1422363d0
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146580500)(args.r);
}
}   // namespace f4m_1422363d0

// @f4 0x142236440
namespace f4m_142236440 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class LoaderInfo; } }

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
					explicit VU(bool v) : VBool(v) {}
					bool VBool;
					struct { void* first; void* second; } VPair;
				};

				void SetBool(bool v)
				{
					Flags = (Flags & ~0x1Eu) | 1;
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
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r(false) {}
				~UnboxArgV0()
				{
					if (!vm.IsException())
						result.SetBool(r);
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

extern int32_t DAT_146580458;
extern void (*DAT_146580450)(void* self, bool* result);

// src: PC_PDB_2019 0x142236440
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 15, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.value.VPair.first);
	UnboxArgV0<bool> args(vm, result);
	DAT_146580450(self + DAT_146580458, &args.r);
}
}   // namespace f4m_142236440

// @f4 0x1422364b0
namespace f4m_1422364b0 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fcc0)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x1422364b0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 22, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*DAT_14657fcc0)(args.r);
}
}   // namespace f4m_1422364b0

// @f4 0x142236580
namespace f4m_142236580 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142236580)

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

struct StringManager_142236580 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_142236580 {
    uint64_t f0[65];
    StringManager_142236580* StringMgr;
};
struct VM_142236580 {
    uint64_t f0[2];
    VMInner_142236580* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_142236580 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_142236580 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142236580 DAT_1465809d0;

struct UnboxArg_142236580 {
    VM_142236580* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_142236580(VM_142236580& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_142236580 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142236580(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142236580() { pNode->Release(); }
};

void FUN_142236580(
    const void*,
    VM_142236580& vm,
    const ThunkInfo_142236580& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_142236580 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_142236580 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465809d0.adj;
        DAT_1465809d0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_142236580

// @f4 0x1422366e0
namespace f4m_1422366e0 {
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
class GraphicsPath : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::GraphicsPath::*DAT_1465801b0)(ASString& result);

// src: PC_PDB_2019 0x1422366e0
template <>
void ThunkFunc0<Instances::fl_display::GraphicsPath, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::GraphicsPath* obj = static_cast<Instances::fl_display::GraphicsPath*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465801b0)(args.r);
}
}   // namespace f4m_1422366e0

// @f4 0x142236750
namespace f4m_142236750 {
struct AS3Value_142236750;
struct AS3Obj_142236750;

extern "C" {
void FUN_1420c6b30(AS3Value_142236750* v);
void FUN_1420c6890(AS3Value_142236750* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_142236750* outVal, const AS3Value_142236750* srcVal);
void FUN_142081560(AS3Value_142236750* val, AS3Obj_142236750* obj);
void FUN_1420c6790(const AS3Obj_142236750* obj);
extern uint8_t DAT_142f09060;
}

struct AS3Obj_142236750 {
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

struct SPtr_142236750 {
    AS3Obj_142236750* pObject;

    SPtr_142236750() : pObject(0) {}
    SPtr_142236750(const SPtr_142236750& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142236750() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142236750*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142236750 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142236750() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142236750();
};

AS3Value_142236750::~AS3Value_142236750() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142236750 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142236750 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142236750 {
    void (*fn)(void*, SPtr_142236750&, AS3Obj_142236750*);
    int32_t adj;
};

extern "C" MemberFnPtr_142236750 DAT_14657fa60;

static inline void AssignSPtr_142236750(AS3Value_142236750* result, SPtr_142236750 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142236750 {
    VM_142236750* vm;
    AS3Value_142236750* result;
    SPtr_142236750 arg;

    UnboxArgV0_142236750(VM_142236750& v, AS3Value_142236750& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142236750() {
        if (!vm->ExceptionThrown) {
            AS3Value_142236750* r = result;
            AssignSPtr_142236750(r, arg);
        }
    }
};

struct UnboxArgV1_142236750 : public UnboxArgV0_142236750 {
    AS3Obj_142236750* v1;

    UnboxArgV1_142236750(VM_142236750& vm, AS3Value_142236750& r, uint32_t argc, const AS3Value_142236750* argv)
        : UnboxArgV0_142236750(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142236750 conv;
            FUN_1420852c0(&vm, &DAT_142f09060, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142236750*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142236750
void FUN_142236750(
    const void*,
    VM_142236750& vm,
    const ThunkInfo_142236750& ti,
    AS3Value_142236750& result,
    uint32_t argc,
    const AS3Value_142236750* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142236750 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fa60.adj;
        DAT_14657fa60.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142236750

// @f4 0x142236940
namespace f4m_142236940 {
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
class MovieClip : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*DAT_146580510)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142236940
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 3, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*DAT_146580510)(args.r);
}
}   // namespace f4m_142236940

// @f4 0x1422369f0
namespace f4m_1422369f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

// The garbage-collected reference count of AS3 objects.
template <int Stat>
class RefCountBaseGC {
public:
    enum { Flag_Mask = 0x70400000, RefCount_Mask = 0x3fffff };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Flag_Mask;
    }
    void Release() const
    {
        if ((RefCount & RefCount_Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;   // 0x20
};

// A strong reference to a garbage-collected object; the low bit marks a pointer that is not owned.
template <class T>
class SPtr {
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
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Object : public RefCountBaseGC<328> {};

namespace Instances { namespace fl {
class Object : public AS3::Object {};
} }

namespace Instances { namespace fl { class Object; } }

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    void FUN_142081560(Object* v);   // AssignUnsafe(Object*)
    void AssignUnsafe(const SPtr<Instances::fl::Object>& v) { SPtr<Instances::fl::Object> keep(v); FUN_142081560(keep.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;   // 0xa8
};

namespace Instances { namespace fl_display {
class __multiple_inheritance LoaderInfo;
} }

} } }

using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (LoaderInfo method 16).
extern void (Instances::fl_display::LoaderInfo::* const DAT_146580460)(SPtr<Instances::fl::Object>& result);

namespace Scaleform { namespace GFx { namespace AS3 {


// Holds the result of a thunked call and stores it in the AS3 result when no exception was thrown.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& vm;
    Value& Result;
    R r;
};

template <class T, size_t N, class R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R>
void ThunkFunc0<T, N, R>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV0<R> args(vm, result);
    (_this->*DAT_146580460)(args.r);
}

// src: PC_PDB_2019 0x1422369f0
template struct ThunkFunc0<Instances::fl_display::LoaderInfo, 16, SPtr<Instances::fl::Object> >;

} } }
}   // namespace f4m_1422369f0

// @f4 0x142236aa0
namespace f4m_142236aa0 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fcd0)(double& result);

// src: PC_PDB_2019 0x142236aa0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 23, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fcd0)(args.r);
}
}   // namespace f4m_142236aa0

// @f4 0x142236b30
namespace f4m_142236b30 {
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

extern void (Instances::fl_display::Stage::*DAT_1465809e0)(bool& result);

// src: PC_PDB_2019 0x142236b30
template <>
void ThunkFunc0<Instances::fl_display::Stage, 25, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Stage*>(_this.GetObject())->*DAT_1465809e0)(args.r);
}
}   // namespace f4m_142236b30

// @f4 0x142236ba0
namespace f4m_142236ba0 {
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
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*DAT_146580730)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142236ba0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 12, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*DAT_146580730)(args.r);
}
}   // namespace f4m_142236ba0

// @f4 0x142236d50
namespace f4m_142236d50 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142236d50)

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

struct StringManager_142236d50 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_142236d50 {
    uint64_t f0[65];
    StringManager_142236d50* StringMgr;
};
struct VM_142236d50 {
    uint64_t f0[2];
    VMInner_142236d50* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_142236d50 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_142236d50 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142236d50 DAT_1465801c0;

struct UnboxArg_142236d50 {
    VM_142236d50* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_142236d50(VM_142236d50& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_142236d50 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142236d50(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142236d50() { pNode->Release(); }
};

void FUN_142236d50(
    const void*,
    VM_142236d50& vm,
    const ThunkInfo_142236d50& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_142236d50 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_142236d50 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465801c0.adj;
        DAT_1465801c0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_142236d50

// @f4 0x142236e50
namespace f4m_142236e50 {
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
class Scene : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class MovieClip : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*DAT_146580520)(SPtr<Instances::fl_display::Scene>& result);

// src: PC_PDB_2019 0x142236e50
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 4, SPtr<Instances::fl_display::Scene> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Scene> args(vm, result);
    (obj->*DAT_146580520)(args.r);
}
}   // namespace f4m_142236e50

// @f4 0x142236f00
namespace f4m_142236f00 {
struct AS3Value_142236f00;

extern "C" {
void FUN_14207db50(const AS3Value_142236f00* v);
void FUN_14207dae0(const AS3Value_142236f00* v);
void FUN_1420c6b30(AS3Value_142236f00* v);
void FUN_1420c6890(AS3Value_142236f00* v);
const AS3Value_142236f00& FUN_1420ae1d0();
}

struct VU_142236f00 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_142236f00 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142236f00 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_142236f00(const AS3Value_142236f00& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_142236f00();
};

AS3Value_142236f00::~AS3Value_142236f00() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142236f00 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142236f00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142236f00 {
    void (*fn)(void*, AS3Value_142236f00&, const AS3Value_142236f00&);
    int32_t adj;
};

extern "C" MemberFnPtr_142236f00 DAT_146580470;

static inline AS3Value_142236f00 GetDef_142236f00() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_142236f00& PassRef_142236f00(const AS3Value_142236f00& v) {
    return v;
}

struct UnboxArgV0_142236f00 {
    VM_142236f00* vm;
    AS3Value_142236f00* result;

    UnboxArgV0_142236f00(VM_142236f00& v, AS3Value_142236f00& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_142236f00 : public UnboxArgV0_142236f00 {
    const AS3Value_142236f00* v1;

    UnboxArgV1_142236f00(VM_142236f00& vm, AS3Value_142236f00& r, uint32_t argc, const AS3Value_142236f00* argv, const AS3Value_142236f00& def)
        : UnboxArgV0_142236f00(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x142236f00
void FUN_142236f00(
    const void*,
    VM_142236f00& vm,
    const ThunkInfo_142236f00& ti,
    AS3Value_142236f00& result,
    uint32_t argc,
    const AS3Value_142236f00* argv
) {
    void* obj = ti.obj;
    AS3Value_142236f00 defVal(PassRef_142236f00(GetDef_142236f00()));
    UnboxArgV1_142236f00 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580470.adj;
        DAT_146580470.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_142236f00
