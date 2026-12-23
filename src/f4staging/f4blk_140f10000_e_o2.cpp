// src/f4staging/f4blk_140f10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x140f1e0d0
namespace f4m_140f1e0d0 {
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
int FUN_140f1e0d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f1e0d0

// @f4 0x140f1e110
namespace f4m_140f1e110 {
void FUN_1400115b0(void* apArg1);

int FUN_140f1e110(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f1e110

// @f4 0x140f1e150
namespace f4m_140f1e150 {
struct Form_140f1e150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f1e150
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f1e150** form);

struct Functor_140f1e150
{
    const uint8_t* formType;
    Collector_140f1e150** collector;

    uint32_t operator()(Form_140f1e150** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f1e150(Functor_140f1e150* self, Form_140f1e150** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f1e150

// @f4 0x140f1e180
namespace f4m_140f1e180 {
// FUN_140f1e180: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t FUN_140f1dc80(void* visitor, NiPointer<RefCounted> entry);

uint32_t FUN_140f1e180(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return FUN_140f1dc80(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140f1e180

// @f4 0x140f1e220
namespace f4m_140f1e220 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

extern BSSpinLock DAT_1458d0658;

// Holds the spin lock for its scope.
struct BSAutoLock_140f1e220
{
    explicit BSAutoLock_140f1e220(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140f1e220() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Container_140f1e220
{
    void FUN_140f1e180(void* arg) throw();

    char pad00[0x18];
    char member[8];                 // 0x18
};

struct Owner_140f1e220
{
    char pad00[0x18];
    char member[8];
};

void FUN_140f1e180(void* member, void* arg) throw();

void FUN_140f1e220(Owner_140f1e220* self, void* arg)
{
    BSAutoLock_140f1e220 guard(&DAT_1458d0658);
    FUN_140f1e180(self->member, arg);
}
}   // namespace f4m_140f1e220

// @f4 0x140f1e290
namespace f4m_140f1e290 {
typedef volatile long vlong;

void* FUN_1403f74d0(void* owner);
void FUN_1400244d0(BSSpinLock* lock, int reserved);
void FUN_140f1e180(void* collection, void** out);

extern BSSpinLock DAT_1458d0658;

struct EntryCollection {
    char unk00[0x18];
    void* entries;
};

void FUN_140f1e290(void* owner, void* out)
{
    void* entries = FUN_1403f74d0(owner);
    if (entries)
    {
        BSSpinLock* lock = &DAT_1458d0658;
        FUN_1400244d0(lock, 0);
        FUN_140f1e180(&((EntryCollection*)entries)->entries, &out);

        long count = (long)lock->lockCount;
        long next = count - 1;
        if (next == 0)
        {
            lock->owningThread = (uint32_t)next;
            _mm_mfence();
            _InterlockedCompareExchange((vlong*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((vlong*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140f1e290

// @f4 0x140f1e300
namespace f4m_140f1e300 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140f1e300(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140f1e300

// @f4 0x140f1e3b0
namespace f4m_140f1e3b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (.?AVRefrInteraction@@)
class RefrInteraction : public SyncQueueObj {
public:
    virtual ~RefrInteraction() {}
};

// src: RTTI (slot 0 of RefrInteraction's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RefrInteraction* object, unsigned int flags)
{
    object->RefrInteraction::~RefrInteraction();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f1e3b0

// @f4 0x140f1e400
namespace f4m_140f1e400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (slot 0 of SyncQueueObj's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SyncQueueObj* object, unsigned int flags)
{
    object->SyncQueueObj::~SyncQueueObj();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f1e400

// @f4 0x140f1e450
namespace f4m_140f1e450 {
class BSFixedString;
class FactoryManager_140f1e450;

class FactoryCreator_140f1e450
{
public:
    virtual ~FactoryCreator_140f1e450();
    virtual void* Create();
};

FactoryManager_140f1e450* FUN_1409c8300();
FactoryCreator_140f1e450* FUN_140f1e5a0(FactoryManager_140f1e450* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f1e450(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f1e450* creator = FUN_140f1e5a0(FUN_1409c8300(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f1e450

// @f4 0x140f1e4a0
namespace f4m_140f1e4a0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140f1e4a0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140f1e4a0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140f1e4a0

// @f4 0x140f1e500
namespace f4m_140f1e500 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140f1e500(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0xd8);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140f1e500

// @f4 0x140f1e5a0
namespace f4m_140f1e5a0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140f1e5a0 { uint32_t key; void* value; Entry_140f1e5a0* next; };

struct Table_140f1e5a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140f1e5a0* sentinel;
    uint8_t pad18[0xc0];
    Entry_140f1e5a0* entries;

    __forceinline Entry_140f1e5a0* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140f1e5a0* result = 0;
        if (entries) {
            Entry_140f1e5a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140f1e5a0 {
    uint8_t pad0[0x8];
    Table_140f1e5a0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f1e5a0(Owner_140f1e5a0* table, const uint32_t& key)
{
    void* value = 0;
    Entry_140f1e5a0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f1e5a0

// @f4 0x140f1e6c0
namespace f4m_140f1e6c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f1e6c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1e6c0

// @f4 0x140f1e710
namespace f4m_140f1e710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f1e710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f1e710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f1e710* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f1e710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f1e710(void* context, Entry140f1e710** item)
{
    EntryManager140f1e710* manager = DAT_1458cd0a0;
    Entry140f1e710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f1e710

// @f4 0x140f1e820
namespace f4m_140f1e820 {
// The actor state of the action's reference at +8: when it is an actor (ACHR), its ActorState base; otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR); its bases and members up to +0x110 as one block
class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xF0];
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    unsigned char unknown008[0x10];
};

// src: RTTI (ActorState; a base of Actor at +0x128)
class ActorState
{
public:
    virtual ~ActorState();
};

// src: RTTI (Actor; TESObjectREFR at +0, MagicTarget at +0x110, ActorState at +0x128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: RTTI (TESActionData; bases BGSActionData, ActionInput); the reference field is named by its offset
class TESActionData
{
public:
    virtual ~TESActionData();
    ActorState* FUN_140f1e820() const;

    TESObjectREFR* unknown008;   // 008
};

ActorState* TESActionData::FUN_140f1e820() const
{
    TESObjectREFR* reference = unknown008;
    Actor* actor = NULL;
    if (reference)
        actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return actor;
}
}   // namespace f4m_140f1e820

// @f4 0x140f1e850
namespace f4m_140f1e850 {
class TESActionData;

int FUN_140f1e850(const TESActionData*)
{
    return 0;
}
}   // namespace f4m_140f1e850

// @f4 0x140f1e860
namespace f4m_140f1e860 {
// Hands out a value.  src: reasoned name
struct Part {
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
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void* Get() = 0;  // vtable +0x2b8
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140f1e860();
};

// The part's value, or null when there is no part.
void* Owner::FUN_140f1e860()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_140f1e860

// @f4 0x140f1e880
namespace f4m_140f1e880 {
extern void* DAT_145aa4710;
void FUN_140e20fb0(void*, void*);

void FUN_140f1e880(void* apArg1)
{
    FUN_140e20fb0(DAT_145aa4710, apArg1);
}
}   // namespace f4m_140f1e880

// @f4 0x140f1e8a0
namespace f4m_140f1e8a0 {
struct Pair140f1e8a0 { int value; };

Pair140f1e8a0* FUN_140f1e8a0(Pair140f1e8a0* self, Pair140f1e8a0* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f1e8a0

// @f4 0x140f1e8b0
namespace f4m_140f1e8b0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f1e8b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1e8b0

// @f4 0x140f1e930
namespace f4m_140f1e930 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f1e930(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1e930

// @f4 0x140f1e9c0
namespace f4m_140f1e9c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f1e9c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f1e9c0

// @f4 0x140f1e9e0
namespace f4m_140f1e9e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f1e9e0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f1e9e0

// @f4 0x140f1ea30
namespace f4m_140f1ea30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f1ea30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f1ea30

// @f4 0x140f1ea80
namespace f4m_140f1ea80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f1ea80(ManagedObject* const& object)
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
}   // namespace f4m_140f1ea80

// @f4 0x140f1eae0
namespace f4m_140f1eae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140013bf0(ConstructedObject* object);

extern const char DAT_142c4a2a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140f1eae0(ConstructedObject* object)
{
    FUN_140013bf0(object);
    object->vtable = &DAT_142c4a2a8;
    return object;
}
}   // namespace f4m_140f1eae0

// @f4 0x140f1eb10
namespace f4m_140f1eb10 {
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);
private:
    BSStringPool::Entry* entry;
};

class ActionInput {
protected:
    virtual ~ActionInput();
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence, kSequence, kSequenceEnd };
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;

    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }
};

class BGSActionData : public ActionInput, public ActionOutput {
    unsigned int flags;
};

class TESActionData : public BGSActionData {
protected:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140f1eb10
void TESActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace f4m_140f1eb10

// @f4 0x140f1ebd0
namespace f4m_140f1ebd0 {
struct FUN_140f1ebd0_Target;

struct FUN_140f1ebd0_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void FUN_14000eea0(void* table, FUN_140f1ebd0_Target* target, uint32_t id);

extern FUN_140f1ebd0_Registry* DAT_1458cd0a0;

// Registers the target under the given id when one is supplied; always reports false.
bool FUN_140f1ebd0(const uint32_t* id, FUN_140f1ebd0_Target** target)
{
    if (*target) {
        FUN_14000eea0(DAT_1458cd0a0->table, *target, *id);
    }
    return false;
}
}   // namespace f4m_140f1ebd0

// @f4 0x140f1ec20
namespace f4m_140f1ec20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f1ec20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f1ec20

// @f4 0x140f1ec90
namespace f4m_140f1ec90 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140f1ec90(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140f1ec90

// @f4 0x140f1ecf0
namespace f4m_140f1ecf0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140f1ecf0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140f1ecf0

// @f4 0x140f1ed30
namespace f4m_140f1ed30 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d46fc0;
Obj* FUN_140f1ed30(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d46fc0; return self; }
}   // namespace f4m_140f1ed30

// @f4 0x140f1ed50
namespace f4m_140f1ed50 {
// src: RTTI
class ActorMover
{
public:
    ActorMover() {}
    virtual ~ActorMover();

    void FUN_140f1ed50();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ActorMover::FUN_140f1ed50()
{
    this->ActorMover::ActorMover();
}
}   // namespace f4m_140f1ed50

// @f4 0x140f1ed70
namespace f4m_140f1ed70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t FUN_140f1ed70(void* apArg2);
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int32_t m8;
};

struct Object4
{
    virtual void vf0();
    virtual uint8_t vf1(void*);
};

extern uint8_t DAT_146594830[];
extern "C" Object2* FUN_140dadbf0(void*);

uint8_t Object::FUN_140f1ed70(void* apArg2)
{
    uint8_t value8 = 0;
    Object2* result = FUN_140dadbf0(this->m8);
    Object3* value9 = result->m0;
    if (result->m0 != 0)
    {
        Object3* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        if (value2 != 0)
        {
            Object4* result2 = (Object4*)value2->vf3(DAT_146594830);
            if (result2 != 0)
            {
                value8 = result2->vf1(apArg2);
            }
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
        value9 = value2;
    }
    return value8;
}
}   // namespace f4m_140f1ed70
