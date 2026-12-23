// src/f4staging/f4blk_141410000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141418750
namespace f4m_141418750 {
// src: modding community (TESForm_141418750, formType at 0x1A)
struct TESForm_141418750
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_141418750* const& form);

struct FormTypeFilter_141418750
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_141418750(const FormTypeFilter_141418750* filter, TESForm_141418750* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141418750

// @f4 0x141418790
namespace f4m_141418790 {
struct EntryArray;
struct ArrayEntry;

uint32_t FUN_1400115b0(EntryArray* array, const ArrayEntry& entry);

struct EntryDestination
{
    EntryArray* array;
};

struct AppendEntryVisitor
{
    EntryDestination* destination;

    int32_t FUN_141418790(const ArrayEntry& entry);
};

int32_t AppendEntryVisitor::FUN_141418790(const ArrayEntry& entry)
{
    FUN_1400115b0(destination->array, entry);
    return 1;
}
}   // namespace f4m_141418790

// @f4 0x1414188a0
namespace f4m_1414188a0 {
char* FUN_14008afa0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1414188a0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    char* result3 = FUN_14008afa0(value2);
    if (result3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((result3 + 0x1A));
        if (value4 == 0x2D) {
            char* value5 = *reinterpret_cast<char**>(value1);
            *reinterpret_cast<char**>(value5) = result3;
        }
    }
}
}   // namespace f4m_1414188a0

// @f4 0x1414188e0
namespace f4m_1414188e0 {
// FUN_1414188e0 stores the pointer returned by FUN_14008b090 into a slot
// reached through two levels of indirection from the first argument.
// The target's real name is not known; the placeholder is retained.

struct ResultSlot {
    void* value;            // +0x00
};

struct SlotHolder {
    ResultSlot* slot;       // +0x00
};

struct SlotRoot {
    SlotHolder* holder;     // +0x00
};

struct LookupSource {
    void* field0;           // +0x00
    void* field8;           // +0x08
    void* field10;          // +0x10
    void* query;            // +0x18
};

extern "C" void* FUN_14008b090(void* query);

void FUN_1414188e0(SlotRoot* root, void* context, LookupSource* source)
{
    SlotHolder* holder = root->holder;
    void* result = FUN_14008b090(source->query);
    holder->slot->value = result;
}
}   // namespace f4m_1414188e0

// @f4 0x141418930
namespace f4m_141418930 {
struct ExtraDataList;
struct TESBoundObject;

// src: CommonLibF4 (BGSInventoryItem.h) + reasoned
struct InventoryStack
{
    void* vtable;                 // 00
    uint32_t refCount;            // 08
    uint32_t pad0C;               // 0C
    InventoryStack* spNextStack;  // 10
    ExtraDataList* spExtra;       // 18
};

// src: CommonLibF4 (BGSInventoryItem.h)
struct BGSInventoryItem
{
    TESBoundObject* object;     // 00
    InventoryStack* stackData;  // 08
};

// Captured state of the inventory scan
struct InventoryScanState
{
    uint16_t formID;            // 00
    char pad02[6];              // 02
    TESBoundObject*** pppBase;  // 08
};

extern void FUN_140097c20(ExtraDataList* extra, uint16_t* uniqueID, uint32_t* value);
extern TESBoundObject* FUN_14008f820(ExtraDataList* extra);

// src: reasoned - walks the item's stack chain for a matching unique ID and
// stores the level-creature original base in the captured result slot.
uint32_t FUN_141418930(InventoryScanState* scan, const BGSInventoryItem* item)
{
    uint16_t formID = scan->formID;
    TESBoundObject*** pppBase = scan->pppBase;
    InventoryStack* stack = item->stackData;
    uint32_t result = 1;

    do
    {
        if (stack == nullptr)
            break;
        ExtraDataList* extra = stack->spExtra;
        uint16_t uniqueID = 0;
        uint32_t value = 0;
        FUN_140097c20(extra, &uniqueID, &value);
        result = 1;
        if (uniqueID == formID)
        {
            result = 0;
            **pppBase = FUN_14008f820(stack->spExtra);
            if (**pppBase == nullptr)
                **pppBase = item->object;
        }
        stack = stack->spNextStack;
    } while (result == 1);

    return result;
}
}   // namespace f4m_141418930

// @f4 0x1414189e0
namespace f4m_1414189e0 {
char* FUN_14008afa0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1414189e0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    char* result3 = FUN_14008afa0(value2);
    if (result3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((result3 + 0x1A));
        if (value4 == 0xE) {
            char* value5 = *reinterpret_cast<char**>(value1);
            *reinterpret_cast<char**>(value5) = result3;
        }
    }
}
}   // namespace f4m_1414189e0

// @f4 0x141418ae0
namespace f4m_141418ae0 {
uint8_t FUN_14008b0d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141418ae0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    uint8_t result3 = FUN_14008b0d0(value2);
    char* value4 = *reinterpret_cast<char**>(value1);
    *reinterpret_cast<uint8_t*>(value4) = result3;
}
}   // namespace f4m_141418ae0

// @f4 0x141418b30
namespace f4m_141418b30 {
// FUN_141418b30: walks a linked list of extra-data holders and stops at the
// first entry whose unique ID matches the captured one.

class ExtraDataList
{
public:
    void GetUniqueID(uint16_t& a_id, uint32_t& a_value) const;
};

struct ExtraDataNode
{
    uint8_t m_unk00[0x10];
    ExtraDataNode* m_pkNext;
    ExtraDataList* m_pkExtraData;
};

struct ExtraDataOwner
{
    uint8_t m_unk00[0x08];
    ExtraDataNode* m_pkHead;
};

struct ExtraDataFilter
{
    uint16_t m_id;
    uint16_t m_unk02;
    uint32_t m_unk04;
    void* m_pkOwner;
};

void FUN_141408480(void* a_owner, ExtraDataOwner* a_list, ExtraDataNode* a_node);

int FUN_141418b30(const ExtraDataFilter* a_filter, ExtraDataOwner* a_list)
{
    uint16_t targetID = a_filter->m_id;
    void* owner = a_filter->m_pkOwner;
    ExtraDataNode* node = a_list->m_pkHead;
    int result = 1;

    do
    {
        if (!node)
            break;

        ExtraDataList* extraData = node->m_pkExtraData;
        uint16_t id = 0;
        uint32_t value = 0;
        extraData->GetUniqueID(id, value);

        result = 1;
        if (id == targetID)
        {
            result = 0;
            FUN_141408480(owner, a_list, node);
        }

        node = node->m_pkNext;
    } while (result == 1);

    return result;
}
}   // namespace f4m_141418b30

// @f4 0x141418bd0
namespace f4m_141418bd0 {
uint8_t FUN_1400989a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141418bd0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    uint8_t result3 = FUN_1400989a0(value2);
    char* value4 = *reinterpret_cast<char**>(value1);
    *reinterpret_cast<uint8_t*>(value4) = result3;
}
}   // namespace f4m_141418bd0

// @f4 0x141418c00
namespace f4m_141418c00 {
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
void FUN_141418c00(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace f4m_141418c00

// @f4 0x141418cd0
namespace f4m_141418cd0 {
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

struct OwnerData_141418cd0 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_141418cd0* data;  // 00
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

struct RegistryEx_141418cd0 : Registry {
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

void FUN_141418cd0(Owner* owner, void* key, Container* container, RegistryEx_141418cd0* registry)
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
}   // namespace f4m_141418cd0

// @f4 0x141418da0
namespace f4m_141418da0 {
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
void FUN_141418da0(Holder* holder, void* context, Sink* sink, Source* source)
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
}   // namespace f4m_141418da0

// @f4 0x141418e70
namespace f4m_141418e70 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141418e70_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141418e70_Holder {
    void* f00;
    _141418e70_Ref* ref;
};

struct _141418e70_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141418e70_Target {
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
        typedef void* (__fastcall *Fn)(_141418e70_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141418e70_Self {
    _141418e70_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141418e70_Ctx* ctx, _141418e70_Target* tgt);
};

void __fastcall _141418e70_Self::ApplyValue(void* key, _141418e70_Ctx* ctx, _141418e70_Target* tgt) {
    _141418e70_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x2d, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141418e70

// @f4 0x141418f40
namespace f4m_141418f40 {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void FUN_1426e3bc0(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative_141418f40(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            FUN_1426e3bc0(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace f4m_141418f40
