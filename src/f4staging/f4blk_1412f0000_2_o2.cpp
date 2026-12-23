// src/f4staging/f4blk_1412f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412f2050
namespace f4m_1412f2050 {
struct SaveStream;
struct SaveTable { void* storage; };
struct Form;
struct SaveContext;
struct SavePolicy;

struct SaveCallback
{
    virtual void Start();
    virtual void Finish();
    virtual bool Visit(void* context, Form* form);
};

struct BoundSaveCallback
{
    SaveCallback* callback;
    void* context;
};

struct SaveRecord
{
    void* owner;
    SaveTable table;
};

struct EntryWriter
{
    SaveStream* stream;
    SaveContext* context;

    EntryWriter(SaveStream* output, SaveContext* save)
        : stream(output), context(save) {}
};

struct EntryTag {};

struct SaveVisitor
{
    uint8_t* success;
    BoundSaveCallback* callback;
    SaveContext* context;
    SavePolicy* policy;
    SaveStream* stream;
};

bool FUN_1412fb770(SaveTable* table, const EntryTag& tag, const EntryWriter& writer,
                   SaveContext* context, SavePolicy* policy, SaveStream* stream);
bool FUN_14135bf30(SaveStream* stream);

inline bool WriteTable(SaveTable* table, SaveContext* context, SavePolicy* policy, SaveStream* stream)
{
    EntryTag tag;
    return FUN_1412fb770(table, tag, EntryWriter(stream, context), context, policy, stream);
}

uint32_t FUN_1412f2050(SaveVisitor* visitor, Form* const& form, SaveRecord* const& record)
{
    *visitor->success = *visitor->success && visitor->callback->callback->Visit(visitor->callback->context, form) ? 1 : 0;
    if (record)
    {
        *visitor->success = *visitor->success && WriteTable(&record->table, visitor->context, visitor->policy, visitor->stream) ? 1 : 0;
    }
    else
    {
        *visitor->success = *visitor->success && FUN_14135bf30(visitor->stream) ? 1 : 0;
    }
    return *visitor->success ? 1 : 0;
}
}   // namespace f4m_1412f2050

// @f4 0x1412f2160
namespace f4m_1412f2160 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object6
{
    void* m0; // +0x0
};

unsigned char FUN_1412efef0(void*, void*, void*, void*);
unsigned char FUN_14135bfb0(void*);

unsigned int FUN_1412f2160(Object* apArg1, Object3* apArg2, Object6* apArg3)
{
    int value;
    void* value2;
    int value3;
    int value4;
    if (apArg1->m0->m0 != 0)
    {
        if ((apArg1->m8->m0->vf2(apArg1->m8->m8, apArg2->m0)) != 0)
        {
            value = 0 + 1;
            goto L_47;
        }
    }
    value = 0;
    L_47: ;
    value2 = apArg1->m0;
    apArg1->m0->m0 = value;
    if (apArg3->m0 != 0)
    {
        value3 = 0 + 1;
        if (apArg1->m0->m0 == 0 || (FUN_1412efef0(apArg3->m0, apArg1->m10, apArg1->m18, apArg1->m20)) == 0)
        {
            value3 = 0;
        }
        apArg1->m0->m0 = value3;
    }
    else
    {
        value4 = 0 + 1;
        if (apArg1->m0->m0 == 0 || FUN_14135bfb0(apArg1->m20) == 0)
        {
            value4 = 0;
        }
        apArg1->m0->m0 = value4;
    }
    return (apArg1->m0->m0 != 0);
}
}   // namespace f4m_1412f2160

// @f4 0x1412f2230
namespace f4m_1412f2230 {
struct TableKey
{
    uint64_t value;
};

struct TableEntry;

void FUN_141b10830(uint32_t* hash, uint64_t value, uint32_t seed);

inline uint32_t HashKey(uint64_t value)
{
    uint32_t hash;
    FUN_141b10830(&hash, value, 0);
    return hash;
}

struct ScatterTable;
bool FUN_1412f4e70(ScatterTable* table, TableEntry* entries, uint32_t hash, const TableKey* key, uint8_t* scratch);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;

    bool Remove(const TableKey* key)
    {
        uint8_t scratch;
        return FUN_1412f4e70(this, entries, HashKey(key->value), key, &scratch);
    }

    uint32_t GetCount() const { return capacity - freeCount; }
    bool IsEmpty() const { return GetCount() == 0; }
};

struct TableOwner
{
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

// Removes the key from the owner's table (if there is one) and reports whether the table is now empty.
uint32_t FUN_1412f2230(TableKey** key, void* unused, TableOwner** owner, bool* isEmpty)
{
    *isEmpty = true;
    if (*owner) {
        (*owner)->table.Remove(*key);
        *isEmpty = (*owner)->table.IsEmpty();
    }
    return 1;
}
}   // namespace f4m_1412f2230

// @f4 0x1412f22c0
namespace f4m_1412f22c0 {
struct TableKey
{
    uint64_t value;
};

struct TableEntry;

void FUN_141b10830(uint32_t* hash, uint64_t value, uint32_t seed);

inline uint32_t HashKey(uint64_t value)
{
    uint32_t hash;
    FUN_141b10830(&hash, value, 0);
    return hash;
}

struct ScatterTable;
bool FUN_1412f4f70(ScatterTable* table, TableEntry* entries, uint32_t hash, const TableKey* key, uint8_t* scratch);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;

    bool Remove(const TableKey* key)
    {
        uint8_t scratch;
        return FUN_1412f4f70(this, entries, HashKey(key->value), key, &scratch);
    }

    uint32_t GetCount() const { return capacity - freeCount; }
    bool IsEmpty() const { return GetCount() == 0; }
};

struct TableOwner
{
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

// Removes the key from the owner's table (if there is one) and reports whether the table is now empty.
uint32_t FUN_1412f22c0(TableKey** key, void* unused, TableOwner** owner, bool* isEmpty)
{
    *isEmpty = true;
    if (*owner) {
        (*owner)->table.Remove(*key);
        *isEmpty = (*owner)->table.IsEmpty();
    }
    return 1;
}
}   // namespace f4m_1412f22c0

// @f4 0x1412f2350
namespace f4m_1412f2350 {
struct RegistryKey
{
    uintptr_t id;
};

struct RegistryEntry
{
    uintptr_t id;
    RegistryEntry* next;
};

struct RegistryTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;
};

struct Registry
{
    void* owner;
    void* lock;
    RegistryTable table;
};

void FUN_141b10830(uint32_t* hash, uintptr_t key, uint32_t seed);
bool FUN_1412f4d80(RegistryTable* table, RegistryEntry* entries, uint32_t hash,
                  const RegistryKey* key, bool* removed);

uint32_t FUN_1412f2350(const RegistryKey* const* keyReference, void*, Registry* const* registryReference,
                       bool* empty)
{
    *empty = true;
    Registry* registry = *registryReference;
    if (registry)
    {
        const RegistryKey* key = *keyReference;
        uint32_t hash;
        FUN_141b10830(&hash, key->id, 0);
        bool removed;
        FUN_1412f4d80(&registry->table, registry->table.entries, hash, key, &removed);
        const RegistryTable& table = (*registryReference)->table;
        const uint32_t usedCount = table.capacity - table.freeCount;
        *empty = usedCount == 0;
    }
    return 1;
}
}   // namespace f4m_1412f2350

// @f4 0x1412f23e0
namespace f4m_1412f23e0 {
// A set of handles with a count of what is left to find.
struct HandleSet
{
	uint32_t m_unk00;
	uint32_t m_capacity;
	uint32_t m_freeCount;

	void FUN_1412f5f50(void** a_handle);
	uint32_t size() const { return m_capacity - m_freeCount; }
	bool empty() const { return size() == 0; }
};

// The object whose set is worked through.
struct HandleOwner
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	HandleSet m_set;
};

// The search: the handle looked for.
struct HandleSearch
{
	void* m_handle;

	uint32_t FUN_1412f23e0(void* a_handle, HandleOwner** a_owner, bool* a_done);
};

// Marks the search done when the handle is the one looked for; otherwise removes the handle looked for from the
// owner's set and is done when the set's two counts meet. Always goes on (1).
uint32_t HandleSearch::FUN_1412f23e0(void* a_handle, HandleOwner** a_owner, bool* a_done)
{
	*a_done = a_handle == m_handle;
	if (!*a_done && *a_owner)
	{
		void* handle = m_handle;
		(*a_owner)->m_set.FUN_1412f5f50(&handle);
		*a_done = (*a_owner)->m_set.empty();
	}
	return 1;
}
}   // namespace f4m_1412f23e0

// @f4 0x1412f2460
namespace f4m_1412f2460 {
// A set of handles with a count of what is left to find.
struct HandleSet
{
	uint32_t m_unk00;
	uint32_t m_capacity;
	uint32_t m_freeCount;

	void FUN_1412f5f50(void** a_handle);
	uint32_t size() const { return m_capacity - m_freeCount; }
	bool empty() const { return size() == 0; }
};

// This search's set: the shared HandleSet with the removal routine it uses here.
struct HandleSet_1412f2460 : HandleSet
{
	void FUN_1412f5ba0(void** a_handle);
};

// The object whose set is worked through.
struct HandleOwner_1412f2460
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	HandleSet_1412f2460 m_set;
};

// The search: the handle looked for.
struct HandleSearch_1412f2460
{
	void* m_handle;

	uint32_t FUN_1412f2460(void* a_handle, HandleOwner_1412f2460** a_owner, bool* a_done);
};

// Marks the search done when the handle is the one looked for; otherwise removes the handle looked for from the
// owner's set and is done when the set's two counts meet. Always goes on (1).
uint32_t HandleSearch_1412f2460::FUN_1412f2460(void* a_handle, HandleOwner_1412f2460** a_owner, bool* a_done)
{
	*a_done = a_handle == m_handle;
	if (!*a_done && *a_owner)
	{
		void* handle = m_handle;
		(*a_owner)->m_set.FUN_1412f5ba0(&handle);
		*a_done = (*a_owner)->m_set.empty();
	}
	return 1;
}
}   // namespace f4m_1412f2460

// @f4 0x1412f24f0
namespace f4m_1412f24f0 {
extern "C" void FUN_1412f7b70(void* self, void* key);

extern "C" int FUN_1412f24f0(void* self, void* unused, void** handle)
{
    void* ptr = *handle;
    if (ptr != nullptr) {
        uint64_t key[2];
        key[0] = *reinterpret_cast<uint64_t*>(self);
        key[1] = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        FUN_1412f7b70(reinterpret_cast<uint8_t*>(ptr) + 0x10, key);
    }
    return 1;
}
}   // namespace f4m_1412f24f0

// @f4 0x1412f2550
namespace f4m_1412f2550 {
extern "C" void FUN_1412f7ce0(void* self, void* key);

extern "C" int FUN_1412f2550(void* self, void* unused, void** handle)
{
    void* ptr = *handle;
    if (ptr != nullptr) {
        uint64_t key[2];
        key[0] = *reinterpret_cast<uint64_t*>(self);
        key[1] = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        FUN_1412f7ce0(reinterpret_cast<uint8_t*>(ptr) + 0x10, key);
    }
    return 1;
}
}   // namespace f4m_1412f2550

// @f4 0x1412f2590
namespace f4m_1412f2590 {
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
void FUN_1412f2590(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace f4m_1412f2590

// @f4 0x1412f2660
namespace f4m_1412f2660 {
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

struct OwnerData_1412f2660 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_1412f2660* data;  // 00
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

struct RegistryEx_1412f2660 : Registry {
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

void FUN_1412f2660(Owner* owner, void* key, Container* container, RegistryEx_1412f2660* registry)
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
}   // namespace f4m_1412f2660

// @f4 0x1412f2730
namespace f4m_1412f2730 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void FUN_1426e3bc0(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void FUN_1412f2730(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x33, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1412f2730

// @f4 0x1412f2800
namespace f4m_1412f2800 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void FUN_1426e3bc0(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void FUN_1412f2800(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x15, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1412f2800

// @f4 0x1412f2f30
namespace f4m_1412f2f30 {
void FUN_1412f6800(void* apThis);

void* FUN_1412f2f30(void* apThis)
{
	FUN_1412f6800(apThis);
	return apThis;
}
}   // namespace f4m_1412f2f30
