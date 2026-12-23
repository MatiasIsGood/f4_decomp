// src/f4staging/f4blk_1402a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1402a9010
namespace f4m_1402a9010 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void FUN_1402a8d30(void*, void*);

void FUN_1402a9010(void* a, void* b)
{
    void* first = a;
    void* value = b;
    FUN_1402a8d30(first, &value);
}
}   // namespace f4m_1402a9010

// @f4 0x1402a9050
namespace f4m_1402a9050 {
struct Node
{
    void* key;
    uint32_t value;
    uint8_t unknown00c[4];
    Node* next;
};

struct BucketTable
{
    uint8_t unknown000[4];
    uint32_t count;
    uint8_t unknown008[8];
    Node* sentinel;
};

bool FUN_1402a9050(BucketTable* table, Node* buckets, uint32_t mask, void** key, uint32_t* result)
{
    Node* found = NULL;
    if (buckets != NULL)
    {
        uint64_t index = (uint64_t)(table->count - 1) & mask;
        Node* node = &buckets[index];
        if (node != NULL && node->next != NULL)
        {
            void* searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            }
            while (node != NULL && node != table->sentinel);
        }
    }
    bool foundAny = (found != NULL);
    if (foundAny)
        *result = found->value;
    return foundAny;
}
}   // namespace f4m_1402a9050

// @f4 0x1402a90c0
namespace f4m_1402a90c0 {
// addr: 0x1402a90c0
// src: reasoned

struct ScrapStreamer_1402a90c0
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;
};

struct FormHeader_1402a90c0
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

struct ColorValue_1402a90c0
{
    void*    color;
    float    value;
    int32_t  blendOp;
    uint16_t swatchID;

    void FUN_1402a62b0(const ScrapStreamer_1402a90c0& streamer);
};

struct FileStream_1402a90c0
{
    bool FUN_1401317f0(void* data, uint32_t size);

    char                 pad0[0x29C];
    FormHeader_1402a90c0 currentForm;
    int32_t              currentChunkID;
    uint32_t             actualChunkSize;
};

extern "C" void __fastcall FUN_141b47f50(void* streamer);
extern "C" void __fastcall FUN_141b47fb0(void* streamer);

bool __fastcall FUN_1402a90c0(FileStream_1402a90c0* file, ColorValue_1402a90c0* data, uint32_t count)
{
    ScrapStreamer_1402a90c0 streamer;
    streamer.size = file->actualChunkSize;
    FUN_141b47f50(&streamer);
    streamer.cursor = streamer.buffer;
    streamer.version = file->currentForm.formVersion;
    bool ok = file->FUN_1401317f0(streamer.buffer, file->actualChunkSize);
    if (ok && count != 0)
    {
        for (uint64_t i = count; i != 0; --i)
        {
            data->FUN_1402a62b0(streamer);
            ++data;
        }
    }
    FUN_141b47fb0(&streamer);
    return ok;
}
}   // namespace f4m_1402a90c0

// @f4 0x1402a9170
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSColorForm_DEFINED")
namespace f4m_1402a9170 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSColorForm_DEFINED
#define F4_FORM_REFERENCE_BGSColorForm_DEFINED
class BGSColorForm : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402a9170(FormReference<BGSColorForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSColorForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402a9170
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSColorForm_DEFINED")

// @f4 0x1402a91f0
namespace f4m_1402a91f0 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_1402a91f0(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1402a91f0

// @f4 0x1402a9290
namespace f4m_1402a9290 {
// src: PDB 1.10.155
struct BGSCharacterTintEntry;

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator> layout:
// The template embeds the allocator functor (vtable at 0x00, data at 0x08, capacity at 0x10)
// followed by BSTArrayBase::size. But size is at 0x10 in the disassembly, so capacity and size
// share the offset — the template must lay out differently.
// Disassembly: mov esi, [rcx+0x10] reads size. So size is at 0x10.
struct BSTArray_BGSCharacterTintEntry {
    void* vtable;           // +0x00 (IAllocatorFunctor vtable)
    void* data;             // +0x08
    uint32_t size;          // +0x10
};

// Forward declarations for callees
unsigned int __fastcall FUN_1402a7b80(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor,
    unsigned int lo,
    unsigned int hi);

void __fastcall FUN_1402a7c70(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor,
    unsigned int lo,
    unsigned int hi);

// QuickSort<BGSCharacterTint::Entry*,<lambda_4ca0cd413df6d902f019a1f39ee409a0>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
void __fastcall FUN_1402a9290(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor)
{
    unsigned int iSize = array->size;
    if (iSize > 1)
    {
        unsigned int v5 = iSize - 1;
        if (v5 != 0)
        {
            unsigned int v6 = FUN_1402a7b80(array, functor, 0, v5);
            unsigned int v7 = v6;
            if (v6 != 0)
                FUN_1402a7c70(array, functor, 0, v6 - 1);
            if (v7 < array->size - 1)
                FUN_1402a7c70(array, functor, v7 + 1, v5);
        }
    }
}
}   // namespace f4m_1402a9290

// @f4 0x1402a9310
namespace f4m_1402a9310 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1402aac50(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1402a9310(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1402aac50(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402a9310

// @f4 0x1402a9480
namespace f4m_1402a9480 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402aafc0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402a9310(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402a9480(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402a9310(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402aafc0(table);
    }
}
}   // namespace f4m_1402a9480

// @f4 0x1402a9540
namespace f4m_1402a9540 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402a9540(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402a9540

// @f4 0x1402a9560
namespace f4m_1402a9560 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402a9560(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402a9560

// @f4 0x1402a9640
namespace f4m_1402a9640 {
extern const char DAT_1436dfe24[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1402a9640(Entry* entry)
{
    entry->field_10 = DAT_1436dfe24;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1402a9640

// @f4 0x1402a96a0
namespace f4m_1402a96a0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436dfe24;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1402a96a0(InitObject* self)
{
    self->vtable = &DAT_1436dfe24;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1402a96a0

// @f4 0x1402a9700
namespace f4m_1402a9700 {
extern const char DAT_1436dfe24[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1402a9700(Entry* entry)
{
    entry->field_10 = DAT_1436dfe24;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1402a9700

// @f4 0x1402a97c0
namespace f4m_1402a97c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1402a97c0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1402a97c0

// @f4 0x1402a9800
namespace f4m_1402a9800 {
// The two handles the object takes from the database.
struct DatabaseHandles_1402a9800
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1402a9800
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1402a9800 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436dfe24;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1402a9800* FUN_1402a9800(InitObject_1402a9800* self)
{
    self->vtable = &DAT_1436dfe24;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1402a9800 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1402a9800

// @f4 0x1402a98a0
namespace f4m_1402a98a0 {
// BGSLocalizedString constructor. // src: PDB 1.10.155
extern void FUN_1401b2cf0(void* aName);

// TESCondition constructor. // src: PDB 1.10.155
extern void FUN_14072aa00(void* aConditions);

// Vftable of BGSCharacterTint::Template::Entry. // src: PDB 1.10.155
extern const unsigned char DAT_142c6ad58[];

// Layout of BGSCharacterTint::Template::Entry. // src: PDB 1.10.155
struct TintTemplateEntry
{
    const unsigned char* vftable; // 0x00
    char Name[8];                 // 0x08
    char ChargenConditions[8];    // 0x10
    int eSlot;                    // 0x18
    unsigned short usUniqueID;    // 0x1c
    unsigned char cFlags;         // 0x1e
};

// BGSCharacterTint::Template::Entry::Entry. // src: PDB 1.10.155
TintTemplateEntry* FUN_1402a98a0(TintTemplateEntry* aEntry, int aeSlot, unsigned short ausID)
{
    aEntry->vftable = DAT_142c6ad58;
    FUN_1401b2cf0(&aEntry->Name);
    FUN_14072aa00(&aEntry->ChargenConditions);
    aEntry->eSlot = aeSlot;
    aEntry->usUniqueID = ausID;
    aEntry->cFlags = 0;
    return aEntry;
}
}   // namespace f4m_1402a98a0

// @f4 0x1402a9900
namespace f4m_1402a9900 {
class BGSLocalizedString {
public:
    BGSLocalizedString();

private:
    const char* data;
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

namespace BGSCharacterTint {
namespace Template {
class Entry;

class Group {
public:
    Group();

private:
    BGSLocalizedString name;
    int index;
    uint32_t flags;
    BSTArray<Entry*> entriesA;
};

// src: PC_PDB_2019 0x1402a9900
Group::Group() : index(-1), flags(0) {}
}
}
}   // namespace f4m_1402a9900

// @f4 0x1402a9940
namespace f4m_1402a9940 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	Member10_Object k10;
	unsigned int u18;
	unsigned short u1c;
	unsigned char u1e;
	char pad1f[0x1];
	Member20_Object k20;
	unsigned int u28;
};

extern void* DAT_142c6ad58[];
extern void* DAT_142c6ad88[];
void FUN_1401b2cf0(void*);
void FUN_14072aa00(void*);
void FUN_141b41ca0(void*);

Object* FUN_1402a9940(Object* apThis, unsigned int auiArg1, unsigned short auiArg2)
{
	apThis->pVtable = DAT_142c6ad58;
	FUN_1401b2cf0(&apThis->k8);
	FUN_14072aa00(&apThis->k10);
	apThis->pVtable = DAT_142c6ad88;
	apThis->u18 = (unsigned int)auiArg1;
	apThis->u1c = (unsigned short)((unsigned short)auiArg2);
	apThis->u1e = 0;
	FUN_141b41ca0(&apThis->k20);
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1402a9940

// @f4 0x1402a99d0
namespace f4m_1402a99d0 {
namespace BGSCharacterTint {
namespace Template {

// The sub-objects the palette ctor builds by name; declared only.
// src: reasoned name (each address is the only call site)
class _FUN_1401b2cf0 {
public:
    _FUN_1401b2cf0();
    uint64_t m_pad;
};

class _FUN_14072aa00 {
public:
    _FUN_14072aa00();
    uint64_t m_pad;
};

class _FUN_141b41ca0 {
public:
    _FUN_141b41ca0();
    uint64_t m_pad;
};

class _FUN_141b10fd0 {
public:
    _FUN_141b10fd0();
    uint64_t m_pad[2];
};

class _FUN_141b10d00 {
public:
    _FUN_141b10d00();
    uint64_t m_pad[2];
};

// The tint template base: its vtable and the two sub-objects.  src: RTTI
// (??_7Entry@Template@BGSCharacterTint@@6B@)
class Entry {
public:
    Entry() {}
    virtual void Unknown0();

    _FUN_1401b2cf0 m_field08;  // 0x08
    _FUN_14072aa00 m_field10;  // 0x10
};

// A palette: the template plus the form, the flag pair and two arrays.
// src: RTTI (??_7Palette@Template@BGSCharacterTint@@6B@)
class Palette : public Entry {
public:
    Palette(int form, uint16_t flags);

private:
    int32_t m_form;              // 0x18
    uint16_t m_flags;            // 0x1c
    uint8_t m_flag;              // 0x1e
    _FUN_141b41ca0 m_field20;    // 0x20
    int32_t m_index;             // 0x28
    _FUN_141b10fd0 m_array30;    // 0x30
    _FUN_141b10d00 m_array40;    // 0x40
};

}  // namespace Template
}  // namespace BGSCharacterTint

// Builds a palette: the template base, the form and flags and the arrays.
// src: RTTI (the class keys name this constructor)
BGSCharacterTint::Template::Palette::Palette(int form, uint16_t flags)
    : m_form(form), m_flags(flags), m_flag(0)
{
    m_index = -1;
}
}   // namespace f4m_1402a99d0

// @f4 0x1402a9a80
namespace f4m_1402a9a80 {
struct Str { void* p; };
void FUN_1401b2cf0(void*);
void FUN_14072aa00(void*);
void FUN_141b41ca0(void*);
namespace BGSCharacterTint {
namespace Template {
class Entry {
public:
    virtual ~Entry() {}
    Str name; Str extra; unsigned int id; unsigned short slot; bool flag;
};
class TextureSet {
public:
    virtual ~TextureSet() {}
    Str name; Str extra; unsigned int id; unsigned short slot; bool flag;
    Str diffuse; Str normal; Str specular; struct Pair32 { unsigned int a, b; } extraData;
    TextureSet* FUN_1402a9a80(unsigned int id, unsigned short slot);
};
}
}
using namespace BGSCharacterTint::Template;
TextureSet* TextureSet::FUN_1402a9a80(unsigned int newId, unsigned short newSlot) {
    reinterpret_cast<Entry*>(this)->Entry::~Entry();
    FUN_1401b2cf0(&name);
    FUN_14072aa00(&extra);
    this->TextureSet::~TextureSet();
    id = newId;
    slot = newSlot;
    flag = false;
    FUN_141b41ca0(&diffuse);
    FUN_141b41ca0(&normal);
    FUN_141b41ca0(&specular);
    extraData.a = 0; extraData.b = 0;
    return this;
}
}   // namespace f4m_1402a9a80

// @f4 0x1402a9b20
namespace f4m_1402a9b20 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402a9b20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::FUN_1402a9b20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402a9b20

// @f4 0x1402a9b60
namespace f4m_1402a9b60 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402a9b60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::FUN_1402a9b60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402a9b60

// @f4 0x1402a9ba0
namespace f4m_1402a9ba0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402a9ba0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_Palette_ColorValueArray::FUN_1402a9ba0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402a9ba0

// @f4 0x1402a9c80
namespace f4m_1402a9c80 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_1402aaea0(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_1402a9c80(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1402aaea0(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1402a9c80

// @f4 0x1402a9d80
namespace f4m_1402a9d80 {
extern "C" {
    void FUN_14072aa20(void* param);
    void FUN_141b427e0(void* param);
}

extern "C" {
    extern const void* DAT_142c6ad58[];
}

void FUN_1402a9d80(void* self) {
    *(const void**)self = DAT_142c6ad58;
    FUN_14072aa20((uint8_t*)self + 0x10);
    FUN_141b427e0((uint8_t*)self + 0x8);
}
}   // namespace f4m_1402a9d80

// @f4 0x1402a9e00
namespace f4m_1402a9e00 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void* DAT_142c6ad58;

struct Entry_1402a9e00 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void FUN_1402a9e00(Entry_1402a9e00* self)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142c6ad58;
    FUN_14072aa20(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1402a9e00

// @f4 0x1402a9e50
namespace f4m_1402a9e50 {
// addr: 0x1402a9e50
// src: PC_PDB_2019 0x1402a9e50
// src: reasoned teardown of the tint palette through its member and base destructors.
extern "C" void FUN_141b111f0(void* p);
extern "C" void FUN_141b10fc0(void* p);
extern "C" void FUN_141b11250(void* p);
extern "C" void FUN_141b41e60(void* p);
extern "C" void FUN_14072aa20(void* p);
extern "C" void FUN_141b427e0(void* p);
extern unsigned char DAT_142c6ad58[];

struct PaletteAllocator_1402a9e50 {
    void* pData;
    unsigned int uiCapacity;
    ~PaletteAllocator_1402a9e50() { FUN_141b11250(this); }
};
struct PaletteArrayBase_1402a9e50 {
    unsigned int uiSize;
    ~PaletteArrayBase_1402a9e50() { FUN_141b10fc0(this); }
};
struct PaletteColorArray_1402a9e50 {
    PaletteAllocator_1402a9e50 kAllocator;
    PaletteArrayBase_1402a9e50 kBase;
    ~PaletteColorArray_1402a9e50() {
        if (kAllocator.pData) {
            FUN_141b111f0(&kAllocator);
            kBase.uiSize = 0;
        }
    }
};
struct PaletteString_1402a9e50 {
    void* pEntry;
    ~PaletteString_1402a9e50() { FUN_141b41e60(this); }
};
struct PaletteStringCS_1402a9e50 {
    void* pEntry;
    ~PaletteStringCS_1402a9e50() { FUN_141b427e0(this); }
};
struct PaletteCondition_1402a9e50 {
    void* pHead;
    ~PaletteCondition_1402a9e50() { FUN_14072aa20(this); }
};
struct TintEntry_1402a9e50 {
    void* pVtbl;
    PaletteStringCS_1402a9e50 kName;
    PaletteCondition_1402a9e50 kCondition;
    void* pPad;
    ~TintEntry_1402a9e50() { pVtbl = (void*)DAT_142c6ad58; }
};
struct Palette_1402a9e50 : TintEntry_1402a9e50 {
    PaletteString_1402a9e50 cMaskTextureName;
    unsigned int uiDefaultIndex;
    PaletteColorArray_1402a9e50 kColors;
    void FUN_1402a9e50();
};
void Palette_1402a9e50::FUN_1402a9e50() {
    kColors.~PaletteColorArray_1402a9e50();
    cMaskTextureName.~PaletteString_1402a9e50();
    TintEntry_1402a9e50::~TintEntry_1402a9e50();
}
}   // namespace f4m_1402a9e50

// @f4 0x1402a9ed0
namespace f4m_1402a9ed0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14072aa20(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void* DAT_142c6ad58;

struct Entry_1402a9ed0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" void FUN_1402a9ed0(Entry_1402a9ed0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141b41e60(p + 0x30);
    FUN_141b41e60(p + 0x28);
    FUN_141b41e60(p + 0x20);
    self->vtable = &DAT_142c6ad58;
    FUN_14072aa20(p + 0x10);
    FUN_141b427e0(p + 8);
}
}   // namespace f4m_1402a9ed0
