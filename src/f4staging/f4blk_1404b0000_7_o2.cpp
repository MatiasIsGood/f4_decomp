// src/f4staging/f4blk_1404b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1404b7150
namespace f4m_1404b7150 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x20 - 0x8];
};

class FormSecondBase_1404b7150
{
public:
    virtual void Slot0();
    char pad08[0x10 - 0x8];
};

class FormWithSecondBase_1404b7150 : public TESForm, public FormSecondBase_1404b7150
{
};

TESForm* FUN_140152c90(uint32_t formId);

union FormRef_1404b7150
{
    uint64_t raw;
    uint32_t id;
    TESForm* first;
    FormSecondBase_1404b7150* form;
};

struct FormRefArray_1404b7150
{
    FormRef_1404b7150* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    FormRef_1404b7150* begin() { return size == 0 ? 0 : data; }
    FormRef_1404b7150* end() { return size == 0 ? 0 : data + size; }
};

int FUN_1404b7150(FormRefArray_1404b7150* array, TESForm** ownerPtr)
{
    FormRef_1404b7150* it = array->begin();
    FormRef_1404b7150* last = array->end();
    for (; it != last; ++it)
    {
        TESForm* form = it->first;
        if (form)
        {
            TESForm* owner = *ownerPtr;
            uint32_t id = (uint32_t)(uint64_t)form;
            if (id && owner)
            {
                TESForm::AddCompileIndex(id, owner->GetFile(-1));
                form = FUN_140152c90(id);
            }
            it->form = static_cast<FormWithSecondBase_1404b7150*>(form);
        }
    }
    return 1;
}
}   // namespace f4m_1404b7150

// @f4 0x1404b71f0
namespace f4m_1404b71f0 {
struct Element
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint8_t flag, float value) = 0;
};

struct Entry
{
    Element** elements;
    uint8_t unknown008[0x10];
};

struct Source
{
    uint8_t flag;
    uint8_t unknown001[3];
    float value;
};

struct Object
{
    uint8_t unknown000[0x18];
    Entry entries[3];
    uint32_t indices[3];
};

void FUN_1404b71f0(Object* object, const Source* source)
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        uint32_t index = object->indices[i];
        if ((int32_t)index >= 0)
        {
            uint8_t flag = source->flag;
            float value = source->value;
            Entry* entry = &object->entries[i];
            Element* element = entry->elements[index];
            element->unknown020(flag, value);
        }
    }
}
}   // namespace f4m_1404b71f0

// @f4 0x1404b7260
namespace f4m_1404b7260 {
struct SelectableEntry {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Activate();
};

struct EntryGroup {
    SelectableEntry** entries;
    size_t count;
    size_t capacity;
};

struct EntrySelection {
    EntryGroup defaultGroup;
    EntryGroup groups[3];
    int32_t activeIndices[3];

    void FUN_1404b7260();
};

void EntrySelection::FUN_1404b7260()
{
    for (size_t group = 0; group < 3; ++group) {
        const int32_t index = activeIndices[group];
        if (index >= 0) {
            groups[group].entries[static_cast<uint32_t>(index)]->Activate();
        }
    }
}
}   // namespace f4m_1404b7260

// @f4 0x1404b72c0
namespace f4m_1404b72c0 {
struct ComponentBase_1404b72c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ComponentSlot_1404b72c0 {
    int32_t index;
};

struct ComponentEntry_1404b72c0 {
    ComponentBase_1404b72c0** items;
    uint64_t unk08;
    uint64_t unk10;
};

struct ComponentOwner_1404b72c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ComponentEntry_1404b72c0 entries[3];
    int32_t slots[3];
};

void FUN_1404b72c0(ComponentOwner_1404b72c0* owner)
{
    ComponentEntry_1404b72c0* entry = owner->entries;
    int32_t* slot = owner->slots;
    uint64_t remaining = 3;
    do {
        int32_t index = *slot;
        if (index >= 0) {
            uint32_t unsignedIndex = (uint32_t)index;
            ComponentBase_1404b72c0* component = entry->items[unsignedIndex];
            component->unk10();
        }
        ++slot;
        ++entry;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_1404b72c0

// @f4 0x1404b7320
namespace f4m_1404b7320 {
struct PluginFile;
struct TrackLoadContext
{
    void* fileGroup;
};

struct MusicTrack
{
    const void* vtable;
    uint32_t status;
    uint32_t flags;
    float duration;
    float fadeTime;
};

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct MusicTrackForm
{
    FormHeader form;
    MusicTrack track;
};

struct TrackArrayStorage
{
    MusicTrack** entries;
    uint32_t capacity;
};

struct TrackArray
{
    TrackArrayStorage storage;
    uint32_t count;

    MusicTrack** Begin() const
    {
        return !count ? 0 : storage.entries;
    }

    MusicTrack** End() const
    {
        return !count ? 0 : storage.entries + count;
    }
};

struct TrackCollection
{
    MusicTrack track;
    TrackArray layers[3];
};

PluginFile* FUN_140153690(void* fileGroup, int32_t fileIndex);
void FUN_1401549f0(uint32_t* formId, PluginFile* file);
MusicTrackForm* FUN_140152c90(uint32_t formId);

inline MusicTrackForm* ResolveTrack(MusicTrackForm* form, void* fileGroup)
{
    uint32_t formId = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form));
    if (formId && fileGroup)
    {
        FUN_1401549f0(&formId, FUN_140153690(fileGroup, -1));
        return FUN_140152c90(formId);
    }
    return form;
}

void FUN_1404b7320(TrackCollection* collection, const TrackLoadContext* context)
{
    for (size_t layer = 0; layer < 3; ++layer)
    {
        const TrackArray& tracks = collection->layers[layer];
        MusicTrack** entry = tracks.Begin();
        MusicTrack** end = tracks.End();
        for (; entry != end; ++entry)
        {
            if (*entry)
            {
                MusicTrackForm* form = ResolveTrack(reinterpret_cast<MusicTrackForm*>(*entry), context->fileGroup);
                *entry = form ? &form->track : 0;
            }
        }
    }
}
}   // namespace f4m_1404b7320

// @f4 0x1404b73d0
namespace f4m_1404b73d0 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1404b73d0(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1404b73d0

// @f4 0x1404b7460
namespace f4m_1404b7460 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_1404b8070(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool FUN_1404b7460(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1404b8070(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1404b7460

// @f4 0x1404b75d0
namespace f4m_1404b75d0 {
// FUN_1404b75d0: inserts a key and its value into a scatter table keyed by 32-bit values that keeps its entries in a
// fixed block inside the table, growing the table until the insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator (field names after CommonLibF4); a private stand-in until
// include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_1404b7460(Entry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, bool& flag);
    void FUN_1404b83a0();  // grows the table
    void FUN_1404b75d0(const uint32_t& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0xd8];
    Entry* entries;
};

void ScatterTable::FUN_1404b75d0(const uint32_t& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!FUN_1404b7460(entries, hash, key, value, flag))
        FUN_1404b83a0();
}
}   // namespace f4m_1404b75d0

// @f4 0x1404b7680
namespace f4m_1404b7680 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90d08;
// vtable of AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90d28;

void* FUN_1404b8250();
void FUN_1404b87a0(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSIMusicTrack
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMusicPaletteTrack(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c90d08;
    const void* self = creator;
    FUN_1404b87a0(static_cast<char*>(FUN_1404b8250()) + 8, key, &self);
    *creator = &DAT_142c90d28;
    return creator;
}
}   // namespace f4m_1404b7680

// @f4 0x1404b76d0
namespace f4m_1404b76d0 {
struct MusicPaletteFactory
{
    const void* vtable;
};

struct MusicTrackCreatorMap;
struct MusicTrackFactoryManager
{
    void* managerState;
    MusicTrackCreatorMap* CreatorMap()
    {
        return reinterpret_cast<MusicTrackCreatorMap*>(this + 1);
    }
};

extern const void* const DAT_142c90d08[];
MusicTrackFactoryManager* FUN_1404b8250();
void FUN_1404b87a0(MusicTrackCreatorMap* map, const uint32_t& key, MusicPaletteFactory* const* creator);

MusicPaletteFactory* FUN_1404b76d0(MusicPaletteFactory* factory, const uint32_t& key)
{
    factory->vtable = DAT_142c90d08;
    MusicPaletteFactory* creator = factory;
    MusicTrackFactoryManager* manager = FUN_1404b8250();
    FUN_1404b87a0(manager->CreatorMap(), key, &creator);
    return factory;
}
}   // namespace f4m_1404b76d0

// @f4 0x1404b7720
namespace f4m_1404b7720 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1404b7720(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1404b7720

// @f4 0x1404b7920
namespace f4m_1404b7920 {
struct BSIMusicTrack;  // BSIMusicTrack
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404b7920();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSIMusicTrackPtrArray::FUN_1404b7920()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1404b7920

// @f4 0x1404b79d0
namespace f4m_1404b79d0 {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void FUN_1404b8220(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void FUN_1404b79d0(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    FUN_1404b8220(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace f4m_1404b79d0

// @f4 0x1404b7ac0
namespace f4m_1404b7ac0 {
struct Object_1404b7ac0;
struct Object2_1404b7ac0;

struct Object_1404b7ac0
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

struct Object2_1404b7ac0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
};

void FUN_1404ba1f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(Object2_1404b7ac0*);
void FUN_141b11250(Object2_1404b7ac0*);

void FUN_1404b7ac0(Object_1404b7ac0* apArg1)
{
    Object2_1404b7ac0* sub = (Object2_1404b7ac0*)&apArg1->m60;
    int cur2 = 2;
    do
    {
        --sub;
        if (sub->m0 != 0)
        {
            FUN_141b111f0(sub);
            sub->m10 = 0;
        }
        FUN_141b10fc0(&sub->m10);
        FUN_141b11250(sub);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_1404ba1f0(apArg1);
}
}   // namespace f4m_1404b7ac0

// @f4 0x1404b7b90
namespace f4m_1404b7b90 {
class FUN_1404b7b90_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Set(uint8_t index, float value); // 0x20
};

// Reasoned: functor; applies the (index, value) pair to the target; continues.
struct FUN_1404b7b90_Functor
{
    int32_t FUN_1404b7b90(FUN_1404b7b90_Target** target);

    uint8_t index; // 0x00
    float   value; // 0x04
};

int32_t FUN_1404b7b90_Functor::FUN_1404b7b90(FUN_1404b7b90_Target** target)
{
    (*target)->Set(index, value);
    return 1;
}
}   // namespace f4m_1404b7b90

// @f4 0x1404b7bc0
namespace f4m_1404b7bc0 {
// The shared two-word header of a music track form: vtable pointer and status.  src: PDB 1.10.155
struct BSIMusicTrack {
    void *__vftable;
    int eTrackStatus;
};

struct TESForm;
struct TESFile;

TESFile *FUN_140153690(TESForm *pOwner, int a_fileIndex);
void FUN_1401549f0(uint32_t *puiFormID, TESFile *pFile);
TESForm *FUN_140152c90(uint32_t uiFormID);

namespace {
// Resolves a stored track form and replaces the entry with the track object.  src: PDB 1.10.155
struct InitTrackFunctor {
    TESForm *pOwner;  // src: PDB 1.10.155

    int operator()(BSIMusicTrack **apTrack);
};
}  // namespace

int InitTrackFunctor::operator()(BSIMusicTrack **apTrack)
{
    BSIMusicTrack *pTrack = *apTrack;
    if (pTrack != nullptr) {
        TESForm *pOwner = this->pOwner;
        uint32_t uiTrackID = (uint32_t)(uintptr_t)pTrack;
        if (uiTrackID != 0 && pOwner != nullptr) {
            TESFile *pFile = FUN_140153690(pOwner, -1);
            FUN_1401549f0(&uiTrackID, pFile);
            pTrack = (BSIMusicTrack *)FUN_140152c90(uiTrackID);
        }
        *apTrack = pTrack != nullptr ? pTrack + 2 : pTrack;
    }
    return 1;
}
}   // namespace f4m_1404b7bc0

// @f4 0x1404b7c40
namespace f4m_1404b7c40 {
struct Arg1;
class Type1_0;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};



unsigned int FUN_1404b7c40(void*, Arg1* apArg1)
{
	apArg1->p0->V3();
	return 1;
}
}   // namespace f4m_1404b7c40

// @f4 0x1404b7c60
namespace f4m_1404b7c60 {
struct Arg1;
class Type1_0;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};



unsigned int FUN_1404b7c60(void*, Arg1* apArg1)
{
	apArg1->p0->V2();
	return 1;
}
}   // namespace f4m_1404b7c60

// @f4 0x1404b7c80
namespace f4m_1404b7c80 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicPaletteTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404b7c80

// @f4 0x1404b7cd0
namespace f4m_1404b7cd0 {
class BSIMusicTrack;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<BSIMusicTrack>* FUN_1404b7cd0(IBSTCreator<BSIMusicTrack>* creator, unsigned int flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1404b7cd0

// @f4 0x1404b7d20
namespace f4m_1404b7d20 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class BSIMusicTrack;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the music palette track (BSTDerivedCreator, RTTI).
class MusicPaletteTrackCreator : public IBSTCreator<BSIMusicTrack>
{
public:
    BSIMusicTrack* Create();

    MusicPaletteTrackCreator* FUN_1404b7d20(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
MusicPaletteTrackCreator* MusicPaletteTrackCreator::FUN_1404b7d20(uint32_t flags)
{
    this->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1404b7d20

// @f4 0x1404b7d70
namespace f4m_1404b7d70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<BSIMusicTrack>*>: one slot of the hash table.
struct UintIBSTCreatorBSIMusicTrackEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIMusicTrackEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIMusicTrackEntry* FUN_1404b7d70(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSIMusicTrackEntry* UintIBSTCreatorBSIMusicTrackEntry::FUN_1404b7d70(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1404b7d70

// @f4 0x1404b7dc0
namespace f4m_1404b7dc0 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSIMusicTrack> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSIMusicTrack>* IBSTCreator_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404b7dc0

// @f4 0x1404b7e10
namespace f4m_1404b7e10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404b7ac0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404b7e10(void* object, uint32_t flags)
{
    FUN_1404b7ac0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b7e10

// @f4 0x1404b7e70
namespace f4m_1404b7e70 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1404b7e70(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1404b7e70

// @f4 0x1404b7ed0
namespace f4m_1404b7ed0 {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIMusicTrackPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIMusicTrack*));
}
}   // namespace f4m_1404b7ed0

// @f4 0x1404b7f20
namespace f4m_1404b7f20 {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIMusicTrackPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404b7f20

// @f4 0x1404b7f70
namespace f4m_1404b7f70 {
class MemoryManager;
class BGSMusicPaletteTrack;
class BSIMusicTrack;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMusicPaletteTrack* FUN_1404b6930(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSMusicPaletteTrack* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSMusicPaletteTrack* BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x88;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1404b6930(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404b7f70

// @f4 0x1404b7fd0
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
namespace f4m_1404b7fd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};
#endif

void FUN_1404b7fd0(void*, BSIMusicTrack* product)
{
    delete product;
}
}   // namespace f4m_1404b7fd0
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b7ff0
namespace f4m_1404b7ff0 {
void FUN_1404b7ff0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1404b7ff0
