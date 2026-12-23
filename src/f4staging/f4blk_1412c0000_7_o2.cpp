// src/f4staging/f4blk_1412c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1412c70b0
namespace f4m_1412c70b0 {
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

struct OwnerData {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData* data;  // 00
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

struct RegistryEx : Registry {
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

void FUN_1412c70b0(Owner* owner, void* key, Container* container, RegistryEx* registry)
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
}   // namespace f4m_1412c70b0

// @f4 0x1412c73b0
namespace f4m_1412c73b0 {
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
void FUN_1412c73b0(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace f4m_1412c73b0

// @f4 0x1412c74a0
namespace f4m_1412c74a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412c74a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412c74a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412c74a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1412c74a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412c74a0(void* context, Entry1412c74a0** item)
{
    EntryManager1412c74a0* manager = DAT_1438ccfd0;
    Entry1412c74a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412c74a0

// @f4 0x1412c74f0
namespace f4m_1412c74f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412c74f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412c74f0

// @f4 0x1412c7570
namespace f4m_1412c7570 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412c7570(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412c7570

// @f4 0x1412c7590
namespace f4m_1412c7590 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1412c7590(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1412c7590

// @f4 0x1412c75f0
namespace f4m_1412c75f0 {
void FUN_1412c6e80(void* apThis);

void* FUN_1412c75f0(void* apThis)
{
	FUN_1412c6e80(apThis);
	return apThis;
}
}   // namespace f4m_1412c75f0

// @f4 0x1412c7610
namespace f4m_1412c7610 {
void FUN_1412c7180(void* apThis);

void* FUN_1412c7610(void* apThis)
{
	FUN_1412c7180(apThis);
	return apThis;
}
}   // namespace f4m_1412c7610

// @f4 0x1412c7650
namespace f4m_1412c7650 {
struct RefObj_1412c7650 {
    virtual void* Delete(uint32_t flags);
    long refCount;
};
struct Src_1412c7650 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool Get(uint32_t i, RefObj_1412c7650** out);
};
extern uint64_t* FUN_1426fcb40(uint64_t* out, RefObj_1412c7650** in, uint32_t flag);

uint64_t* FUN_1412c7650(uint64_t* result, Src_1412c7650* src) {
    RefObj_1412c7650* ref = 0;
    uint64_t out;
    uint64_t tmp;
    uint64_t* pk;
    if (src->Get(0, &ref)) {
        pk = FUN_1426fcb40(&out, &ref, 0);
    } else {
        tmp = 0;
        *(uint32_t*)&tmp = 1;
        pk = &tmp;
    }
    *result = *pk;
    RefObj_1412c7650* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        r->Delete(1);
    return result;
}
}   // namespace f4m_1412c7650

// @f4 0x1412c7750
namespace f4m_1412c7750 {
// Script type information: a raw type code, or a complex type pointer with bit 0 marking an array.
class TypeInfo {
public:
    TypeInfo(uint32_t kind) : raw(0) { rawType = kind; }

    union {
        uint64_t raw;
        uint32_t rawType;
    };
};

class IComplexType {
public:
    virtual ~IComplexType();

    long refCount;  // 08
};

struct ComplexTypePointer {
    IComplexType* object;
};

TypeInfo FUN_1426fcb40(const ComplexTypePointer& type, bool isArray);

class TypeSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool GetComplexType(uint32_t index, ComplexTypePointer& type);
};

// Builds the type information for the source's complex type, or the plain object type when it has none.
TypeInfo FUN_1412c7750(TypeSource* source)
{
    ComplexTypePointer type = {0};
    TypeInfo result = source->GetComplexType(0, type) ? FUN_1426fcb40(type, false) : TypeInfo(1);
    IComplexType* object = type.object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    return result;
}
}   // namespace f4m_1412c7750

// @f4 0x1412c77d0
namespace f4m_1412c77d0 {
void FUN_1412c7650(void* apThis);

void* FUN_1412c77d0(void* apThis)
{
	FUN_1412c7650(apThis);
	return apThis;
}
}   // namespace f4m_1412c77d0

// @f4 0x1412c77f0
namespace f4m_1412c77f0 {
struct Object_1412c77f0;
void FUN_1412c76d0(Object_1412c77f0* object);

// Runs the object's set-up function and returns the object.
Object_1412c77f0* FUN_1412c77f0(Object_1412c77f0* object)
{
    FUN_1412c76d0(object);
    return object;
}
}   // namespace f4m_1412c77f0

// @f4 0x1412c7820
namespace f4m_1412c7820 {
// src: STRING "CameraShot" (the script object type name it passes); reasoned name. It forwards the type id 0x63 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1412c7820(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x63, "CameraShot");
}
}   // namespace f4m_1412c7820

// @f4 0x1412c7840
namespace f4m_1412c7840 {
// src: STRING "HeadPart" (the script object type name it passes); reasoned name. It forwards the type id 0xF and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1412c7840(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xF, "HeadPart");
}
}   // namespace f4m_1412c7840

// @f4 0x1412c7860
namespace f4m_1412c7860 {
// src: STRING "IdleMarker" (the script object type name it passes); reasoned name. It forwards the type id 0x31 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1412c7860(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x31, "IdleMarker");
}
}   // namespace f4m_1412c7860

// @f4 0x1412c7880
namespace f4m_1412c7880 {
// The base error-message constructor and destructor.  src: traced callee
extern "C" void FUN_14270a120(void* pError);
extern "C" void FUN_14270a140(void* pError);
// The name half of the message block, constructed and destroyed in place.
// src: traced callee
extern "C" void* FUN_141b41ca0(void* pName);

// The concrete "const char*" error message vtable.  src: RTTI
extern "C" char DAT_142d8dce0[];
// "Cannot merge an InstanceNamingRules form with a None object".
// src: string in the executable
extern "C" char DAT_142d8dcf0[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* pError, int32_t iId, int32_t iFlags);  // +0x1e0
};

// A cached error message: the vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* m_pVtable;       // +0x00
    const char* m_pText;   // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;     // +0x00
    char name[8];          // +0x10
};

// Merges another rule set into this one.  src: string ("Cannot merge an
// InstanceNamingRules form with a None object")
extern "C" void FUN_1402d3310(void* pTarget, void* pSource);

// Merges the other rule set, or reports the None argument as an error.
// src: string ("Cannot merge an InstanceNamingRules form with a None object")
void FUN_1412c7880(void* self, uint32_t uiId, void* pTarget, void* pSource)
{
    if (pSource != NULL)
    {
        FUN_1402d3310(pTarget, pSource);
    }
    else
    {
        ErrorBlock block;
        FUN_14270a120(&block.error);
        block.error.m_pVtable = DAT_142d8dce0;
        block.error.m_pText = DAT_142d8dcf0;
        FUN_141b41ca0(block.name);

        (*(TargetVtbl**)self)->send(self, &block.error, uiId, 2);
        ((BSFixedString*)block.name)->~BSFixedString();
        FUN_14270a140(&block.error);
    }
}
}   // namespace f4m_1412c7880

// @f4 0x1412c7920
namespace f4m_1412c7920 {
// src: STRING "InstanceNamingRules" (the script object type name it passes); reasoned name. It forwards the type id 0x93 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1412c7920(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x93, "InstanceNamingRules");
}
}   // namespace f4m_1412c7920

// @f4 0x1412c7a00
namespace f4m_1412c7a00 {
void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

namespace BSScript {

// The interface base is novtable: its out-of-line constructor installs the vptr.
struct __declspec(novtable) ICachedErrorMessage {
    virtual void GetMessage() = 0;
    ICachedErrorMessage() { FUN_14270a120(this); }
};

namespace Internal {

// The reference-counted message storage subobject.
struct CachedErrorMessageStorage {
    void* holder;
    uint64_t reserved;
    CachedErrorMessageStorage() { FUN_141b41ca0(this); }
};

// src: RTTI (??_7?$CachedErrorMessageImpl@PEBD@Internal@BSScript@@6B@)
template <typename T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    virtual void GetMessage() {}
    CachedErrorMessageImpl(T text) : message(text) {}
    T message;
    CachedErrorMessageStorage storage;
};

} // namespace Internal
} // namespace BSScript

// The reporting interface; reportError is virtual slot 0x1e0 / 8 = 60.
class ScriptErrorReporter {
public:
    virtual void diagnostic00() = 0;
    virtual void diagnostic01() = 0;
    virtual void diagnostic02() = 0;
    virtual void diagnostic03() = 0;
    virtual void diagnostic04() = 0;
    virtual void diagnostic05() = 0;
    virtual void diagnostic06() = 0;
    virtual void diagnostic07() = 0;
    virtual void diagnostic08() = 0;
    virtual void diagnostic09() = 0;
    virtual void diagnostic10() = 0;
    virtual void diagnostic11() = 0;
    virtual void diagnostic12() = 0;
    virtual void diagnostic13() = 0;
    virtual void diagnostic14() = 0;
    virtual void diagnostic15() = 0;
    virtual void diagnostic16() = 0;
    virtual void diagnostic17() = 0;
    virtual void diagnostic18() = 0;
    virtual void diagnostic19() = 0;
    virtual void diagnostic20() = 0;
    virtual void diagnostic21() = 0;
    virtual void diagnostic22() = 0;
    virtual void diagnostic23() = 0;
    virtual void diagnostic24() = 0;
    virtual void diagnostic25() = 0;
    virtual void diagnostic26() = 0;
    virtual void diagnostic27() = 0;
    virtual void diagnostic28() = 0;
    virtual void diagnostic29() = 0;
    virtual void diagnostic30() = 0;
    virtual void diagnostic31() = 0;
    virtual void diagnostic32() = 0;
    virtual void diagnostic33() = 0;
    virtual void diagnostic34() = 0;
    virtual void diagnostic35() = 0;
    virtual void diagnostic36() = 0;
    virtual void diagnostic37() = 0;
    virtual void diagnostic38() = 0;
    virtual void diagnostic39() = 0;
    virtual void diagnostic40() = 0;
    virtual void diagnostic41() = 0;
    virtual void diagnostic42() = 0;
    virtual void diagnostic43() = 0;
    virtual void diagnostic44() = 0;
    virtual void diagnostic45() = 0;
    virtual void diagnostic46() = 0;
    virtual void diagnostic47() = 0;
    virtual void diagnostic48() = 0;
    virtual void diagnostic49() = 0;
    virtual void diagnostic50() = 0;
    virtual void diagnostic51() = 0;
    virtual void diagnostic52() = 0;
    virtual void diagnostic53() = 0;
    virtual void diagnostic54() = 0;
    virtual void diagnostic55() = 0;
    virtual void diagnostic56() = 0;
    virtual void diagnostic57() = 0;
    virtual void diagnostic58() = 0;
    virtual void diagnostic59() = 0;
    virtual void reportError(BSScript::ICachedErrorMessage* error, int code, int subcode) = 0;

    void FUN_1412c7a00(const char* text, int code, int subcode);
};

void ScriptErrorReporter::FUN_1412c7a00(const char* text, int code, int subcode) {
    BSScript::Internal::CachedErrorMessageImpl<const char*> error(text);
    reportError(&error, code, subcode);
    FUN_141b41e60(&error.storage);
    FUN_14270a140(&error);
}
}   // namespace f4m_1412c7a00

// @f4 0x1412c7a90
namespace f4m_1412c7a90 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412c7a90(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8dce0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412c7a90

// @f4 0x1412c7bd0
namespace f4m_1412c7bd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412c7bd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412c7bd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412c7bd0

// @f4 0x1412c7c10
namespace f4m_1412c7c10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412c7c10 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412c7c10* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1412c7c10* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412c7c10* CachedErrorMessageImpl1412c7c10::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412c7c10

// @f4 0x1412c7c80
namespace f4m_1412c7c80 {
struct Resource;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14270dc70(Resource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

Resource* FUN_1412c7c80(Resource* resource, uint32_t destructionFlags)
{
    FUN_14270dc70(resource);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
    return resource;
}
}   // namespace f4m_1412c7c80

// @f4 0x1412c7ce0
namespace f4m_1412c7ce0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1412c7ce0: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* FUN_1412c7e30(ItemSource* source, void* context);

bool FUN_1412c7ce0(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1412c7e30(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1412c7ce0

// @f4 0x1412c7dc0
namespace f4m_1412c7dc0 {
struct Object_1412c7dc0
{
    union
    {
        uint64_t unk00;        
        uint32_t unk04;        
    };                         
    uint64_t unk08;            
    uint32_t unk10;            
};

extern Object_1412c7dc0 DAT_145a69250;
extern uint8_t DAT_142bd23c0;

void FUN_142936bcc(void* arg);
void FUN_1426f0fb0(Object_1412c7dc0* entry, Object_1412c7dc0* state);

Object_1412c7dc0* FUN_1412c7dc0(Object_1412c7dc0* entry)
{
    uint32_t flags = DAT_145a69250.unk10;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk04 = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69250.unk10 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }
    entry->unk00 = 0;
    (&entry->unk04)[0] = 0;
    entry->unk08 = 0;
    FUN_1426f0fb0(entry, &DAT_145a69250);
    return entry;
}
}   // namespace f4m_1412c7dc0

// @f4 0x1412c7e30
namespace f4m_1412c7e30 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1412c7e30* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c7e30* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* UnpackScriptForm_1412c7e30(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x93u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x93u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c7e30

// @f4 0x1412c7ef0
namespace f4m_1412c7ef0 {
struct ScriptObjectRef_1412c7ef0 {
    void* obj;
};

struct HandlePolicy_1412c7ef0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1412c7ef0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c7ef0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c7ef0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* UnpackScriptForm_1412c7ef0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7ef0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x93u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x93u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c7ef0

// @f4 0x1412c7fb0
namespace f4m_1412c7fb0 {
void FUN_141b41d40(char**, char*);
void FUN_142936bcc(char*);
void FUN_141b41e70(char*, char*);
void FUN_141b41ed0(char*, char*);
extern char DAT_142b57d10[];
extern char DAT_142c4bb83[];
extern char* DAT_1458d4170;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412c7fb0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1458d4178;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_1458d4178 = value2;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    char* value6 = DAT_1458d4170;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        FUN_141b41e70((arg0 + 0x10), value8);
    }
    FUN_141b41ed0(arg1, (arg0 + 0x10));
}
}   // namespace f4m_1412c7fb0
