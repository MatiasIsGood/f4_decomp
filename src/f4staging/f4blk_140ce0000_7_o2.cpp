// src/f4staging/f4blk_140ce0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140ce7030
namespace f4m_140ce7030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce7030(ManagedObject* const& object)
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
}   // namespace f4m_140ce7030

// @f4 0x140ce70d0
namespace f4m_140ce70d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce70d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce70d0

// @f4 0x140ce7120
namespace f4m_140ce7120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce7120(ManagedObject* const& object)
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
}   // namespace f4m_140ce7120

// @f4 0x140ce7180
namespace f4m_140ce7180 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140ce7180: hash a 64-bit value with the supplied seed.
uint32_t FUN_140ce7180(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140ce7180

// @f4 0x140ce71a0
namespace f4m_140ce71a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140ce71a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140ce71a0

// @f4 0x140ce71c0
namespace f4m_140ce71c0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140ce71c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ce71c0

// @f4 0x140ce7290
namespace f4m_140ce7290 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140ce7b50(void* context, void* item);

void FUN_140ce7290(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140ce7b50(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140ce7290

// @f4 0x140ce7300
namespace f4m_140ce7300 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// The forms built in every file.  src: modding community (Buffout 4 PDB, name)
class BGSConstructFormsInAllFilesMap {
public:
    // BGSConstructFormsInAllFilesMap::AddForm  // src: modding community (Buffout 4 PDB)
    void FUN_140178db0(TESForm* form, uint32_t fileIndex);
};

namespace {
// Adds each global to the map of forms built in every file.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct RevertGlobalsFunctor {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        map->FUN_140178db0(form, 0);
        return BSContainer::kContinue;
    }

    BGSConstructFormsInAllFilesMap* map;
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::RevertGlobalsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ce7300(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::FUN_140ce7300<RevertGlobalsFunctor>(ENUM_FORM_ID type, RevertGlobalsFunctor& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140ce7300

// @f4 0x140ce7370
namespace f4m_140ce7370 {
class TESFile;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
struct TESFileContainer {
    TESFile** files;
};
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};

struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class TESObjectList;
class DynamicMemoryManagementPol;
template <class Char, int N, class Policy>
class BSStringT
{
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class TESGlobal : public TESForm
{
public:
    // Names inferred from the editor ID and float value record chunks.
    BSStringT<char, -1, DynamicMemoryManagementPol> formEditorID;
    float fValue;
    bool IsConstant() const { return (iFormFlags & 0x40) != 0; } // name inferred
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm*, unsigned);
    // Inline writers (names and the multi-value path inferred; the multi-value path folds away here).
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);

    void SaveData(const float* values, unsigned length, unsigned version)
    {
        if (length == 1) {
            float value = *values;
            unsigned end = uiPosition + sizeof(value);
            if (end > uiCapacity)
                ExpandBuffer(end);
            *reinterpret_cast<float*>(pBuffer + uiPosition) = value;
            uiPosition = end;
        } else {
            SaveDataEndian(values, length, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(unsigned);
    // Field names inferred from buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

namespace
{
    struct SaveGlobalsFunctor
    {
        // Names inferred from the form write and saved-record count.
        BGSSaveGameBuffer* pBuffer;
        unsigned uiCount;

        void operator()(TESForm* form)
        {
            TESGlobal* global = static_cast<TESGlobal*>(form);
            if (global && !global->IsConstant()) {
                pBuffer->SaveFormID(global, 0);
                float value = global->fValue;
                pBuffer->SaveData(&value, 1, 0);
                ++uiCount;
            }
        }
    };
}

enum ENUM_FORM_ID : int;
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140ce7370
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, SaveGlobalsFunctor&);
}   // namespace f4m_140ce7370

// @f4 0x140ce7430
namespace f4m_140ce7430 {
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
void FUN_140ce7430(Map* m, DestroyFn fn, bool freeMem) {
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
}   // namespace f4m_140ce7430

// @f4 0x140ce74d0
namespace f4m_140ce74d0 {
// src: RTTI
class TESImageSpaceModifier : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESImageSpaceModifier; returns whether the read worked.
bool FUN_140ce74d0(Reader* reader, TESImageSpaceModifier** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESImageSpaceModifier*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140ce74d0

// @f4 0x140ce7530
namespace f4m_140ce7530 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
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

extern HashEntry* FUN_140ce7ea0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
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
bool FUN_140ce7530(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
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
                HashEntry* freeEntry = FUN_140ce7ea0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140ce7530

// @f4 0x140ce76a0
namespace f4m_140ce76a0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140ce8050(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ce7530(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ce76a0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ce7530(table, table->entries, keyHash, key, value, extra)) {
        FUN_140ce8050(table);
    }
}
}   // namespace f4m_140ce76a0

// @f4 0x140ce7730
namespace f4m_140ce7730 {
extern const char DAT_143789a30[];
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

Entry* FUN_140ce7730(Entry* entry)
{
    entry->field_10 = DAT_143789a30;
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
}   // namespace f4m_140ce7730

// @f4 0x140ce7790
namespace f4m_140ce7790 {
struct MemoryManager;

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
extern MemoryManager DAT_1438cc980;
extern uint8_t DAT_143789a30;
void FUN_141b0f450(MemoryManager*,int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_140ce7790(InitObject* self)
{
    self->vtable = &DAT_143789a30;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((MemoryManager*)&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ce7790

// @f4 0x140ce77f0
namespace f4m_140ce77f0 {
extern const char DAT_143789a30[];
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

Entry* FUN_140ce77f0(Entry* entry)
{
    entry->field_10 = DAT_143789a30;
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
}   // namespace f4m_140ce77f0

// @f4 0x140ce78c0
namespace f4m_140ce78c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140ce78c0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140ce78c0

// @f4 0x140ce7900
namespace f4m_140ce7900 {
struct MemoryManager;

// The two handles the object takes from the database.
struct DatabaseHandles_140ce7900
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140ce7900
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140ce7900 handles; // 0x20
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint8_t DAT_143789a30;
void FUN_141b0f450(MemoryManager*,int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_140ce7900* FUN_140ce7900(InitObject_140ce7900* self)
{
    self->vtable = &DAT_143789a30;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((MemoryManager*)&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140ce7900 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ce7900

// @f4 0x140ce79f0
namespace f4m_140ce79f0 {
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

void FUN_140ce7fb0(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_140ce79f0(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_140ce7fb0(entry, &entry->field_08);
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
}   // namespace f4m_140ce79f0

// @f4 0x140ce7b50
namespace f4m_140ce7b50 {
// src: reasoned name; a stored pointer and its collision chain.
struct PointerTableEntry {
    void* value;
    PointerTableEntry* next;
};

// src: reasoned name; storage used by the insertion and growth operations.
struct PointerTable {
    uint64_t hashPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t generation;
    void* sentinel;
    void* entries;
};

// src: reasoned name; the table follows the owning object's header.
struct PointerTableOwner {
    uint64_t header;
    PointerTable table;
};

// src: reasoned name; indirect access to the table owner.
struct PointerTableHandle {
    PointerTableOwner* owner;
};

extern void FUN_141b10830(uint32_t* hash, void* value, uint32_t seed);
extern bool FUN_140ce7530(PointerTable* table, void* entries, uint32_t hash,
                         PointerTableEntry* value, bool* insert, bool* position);
extern void FUN_140ce8050(PointerTable* table);

// src: reasoned name; inserts a non-null pointer, growing the table as needed.
uint32_t FUN_140ce7b50(PointerTableHandle* handle, void* value)
{
    PointerTableEntry entry;
    entry.value = value;
    if (value) {
        PointerTable* table = &handle->owner->table;
        bool insert = true;
        uint32_t hashValue;
        bool position;
        FUN_141b10830(&hashValue, value, 0);
        uint32_t hash = hashValue;
        while (!FUN_140ce7530(table, table->entries, hash, &entry, &insert, &position)) {
            FUN_140ce8050(table);
        }
    }
    return true;
}
}   // namespace f4m_140ce7b50

// @f4 0x140ce7c20
namespace f4m_140ce7c20 {
void FUN_140178db0(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ce7c20(char* arg0, void* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    FUN_140178db0(value1, arg1, 0);
    return 1;
}
}   // namespace f4m_140ce7c20

// @f4 0x140ce7c40
namespace f4m_140ce7c40 {
struct Object
{
    uint8_t pad0[0x10]; // +0x0
    uint32_t flags; // +0x10
    uint8_t pad14[0x1c]; // +0x14
    float fvalue; // +0x30
};

struct Buffer
{
    uint8_t pad0[8]; // +0x0
    void* data; // +0x8
    uint32_t capacity; // +0x10
    uint32_t pos; // +0x14
};

struct Functor
{
    Buffer* buffer; // +0x0
    uint32_t count; // +0x8
};

struct FloatHolder
{
    volatile float value; // +0x0
};

void FUN_140d09aa0(Buffer*, void*, int);
void* FUN_140d0a110(void*, int);

int FUN_140ce7c40(Functor* self, Object* apForm)
{
    unsigned int rawflags = apForm->flags;
    unsigned int shifted = rawflags >> (unsigned char)6;
    unsigned char bit = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (bit == 0)
    {
        FUN_140d09aa0(self->buffer, apForm, 0);
        float fvalue = apForm->fvalue;
        FloatHolder holder;
        holder.value = fvalue;
        Buffer* buffer = self->buffer;
        uint32_t newpos = buffer->pos + 4;
        if (newpos > buffer->capacity)
            FUN_140d0a110(buffer, (int)newpos);
        uint32_t pos = buffer->pos;
        *(float*)((uint8_t*)pos + (uintptr_t)buffer->data) = fvalue;
        buffer->pos = newpos;
        ++self->count;
    }
    return 1;
}
}   // namespace f4m_140ce7c40

// @f4 0x140ce7cc0
namespace f4m_140ce7cc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ce7cc0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ce7cc0

// @f4 0x140ce7ea0
namespace f4m_140ce7ea0 {
// BSTScatterTableEntry<TESGlobal*, bool>: one slot of the hash table.
struct TESGlobalBoolEntry {
    void* key;
    bool value;
    TESGlobalBoolEntry* next;
};

// BSTScatterTableKernel for keys TESGlobal* and values bool: the counts of a hash table.
struct TESGlobalBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESGlobalBoolEntry* GetNewEntry(TESGlobalBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESGlobalBoolEntry* TESGlobalBoolEntryKernel::GetNewEntry(TESGlobalBoolEntry* entries)
{
    TESGlobalBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140ce7ea0

// @f4 0x140ce7f40
namespace f4m_140ce7f40 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_140ce7f40(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140ce7f40

// @f4 0x140ce7fb0
namespace f4m_140ce7fb0 {
// Does nothing (an empty override or callback).
void FUN_140ce7fb0()
{
}
}   // namespace f4m_140ce7fb0

// @f4 0x140ce7fc0
namespace f4m_140ce7fc0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    float unk20;
};

float FUN_140ce7fc0(C* self)
{
    return self->unk20;
}
}   // namespace f4m_140ce7fc0

// @f4 0x140ce7fd0
namespace f4m_140ce7fd0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};
int FUN_140ce7fd0(const UnknownRecord* record)
{
    return record->unk24;
}
}   // namespace f4m_140ce7fd0

// @f4 0x140ce7fe0
namespace f4m_140ce7fe0 {
// Returns its argument unchanged; the identity accessor.
void* FUN_140ce7fe0(void* object)
{
    return object;
}
}   // namespace f4m_140ce7fe0

// @f4 0x140ce7ff0
namespace f4m_140ce7ff0 {
void* FUN_140ce7ff0(void* value)
{
    return value;
}
}   // namespace f4m_140ce7ff0
