// src/f4staging/f4blk_142080000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142086300
namespace f4m_142086300 {
// src: PC_PDB_2019 0x142086300
namespace Scaleform {
namespace GFx {
namespace AS3 {

class ValueExtra {
public:
    int refs;
};

class ObjectA {
public:
    char pad[0x18];
    int refs;
};

class ObjectB {
public:
    char pad[0x20];
    unsigned long refs;
};

class ValueVU {
public:
    ObjectB* first;
    ObjectB* second;
};

class Value {
public:
    unsigned long Flags;
    ValueExtra* Bonus;
    ValueVU value;
};

} // namespace AS3
} // namespace GFx

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
};

template <>
void ConstructorMov<GFx::AS3::Value>::Construct(void* p, const GFx::AS3::Value& source) {
    if (!p)
        return;
    GFx::AS3::Value* dst = static_cast<GFx::AS3::Value*>(p);
    dst->Flags = source.Flags;
    dst->Bonus = source.Bonus;
    dst->value = source.value;

    const unsigned long flags = source.Flags;
    const int type = static_cast<int>(flags & 0x1f);
    if (type <= 9)
        return;
    if (((unsigned char)(flags >> 9)) & 1) {
        ++source.Bonus->refs;
        return;
    }
    switch (type) {
    case 10:
        ++reinterpret_cast<GFx::AS3::ObjectA*>(source.value.first)->refs;
        return;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 16:
    case 17:
        break;
    default:
        return;
    }
    GFx::AS3::ObjectB* obj = (type <= 15) ? source.value.first : source.value.second;
    if (!obj)
        return;
    obj->refs = (obj->refs + 1) & 0x8fbfffffUL;
}

} // namespace Scaleform
}   // namespace f4m_142086300

// @f4 0x142086380
namespace f4m_142086380 {
namespace Scaleform {
template<class T> class ConstructorPOD { public: static void Construct(void* p, const T& source); };
// src: PC_PDB_2019 0x142086380
template<> void ConstructorPOD<unsigned char>::Construct(void* p, const unsigned char& source) { *static_cast<unsigned char*>(p) = source; }
}
}   // namespace f4m_142086380

// @f4 0x142086390
namespace f4m_142086390 {
// Copies the leading pointer-sized value from src into dst.
void FUN_142086390(void** dst, void** src) {
    *dst = *src;
}
}   // namespace f4m_142086390

// @f4 0x1420863a0
namespace f4m_1420863a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Tracer {
    struct Recalculate {
        uint64_t unknown000;
        uint64_t unknown008;
    };
};

}
}
}

void FUN_1420863a0(void *object, const Scaleform::GFx::AS3::Tracer::Recalculate &source)
{
    Scaleform::GFx::AS3::Tracer::Recalculate *destination = (Scaleform::GFx::AS3::Tracer::Recalculate *)object;
    destination->unknown000 = source.unknown000;
    destination->unknown008 = source.unknown008;
}
}   // namespace f4m_1420863a0

// @f4 0x1420863b0
namespace f4m_1420863b0 {
void FUN_1420863b0(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_1420863b0

// @f4 0x1420863d0
namespace f4m_1420863d0 {
// Copies the leading pointer-sized value from src into dst.
void FUN_1420863d0(void** dst, void** src) {
    *dst = *src;
}
}   // namespace f4m_1420863d0

// @f4 0x1420863e0
namespace f4m_1420863e0 {
struct Class;
struct Value;
struct VM;
struct Traits;
struct ASStringNode;

struct ObjectWithVf68
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13(bool);
};

struct Value
{
    uint32_t flags;
    uint8_t pad4[12];
    ObjectWithVf68* obj;
};

struct ClassInfo
{
    uint8_t pad0[0x80];
    VM* vm;
    uint8_t pad88[0x40];
    Traits* traits;
};

struct Class
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual uint8_t* vf20(void* result, Value& _this);
    virtual void vf21(Value& _this, unsigned int argc, Value const* argv);

    uint8_t pad8[0x20];
    ClassInfo* info;
};

struct Traits
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11(Value& _this, Traits* traits);
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Error
{
    void* m0;
    ASStringNode* message;
};

extern unsigned char DAT_142ee6470[];
extern "C" void* FUN_14205fb80(void*, int, void*);
void FUN_1420d8400(void*, void*, void*);
void FUN_1421aca00(void*);

void FUN_1420863e0(Class* apThis, Value& _this, unsigned int argc, Value const* argv, bool extCall)
{
    Traits* traits = apThis->info->traits;
    VM* vm = apThis->info->vm;
    traits->vf11(_this, traits);

    uint32_t type = _this.flags & 0x1f;
    if ((type - 0xc <= 3 || type == 0xa) && _this.obj == 0)
    {
        Error err;
        void* pErr = FUN_14205fb80(&err, 0x3e8, vm);
        FUN_1420d8400(vm, pErr, DAT_142ee6470);
        ASStringNode* node = err.message;
        if (--node->refCount == 0)
        {
            FUN_1421aca00(node);
        }
    }

    uint8_t resBuf[8];
    uint8_t* res = apThis->vf20(resBuf, _this);
    if (*res != 0)
    {
        _this.obj->vf13(extCall);
        apThis->vf21(_this, argc, argv);
    }
}
}   // namespace f4m_1420863e0

// @f4 0x1420864c0
namespace f4m_1420864c0 {
struct RefTarget_1420813c0;

struct Owner_1420864c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

struct Inner_1420864c0
{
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
    void* unk80;
};

struct RefCounted_1420864c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;   
};

extern const char DAT_142ebdf70;

void* FUN_14205fb80(void* out, int id, void* owner);
void FUN_1420d8400(void* target, void* arg, const char* name);
void FUN_1421aca00(RefTarget_1420813c0*);

void FUN_1420864c0(Owner_1420864c0* owner)
{
    Inner_1420864c0* inner = (Inner_1420864c0*)owner->unk28;
    void* target = inner->unk80;

    uint64_t out[2];
    void* result = FUN_14205fb80(&out, 0x45b, target);
    FUN_1420d8400(target, result, &DAT_142ebdf70);

    RefCounted_1420864c0* ref = (RefCounted_1420864c0*)out[1];
    if (--ref->refCount == 0)
        FUN_1421aca00((RefTarget_1420813c0*)ref);
}
}   // namespace f4m_1420864c0

// @f4 0x142086510
namespace f4m_142086510 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAppDomain;
struct TypeInfo;
struct Value;
struct Class;

struct ASStringNode
{
    uint8_t pad00[0x18];
    int32_t refCount;
};

struct StringDataPtr
{
    const char* text;
    size_t length;
};

struct ClassVTable
{
    uint8_t pad00[0x60];
    void (*Construct)(Class* cls, Value& result, unsigned int argc, Value const* argv, bool extCall);
};

struct Class
{
    ClassVTable* vtable;
    uint8_t pad08[0x18];
    uint32_t refCount;

    void Construct(Value& result, unsigned int argc, Value const* argv, bool extCall)
    {
        ClassVTable* table = vtable;
        table->Construct(this, result, argc, argv, extCall);
    }
};

struct Value
{
    int32_t flags;
    uint8_t pad04[4];
    void* counter;
    Class* cls;
    ASStringNode* node;

    Value()
    {
        flags = 0;
        counter = nullptr;
    }
};

struct GlobalObject
{
    void** vtable;
};
extern GlobalObject* DAT_146577eb0;

extern "C" void FUN_1420c6890(Value& value);

struct VMError
{
    uint8_t pad00[8];
    ASStringNode* node;

    VMError()
    {
    }
};

struct VM
{
    uint8_t pad00[0xa8];
    bool HandleException;
    uint8_t padA9[0x47];
    uint64_t stackCount;

    bool Construct(char const* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, Value const* argv, bool extCall);
};

}}}

using namespace Scaleform::GFx::AS3;

extern const unsigned char DAT_142ebdb48[];

extern "C" Class* FUN_1420a2ef0(VM& vm, StringDataPtr const& key, VMAppDomain& appDomain);
extern "C" VMError* FUN_14205fb80(VMError& error, int id, VM& vm);
extern "C" void FUN_1420d8400(VM& vm, VMError const* error, const void* typeInfo);
extern "C" void FUN_1421aca00(ASStringNode* node);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x142086510
bool VM::Construct(char const* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, Value const* argv, bool extCall)
{
    Value& out = result;
    void* counter = nullptr;
    uint64_t savedStackCount = stackCount;
    int state = 0;
    StringDataPtr key;
    VMError error;
    Value value;
    bool ok;

    key.text = gname;
    key.length = gname ? strlen(gname) : 0;

    Class* cls = FUN_1420a2ef0(*this, key, appDomain);
    if (cls)
    {
        value.node = error.node;
        unsigned int count = cls->refCount;
        value.cls = cls;
        ++count;
        state = 13;
        count &= 0x8fbfffff;
        value.flags = state;
        (&cls->refCount)[0] = count;
        cls->Construct(out, argc, argv, extCall);
        if (!HandleException)
        {
            ok = stackCount > savedStackCount;
            goto done;
        }
    }
    else if (!HandleException)
    {
        VMError* err = FUN_14205fb80(error, 0x429, *this);
        FUN_1420d8400(*this, err, (const void*)&DAT_142ebdb48);
        ASStringNode* node = error.node;
        if (!--node->refCount)
            FUN_1421aca00(node);
    }
    ok = false;

done:
    if ((state & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)state >> 9) & 1) != 0)
        {
            if (--*(int32_t*)counter == 0)
            {
                GlobalObject* obj = DAT_146577eb0;
                ((void (*)(GlobalObject*, int))obj->vtable[12])(obj, 0);
            }
        }
        else
            FUN_1420c6890(value);
    }
    return ok;
}

}}}
}   // namespace f4m_142086510

// @f4 0x1420868a0
namespace f4m_1420868a0 {
namespace Scaleform
{

template <class T>
class ConstructorMov
{
public:
    static void ConstructArray(void* p, unsigned __int64 count, const T* psource);
};

namespace GFx
{
namespace AS3
{

struct WeakProxy
{
    uint32_t RefCount;
};

struct ASStringNode
{
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct GASRefCountBase
{
    uint8_t pad00[0x20];
    uint32_t RefCount;

    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFFU;
    }
};

class Value
{
public:
    enum Kind
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString = 10,
        kObject = 11,
        kNamespace = 12,
        kFunction = 13,
        kClass = 14,
        kInstance = 15,
        kThunkClosure = 16,
        kVtableClosure = 17
    };

    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    struct V1U
    {
        union
        {
            ASStringNode* VStr;
            GASRefCountBase* VObj;
            uint64_t raw;
        };
    };

    struct V2U
    {
        union
        {
            GASRefCountBase* VObj;
            uint64_t raw;
        };
    };

    struct VU
    {
        V1U _1;
        V2U _2;
    };

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRefInternal();
    }

    Kind GetKind() const
    {
        return static_cast<Kind>(Flags & 0x1F);
    }

    bool IsWeakRef() const
    {
        return (Flags & 0x200) != 0;
    }

    void AddRefInternal() const
    {
        if (GetKind() > kClassTraits)
        {
            if (IsWeakRef())
            {
                ++Bonus.pWeakProxy->RefCount;
            }
            else
            {
                switch (GetKind())
                {
                case kString:
                    ++value._1.VStr->RefCount;
                    break;
                case kObject:
                case kNamespace:
                case kFunction:
                case kClass:
                case kInstance:
                    if (value._1.VObj)
                    {
                        value._1.VObj->AddRef();
                    }
                    break;
                case kThunkClosure:
                case kVtableClosure:
                    if (value._2.VObj)
                    {
                        value._2.VObj->AddRef();
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

} // namespace AS3
} // namespace GFx

// src: PC_PDB_2019 0x1420868a0
template <>
void ConstructorMov<GFx::AS3::Value>::ConstructArray(void* p, unsigned __int64 count, const GFx::AS3::Value* psource)
{
    GFx::AS3::Value* dst = static_cast<GFx::AS3::Value*>(p);
    for (unsigned __int64 i = 0; i < count; ++i, ++dst, ++psource)
    {
        new (dst) GFx::AS3::Value(*psource);
    }
}

} // namespace Scaleform
}   // namespace f4m_1420868a0

// @f4 0x142086960
namespace f4m_142086960 {
// Empty stub: returns immediately without touching any state.
void FUN_142086960() {
}
}   // namespace f4m_142086960

// @f4 0x142086970
namespace f4m_142086970 {
// Empty stub: returns immediately without touching any state.
void FUN_142086970() {
}
}   // namespace f4m_142086970

// @f4 0x142086980
namespace f4m_142086980 {
// src: REASONED (no name in the shared symbol map; copies a run of 20-byte records)
void FUN_142086980(void* dst, unsigned __int64 count, const void* src)
{
    memcpy(dst, src, count * 20);
}
}   // namespace f4m_142086980

// @f4 0x1420869a0
namespace f4m_1420869a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420869a0() {
}
}   // namespace f4m_1420869a0

// @f4 0x1420869b0
namespace f4m_1420869b0 {
void* FUN_142936d44(void* dest, const void* src, uint64_t size);

void* FUN_1420869b0(void* dest, uint64_t count, const void* src)
{
    return FUN_142936d44(dest, src, count * 8);
}
}   // namespace f4m_1420869b0

// @f4 0x142086c80
namespace f4m_142086c80 {
extern int DAT_14657d40c;
extern uint8_t DAT_142eaff20;

struct RefInterface_142086c80 {
    virtual void unk00();
    virtual void unk08();
};

struct RefObject_142086c80 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    RefInterface_142086c80 unk10;         
};

struct Object_142086c80 {
    void* unk00;                          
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
    RefObject_142086c80* unk90;           
    int unk98;                            
};

void* FUN_14207ffe0(void* allocator, uint32_t size);
void FUN_142061b30(Object_142086c80* destination, Object_142086c80* source);

Object_142086c80* FUN_142086c80(Object_142086c80* source, void* allocator)
{
    ++DAT_14657d40c;
    Object_142086c80* result = (Object_142086c80*)FUN_14207ffe0(allocator, 0xa0);
    if (result != 0) {
        FUN_142061b30(result, source);
        result->unk00 = &DAT_142eaff20;
        RefObject_142086c80* ref = source->unk90;
        if (ref != 0)
            ref->unk10.unk08();
        result->unk90 = source->unk90;
        result->unk98 = source->unk98;
        return result;
    }
    return 0;
}
}   // namespace f4m_142086c80

// @f4 0x142086d60
namespace f4m_142086d60 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class AbsoluteIndex {
    ptrdiff_t Index;
public:
    explicit AbsoluteIndex(ptrdiff_t i) : Index(i) {}
    bool operator<(size_t other) const { return Index < 0 ? true : static_cast<size_t>(Index) < other; }
    unsigned Get() const { return static_cast<unsigned>(Index); }
};

class Value {
    unsigned Flags;
    void* Extra;
    uint64_t Data;
public:
    Value() : Flags(0), Extra(0) {}
};
class SlotInfo {
    unsigned Attributes : 8;
    unsigned Storage : 2;
    signed BindingType : 5;
    signed Offset : 17;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
public:
    void Construct(Object& obj) const {
        if (Storage) return;
        char* address = reinterpret_cast<char*>(&obj) + Offset;
        switch (BindingType) {
        case 2: new (address) Value(); break;
        case 3: if (address) *reinterpret_cast<void**>(address) = 0; break;
        case 9: *reinterpret_cast<void**>(address) = 0; break;
        }
    }
};

class Slots {
    struct Pair { void* Key; ptrdiff_t Prev; SlotInfo Value; };
    size_t FirstOwnSlotNum;
    const Slots* Parent;
    struct SlotArray {
        Pair* Data;
        size_t Size, Capacity;
        const Pair& operator[](size_t i) const { return Data[i]; }
    } VArray;
    void* Set;
public:
    size_t GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.Size; }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
        if (ind < FirstOwnSlotNum) return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};
class GASRefCountBase {
    void* unk00;
    size_t unk08, unk10, unk18, unk20;
};
class Traits : public GASRefCountBase, public Slots {
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
    void ConstructTail(Object& obj) const;
};

// src: PC_PDB_2019 0x142086d60
void Traits::ConstructTail(Object& obj) const {
    const size_t size = GetSlotInfoNum();
    for (size_t i = 0; i < size; ++i)
        GetSlotInfo(AbsoluteIndex(i)).Construct(obj);
}
}}}
}   // namespace f4m_142086d60

// @f4 0x142086ea0
namespace f4m_142086ea0 {
// src: PC_PDB_2019 0x142086ea0

namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID = 2>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> {};

namespace GFx {

typedef struct {
    char pad[0x1c];
    unsigned int HashFlags;
} ASStringNode;

class ASString {
public:
    ASStringNode* pNode;

    bool operator==(const ASString& other) const {
        return pNode == other.pNode;
    }
};

namespace AS3 {

class GASRefCountBase {
public:
    virtual ~GASRefCountBase() {}
    char pad[0x20];
};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
};

namespace Abc {
enum MultinameKind {
    MN_QName = 0,
    MN_Multiname = 2
};
}

namespace Instances {
namespace fl {

class Namespace : public GASRefCountBase {
public:
    unsigned __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    unsigned __int64 pad_28 : 59;
    void* VMRef; // offset 48 (0x30)
    ASString Uri; // offset 56 (0x38)
    void* pFactory; // offset 64 (0x40)
    char Prefix[32]; // offset 72 (0x48)

    bool operator==(const Namespace& other) const {
        return Uri == other.Uri && Kind == other.Kind;
    }
};

} // namespace fl
} // namespace Instances

class NamespaceSet : public GASRefCountBase {
public:
    ArrayLH<SPtr<Instances::fl::Namespace> > Namespaces;

    const ArrayLH<SPtr<Instances::fl::Namespace> >& GetNamespaces() const {
        return Namespaces;
    }
};

class Multiname {
public:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    char Name[32];

    inline bool IsMultiname() const {
        return (Kind & 3) == 2;
    }

    const Instances::fl::Namespace& GetNamespace() const {
        return *reinterpret_cast<const Instances::fl::Namespace*>(Obj.GetPtr());
    }

    const NamespaceSet& GetNamespaceSet() const {
        return *reinterpret_cast<const NamespaceSet*>(Obj.GetPtr());
    }

    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
};

bool Multiname::ContainsNamespace(const Instances::fl::Namespace& ns) const {
    if (!IsMultiname())
        return GetNamespace() == ns;

    const ArrayLH<SPtr<Instances::fl::Namespace> >& namespaces = GetNamespaceSet().GetNamespaces();
    for (UPInt i = 0; i < namespaces.GetSize(); ++i) {
        if (*namespaces[i] == ns)
            return true;
    }
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142086ea0

// @f4 0x142086f10
namespace f4m_142086f10 {
// src: PC_PDB_2019 0x142086f10 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            uint8_t unknown000[0x20];
            unsigned int Size;
        };

        namespace NumberUtil
        {
            // src: PDB 1.10.155 (IsNaN, IsPOSITIVE_ZERO, IsNEGATIVE_ZERO)
            inline bool IsNaN(double v)
            {
                // all exponent bits set and a mantissa that is not zero
                union
                {
                    unsigned __int64 I;
                    double D;
                    uint8_t unknown000[0x8];
                } u;
                u.D = v;
                return (u.I & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.I & 0xfffffffffffffULL);
            }

            bool IsPOSITIVE_ZERO(double v);
            bool IsNEGATIVE_ZERO(double v);
        }

        namespace AS3
        {
            class Object;

            // src: PDB 1.10.155 (members, KindType, kind tests, number tests, Convert2Boolean)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }

                static bool IsString(KindType kind) { return kind == kString; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsNull() const
                {
                    KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                // forced inline, as the library declares them
                __forceinline bool IsNaN() const { return NumberUtil::IsNaN(value.VNumber); }
                __forceinline bool IsPOSITIVE_ZERO() const { return NumberUtil::IsPOSITIVE_ZERO(value.VNumber); }
                __forceinline bool IsNEGATIVE_ZERO() const { return NumberUtil::IsNEGATIVE_ZERO(value.VNumber); }

                bool Convert2Boolean() const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            bool Value::Convert2Boolean() const
            {
                bool result = false;

                switch (GetKind())
                {
                case kUndefined:
                    result = false;
                    break;
                case kBoolean:
                    result = value.VS._1.VBool;
                    break;
                case kInt:
                    result = value.VS._1.VInt != 0;
                    break;
                case kUInt:
                    result = value.VS._1.VUInt != 0;
                    break;
                case kNumber:
                    // NaN and both zeros are false
                    if (IsNaN() || IsPOSITIVE_ZERO() || IsNEGATIVE_ZERO())
                    {
                        result = false;
                    }
                    else
                    {
                        result = true;
                    }
                    break;
                case kString:
                    // an empty string and null are false
                    if (value.VS._1.VStr)
                    {
                        result = value.VS._1.VStr->Size != 0;
                    }
                    else
                    {
                        result = false;
                    }
                    break;
                case kNamespace:
                    result = false;
                    break;
                case kFunction:
                case kObject:
                case kClass:
                case kThunkFunction:
                    if (IsNull())
                    {
                        result = false;
                    }
                    else
                    {
                        result = true;
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    // a closure is never null
                    result = true;
                    break;
                case kThunk:
                case kVTableInd:
                    result = true;
                    break;
                default:
                    break;
                }

                return result;
            }
        }
    }
}
}   // namespace f4m_142086f10
