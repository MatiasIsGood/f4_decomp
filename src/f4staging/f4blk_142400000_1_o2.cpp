// src/f4staging/f4blk_142400000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142401040
namespace f4m_142401040 {
extern "C" int32_t DAT_1465934b8;
extern "C" void (*DAT_1465934b0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142401040(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465934b0(DAT_1465934b8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142401040

// @f4 0x142401060
namespace f4m_142401060 {
struct RefCountedPtr;

void FUN_1420be0d0(RefCountedPtr* self, void* src);

// Stand-in for the pointer-like object whose assignment this forwards.
struct RefCountedPtr {
    void set(void* src);
};

RefCountedPtr* FUN_142401060(RefCountedPtr* self, void* src) {
    FUN_1420be0d0(self, src);
    return self;
}
}   // namespace f4m_142401060

// @f4 0x1424010b0
namespace f4m_1424010b0 {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void FUN_1420c6790() throw();

    void AddRef() throw() { refCount = (refCount + 1) & 0x8FBFFFFF; }

    void Release() throw()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            FUN_1420c6790();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    CollectedPointer(const CollectedPointer& other) throw() : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }

    ~CollectedPointer() throw()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

struct ScriptInstance {
    void FUN_142081560(CollectedObject* object) throw();
    void FUN_1424010b0(const CollectedPointer& reference);
};

// Passes the referenced object on, holding an extra reference to it for the duration of the call.
void ScriptInstance::FUN_1424010b0(const CollectedPointer& reference)
{
    CollectedPointer held(reference);
    FUN_142081560(held.object);
}
}   // namespace f4m_1424010b0

// @f4 0x142401170
namespace f4m_142401170 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_142401170(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_142401170

// @f4 0x1424011e0
namespace f4m_1424011e0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* FUN_1420ae1d0();
void FUN_14207dae0(const Entry* entry);
void FUN_14207db50(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* FUN_1424011e0(Entry* object) {
    const Entry* source = FUN_1420ae1d0();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            FUN_14207db50(source);
        } else {
            FUN_14207dae0(source);
        }
    }
    return object;
}
}   // namespace f4m_1424011e0

// @f4 0x142401260
namespace f4m_142401260 {
// FUN_142401260: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142401260 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142401260 a_pred);

void FUN_142401260(void* a_first, void* a_last, Less_142401260 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142401260

// @f4 0x142401270
namespace f4m_142401270 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_142401270
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void FUN_142081560(void* target, HandleEntry_142401270* entry) throw();
void FUN_1420c6790(HandleEntry_142401270* entry);

struct TaggedHandle_142401270
{
    HandleEntry_142401270* entry;

    TaggedHandle_142401270(const TaggedHandle_142401270& other) : entry(other.entry) {}

    ~TaggedHandle_142401270()
    {
        HandleEntry_142401270* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_142401270*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    FUN_1420c6790(current);
                }
            }
        }
    }
};

struct HandleSink_142401270
{
    HandleSink_142401270* FUN_142401270(void* target, TaggedHandle_142401270 handle);
};

HandleSink_142401270* HandleSink_142401270::FUN_142401270(void* target, TaggedHandle_142401270 handle)
{
    FUN_142081560(target, handle.entry);
    return this;
}
}   // namespace f4m_142401270

// @f4 0x142401350
namespace f4m_142401350 {
struct ASStringNode_142401350;

void FUN_1421aca00(ASStringNode_142401350* node);

// src: Scaleform GFx SDK (public) string node and AS3 value layout
struct ASStringNode_142401350
{
    const char* data;
    char* manager;
    ASStringNode_142401350* nextAlloc;
    uint32_t refCount;

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct ASString_142401350
{
    ASStringNode_142401350* node;

    ASString_142401350(const ASString_142401350& other) : node(other.node) { node->AddRef(); }

    void SetEmpty()
    {
        ASStringNode_142401350* empty = reinterpret_cast<ASStringNode_142401350*>(node->manager + 0x68);
        empty->AddRef();
        node->Release();
        node = empty;
    }
};

struct CheckResult_142401350
{
    bool result;
    CheckResult_142401350(bool r) : result(r) {}
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* object;

    CheckResult_142401350 FUN_142087920(ASString_142401350& result) const;
};

struct StringConverter_142401350
{
    void* unk00;
    void* unk08;
    void* unk10;
    ASString_142401350 str;

    StringConverter_142401350(void* a, void* b, int convert, const Value& value, const ASString_142401350& init);
};

// src: reasoned name; keeps a string that is optionally converted from a value
StringConverter_142401350::StringConverter_142401350(void* a, void* b, int convert, const Value& value, const ASString_142401350& init)
    : unk00(a), unk08(b), unk10(0), str(init)
{
    if (convert)
    {
        uint32_t kind = value.flags & 0x1f;
        if (((kind >= 12 && kind <= 15) || kind == 10) && value.object == 0)
            str.SetEmpty();
        else
            value.FUN_142087920(str);
    }
}
}   // namespace f4m_142401350

// @f4 0x142401400
namespace f4m_142401400 {
// src: PC_PDB_2019 0x142401400

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    unsigned char pad00[8];
    ASStringNode* pLower;
    unsigned char pad10[8];
    long RefCount;
    void ReleaseNode();
    __forceinline void AddRef() { ++RefCount; }
    __forceinline void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString;

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) : Result(r) {}
    __forceinline operator bool() const { return Result; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char pad04[4];
    unsigned __int64 Bonus;
    struct VU { unsigned __int64 v[2]; } value;
    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    __forceinline unsigned int GetKind() const { return Flags & 0x1f; }
};

} // namespace AS3

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASString const& other) : pNode(other.pNode) { pNode->AddRef(); }
    __forceinline ASString& operator=(AS3::Value const& v) {
        unsigned int kind = v.GetKind();
        if (((kind - 0xc <= 3) || kind == 0xa) && v.value.v[0] == 0) {
            ASStringNode* pNew = (ASStringNode*)((char*)pNode->pLower + 0x68);
            pNew->AddRef();
            pNode->Release();
            pNode = pNew;
        } else {
            v.Convert2String(*this);
        }
        return *this;
    }
};

namespace AS3 {

class VM {
public:
    unsigned char pad00[0xa8];
    bool HandleException;
};

template <class T> class SPtr {
public:
    T* p;
    __forceinline SPtr() : p(0) {}
};

namespace Instances {
namespace fl_external { class ExtensionContext; }
}

template <class T> struct Clean { typedef T type; };
template <class T> struct Clean<T const&> { typedef T type; };

template <class A0> struct DefArgs1 {
    typename Clean<A0>::type _0;
};
template <class A0, class A1> struct DefArgs2 : DefArgs1<A0> {
    typename Clean<A1>::type _1;
};

template <class R> class UnboxArgV0 {
public:
    VM& Vm;
    Value& r;
    R result;
    __forceinline UnboxArgV0(VM& vm, Value& res) : Vm(vm), r(res) {}
};

template <class R, class A0> class UnboxArgV1 : public UnboxArgV0<R> {
public:
    Scaleform::GFx::ASString a0;
    __forceinline UnboxArgV1(VM& vm, Value& res, unsigned int argc, Value const* argv, DefArgs1<A0> const& da)
        : UnboxArgV0<R>(vm, res), a0(da._0) {
        if (argc)
            a0 = argv[0];
    }
};

template <class R, class A0, class A1> class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    Scaleform::GFx::ASString a1;
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs2<A0, A1> const& da);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <>
Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,
    Scaleform::GFx::ASString const&,
    Scaleform::GFx::ASString const&>::UnboxArgV2(
        Scaleform::GFx::AS3::VM& vm,
        Scaleform::GFx::AS3::Value& result,
        unsigned int argc,
        Scaleform::GFx::AS3::Value const* argv,
        Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&> const& da)
    : UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,
                 Scaleform::GFx::ASString const&>(vm, result, argc, argv, da),
      a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        a1 = argv[1];
}
}   // namespace f4m_142401400

// @f4 0x142401530
namespace f4m_142401530 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142216d90(ConstructedObject* object);

extern const char DAT_142f10200;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_142401530(ConstructedObject* object)
{
    FUN_142216d90(object);
    object->vtable = &DAT_142f10200;
    return object;
}
}   // namespace f4m_142401530

// @f4 0x142401560
namespace f4m_142401560 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f10260[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142401560();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142401560()
{
    FUN_14205f840(this);
    vftable = DAT_142f10260;
    return this;
}
}   // namespace f4m_142401560

// @f4 0x142401590
namespace f4m_142401590 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f10180[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142401590();
};
// Base class constructor.
void FUN_142216df0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142401590()
{
    FUN_142216df0(this);
    vftable = DAT_142f10180;
    return this;
}
}   // namespace f4m_142401590

// @f4 0x1424015c0
namespace f4m_1424015c0 {
// A reference-counted engine object; the count sits at +0x18.  src: reasoned name
struct Referenced {
    char pad00[0x18];
    int32_t refCount;  // +0x18
};

// Holds a pointer to the shared default object.  src: reasoned name
struct DefaultSlot {
    Referenced* value;  // +0x00
};

// The source record reached through the owner.  src: reasoned name
struct DefaultSource {
    char pad00[0x10];
    DefaultSlot* slot;  // +0x10
};

// The owner record reached from the derived object.  src: reasoned name
struct Owner {
    char pad00[0x80];
    DefaultSource* source;  // +0x80
};

// The constructed object: two references to the default object.  src: reasoned name
struct Derived {
    void* vfptr;             // +0x00
    char pad08[0x20];        // +0x08
    Owner* owner;            // +0x28
    char pad30[0x28];        // +0x30
    Referenced* first;       // +0x58
    Referenced* second;      // +0x60
};

extern "C" void FUN_142216e20(Derived* self);
extern "C" char DAT_142f100e0[];

// src: reasoned name
Derived* FUN_1424015c0(Derived* self)
{
    FUN_142216e20(self);
    self->vfptr = DAT_142f100e0;

    Referenced* first = self->owner->source->slot->value;
    self->first = first;
    first->refCount++;

    Referenced* second = self->owner->source->slot->value;
    self->second = second;
    second->refCount++;

    return self;
}
}   // namespace f4m_1424015c0

// @f4 0x142401620
namespace f4m_142401620 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ff10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142401620();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142401620()
{
    FUN_142166e80(this);
    vftable = DAT_142f0ff10;
    return this;
}
}   // namespace f4m_142401620

// @f4 0x142401650
namespace f4m_142401650 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ff70[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142401650();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142401650()
{
    FUN_14205f840(this);
    vftable = DAT_142f0ff70;
    return this;
}
}   // namespace f4m_142401650

// @f4 0x1424016b0
namespace f4m_1424016b0 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1424016b0(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1424016b0

// @f4 0x142401750
namespace f4m_142401750 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void FUN_1421aca00(SharedCounter* counter);
void FUN_142081560(uint64_t arg1, RefCounted* refObject);
void FUN_1420c6790(RefCounted* refObject);

void FUN_142401750(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        FUN_1421aca00(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        FUN_142081560(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    FUN_1420c6790(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                FUN_1420c6790(refObject);
            }
        }
    }
}
}   // namespace f4m_142401750

// @f4 0x142401800
namespace f4m_142401800 {
struct FUN_142401800_Shared
{
    uint8_t  unk00[0x18];
    int32_t  refCount; // 0x18
};

void FUN_1421aca00(FUN_142401800_Shared* shared);
struct FUN_142401800_Object;
void FUN_142401750(FUN_142401800_Object* object);

// Reasoned: releases the shared data (0x20), then the rest.
struct FUN_142401800_Object
{
    void FUN_142401800();

    uint8_t               unk00[0x20];
    FUN_142401800_Shared* shared; // 0x20
};

void FUN_142401800_Object::FUN_142401800()
{
    FUN_142401800_Shared* s = shared;
    if (--s->refCount == 0)
        FUN_1421aca00(s);
    FUN_142401750(this);
}
}   // namespace f4m_142401800

// @f4 0x142401830
namespace f4m_142401830 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142401830(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142401830

// @f4 0x1424018b0
namespace f4m_1424018b0 {
extern "C" void* DAT_142f100e0;
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_142219160(void* self);

struct Cls_1424018b0 {
    void* vtable;
    uint8_t unk08[0x50];
    void* ptr58;
    void* ptr60;
};

extern "C" void FUN_1424018b0(Cls_1424018b0* self)
{
    self->vtable = &DAT_142f100e0;
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        FUN_1421aca00(p60);
    }
    void* p58 = self->ptr58;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p58) + 0x18) == 0) {
        FUN_1421aca00(p58);
    }
    FUN_142219160(self);
}
}   // namespace f4m_1424018b0

// @f4 0x1424018f0
namespace f4m_1424018f0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1424018f0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1424018f0

// @f4 0x142401980
namespace f4m_142401980 {
extern unsigned __int64 DAT_146577eb0;

// Reference-counted traits object; RefCount sits at offset 0x20. // src: PDB 1.10.155
struct TraitsRefObject
{
    char pad0[0x20];
    uint32_t RefCount;
};

// Heap object with a vtable; the Free slot sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* ptr);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

// ClassTraits object; the managed object pointer sits at offset 0xc8. // src: PDB 1.10.155
struct ExtensionContextTraits
{
    char pad0[0xc8];
    TraitsRefObject* pObject;
};

// ReleaseInternal of the GC reference-counted base. // src: PDB 1.10.155
extern "C" void FUN_1420c6790(TraitsRefObject* pObject);
// Traits base destructor. // src: PDB 1.10.155
extern "C" void FUN_14206e3c0(ExtensionContextTraits* pTraits);

// ClassTraits::fl_external::ExtensionContext scalar deleting destructor. // src: PDB 1.10.155
ExtensionContextTraits* FUN_142401980(ExtensionContextTraits* this_ptr, int flags)
{
    TraitsRefObject* pObject = this_ptr->pObject;
    if (pObject != nullptr)
    {
        if (((uintptr_t)pObject & 1) != 0)
        {
            this_ptr->pObject = (TraitsRefObject*)((char*)pObject - 1);
        }
        else
        {
            uint32_t refCount = pObject->RefCount;
            if ((refCount & 0x3fffffu) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790(pObject);
            }
        }
    }
    FUN_14206e3c0(this_ptr);
    if ((flags & 1) != 0)
    {
        GlobalHeap* heap = (GlobalHeap*)DAT_146577eb0;
        heap->vtable->Free(heap, this_ptr);
    }
    return this_ptr;
}
}   // namespace f4m_142401980

// @f4 0x1424019f0
namespace f4m_1424019f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1424019f0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424019f0

// @f4 0x142401a30
namespace f4m_142401a30 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142401a30(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142401a30

// @f4 0x142401a70
namespace f4m_142401a70 {
extern char DAT_142f100e0;
extern void* DAT_146577eb0;

void FUN_1421aca00(void* object);
void FUN_142219160(void* object);

struct Owner_142401a70;

struct RefCountedBlock_142401a70 {
    char pad00[0x18];
    int refCount;
};

struct Subsystem_142401a70 {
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

struct Owner_142401a70 {
    void* vtable;
    char pad08[0x50];
    RefCountedBlock_142401a70* block58;
    RefCountedBlock_142401a70* block60;
};

Owner_142401a70* FUN_142401a70(Owner_142401a70* self, int freeFlags)
{
    self->vtable = (void*)&DAT_142f100e0;

    RefCountedBlock_142401a70* block60 = self->block60;
    if (--block60->refCount == 0) {
        FUN_1421aca00(block60);
    }

    RefCountedBlock_142401a70* block58 = self->block58;
    if (--block58->refCount == 0) {
        FUN_1421aca00(block58);
    }

    FUN_142219160(self);

    if (freeFlags & 1) {
        Subsystem_142401a70* subsystem = (Subsystem_142401a70*)DAT_146577eb0;
        subsystem->unk60(self);
    }

    return self;
}
}   // namespace f4m_142401a70

// @f4 0x142401ae0
namespace f4m_142401ae0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_142401ae0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142401ae0

// @f4 0x142401b50
namespace f4m_142401b50 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_142401b50(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142401b50

// @f4 0x142401c00
namespace f4m_142401c00 {
extern "C" const void* const DAT_142f100e0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(const ASStringNodeHolder& other)
    {
        pNode = other.pNode;
        ASStringNode* node = pNode;
        ++node->RefCount;
        return *this;
    }
};

struct ASString : ASStringNodeHolder
{
    using ASStringNodeHolder::operator=;
};

struct StringManager
{
    ASStringNodeHolder Builtins[1];
};

namespace AS3
{
struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_external { class ExtensionContext; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class EventDispatcher : public Event {};
}
namespace fl_external
{
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_external::ExtensionContext> MakeInstance(ExtensionContext& t);
};
}
}

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
protected:
    __declspec(nothrow) EventDispatcher(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char eventState[0x20];
    AS3::Traits* pTraits;
    char eventTail[0x28];
};
}

namespace fl_external
{
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    __forceinline __declspec(nothrow) explicit ExtensionContext(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142f100e0;
        field58 = pTraits->pVM->StringManagerRef.Builtins[0];
        field60 = pTraits->pVM->StringManagerRef.Builtins[0];
    }

private:
    ASString field58;
    ASString field60;
};
}
}

namespace InstanceTraits
{
namespace fl_external
{
// src: PC_PDB_2019 0x142401c00
Pickable<Instances::fl_external::ExtensionContext> ExtensionContext::MakeInstance(ExtensionContext& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_external::ExtensionContext>(
        storage ? new (storage) Instances::fl_external::ExtensionContext(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142401c00

// @f4 0x142401d60
namespace f4m_142401d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142401d60()
{
}
}   // namespace f4m_142401d60

// @f4 0x142401d70
namespace f4m_142401d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142401d70()
{
}
}   // namespace f4m_142401d70

// @f4 0x142401d80
namespace f4m_142401d80 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142401d80;
struct Object2_142401d80;
struct Object3_142401d80;

struct Object_142401d80
{
    uint8_t pad0[0x28];
    Object2_142401d80* m28; // +0x28
};

struct Object2_142401d80
{
    uint8_t pad0[0x80];
    Object3_142401d80* m80; // +0x80
};

struct Object3_142401d80
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void FUN_14207cec0(void*, void*, void*);

void FUN_142401d80(Object_142401d80* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_14207cec0(apArg1->m28->m80->m2d0, apArg3, apArg4);
}
}   // namespace f4m_142401d80

// @f4 0x142401da0
namespace f4m_142401da0 {
namespace Scaleform { namespace GFx {

class ExternalInterface;

class MovieImpl
{
public:
    ExternalInterface* GetExternalInterface() const { return externalInterface; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230;
    ExternalInterface* externalInterface;   // +0x238
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_external {

class ExternalInterface
{
public:
    void availableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "available" (property getter of the ActionScript class ExternalInterface)
void ExternalInterface::availableGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetExternalInterface() != NULL;
}

} }   // namespace Classes::fl_external

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142401da0

// @f4 0x142401dd0
namespace f4m_142401dd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142401dd0()
{
}
}   // namespace f4m_142401dd0

// @f4 0x142401ff0
namespace f4m_142401ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142401ff0()
{
}
}   // namespace f4m_142401ff0
