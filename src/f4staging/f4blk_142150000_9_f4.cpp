// src/f4staging/f4blk_142150000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142159190
namespace f4m_142159190 {
// src: PC_PDB_2019 0x142159190
// Scaleform AS3 thunk for Date method 0 (a no-argument method returning a Number): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (+Infinity until set) and, unless the
// VM is handling an exception, boxes the number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl
{
class __multiple_inheritance Date;
}
}

typedef void (Instances::fl::Date::*DateNumberMethod142159190)(double& result);
extern DateNumberMethod142159190 DAT_14657d4a0;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::Date, 0, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl::Date* obj = reinterpret_cast<Instances::fl::Date*>(_this.GetObject());
    UnboxArgV0<double> args(vm, result);
    (obj->*DAT_14657d4a0)(args.r);
}
}
}
}
}   // namespace f4m_142159190

// @f4 0x142159200
namespace f4m_142159200 {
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
namespace fl {
class Math;
} // namespace fl
} // namespace ClassTraits

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

namespace Classes {
namespace fl {
class Math : public Class {
    friend class ClassTraits::fl::Math;

private:
    Math(ClassTraits::Traits& traits);

public:
    uint8_t mathData[0x40];
};
} // namespace fl
} // namespace Classes

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebceb8;
extern void* DAT_142ec17b0[];
extern void* DAT_142ebeb00[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Math.
class Math : public InstanceTraits::CTraits {
public:
    Math(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ebeb00;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace ClassTraits {
namespace fl {
// The class traits of Math.
class Math : public ClassTraits::Traits {
public:
    Math(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec17b0;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Math.  src: PC_PDB_2019 0x142159200
Pickable<Traits> Math::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Math(vm, DAT_142ebceb8));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Math(vm, DAT_142ebceb8));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Math(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142159200

// @f4 0x1421592e0
namespace f4m_1421592e0 {
// src: PDB 1.10.155

extern "C" void FUN_1421aca00(void* node);
extern "C" void FUN_142087920(const void* val, void* outRes, void* outStr);
extern "C" void FUN_142169ed0(void* args);
extern "C" void (*DAT_14657dc40)(void* obj, void* res, void* a1);
extern "C" int32_t DAT_14657dc48;

struct ASStringNode_1421592e0 {
    uint64_t f00;
    uint8_t* pMgr;
    uint64_t f10;
    uint32_t RefCount;
    void AddRef() {
        if (++RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1421592e0 {
    ASStringNode_1421592e0* pNode;
    ASString_1421592e0(ASStringNode_1421592e0* n) : pNode(n) { pNode->AddRef(); }
    ~ASString_1421592e0() { pNode->Release(); }
};

struct StringMgr_1421592e0 {
    uint8_t unk00[0x40];
    ASStringNode_1421592e0 EmptyStringNode;
};

struct FlashUI_1421592e0 {
    uint8_t unk00[0x208];
    StringMgr_1421592e0* pStringMgr;
};

struct VM_1421592e0 {
    uint8_t unk00[0x10];
    FlashUI_1421592e0* pUI;
    uint8_t unk18[0x90];
    uint8_t ExceptionThrown;
};

struct Value_1421592e0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t f08;
    uint8_t* pObj;
};

struct CallArgs_1421592e0 {
    VM_1421592e0* pVM;
    void* pResult;
    void* resObj;
    ASStringNode_1421592e0* arg1;
};

struct ThunkFunc1_1421592e0 {
    static void Func_1421592e0(const void*, VM_1421592e0& vm, const Value_1421592e0& _this, void* result, uint32_t argc, const Value_1421592e0* argv);
};

void ThunkFunc1_1421592e0::Func_1421592e0(const void*, VM_1421592e0& vm, const Value_1421592e0& _this, void* result, uint32_t argc, const Value_1421592e0* argv) {
    uint8_t* obj = _this.pObj;
    ASString_1421592e0 emptyStr(&vm.pUI->pStringMgr->EmptyStringNode);
    CallArgs_1421592e0 args;
    args.pVM = &vm;
    args.pResult = result;
    args.resObj = 0;
    args.arg1 = emptyStr.pNode;
    ++emptyStr.pNode->RefCount;
    if (argc > 0) {
        uint32_t kind = argv->Flags & 0x1fu;
        if (((kind - 12u) <= 3u || kind == 10u) && argv->pObj == 0) {
            ASStringNode_1421592e0* nullNode = reinterpret_cast<ASStringNode_1421592e0*>(args.arg1->pMgr + 0x68);
            ++nullNode->RefCount;
            args.arg1->Release();
            args.arg1 = nullNode;
        } else {
            FUN_142087920(argv, &argc, &args.arg1);
        }
    }
    if (!vm.ExceptionThrown) {
        DAT_14657dc40(obj + DAT_14657dc48, &args.resObj, &args.arg1);
    }
    FUN_142169ed0(&args);
}
}   // namespace f4m_1421592e0

// @f4 0x1421593f0
namespace f4m_1421593f0 {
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
namespace fl {
class QName;
} // namespace fl
} // namespace ClassTraits

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebc9e8;
extern void* DAT_142ebfeb0[];
extern void* DAT_142ebfe30[];
extern void* DAT_142ebff10[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of QName.
class QName : public InstanceTraits::CTraits {
public:
    QName(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ebfe30;
        traitsType = 12;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of QName.
class QName : public Class {
public:
    QName(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ebff10;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of QName.
class QName : public ClassTraits::Traits {
public:
    QName(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ebfeb0;
        traitsType = 12;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of QName.  src: PC_PDB_2019 0x1421593f0
Pickable<Traits> QName::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) QName(vm, DAT_142ebc9e8));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::QName(vm, DAT_142ebc9e8));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::QName(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421593f0

// @f4 0x142159840
#pragma push_macro("SF_INLINE")
namespace f4m_142159840 {
// Scaleform GFx AS3: uint.prototype.toExponential thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kUInt = 3 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        UInt32 VUInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2UInt32(UInt32& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class uint
{
public:
    static void AS3toExponential(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceUInt(const Value& v, Value& result)
{
    UInt32 r;
    if (!v.Convert2UInt32(r))
        return false;
    result.SetUInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142159840
void uint::toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceUInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toExponential(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159840
#pragma pop_macro("SF_INLINE")

// @f4 0x142159980
namespace f4m_142159980 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142159980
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

struct Machine_142159980
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142159980* heap;
};

struct ClassTraits_142159980;
struct InstanceTraits_142159980;
struct Class_142159980;

extern const char DAT_142ebd5b0;
extern const char DAT_142ec0e20;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142159980
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142159980(Machine_142159980* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebd5b0);
        vtable = &DAT_142ec0e20;
    }

    static void* operator new(size_t size, Heap_142159980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142159980*) {}
};

// Instance traits of this class.
struct InstanceTraits_142159980
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142159980(Machine_142159980* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebd5b0);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_142159980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142159980*) {}
};

// The class object itself.
struct Class_142159980
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142159980(ClassTraits_142159980* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_142159980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142159980*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142159980
{
    ClassTraits_142159980* pointer;

    explicit TraitsPointer_142159980(ClassTraits_142159980* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142159980 FUN_142159980(Machine_142159980* machine)
{
    Heap_142159980* heap = machine->heap;

    TraitsPointer_142159980 classTraits(new (heap) ClassTraits_142159980(machine));

    InstanceTraits_142159980* instanceTraits = new (heap) InstanceTraits_142159980(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_142159980(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142159980

// @f4 0x142159a70
#pragma push_macro("SF_INLINE")
namespace f4m_142159a70 {
// Scaleform GFx AS3: uint.prototype.toFixed thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kUInt = 3 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        UInt32 VUInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2UInt32(UInt32& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class uint
{
public:
    static void AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceUInt(const Value& v, Value& result)
{
    UInt32 r;
    if (!v.Convert2UInt32(r))
        return false;
    result.SetUInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142159a70
void uint::toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceUInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toFixed(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159a70
#pragma pop_macro("SF_INLINE")

// @f4 0x142159ba0
namespace f4m_142159ba0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class Object;

class Class {
public:
    Object& GetPrototype();
};

class VM {
public:
    enum ErrorID {
        eInvokeOnIncompatibleObjectError = 0x3ec
    };

    class Error {
    public:
        ErrorID ID;
        unsigned int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    void ThrowUninitializedError(const Error& e);
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kObject = 12
    };

    struct VU {
        double VNumber;
        double pad08;
    };

    union {
        unsigned int Flags;
        struct {
            unsigned int Kind : 5;
        } bf;
    };
    unsigned int pad04;
    void* VWeak;
    union {
        void* VObj1;
        VU value;
    };

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }
    bool IsRefCounted() const {
        return GetKind() > 9;
    }
    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }
    bool IsObject() const {
        KindType k = GetKind();
        return k == 12 || k == 13 || k == 14 || k == 15;
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void SetNumber(double v) {
        Release();
        bf.Kind = kNumber;
        VU vu;
        vu.VNumber = v;
        value = vu;
    }

    void Assign(const Value& other);
};

}
}
}

extern "C" Scaleform::GFx::AS3::Class* FUN_1420a32e0(Scaleform::GFx::AS3::VM* vm);

void Number_valueOf(void* thunk, Scaleform::GFx::AS3::VM& vm, Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result) {
    if (_this.IsObject()) {
        void* obj = _this.VObj1;
        if (obj == &FUN_1420a32e0(&vm)->GetPrototype()) {
            result.SetNumber(0.0);
            return;
        }
    }
    if (_this.GetKind() != Scaleform::GFx::AS3::Value::kNumber) {
        vm.ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}
}   // namespace f4m_142159ba0

// @f4 0x142159cb0
#pragma push_macro("SF_INLINE")
namespace f4m_142159cb0 {
// Scaleform GFx AS3: uint.prototype.toPrecision thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kUInt = 3 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        UInt32 VUInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2UInt32(UInt32& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class uint
{
public:
    static void AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceUInt(const Value& v, Value& result)
{
    UInt32 r;
    if (!v.Convert2UInt32(r))
        return false;
    result.SetUInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142159cb0
void uint::toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceUInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toPrecision(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159cb0
#pragma pop_macro("SF_INLINE")

// @f4 0x142159de0
#pragma push_macro("SF_INLINE")
namespace f4m_142159de0 {
// Scaleform GFx AS3: Number.prototype.toExponential thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kNumber = 4 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Number(Number& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        VU t;
        t.VNumber = v;
        value = t;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

static SF_INLINE bool CoerceNumber(const Value& v, Value& result)
{
    Value::Number r;
    if (!v.Convert2Number(r))
        return false;
    result.SetNumber(r);
    return true;
}

class Number
{
public:
    static void AS3toExponential(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x142159de0
void Number::toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceNumber(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toExponential(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159de0
#pragma pop_macro("SF_INLINE")

// @f4 0x142159f10
#pragma push_macro("SF_INLINE")
namespace f4m_142159f10 {
// Scaleform GFx AS3: Number.prototype.toFixed thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kNumber = 4 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Number(Number& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        VU t;
        t.VNumber = v;
        value = t;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

static SF_INLINE bool CoerceNumber(const Value& v, Value& result)
{
    Value::Number r;
    if (!v.Convert2Number(r))
        return false;
    result.SetNumber(r);
    return true;
}

class Number
{
public:
    static void AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x142159f10
void Number::toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceNumber(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toFixed(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159f10
#pragma pop_macro("SF_INLINE")
