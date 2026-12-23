// src/f4staging/f4blk_140560000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x14056e010
namespace f4m_14056e010 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_14056dc60(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14056e010(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14056dc60(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14056e010

// @f4 0x14056e160
namespace f4m_14056e160 {
struct HashMap_14056e160
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14056d270(HashMap_14056e160* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14056de30(HashMap_14056e160* map);

void FUN_14056e160(HashMap_14056e160* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14056d270(map, map->entries, keyHash, key, value, &result))
        FUN_14056de30(map);
}
}   // namespace f4m_14056e160

// @f4 0x14056e290
namespace f4m_14056e290 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14056e290(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14056e290

// @f4 0x14056e2e0
namespace f4m_14056e2e0 {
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

bool FUN_14056e2e0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14056e2e0

// @f4 0x14056e440
namespace f4m_14056e440 {
extern "C" void FUN_140152220(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_140146e10(void* self);
extern "C" void FUN_1401690c0(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_14015fd60(void* self);
extern "C" void FUN_140169a50(void* self);
extern "C" void FUN_14016a200(void* self);
extern "C" void FUN_140324400(void* self);

extern "C" uint8_t DAT_142cb59a8[];
extern "C" uint8_t DAT_142cb5ce8[];
extern "C" uint8_t DAT_142cb5d28[];
extern "C" uint8_t DAT_142cb5d68[];
extern "C" uint8_t DAT_142cb5dc8[];
extern "C" uint8_t DAT_142cb5e18[];
extern "C" uint8_t DAT_142cb5e78[];
extern "C" uint8_t DAT_142c4bf38[];

struct Cls_14056e440 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x10];
    uint8_t unk78[0x10];
    uint8_t unk88[0x30];
    uint8_t unk_b8[0x8];
    uint8_t unk_c0[0x8];
    uint8_t unk_c8[0x10];
    uint8_t unk_d8[0x18];
    uint8_t unk_f0[0x8];
};

extern "C" void FUN_14056e440(Cls_14056e440* self)
{
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x00) = DAT_142cb59a8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x68) = DAT_142cb5ce8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x78) = DAT_142cb5d28;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x88) = DAT_142cb5d68;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = DAT_142cb5dc8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xc8) = DAT_142cb5e18;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8) = DAT_142cb5e78;
    FUN_140152220(self);
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0xf0);
    FUN_140146e10(reinterpret_cast<uint8_t*>(self) + 0xd8);
    FUN_1401690c0(reinterpret_cast<uint8_t*>(self) + 0xc8);
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 0xc0);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = DAT_142c4bf38;
    FUN_14015fd60(reinterpret_cast<uint8_t*>(self) + 0x88);
    FUN_140169a50(reinterpret_cast<uint8_t*>(self) + 0x78);
    FUN_14016a200(reinterpret_cast<uint8_t*>(self) + 0x68);
    FUN_140324400(self);
}
}   // namespace f4m_14056e440

// @f4 0x14056e540
namespace f4m_14056e540 {
// Sets a note form's data to its defaults: no sound, type 1, not read.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (BGSNote)
class BGSNote
{
public:
    void FUN_14056e540();

    unsigned char unknown000[0xF8];
    union
    {
        BGSSoundDescriptorForm* noteSound;
        size_t noteFormID;
    };
    int8_t type;
    bool hasBeenRead;
};

void BGSNote::FUN_14056e540()
{
    type = 1;
    hasBeenRead = false;
    noteSound = 0;
}
}   // namespace f4m_14056e540

// @f4 0x14056e9b0
namespace f4m_14056e9b0 {
// src: RTTI .?AVBGSNote@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSNote {
public:
    virtual void FUN_14056e9b0();  // vtable slot 22
};

// Does nothing in this class.
void BGSNote::FUN_14056e9b0()
{
}
}   // namespace f4m_14056e9b0

// @f4 0x14056e9c0
namespace f4m_14056e9c0 {
// src: PC_PDB_2019 0x14056e9c0

enum NOTE_TYPE
{
    kNoteTypeSound = 0,
    kNoteTypeVoice = 1,
    kNoteTypeProgram = 2,
    kNoteTypeScene = 3
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    const char* m_pData;
};

extern const char DAT_142c4bb83;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Keeps the note-array state that the type change temporarily overwrites.
struct NoteArrayState
{
    unsigned int m_uiSaved;
};

class BGSNote
{
public:
    void SetNoteType(NOTE_TYPE aeVal);

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_unkE0;
    uint64_t m_unkE8;
    BSFixedString ProgramFile;
    uint64_t uiNoteFormID;
    char cType;
    bool bHasBeenRead;
};

void BGSNote::SetNoteType(NOTE_TYPE aeVal)
{
    NoteArrayState kState;
    kState.m_uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;

    if (aeVal != cType)
        cType = (char)aeVal;

    if (cType != kNoteTypeProgram)
        ProgramFile = &DAT_142c4bb83;

    DAT_146a8c9c0 = kState.m_uiSaved;
}
}   // namespace f4m_14056e9c0

// @f4 0x14056ea70
namespace f4m_14056ea70 {
void* FUN_140152c90(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xf8 while the mode (0x100) is 1, else NULL.
struct FUN_14056ea70_Object
{
    void* FUN_14056ea70() const;

    uint8_t  unk000[0xf8];
    uint32_t id;   // 0xf8
    uint32_t unkFC;
    uint8_t  mode; // 0x100
};

void* FUN_14056ea70_Object::FUN_14056ea70() const
{
    if (mode == 1)
        return FUN_140152c90(id);
    return NULL;
}
}   // namespace f4m_14056ea70

// @f4 0x14056ea90
namespace f4m_14056ea90 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0xf];
    unsigned char m100; // +0x100
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_14056ea90(Object* apArg1)
{
    if (apArg1->m100 == 2)
    {
        return &apArg1->mf0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14056ea90

// @f4 0x14056eb10
namespace f4m_14056eb10 {
void* FUN_140152c90(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xf8 while the mode (0x100) is 3, else NULL.
struct FUN_14056eb10_Object
{
    void* FUN_14056eb10() const;

    uint8_t  unk000[0xf8];
    uint32_t id;   // 0xf8
    uint32_t unkFC;
    uint8_t  mode; // 0x100
};

void* FUN_14056eb10_Object::FUN_14056eb10() const
{
    if (mode == 3)
        return FUN_140152c90(id);
    return NULL;
}
}   // namespace f4m_14056eb10

// @f4 0x14056eb30
namespace f4m_14056eb30 {
class DispatchInterface14056eb30_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14056eb30_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_14056eb30(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x101);
    if (!(value1 == static_cast<uint8_t>(arg2))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(arg1 + 0x101) = static_cast<uint8_t>(arg2);
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            reinterpret_cast<DispatchInterface14056eb30_1a*>(arg1)->Invoke(0x80000000u);
            return;
        }
        reinterpret_cast<DispatchInterface14056eb30_1e*>(arg1)->Invoke(0x80000000u);
        return;
    }
    return;
}
}   // namespace f4m_14056eb30

// @f4 0x14056eb60
namespace f4m_14056eb60 {
extern void* DAT_145aa4388;

void FUN_140eb3920(void*);

bool FUN_14056eb60(void*, void*, void* value3)
{
    if (value3 == DAT_145aa4388) {
        FUN_140eb3920(DAT_145aa4388);
        return true;
    }
    return false;
}
}   // namespace f4m_14056eb60

// @f4 0x14056eb90
namespace f4m_14056eb90 {
// Loads the note as any form; when the read change was saved, the note has been read.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152a90(BGSLoadFormBuffer* buffer);   // TESForm's LoadGame (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSNote; bases TESBoundObject ... BGSPickupPutdownSounds); hasBeenRead and the change type after
// CommonLibF4 TESBoundObjects.h and TESForms.h
class BGSNote : public TESForm
{
public:
    enum
    {
        kNoteRead = 1u << 31   // CHANGE_TYPE
    };

    void FUN_14056eb90(BGSLoadFormBuffer* buffer);   // LoadGame

    unsigned char unknown020[0xE1];
    bool hasBeenRead;   // 101
};

void BGSNote::FUN_14056eb90(BGSLoadFormBuffer* buffer)
{
    TESForm::FUN_140152a90(buffer);
    if (buffer->changeFlags & kNoteRead)
        hasBeenRead = true;
}
}   // namespace f4m_14056eb90

// @f4 0x14056ebd0
namespace f4m_14056ebd0 {
struct UpdateContext
{
    unsigned char state[0x44];
    uint32_t flags;
};

struct UpdateHandler
{
    unsigned char state[0x101];
    bool active;
};

void FUN_140152bb0(UpdateHandler* handler, const UpdateContext& update);

void FUN_14056ebd0(UpdateHandler* handler, const UpdateContext& update)
{
    FUN_140152bb0(handler, update);
    if ((update.flags & 0x80000000u) != 0)
        handler->active = false;
}
}   // namespace f4m_14056ebd0

// @f4 0x14056ec10
namespace f4m_14056ec10 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14056ec10(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14056ec10

// @f4 0x14056ec40
namespace f4m_14056ec40 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14056ec40(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14056ec40

// @f4 0x14056ec80
namespace f4m_14056ec80 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14056ec80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14056ec80

// @f4 0x14056ed00
namespace f4m_14056ed00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14056ed00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14056ed00

// @f4 0x14056ed90
namespace f4m_14056ed90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14056ed90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14056ed90

// @f4 0x14056edb0
namespace f4m_14056edb0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14056edb0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14056edb0

// @f4 0x14056ee00
namespace f4m_14056ee00 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14056ee00(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14056ee00

// @f4 0x14056ee50
namespace f4m_14056ee50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14056ee50(ManagedObject* const& object)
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
}   // namespace f4m_14056ee50

// @f4 0x14056eed0
namespace f4m_14056eed0 {
class TESForm;
class BGSNote;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSNote, 50>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(50, this);
}
}   // namespace f4m_14056eed0

// @f4 0x14056ef40
namespace f4m_14056ef40 {
class TESForm;
class BGSNote;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory()
{
    FUN_140151c30(50);
    FUN_140151af0(this);
}
}   // namespace f4m_14056ef40
