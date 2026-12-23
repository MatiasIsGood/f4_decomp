// src/f4staging/f4blk_1413c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413c6270
namespace f4m_1413c6270 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_1413c68f0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x41: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_1413c6270(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x41, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x41, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_1413c68f0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1413c6270

// @f4 0x1413c66f0
namespace f4m_1413c66f0 {
// src: modding community (TESForm_1413c66f0, formType at 0x1A)
struct TESForm_1413c66f0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_1413c66f0* const& form);

struct FormTypeFilter_1413c66f0
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_1413c66f0(const FormTypeFilter_1413c66f0* filter, TESForm_1413c66f0* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1413c66f0

// @f4 0x1413c6730
namespace f4m_1413c6730 {
void FUN_1400115b0(void* apArg1);

int FUN_1413c6730(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1413c6730

// @f4 0x1413c6750
namespace f4m_1413c6750 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_1413c6750(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1413c6750

// @f4 0x1413c6820
namespace f4m_1413c6820 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData_1413c6820 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_1413c6820* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx_1413c6820 : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void FUN_1426e3bc0(void* manager, Owner* owner, void* item);

void FUN_1413c6820(Owner* owner, void* key, Container* container, RegistryEx_1413c6820* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            FUN_1426e3bc0(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_1413c6820

// @f4 0x1413c68f0
namespace f4m_1413c68f0 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void FUN_1426e3bc0(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void FUN_1413c68f0(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            FUN_1426e3bc0(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_1413c68f0

// @f4 0x1413c69c0
namespace f4m_1413c69c0 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _1413c69c0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1413c69c0_Holder {
    void* f00;
    _1413c69c0_Ref* ref;
};

struct _1413c69c0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1413c69c0_Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1413c69c0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1413c69c0_Self {
    _1413c69c0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1413c69c0_Ctx* ctx, _1413c69c0_Target* tgt);
};

void __fastcall _1413c69c0_Self::ApplyValue(void* key, _1413c69c0_Ctx* ctx, _1413c69c0_Target* tgt) {
    _1413c69c0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x62, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1413c69c0

// @f4 0x1413c6ab0
namespace f4m_1413c6ab0 {
struct Form_1413c6ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1413c6ab0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1413c6ab0** form);

struct Functor_1413c6ab0
{
    const uint8_t* formType;
    Collector_1413c6ab0** collector;

    uint32_t operator()(Form_1413c6ab0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1413c6ab0(Functor_1413c6ab0* self, Form_1413c6ab0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1413c6ab0

// @f4 0x1413c6b00
namespace f4m_1413c6b00 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_1413c6b00(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1413c6b00

// @f4 0x1413c6bb0
namespace f4m_1413c6bb0 {
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int FUN_1413c6bb0(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::FUN_1413c6bb0(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}
}   // namespace f4m_1413c6bb0

// @f4 0x1413c6c00
namespace f4m_1413c6c00 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1413c6c00(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1413c6c00

// @f4 0x1413c6c50
namespace f4m_1413c6c50 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1413c0ef0(void* context, void* item);

void FUN_1413c6c50(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1413c0ef0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1413c6c50

// @f4 0x1413c6cc0
namespace f4m_1413c6cc0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1413c6cc0ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1413c6cc0Functor {
    const void* const* vtable;
    Unknown1413c6cc0ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// A BSScrapArray<TESForm*>.
class Unknown1413c6cc0ScrapArray : public Unknown1413c6cc0ScrapAllocator, public BSTArrayBase {
public:

    void Add(TESForm* const& item)
    {
        Unknown1413c6cc0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda's captures: the array each matching form is added to.
struct Unknown1413c6cc0Lambda {
    Unknown1413c6cc0ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown1413c6cc0Iterator {
public:
    explicit Unknown1413c6cc0Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown1413c6cc0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1413c6cc0Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1413c6cc0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1413c6cc0Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1413c6cc0Iterator(first);
    }
    Unknown1413c6cc0Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1413c6cc0Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1413c6cc0 (BGSListForm::ForEachInList<lambda>)
    void FUN_1413c6cc0(const Unknown1413c6cc0Lambda& arFunc);

    Unknown1413c6cc0Array arrayOfForms;
};

void BGSListForm::FUN_1413c6cc0(const Unknown1413c6cc0Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->Unk2e()) {
            arFunc.rForms.Add(apForm);
        }
    }
}
}   // namespace f4m_1413c6cc0

// @f4 0x1413c6d90
namespace f4m_1413c6d90 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1413c6d90ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1413c6d90Functor {
    const void* const* vtable;
    Unknown1413c6d90ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// A BSScrapArray<TESForm*>.
class Unknown1413c6d90ScrapArray : public Unknown1413c6d90ScrapAllocator, public BSTArrayBase {
public:

    void Add(TESForm* const& item)
    {
        Unknown1413c6d90Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda's captures: the array each matching form is added to.
struct Unknown1413c6d90Lambda {
    Unknown1413c6d90ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown1413c6d90Iterator {
public:
    explicit Unknown1413c6d90Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown1413c6d90Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1413c6d90Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1413c6d90Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1413c6d90Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1413c6d90Iterator(first);
    }
    Unknown1413c6d90Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1413c6d90Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1413c6d90 (BGSListForm::ForEachInList<lambda>)
    void FUN_1413c6d90(const Unknown1413c6d90Lambda& arFunc);

    Unknown1413c6d90Array arrayOfForms;
};

void BGSListForm::FUN_1413c6d90(const Unknown1413c6d90Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->Unk2e()) {
            arFunc.rForms.Add(apForm);
        }
    }
}


}   // namespace f4m_1413c6d90
