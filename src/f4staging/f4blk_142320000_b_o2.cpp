// src/f4staging/f4blk_142320000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14232b0e0
namespace f4m_14232b0e0 {
struct MeshCacheItem14232b0e0;
struct Mesh14232b0e0;

struct NodeLink14232b0e0
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCountVImpl14232b0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct Deallocator14232b0e0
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
    virtual void unk50();
    virtual void unk58();
    virtual void Deallocate(void* data);
};

struct Mesh14232b0e0
{
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    NodeLink14232b0e0* prev;
    NodeLink14232b0e0* next;
    uint64_t unk28;
    uint8_t unk30[0x28];
    RefCountVImpl14232b0e0* unk58;
    void* unk60;
    uint8_t unk68[0x38];
    uint64_t count;
    void** first;
    void* second;
};

extern unsigned char DAT_142eeb040[];
extern unsigned char DAT_142eeb080[];
extern unsigned char DAT_142eeb090[];
extern Deallocator14232b0e0* DAT_146577eb0;

extern "C" void FUN_14243d950(MeshCacheItem14232b0e0* item, Mesh14232b0e0* mesh);
extern "C" void FUN_14210ec90(void* arg);
extern "C" void FUN_14210ead0(Mesh14232b0e0* mesh);

// src: PC_PDB_2019 0x14232b0e0
void FUN_14232b0e0(Mesh14232b0e0* obj)
{
    void** items;
    uint64_t count = obj->count;
    Mesh14232b0e0* self = obj;

    obj->unk00 = DAT_142eeb080;
    obj->unk10 = DAT_142eeb090;

    if (count > 2)
        items = obj->first;
    else
        items = (void **)(&obj->first);

    while (count != 0) {
        MeshCacheItem14232b0e0* item = (MeshCacheItem14232b0e0*)*items;
        --count;
        if (item != 0)
            FUN_14243d950(item, self);
        ++items;
    }

    if (self->unk28 != 0) {
        self->prev->unk10 = self->next;
        self->next->unk08 = self->prev;
        self->prev = (NodeLink14232b0e0*)(uintptr_t)-1;
        self->next = (NodeLink14232b0e0*)(uintptr_t)-1;
    }

    if (self->count > 2)
        DAT_146577eb0->Deallocate(self->first);

    if (self->unk60 != 0)
        FUN_14210ec90(self->unk60);

    if (self->unk58 != 0)
        self->unk58->Release();

    self->unk10 = DAT_142eeb040;
    FUN_14210ead0(self);
}
}   // namespace f4m_14232b0e0

// @f4 0x14232b1e0
namespace f4m_14232b1e0 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_142eeb040;

struct Cls_14232b1e0 {
    uint8_t unk00[0x10];
    void* vtable10;
    uint8_t unk18[0x40];
    void* ptr58;
    void* ptr60;
};

extern "C" void FUN_14232b1e0(Cls_14232b1e0* self)
{
    if (self->ptr60 != nullptr) {
        FUN_14210ec90(self->ptr60);
    }
    if (self->ptr58 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self->ptr58);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(self->ptr58);
    }
    self->vtable10 = &DAT_142eeb040;
    FUN_14210ead0(self);
}
}   // namespace f4m_14232b1e0

// @f4 0x14232b220
namespace f4m_14232b220 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14233f900(void* self);
extern "C" void* DAT_143873020;

struct Obj_14232b220 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14232b220(Obj_14232b220* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        FUN_14210ec90(p);
    }
    void* q = self->unk00;
    if (q != &DAT_143873020) {
        FUN_14233f900(*reinterpret_cast<void**>(q));
    }
}
}   // namespace f4m_14232b220

// @f4 0x14232b270
namespace f4m_14232b270 {
struct EntryLinks
{
    EntryLinks* previous;
    EntryLinks* next;
};

struct LinkedEntry
{
    EntryLinks ownerLinks;
    EntryLinks registrationLinks;
    void* registration;
};

class EntryAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(LinkedEntry* entry);
};

struct EntryOwner
{
    const void* primaryVtable;
    uintptr_t referenceState;
    const void* secondaryVtable;
    void* ownerContext;
    void* retainedObject;
    EntryLinks entries;
    uintptr_t entryState;
    void* memberStorage;
};

extern int DAT_146591b28;
extern const void* const DAT_142eeb0d0[];
extern const void* const DAT_142eeb0d8[];
extern const void* const DAT_142eeb0a8[];
extern EntryAllocator* DAT_146577eb0;

void FUN_14232aba0(void* storage);
void FUN_14210ecb0(void* object);
void FUN_14210ead0(EntryOwner* owner);

// src: reasoned name from the owner and registration lists cleared during teardown
void DestroyLinkedEntryOwner(EntryOwner* owner)
{
    --DAT_146591b28;
    owner->primaryVtable = DAT_142eeb0d0;
    EntryLinks* root = &owner->entries;
    owner->secondaryVtable = DAT_142eeb0d8;

    while (root->next != root)
    {
        LinkedEntry* entry = reinterpret_cast<LinkedEntry*>(owner->entries.next);
        EntryLinks* const unlinked = reinterpret_cast<EntryLinks*>(-1);
        entry->ownerLinks.previous->next = entry->ownerLinks.next;
        entry->ownerLinks.next->previous = entry->ownerLinks.previous;
        entry->ownerLinks.previous = unlinked;
        entry->ownerLinks.next = unlinked;

        if (entry->registration)
        {
            entry->registrationLinks.previous->next = entry->registrationLinks.next;
            entry->registrationLinks.next->previous = entry->registrationLinks.previous;
            entry->registrationLinks.previous = unlinked;
            entry->registrationLinks.next = unlinked;
            entry->registration = nullptr;
        }

        DAT_146577eb0->Free(entry);
    }

    FUN_14232aba0(&owner->memberStorage);
    if (owner->retainedObject)
        FUN_14210ecb0(owner->retainedObject);

    owner->secondaryVtable = DAT_142eeb0a8;
    return FUN_14210ead0(owner);
}
}   // namespace f4m_14232b270

// @f4 0x14232b360
namespace f4m_14232b360 {
extern uint8_t DAT_142eeb0a0;

void FUN_142329870(void* target, void** context);
void FUN_14210ec90(void* item);
void FUN_14210eae0(void* obj);

struct Object_14232b360
{
    void* vtable;                  
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    void* items[2];                
    void* unk30;                   
    void* owner;                   
};

void FUN_14232b360(Object_14232b360* object)
{
    object->vtable = &DAT_142eeb0a0;

    void* owner = object->owner;
    if (owner != 0)
    {
        void* self = object;
        FUN_142329870((char*)owner + 0x18, &self);
    }

    void** item = &object->unk30;
    for (int i = 1; i >= 0; --i)
    {
        void* current = *--item;
        if (current != 0)
            FUN_14210ec90(current);
    }

    return FUN_14210eae0(object);
}
}   // namespace f4m_14232b360

// @f4 0x14232b3d0
namespace f4m_14232b3d0 {
struct Self
{
    uint8_t m_auGap00[0x10];
    void*   m_apField10[2];
};

extern "C" void FUN_14210ec90(void* p);

void FUN_14232b3d0(Self* self)
{
    void** p = self->m_apField10 + 2;
    for (int i = 1; i >= 0; --i)
    {
        void* v = *--p;
        if (v)
            FUN_14210ec90(v);
    }
}
}   // namespace f4m_14232b3d0

// @f4 0x14232b470
namespace f4m_14232b470 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14232b470(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_14232b470(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14232b470

// @f4 0x14232b4b0
namespace f4m_14232b4b0 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14232b4b0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_14232b4b0(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_14232b4b0

// @f4 0x14232b4f0
namespace f4m_14232b4f0 {
extern "C" void FUN_14210ecb0(void* self);

struct RefCounted_142050850 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted_142050850* FUN_14232b4f0(RefCounted_142050850** self, RefCounted_142050850** other)
{
    RefCounted_142050850* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142050850* current = *self;
    if (current != nullptr) {
        FUN_14210ecb0(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted_142050850*>(self);
}
}   // namespace f4m_14232b4f0

// @f4 0x14232b560
namespace f4m_14232b560 {
// One (key, value) record. The two objects compared below each point at a run of these,
// and the run is walked pair by pair by the helper underneath.
struct KeyedPair
{
    uint32_t key;   // +0x00
    uint32_t value; // +0x04
};

// Start and end of such a run.
struct KeyedPairRun
{
    const KeyedPair* begin; // +0x00
    const KeyedPair* end;   // +0x08
};

// Two identifiers, two one-byte attributes, two 64-bit fields and, at +0x20, a run of
// keyed pairs the object refers to rather than owns.
struct KeyedPairOwner
{
    uint32_t id;             // +0x00
    uint32_t index;          // +0x04
    uint8_t flags;           // +0x08
    uint8_t kind;            // +0x09
    uint16_t reserved0a;     // +0x0a
    uint32_t reserved0c;     // +0x0c
    uint64_t field10;        // +0x10
    uint64_t field18;        // +0x18
    const KeyedPairRun* pairs; // +0x20
};

extern "C" {
// Walks two keyed-pair runs in step and reports whether every pair matches.
bool FUN_14232b6a0(const KeyedPairRun* lhs, const KeyedPairRun* rhs);
}

// Field-by-field equality for two keyed-pair owners. The run at +0x20 counts as equal when
// both objects point at the same one, and otherwise when it holds the same pairs.
bool FUN_14232b560(const KeyedPairOwner* lhs, const KeyedPairOwner* rhs)
{
    if (lhs->id != rhs->id || lhs->index != rhs->index || lhs->flags != rhs->flags ||
        lhs->kind != rhs->kind || lhs->field10 != rhs->field10 ||
        lhs->field18 != rhs->field18) {
        return false;
    }

    const KeyedPairRun* lhsPairs = lhs->pairs;
    const KeyedPairRun* rhsPairs = rhs->pairs;

    if (lhsPairs != rhsPairs) {
        if (!FUN_14232b6a0(lhsPairs, rhsPairs)) {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_14232b560

// @f4 0x14232b5c0
namespace f4m_14232b5c0 {
struct Arg1;
struct Type1_0;
struct Object;

struct Arg1
{
	Type1_0* p0;
	float f8;
};

struct Type1_0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	char pad38[0x8];
	float f40;
};

unsigned char FUN_142367030(unsigned __int64, Type1_0*);

unsigned char FUN_14232b5c0(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_142367030(apThis->u30, apArg1->p0);
	Type1_0* v2;
	v2 = (Type1_0*)r0;
	if ((unsigned char)r0)
	{
	Type1_0* v0 = (Type1_0*)apArg1->p0;
	float v1 = apThis->f40;
	if (!v0->u28 || v1 == apArg1->f8)
	{
	return 1;
	}
	v2 = (Type1_0*)v0;
	}
	return 0;
}
}   // namespace f4m_14232b5c0

// @f4 0x14232b620
namespace f4m_14232b620 {
extern bool FUN_14232b6a0(void* object, void* other);

struct Target
{
    uint8_t unknown000[0x10];
    uint32_t first;
    uint32_t second;
    uint8_t third;
    uint8_t fourth;
    uint8_t unknown01a[0x6];
    void* fifth;
    void* sixth;
    void* seventh;
};

struct Source
{
    uint32_t first;
    uint32_t second;
    uint8_t third;
    uint8_t fourth;
    uint8_t unknown00a[0x6];
    void* fifth;
    void* sixth;
    void* seventh;
};

bool FUN_14232b620(Target* object, Source* source)
{
    if (object->first != source->first ||
        object->second != source->second ||
        object->third != source->third ||
        object->fourth != source->fourth ||
        object->fifth != source->fifth ||
        object->sixth != source->sixth)
    {
        return false;
    }
    if (object->seventh != source->seventh && !FUN_14232b6a0(object->seventh, source->seventh))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_14232b620

// @f4 0x14232b6a0
namespace f4m_14232b6a0 {
// One (key, value) record.
struct KeyedPair
{
    uint32_t key;   // +0x00
    uint32_t value; // +0x04
};

// One side of the comparison: a run of keyed pairs reached through the pointer at +0x08.
// Nothing here reads +0x00, and the run has no end in view - it stops at the first pair
// whose value is zero.
struct KeyedPairList
{
    uint64_t field00;       // +0x00
    const KeyedPair* pairs; // +0x08
};

// Walks two keyed-pair runs in step and reports whether every pair matches. Bits 4-7 of a
// value hold a kind: 0x70 and 0x80 mark a pair that is stepped over on its own side without
// being compared. A value of zero on either side ends the walk, and the last pair still has
// to match.
bool FUN_14232b6a0(const KeyedPairList* lhs, const KeyedPairList* rhs)
{
    const KeyedPair* left = lhs->pairs;
    const KeyedPair* right = rhs->pairs;

    while (true) {
        // Zero or 0x10 for kinds 0x70 and 0x80.
        uint32_t leftKind = (left->value & 0xf0) - 0x70;
        if (leftKind == 0 || leftKind == 0x10) {
            ++left;
        }

        uint32_t rightKind = (right->value & 0xf0) - 0x70;
        if (rightKind == 0 || rightKind == 0x10) {
            ++right;
        }

        if (left->value == 0 || right->value == 0) {
            break;
        }

        if (left->key != right->key || left->value != right->value) {
            return false;
        }

        ++left;
        ++right;
    }

    return left->key == right->key && left->value == right->value;
}
}   // namespace f4m_14232b6a0

// @f4 0x14232b720
namespace f4m_14232b720 {
struct Object_14232b720
{
    bool FUN_14232b720(const void* other) const;

    void* value; // 0x00
};

// Compares the stored pointer.
bool Object_14232b720::FUN_14232b720(const void* other) const
{
    return value != other;
}
}   // namespace f4m_14232b720

// @f4 0x14232b730
namespace f4m_14232b730 {
// Reasoned: whether two (a, b) pairs differ.
struct FUN_14232b730_Pair
{
    bool FUN_14232b730(const FUN_14232b730_Pair& other) const;
    bool operator==(const FUN_14232b730_Pair& other) const { return a == other.a && b == other.b; }

    uint32_t a;
    uint32_t b;
};

bool FUN_14232b730_Pair::FUN_14232b730(const FUN_14232b730_Pair& other) const
{
    return !(*this == other);
}
}   // namespace f4m_14232b730

// @f4 0x14232b750
namespace f4m_14232b750 {
struct Elem_14232b750 { char data[0x38]; };

struct Arr_14232b750 {
    Elem_14232b750* items;
    Elem_14232b750* FUN_14232b750(uint64_t index);
};

Elem_14232b750* Arr_14232b750::FUN_14232b750(uint64_t index) { return &items[index]; }
}   // namespace f4m_14232b750

// @f4 0x14232b760
namespace f4m_14232b760 {
struct Item_14232b760
{
    uint8_t unk00[0x20];
};

struct Object_14232b760
{
    Item_14232b760* FUN_14232b760(uint64_t index) const;

    Item_14232b760* items; // 0x00
};

// The address of the item at the index.
Item_14232b760* Object_14232b760::FUN_14232b760(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_14232b760

// @f4 0x14232b770
namespace f4m_14232b770 {
// src: REASONED returns the indexed address within the referenced array of pointer-sized words.
const uintptr_t* AddressOfIndirectWordSlot(const uintptr_t* const* values, ptrdiff_t index) {
    return *values + index;
}
}   // namespace f4m_14232b770

// @f4 0x14232b780
namespace f4m_14232b780 {
// Record whose first word is the value this accessor returns.
struct Object
{
    void* unk00;   // 0x00
};

// Returns the record's leading word.
void* FUN_14232b780(Object* self)
{
    return self->unk00;
}
}   // namespace f4m_14232b780

// @f4 0x14232b790
namespace f4m_14232b790 {
__int64 FUN_14232b790(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232b790

// @f4 0x14232b7a0
namespace f4m_14232b7a0 {
struct Object_14232b7a0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14232b7a0(const Object_14232b7a0* object)
{
    return object->value;
}
}   // namespace f4m_14232b7a0

// @f4 0x14232b7b0
namespace f4m_14232b7b0 {
__int64 FUN_14232b7b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232b7b0

// @f4 0x14232b7c0
namespace f4m_14232b7c0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	float f8;
};

void FUN_142367d30(unsigned __int64, float);

void FUN_14232b7c0(void*, Arg1* apArg1)
{
	FUN_142367d30(apArg1->u0, apArg1->f8);
}
}   // namespace f4m_14232b7c0

// @f4 0x14232b7d0
namespace f4m_14232b7d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x30];
	unsigned __int64 u30;
	char pad38[0x8];
	float f40;
};

void FUN_142367d30(unsigned __int64, float);

void FUN_14232b7d0(void*, Arg1* apArg1)
{
	FUN_142367d30(apArg1->u30, apArg1->f40);
}
}   // namespace f4m_14232b7d0

// @f4 0x14232b7e0
namespace f4m_14232b7e0 {
// Layout of the data hashed by FUN_14232b7e0.
struct HashInput {
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint8_t  field8;   // +0x08
    uint8_t  field9;   // +0x09
    uint64_t field10;  // +0x10
    uint64_t field18;  // +0x18
    uint32_t* field20; // +0x20
};

// FUN_14232b7e0: combines several fields of the input into a 64-bit hash.
// The first argument is unused; the input lives in the second argument.
uint64_t FUN_14232b7e0(uint64_t /*unused*/, const HashInput* p)
{
    uint32_t t = ((uint32_t)p->field8 ^ ((uint32_t)p->field9 << 2)) << 2;
    uint64_t r = t;
    r ^= (uint64_t)(uint32_t)*p->field20;
    r ^= p->field10 >> 2;
    r ^= (uint64_t)p->field4;
    r ^= p->field18;
    r ^= (uint64_t)p->field0;
    return r;
}
}   // namespace f4m_14232b7e0

// @f4 0x14232b820
namespace f4m_14232b820 {
struct HashState_14232b820
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t* unk30;
};

uint64_t FUN_14232b820(void* unused, const HashState_14232b820* state)
{
    uint32_t mixed = (state->unk19 << 2) ^ state->unk18;
    uint64_t hash = (uint64_t)(mixed << 2);
    hash ^= *state->unk30;
    hash ^= state->unk20 >> 2;
    hash ^= state->unk14;
    uint32_t field10 = (&state->unk10)[0];
    hash ^= (&state->unk28)[0];
    return hash ^ (&field10)[0];
}
}   // namespace f4m_14232b820

// @f4 0x14232b8a0
namespace f4m_14232b8a0 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	void** pVtable18;
};
extern void* DAT_143872f80[];

void FUN_14232b8a0(Object* apThis)
{
	apThis->u0 = 3;
	apThis->u8 = 0;
	apThis->u10 = 4;
	apThis->u14 = 0;
	apThis->pVtable18 = DAT_143872f80;
}
}   // namespace f4m_14232b8a0

// @f4 0x14232b8d0
namespace f4m_14232b8d0 {
extern "C" void FUN_140003110(void* ptr);

struct Cls_14232b8d0 {
    void* ptr;
};

extern "C" Cls_14232b8d0* FUN_14232b8d0(Cls_14232b8d0* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14232b8d0

// @f4 0x14232b910
namespace f4m_14232b910 {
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
void FUN_14210ead0(void* apThis);

void* FUN_14232b910(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b910

// @f4 0x14232b950
namespace f4m_14232b950 {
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
void FUN_14210ead0(void* apThis);

void* FUN_14232b950(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b950

// @f4 0x14232b990
namespace f4m_14232b990 {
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
void FUN_14210ead0(void* apThis);

void* FUN_14232b990(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b990

// @f4 0x14232b9d0
namespace f4m_14232b9d0 {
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
void FUN_14210ead0(void* apThis);

void* FUN_14232b9d0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b9d0

// @f4 0x14232ba10
namespace f4m_14232ba10 {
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
void FUN_14210ead0(void* apThis);

void* FUN_14232ba10(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232ba10

// @f4 0x14232ba50
namespace f4m_14232ba50 {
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
void FUN_14232ae90(void* apThis);

void* FUN_14232ba50(void* apThis, unsigned int auiFlags)
{
	FUN_14232ae90(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232ba50

// @f4 0x14232ba90
namespace f4m_14232ba90 {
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
void FUN_14232af80(void* apThis);

void* FUN_14232ba90(void* apThis, unsigned int auiFlags)
{
	FUN_14232af80(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232ba90

// @f4 0x14232bad0
namespace f4m_14232bad0 {
extern "C" void FUN_14210ecb0(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_14232bad0(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ecb0(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14232bad0

// @f4 0x14232bb10
namespace f4m_14232bb10 {
extern "C" void FUN_14233f900(void* self);
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_143873020;

extern "C" void* FUN_14232bb10(void* self, uint32_t flags)
{
    void** obj = reinterpret_cast<void**>(self);
    void* inner = *obj;
    if (inner != &DAT_143873020) {
        FUN_14233f900(*reinterpret_cast<void**>(inner));
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14232bb10

// @f4 0x14232bb60
namespace f4m_14232bb60 {
extern void* DAT_142eeb0a8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14232bb60(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb0a8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14232bb60

// @f4 0x14232bb90
namespace f4m_14232bb90 {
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
void FUN_14232b0e0(void* apThis);

void* FUN_14232bb90(void* apThis, unsigned int auiFlags)
{
	FUN_14232b0e0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bb90

// @f4 0x14232bbd0
namespace f4m_14232bbd0 {
struct Object;
class Type1_58;
class Type_146577eb0;

struct Object
{
	char pad00[0x10];
	char* p10;
	char pad18[0x40];
	Type1_58* p58;
	unsigned __int64 u60;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142eeb040[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

Object* FUN_14232bbd0(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u60;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	Type1_58* v1 = apThis->p58;
	if (v1)
	{
	v1->V2();
	}
	apThis->p10 = DAT_142eeb040;
	FUN_14210ead0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_14232bbd0

// @f4 0x14232bc40
namespace f4m_14232bc40 {
extern "C" void FUN_14210ec90(void* p);
extern "C" void FUN_14233f900(void* p);
extern "C" void FUN_140003110(void* p);
extern "C" void* DAT_143873020;

struct Cls_14232bc40 {
    void** vtable;
    void* unk08;
};

extern "C" Cls_14232bc40* FUN_14232bc40(Cls_14232bc40* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        FUN_14210ec90(p);
    }
    void** vt = self->vtable;
    if (vt != &DAT_143873020) {
        FUN_14233f900(vt[0]);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14232bc40

// @f4 0x14232bc90
namespace f4m_14232bc90 {
extern void* DAT_142eeb040[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14232bc90(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb040;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14232bc90

// @f4 0x14232bcc0
namespace f4m_14232bcc0 {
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
void FUN_14232b270(void* apThis);

void* FUN_14232bcc0(void* apThis, unsigned int auiFlags)
{
	FUN_14232b270(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bcc0

// @f4 0x14232bd00
namespace f4m_14232bd00 {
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
void FUN_14232b360(void* apThis);

void* FUN_14232bd00(void* apThis, unsigned int auiFlags)
{
	FUN_14232b360(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bd00

// @f4 0x14232bd60
namespace f4m_14232bd60 {
struct PendingRange
{
    PendingRange* next;
    PendingRange* previous;
    uint8_t rangeState[0x38];
    uint32_t length;
    uint32_t remaining;
};

struct RangeMetrics
{
    uint8_t rangeState[0x44];
    uint32_t visible;
    uint32_t total;
};

struct RangeEntry
{
    void* range;
    RangeMetrics* metrics;
};

struct RangeCache
{
    uint8_t cacheState[0x28];
    PendingRange* next;
    PendingRange* previous;
    uintptr_t entryState;
    RangeEntry* entries;
    uint32_t total;
    uint32_t capacity;
    uintptr_t updateState;
    uint32_t applied;

    void UpdatePendingRanges()
    {
        uint32_t remaining = total;
        if (applied < remaining)
        {
            PendingRange* sentinel = reinterpret_cast<PendingRange*>(&next);
            for (PendingRange* range = next; range != sentinel; range = range->next)
            {
                remaining -= range->length;
                range->remaining = remaining;
                if (remaining < applied)
                {
                    break;
                }
            }
            applied = total;
        }
    }
};

struct RangeView
{
    uint8_t viewState[0x28];
    uint32_t mode;
    uint8_t displayState[0x14];
    RangeCache* cache;
    uint32_t count;
    uint32_t first;
};

void FUN_14232bd60(RangeView* view, uint32_t* visibleCount, uint32_t* totalCount)
{
    view->cache->UpdatePendingRanges();
    uint32_t count;
    if (view->mode == 2)
    {
        count = 1;
    }
    else
    {
        count = view->count;
    }
    uint32_t visible = 0;
    uint32_t total = 0;
    if (count)
    {
        const RangeCache* cache = view->cache;
        uint32_t index = view->first;
        const RangeEntry* entries = cache->entries;
        size_t remaining = count;
        do
        {
            const RangeMetrics* metrics = entries[index++].metrics;
            visible += metrics->visible;
            total += metrics->total;
        } while (--remaining);
        *visibleCount = visible;
        *totalCount = total;
    }
    else
    {
        *visibleCount = 0;
        *totalCount = 0;
    }
}
}   // namespace f4m_14232bd60

// @f4 0x14232bee0
namespace f4m_14232bee0 {
// src: PC_PDB_2019 0x14232bee0
namespace Scaleform { namespace Render {
enum PrimitiveFillType { PFT_None = 0 };
enum VertexElementType { VET_C=0x200, VET_E=0x1211, VET_U=0x300, VET_W=0x2211 };
struct VertexElement { unsigned int a; unsigned int field; };
struct VertexFormat {
    unsigned int Size; unsigned int pad0; VertexElement* pElements; char pad1[0x10];
    const VertexElement* GetElement(unsigned int, unsigned int) const;
    bool HasUsage(VertexElementType) const;
};
struct PrimitiveFillData { static bool CheckVertexFormat(PrimitiveFillType, const VertexFormat*); };
extern const char* DAT_143872910[];
bool PrimitiveFillData::CheckVertexFormat(PrimitiveFillType fill, const VertexFormat* format)
{
    const VertexElement* e = format->pElements;
    unsigned int field = e->field;
    for (; field; ++e, field = e->field) {
        if ((field & 0xf00) == 0x100) goto found;
    }
    return false;
found:
    const char* s = DAT_143872910[(int)fill];
    for (; *s; ++s) {
        switch (*s) {
        case 'C': if (!format->HasUsage((VertexElementType)0x200)) return false; break;
        case 'E': if (!format->GetElement((unsigned int)0x1211, (unsigned int)0xffff)) return false; break;
        case 'U': if (!format->HasUsage((VertexElementType)0x300)) return false; break;
        case 'W': if (!format->GetElement((unsigned int)0x2211, (unsigned int)0xffff)) return false; break;
        default: break;
        }
    }
    return true;
}
} }
}   // namespace f4m_14232bee0

// @f4 0x14232bfd0
namespace f4m_14232bfd0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14232bfd0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14232bfd0* data;
};

void FUN_14232bfd0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14232bfd0
