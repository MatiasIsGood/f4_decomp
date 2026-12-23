// src/f4staging/f4blk_140370000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14037d010
namespace f4m_14037d010 {
uintptr_t FUN_14037b4c0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14037d010(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14037b4c0(self, a, b, c, scratch);
}
}   // namespace f4m_14037d010

// @f4 0x14037d030
namespace f4m_14037d030 {
// Bethesda scatter table forward declarations // src: reasoned
extern "C" void __cdecl FUN_141b107a0( uint32_t* outHash, uint32_t key, uint32_t seed );
extern "C" bool __cdecl FUN_14037b4c0( void* table, void* entries, uint32_t hash, const uint32_t* key, bool* outValue );

struct ScatterTable  // src: reasoned
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	void* sentinel;
	void* unk18;
	void* entries;

	bool FUN_14037d030( const uint32_t* key );  // src: reasoned
};

bool ScatterTable::FUN_14037d030( const uint32_t* key )
{
	bool removed;
	uint32_t hash;
	FUN_141b107a0( &hash, *key, 0 );
	return FUN_14037b4c0( this, entries, hash, key, &removed );
}
}   // namespace f4m_14037d030

// @f4 0x14037d090
namespace f4m_14037d090 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14037d090(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14037d090

// @f4 0x14037d220
namespace f4m_14037d220 {
struct FormValueEntry
{
    uint32_t formId;
    uint32_t value;
    FormValueEntry* next;
};

struct FormValueTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormValueEntry* chainEnd;
    void* allocator;
    FormValueEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14037bda0(FormValueTable* table, FormValueEntry* entries, uint32_t hash,
    const uint32_t& formId, const uint32_t& value, bool* inserted);
void FUN_14037ceb0(FormValueTable* table);

inline uint32_t HashFormId(const uint32_t& formId)
{
    uint32_t hash;
    FUN_141b107a0(&hash, formId, 0);
    return hash;
}

void FUN_14037d220(FormValueTable* table, const uint32_t& formId, const uint32_t& value)
{
    const uint32_t hash = HashFormId(formId);
    bool inserted;
    while (!FUN_14037bda0(table, table->entries, hash, formId, value, &inserted))
        FUN_14037ceb0(table);
}
}   // namespace f4m_14037d220

// @f4 0x14037d2e0
namespace f4m_14037d2e0 {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void FUN_141b11260(Record* first, Record* second, Record* result, uint64_t size);

void FUN_14037d2e0(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record));
}
}   // namespace f4m_14037d2e0

// @f4 0x14037d320
namespace f4m_14037d320 {
struct Object_14037d320;

void FUN_141b11260(Object_14037d320* object, void* argument, void* buffer, uint32_t bufferSize);

// Calls the worker with a 32-byte scratch buffer.
void FUN_14037d320(Object_14037d320* object, void* argument)
{
    uint8_t buffer[0x20];
    FUN_141b11260(object, argument, buffer, sizeof(buffer));
}
}   // namespace f4m_14037d320

// @f4 0x14037d400
namespace f4m_14037d400 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14037d400(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14037d400

// @f4 0x14037d450
namespace f4m_14037d450 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14037d450(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14037d450

// @f4 0x14037d4a0
namespace f4m_14037d4a0 {
struct Object;
struct Owner;
Owner* FUN_140382620(Object* object);
void FUN_14038afd0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14037d4a0(Object* object)
{
    FUN_14038afd0(FUN_140382620(object), object);
}
}   // namespace f4m_14037d4a0

// @f4 0x14037d4d0
namespace f4m_14037d4d0 {
struct Object;
struct Owner;
Owner* FUN_140382620(Object* object);
void FUN_14038cd90(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14037d4d0(Object* object)
{
    FUN_14038cd90(FUN_140382620(object), object);
}
}   // namespace f4m_14037d4d0

// @f4 0x14037d500
namespace f4m_14037d500 {
struct Object;
struct Owner;
Owner* FUN_1403826f0(Object* object);
void FUN_14038b180(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14037d500(Object* object)
{
    FUN_14038b180(FUN_1403826f0(object), object);
}
}   // namespace f4m_14037d500

// @f4 0x14037d530
namespace f4m_14037d530 {
struct Object;
struct Owner;
Owner* FUN_1403826f0(Object* object);
void FUN_14038cf30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14037d530(Object* object)
{
    FUN_14038cf30(FUN_1403826f0(object), object);
}
}   // namespace f4m_14037d530

// @f4 0x14037d750
namespace f4m_14037d750 {
extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator *self) throw();

class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw() {}
};

class TESForm : public BaseFormComponent {
public:
    TESForm() throw();
    virtual ~TESForm() throw();
    char formData[0x12];
    unsigned char formType;
    char formTail[5];
};

class BGSLocalizedString {
    const char *data;
public:
    BGSLocalizedString() throw();
};

class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString fullName;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() throw();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeywordForm() throw();
    virtual ~BGSKeywordForm() throw();
    void *keywords;
    unsigned numKeywords;
};

struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock() throw();
};

struct BSSpinLockMember : BSSpinLock {
    BSSpinLockMember() throw() {
        owningThread = 0;
        lockCount = 0;
    }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle hHandle;
    BSPointerHandle() throw() {}
    BSPointerHandle &operator=(const BSPointerHandle &h) throw() {
        hHandle.uiHandle = h.hHandle.uiHandle;
        return *this;
    }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle DAT_1438cce04;

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray() throw() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() throw() : pObject(0) {}
};

class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
class QueuedPromoteLocationReferencesTask;

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct SpecialRefData;
    struct UniqueNPCData;
    struct OverrideData;
    struct KEYWORD_DATA;

    BGSLocation() throw();
    virtual ~BGSLocation() throw();

    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData *pOverrideData;
    BSTArray<unsigned int> NewUnloadedRefsA;
    BSTArray<void *> NewSpecialRefsA;
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;
    BSTArray<ObjectRefHandle> PromotedRefsArray;
    volatile int iLoadedCount;
    unsigned int uiFileOffset;
    BSTArray<KEYWORD_DATA> KeywordDataA;
    BSSpinLockMember LocLoadedLock;
    unsigned int uiLastChecked;
    bool bCleared;
    bool bEverCleared;
    BSReadWriteLock kLocker;
};

// src: PC_PDB_2019 0x14037d750
BGSLocation::BGSLocation() throw() : iLoadedCount(0), LocLoadedLock(), kLocker() {
    uiFileOffset = 0;
    pOverrideData = 0;
    pParentLoc = 0;
    pMusicType = 0;
    pZone = 0;
    pUnreportedCrimeFaction = 0;
    formType = 0x6b;
    hWorldLocMarker = DAT_1438cce04;
    hHorseLocMarker = DAT_1438cce04;
    fWorldLocRadius = 0.0f;
    bCleared = false;
    bEverCleared = false;
    uiLastChecked = 0;
    fActorFadeMult = 1.0f;
}
}   // namespace f4m_14037d750

// @f4 0x14037db70
namespace f4m_14037db70 {
// Gives the form its default data: no parent, crime faction, music type or zone; both location markers set to
// the null handle; zero radius; actor fade 1.0; not cleared; last checked 0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESFaction;
class BGSMusicType;
class BGSEncounterZone;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSPointerHandle.h.
class TESObjectREFR;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern ObjectRefHandle DAT_1438cce04;   // the null handle

// src: RTTI (BGSLocation)
class BGSLocation
{
public:
    virtual ~BGSLocation();
    void FUN_14037db70();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    BGSLocation* parentLoc;
    TESFaction* unreportedCrimeFaction;
    BGSMusicType* musicType;
    BGSEncounterZone* zone;
    ObjectRefHandle worldLocMarker;
    float worldLocRadius;
    float actorFadeMult;
    ObjectRefHandle horseLocMarker;
    unsigned char unknown080[0xB0];
    uint32_t lastChecked;
    bool cleared;
    bool everCleared;
};

void BGSLocation::FUN_14037db70()
{
    parentLoc = 0;
    musicType = 0;
    zone = 0;
    unreportedCrimeFaction = 0;
    worldLocMarker = DAT_1438cce04;
    horseLocMarker = DAT_1438cce04;
    worldLocRadius = 0.0f;
    actorFadeMult = 1.0f;
    cleared = false;
    everCleared = false;
    lastChecked = 0;
}
}   // namespace f4m_14037db70
