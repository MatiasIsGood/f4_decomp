// src/f4staging/f4blk_142150000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215c160
namespace f4m_14215c160 {
namespace Scaleform {
namespace GFx {

class ASStringManager;
struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;
class Object;
class Class
{
public:
    Object& GetPrototype();
};

class Traits
{
public:
    Class& FUN_1420a3b70();
};

namespace ClassTraits {
namespace fl {
class Namespace
{
public:
    Traits& GetInstanceTraits()
    {
        return **reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0xc8);
    }
};
}
}

namespace Instances {
namespace fl {
class Namespace
{
public:
    const ASString& GetUri() const
    {
        return *reinterpret_cast<const ASString*>(reinterpret_cast<const char*>(this) + 0x38);
    }
};
}
}

class StringManager
{
public:
    const ASString& GetEmptyString() const { return empty; }

private:
    ASString empty;
};

class VM
{
public:
    enum ErrorID { eUndefinedVarError = 1065 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    StringManager& GetStringManager()
    {
        return **reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x10);
    }

    Class& GetClassNamespace()
    {
        auto* traits = *reinterpret_cast<ClassTraits::fl::Namespace**>(reinterpret_cast<char*>(this) + 0x1e0);
        return traits->GetInstanceTraits().FUN_1420a3b70();
    }

    void ThrowUninitializedError(const Error& error);
};

class Value
{
public:
    bool IsObject() const
    {
        const Kind kind = GetKind();
        return kind >= kObject && kind <= kLastObject;
    }
    bool IsNamespace() const { return GetKind() == kNamespace; }
    Object* GetObject() const { return value.object; }
    const Instances::fl::Namespace& AsNamespace() const { return *value.nameSpace; }
    void Assign(const ASString& text);

private:
    enum Kind { kNamespace = 11, kObject = 12, kLastObject = 15 };
    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }

    unsigned long Flags;
    union Extra {
        const Traits* traits;
        unsigned __int64 bits;
    } Bonus;
    union VU {
        Object* object;
        Instances::fl::Namespace* nameSpace;
        double number;
        unsigned __int64 pair[2];
    } value;
};

namespace InstanceTraits {
namespace fl {
class Namespace
{
public:
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14215c160
void Namespace::toStringProto(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned int, const Value*)
{
    const Object* object;
    if (_this.IsObject() && (object = _this.GetObject()) != nullptr) {
        const Object* prototype = &vm.GetClassNamespace().GetPrototype();
        if (object == prototype)
            return result.Assign(vm.GetStringManager().GetEmptyString());
    } else if (_this.IsNamespace()) {
        return result.Assign(_this.AsNamespace().GetUri());
    }
    vm.ThrowUninitializedError(VM::Error(VM::eUndefinedVarError, vm));
}
}
}
}
}
}
}   // namespace f4m_14215c160

// @f4 0x14215c2a0
namespace f4m_14215c2a0 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215c2a0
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

struct Machine_14215c2a0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215c2a0* heap;
};

struct ClassTraits_14215c2a0;
struct InstanceTraits_14215c2a0;
struct Class_14215c2a0;

extern const char DAT_142ebcd08;
extern const char DAT_142ec2b90;
extern const char DAT_142ec2b10;
extern const char DAT_142ec2bf0;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215c2a0
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215c2a0(Machine_14215c2a0* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebcd08);
        vtable = &DAT_142ec2b90;
    }

    static void* operator new(size_t size, Heap_14215c2a0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c2a0*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215c2a0
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215c2a0(Machine_14215c2a0* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebcd08);
        vtable = &DAT_142ec2b10;
    }

    static void* operator new(size_t size, Heap_14215c2a0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c2a0*) {}
};

// The class object itself.
struct Class_14215c2a0
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215c2a0(ClassTraits_14215c2a0* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ec2bf0;
    }

    static void* operator new(size_t size, Heap_14215c2a0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c2a0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215c2a0
{
    ClassTraits_14215c2a0* pointer;

    explicit TraitsPointer_14215c2a0(ClassTraits_14215c2a0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215c2a0 FUN_14215c2a0(Machine_14215c2a0* machine)
{
    Heap_14215c2a0* heap = machine->heap;

    TraitsPointer_14215c2a0 classTraits(new (heap) ClassTraits_14215c2a0(machine));

    InstanceTraits_14215c2a0* instanceTraits = new (heap) InstanceTraits_14215c2a0(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215c2a0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215c2a0

// @f4 0x14215c390
namespace f4m_14215c390 {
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

struct VMSub {
    ASString Builtins[6];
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

    char pad00[0x10];
    VMSub* pSub;

    void ThrowUninitializedError(const Error& e);
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    union {
        void* VObj1;
        bool VBool;
    };
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }
    bool IsObject() const {
        KindType k = GetKind();
        return k == 12 || k == 13 || k == 14 || k == 15;
    }

    void Assign(const ASString& s);
};

}
}
}

extern "C" Scaleform::GFx::AS3::Class* FUN_1420a31d0(Scaleform::GFx::AS3::VM* vm);

void Boolean_toString(void* thunk, Scaleform::GFx::AS3::VM& vm, Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result) {
    if (_this.IsObject()) {
        void* obj = _this.VObj1;
        if (obj == &FUN_1420a31d0(&vm)->GetPrototype()) {
            result.Assign(vm.pSub->Builtins[5]);
            return;
        }
    }
    if (_this.GetKind() != Scaleform::GFx::AS3::Value::kBoolean) {
        vm.ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(vm.pSub->Builtins[_this.VBool ? 4 : 5]);
}
}   // namespace f4m_14215c390

// @f4 0x14215c460
namespace f4m_14215c460 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215c460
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

struct Machine_14215c460
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215c460* heap;
};

struct ClassTraits_14215c460;
struct InstanceTraits_14215c460;
struct Class_14215c460;

extern const char DAT_142ebe1b0;
extern const char DAT_142ec1060;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215c460
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215c460(Machine_14215c460* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebe1b0);
        vtable = &DAT_142ec1060;
    }

    static void* operator new(size_t size, Heap_14215c460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c460*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215c460
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215c460(Machine_14215c460* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebe1b0);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215c460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c460*) {}
};

// The class object itself.
struct Class_14215c460
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215c460(ClassTraits_14215c460* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215c460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c460*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215c460
{
    ClassTraits_14215c460* pointer;

    explicit TraitsPointer_14215c460(ClassTraits_14215c460* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215c460 FUN_14215c460(Machine_14215c460* machine)
{
    Heap_14215c460* heap = machine->heap;

    TraitsPointer_14215c460 classTraits(new (heap) ClassTraits_14215c460(machine));

    InstanceTraits_14215c460* instanceTraits = new (heap) InstanceTraits_14215c460(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215c460(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215c460

// @f4 0x14215c650
namespace f4m_14215c650 {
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
class Boolean;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebcfb0;
extern void* DAT_142ec0580[];
extern void* DAT_142ec0500[];
extern void* DAT_142ec05e0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Boolean.
class Boolean : public InstanceTraits::CTraits {
public:
    Boolean(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ec0500;
        traitsType = 1;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of Boolean.
class Boolean : public Class {
public:
    Boolean(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ec05e0;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Boolean.
class Boolean : public ClassTraits::Traits {
public:
    Boolean(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec0580;
        traitsType = 1;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Boolean.  src: PC_PDB_2019 0x14215c650
Pickable<Traits> Boolean::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Boolean(vm, DAT_142ebcfb0));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Boolean(vm, DAT_142ebcfb0));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Boolean(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215c650

// @f4 0x14215c750
namespace f4m_14215c750 {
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
class Namespace;
} // namespace fl
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl {
class Namespace : public InstanceTraits::Traits {
public:
    Namespace(VM& vm, const ClassInfo& ci);

public:
    uint8_t namespaceData[0x78];
};
} // namespace fl
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebdb18;
extern void* DAT_142ebf5c0[];
extern void* DAT_142ebf620[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Classes {
namespace fl {
// The class object of Namespace.
class Namespace : public Class {
public:
    Namespace(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ebf620;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Namespace.
class Namespace : public ClassTraits::Traits {
public:
    Namespace(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ebf5c0;
        traitsType = 6;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Namespace.  src: PC_PDB_2019 0x14215c750
Pickable<Traits> Namespace::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Namespace(vm, DAT_142ebdb18));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Namespace(vm, DAT_142ebdb18));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Namespace(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215c750

// @f4 0x14215c840
namespace f4m_14215c840 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215c840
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

struct Machine_14215c840
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215c840* heap;
};

struct ClassTraits_14215c840;
struct InstanceTraits_14215c840;
struct Class_14215c840;

extern const char DAT_142ebe300;
extern const char DAT_142ec10c0;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215c840
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215c840(Machine_14215c840* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebe300);
        vtable = &DAT_142ec10c0;
    }

    static void* operator new(size_t size, Heap_14215c840* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c840*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215c840
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215c840(Machine_14215c840* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebe300);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215c840* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c840*) {}
};

// The class object itself.
struct Class_14215c840
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215c840(ClassTraits_14215c840* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215c840* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215c840*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215c840
{
    ClassTraits_14215c840* pointer;

    explicit TraitsPointer_14215c840(ClassTraits_14215c840* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215c840 FUN_14215c840(Machine_14215c840* machine)
{
    Heap_14215c840* heap = machine->heap;

    TraitsPointer_14215c840 classTraits(new (heap) ClassTraits_14215c840(machine));

    InstanceTraits_14215c840* instanceTraits = new (heap) InstanceTraits_14215c840(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215c840(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215c840
