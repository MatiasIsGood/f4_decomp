// src/f4staging/f4blk_140ff0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140ff6020
namespace f4m_140ff6020 {
// <lambda_412b460f3b48b5e867f587bc9584ae3e>::operator()
// src: PDB 1.10.155 (CombatAimController.obj)

extern unsigned __int64 DAT_1438ccfd8;

extern void FUN_140006840(void *streamer, void *entry, unsigned int flags);

struct ResHandle {
	unsigned int pEntry;
};

bool FUN_140ff6020(ResHandle *aHandle, void **a2)
{
	void *entry = *a2;
	if (entry) {
		char *streamer = (char *)DAT_1438ccfd8 + 0x200;
		FUN_140006840(streamer, entry, aHandle->pEntry);
	}
	return false;
}
}   // namespace f4m_140ff6020

// @f4 0x140ff60a0
namespace f4m_140ff60a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ff60a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ff60a0

// @f4 0x140ff6130
namespace f4m_140ff6130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ff6130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ff6130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ff6130* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140ff6130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ff6130(void* context, Entry140ff6130** item)
{
    EntryManager140ff6130* manager = DAT_1438ccfd0;
    Entry140ff6130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ff6130

// @f4 0x140ff6180
namespace f4m_140ff6180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ff6180(ManagedObject* const& object)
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
}   // namespace f4m_140ff6180

// @f4 0x140ff6200
namespace f4m_140ff6200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ff6200(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ff6200

// @f4 0x140ff6220
namespace f4m_140ff6220 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140ff6220(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140ff6220

// @f4 0x140ff6270
namespace f4m_140ff6270 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ff6270 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ff6270 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ff6270* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ff6270* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ff6270(void* context, Entry140ff6270** item)
{
    EntryManager140ff6270* manager = DAT_1458cd0a0;
    Entry140ff6270* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ff6270

// @f4 0x140ff62c0
namespace f4m_140ff62c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ff62c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ff62c0

// @f4 0x140ff6340
namespace f4m_140ff6340 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140ff6340(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ff6340

// @f4 0x140ff6380
namespace f4m_140ff6380 {
void FUN_1400115b0(void* apArg1);

int FUN_140ff6380(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140ff6380

// @f4 0x140ff63c0
namespace f4m_140ff63c0 {
struct Form_140ff63c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ff63c0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140ff63c0** form);

struct Functor_140ff63c0
{
    const uint8_t* formType;
    Collector_140ff63c0** collector;

    uint32_t operator()(Form_140ff63c0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140ff63c0(Functor_140ff63c0* self, Form_140ff63c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ff63c0

// @f4 0x140ff6450
namespace f4m_140ff6450 {
extern "C" {
    float FUN_1410b6b10(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* FUN_140ff6450(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = FUN_1410b6b10(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140ff6450

// @f4 0x140ff6480
namespace f4m_140ff6480 {
struct Pair_140ff6480
{
    float value;
    uint32_t extra;
};

struct Node_140ff6480
{
    void* pad0;
    void* data;     // 0x08
};

float FUN_1410b6a90(void* a, void* b);

Pair_140ff6480* FUN_140ff6480(Pair_140ff6480* out, Node_140ff6480* a, Node_140ff6480* b)
{
    float v = FUN_1410b6a90(a->data, b->data);
    out->extra = 0;
    out->value = v;
    return out;
}
}   // namespace f4m_140ff6480

// @f4 0x140ff6550
namespace f4m_140ff6550 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_140ff6550 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_140ff6590(RecordArray* array, DestroyFunctor_140ff6550* functor);

void FUN_140ff6550(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_140ff6550 functor;
    FUN_140ff6590(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140ff6550

// @f4 0x140ff6680
namespace f4m_140ff6680 {
struct ByteBuffer
{
    void* allocator;
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t capacity);

struct SerializedValue
{
    uint64_t bits;
};

void FUN_140ff6680(ByteBuffer* buffer, SerializedValue value)
{
    const uint32_t nextSize = buffer->size + sizeof(value);
    if (nextSize > buffer->capacity)
        FUN_140d0a110(buffer, nextSize);
    memcpy(buffer->data + buffer->size, &value, sizeof(value));
    buffer->size = nextSize;
}
}   // namespace f4m_140ff6680

// @f4 0x140ff66e0
namespace f4m_140ff66e0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59638;
extern char DAT_142d59678;
extern unsigned int DAT_145ad7270;
extern unsigned int DAT_145ad7274;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_140ff66e0(Registrant* object)
{
    if ((DAT_145ad7274 & 1) == 0) {
        DAT_145ad7274 |= 1;
        DAT_145ad7270 = FUN_14108a550("CombatAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7270;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59638;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d59678;
    return object;
}
}   // namespace f4m_140ff66e0

// @f4 0x140ff67d0
namespace f4m_140ff67d0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59838;
extern char DAT_142d59878;
extern unsigned int DAT_145ad7290;
extern unsigned int DAT_145ad7294;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_140ff67d0(Registrant* object)
{
    if ((DAT_145ad7294 & 1) == 0) {
        DAT_145ad7294 |= 1;
        DAT_145ad7290 = FUN_14108a550("CombatDisableAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7290;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59838;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d59878;
    return object;
}
}   // namespace f4m_140ff67d0

// @f4 0x140ff68c0
namespace f4m_140ff68c0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d598b8;
extern char DAT_142d598f8;
extern unsigned int DAT_145ad7298;
extern unsigned int DAT_145ad729c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_140ff68c0(Registrant* object)
{
    if ((DAT_145ad729c & 1) == 0) {
        DAT_145ad729c |= 1;
        DAT_145ad7298 = FUN_14108a550("CombatMatchTargetAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7298;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d598b8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d598f8;
    return object;
}
}   // namespace f4m_140ff68c0

// @f4 0x140ff69b0
namespace f4m_140ff69b0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59738;
extern char DAT_142d59778;
extern unsigned int DAT_145ad7280;
extern unsigned int DAT_145ad7284;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_140ff69b0(Registrant* object)
{
    if ((DAT_145ad7284 & 1) == 0) {
        DAT_145ad7284 |= 1;
        DAT_145ad7280 = FUN_14108a550("CombatMeleeAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7280;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59738;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d59778;
    return object;
}
}   // namespace f4m_140ff69b0

// @f4 0x140ff6aa0
namespace f4m_140ff6aa0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d597b8;
extern char DAT_142d597f8;
extern unsigned int DAT_145ad7288;
extern unsigned int DAT_145ad728c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_140ff6aa0(Registrant* object)
{
    if ((DAT_145ad728c & 1) == 0) {
        DAT_145ad728c |= 1;
        DAT_145ad7288 = FUN_14108a550("CombatProjectileAimController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7288;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d597b8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d597f8;
    return object;
}
}   // namespace f4m_140ff6aa0

// @f4 0x140ff6b90
namespace f4m_140ff6b90 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d59938;
extern char DAT_142d59978;
extern unsigned int DAT_145ad72a0;
extern unsigned int DAT_145ad72a4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_140ff6b90(Registrant* object)
{
    if ((DAT_145ad72a4 & 1) == 0) {
        DAT_145ad72a4 |= 1;
        DAT_145ad72a0 = FUN_14108a550("CombatProjectileDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad72a0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d59938;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d59978;
    return object;
}
}   // namespace f4m_140ff6b90

// @f4 0x140ff6c80
namespace f4m_140ff6c80 {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* DAT_142d596b8;
extern const void* DAT_142d596f8;
extern uint32_t DAT_145ad7278;
extern uint32_t DAT_145ad727c;

uint32_t FUN_14108a550(const char* name);
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void FUN_14087a680(FactoryTable* table);

CombatFactoryRegistration* FUN_140ff6c80(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(DAT_145ad727c & 1))
    {
        DAT_145ad727c |= 1;
        key = FUN_14108a550("CombatTrackTargetAimController");
        DAT_145ad7278 = key;
    }
    else
    {
        key = DAT_145ad7278;
    }

    {
        uint32_t keyEntry = key;
        uint32_t hash;
        CombatFactoryRegistration* creator = registration;
        registration->vtable = &DAT_142d596b8;
        FactoryTable* table = &FUN_140879650()->table;
        FUN_141b107a0(&hash, key, 0);
        const uint32_t creatorHash = hash;
        FactoryKeyPolicy policy;
        if (!FUN_14085b100(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
        {
            do
            {
                FUN_14087a680(table);
            } while (!FUN_14085b100(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
        }
    }
    registration->vtable = &DAT_142d596f8;
    return registration;
}
}   // namespace f4m_140ff6c80

// @f4 0x140ff6d70
namespace f4m_140ff6d70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6d70

// @f4 0x140ff6dc0
namespace f4m_140ff6dc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatDisableAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6dc0

// @f4 0x140ff6e10
namespace f4m_140ff6e10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMatchTargetAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6e10

// @f4 0x140ff6e60
namespace f4m_140ff6e60 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6e60

// @f4 0x140ff6eb0
namespace f4m_140ff6eb0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileAimController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6eb0

// @f4 0x140ff6f00
namespace f4m_140ff6f00 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140ff6f00

// @f4 0x140ff6f50
namespace f4m_140ff6f50 {
extern char DAT_142d596b8;
extern char DAT_142d596d8;

// Registers a creator object with the factory manager that owns the created class.
// src: RTTI (AutoRegisterCreator / BSTCreateFactoryManager)
class AutoRegisterCreator
{
public:
    AutoRegisterCreator* FUN_140ff6f50(unsigned long long typeId);

private:
    void* vtable;
};

struct FactoryManager
{
    void* owner;
    void* listEntry;
};

// Looks up the factory manager that adopted the creator's object.
FactoryManager* FUN_140879650(AutoRegisterCreator* pending, unsigned long long typeId);

// Stores the pending creator in the manager's registration list.
void FUN_14087d810(void** entry, unsigned long long typeId, AutoRegisterCreator** pending);

// Installs the class's interface tables and files the creator's object with the manager.
AutoRegisterCreator* AutoRegisterCreator::FUN_140ff6f50(unsigned long long typeId)
{
    this->vtable = &DAT_142d596b8;
    AutoRegisterCreator* pending = this;
    FactoryManager* manager = FUN_140879650(this, typeId);
    FUN_14087d810(&manager->listEntry, typeId, &pending);
    this->vtable = &DAT_142d596d8;
    return this;
}
}   // namespace f4m_140ff6f50

// @f4 0x140ff6fa0
namespace f4m_140ff6fa0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAimController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_140ff6fa0

// @f4 0x140ff6ff0
namespace f4m_140ff6ff0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const DAT_142d59838;

void* FUN_140879650();
void FUN_14087d810(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, ...> (constructor):
// registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatDisableAimController(const void** factory, const unsigned int& key)
{
    *factory = &DAT_142d59838;
    const void* self = factory;
    FUN_14087d810(static_cast<char*>(FUN_140879650()) + 8, key, &self);
    return factory;
}
}   // namespace f4m_140ff6ff0
