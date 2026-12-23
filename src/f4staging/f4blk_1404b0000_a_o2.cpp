// src/f4staging/f4blk_1404b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1404ba100
namespace f4m_1404ba100 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404ba100(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ba100

// @f4 0x1404ba150
namespace f4m_1404ba150 {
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

bool FUN_1404ba150(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ba150

// @f4 0x1404ba1a0
namespace f4m_1404ba1a0 {
// Tells whether the music track may play: true without conditions; else its conditions evaluated on the player,
// false when there is no player.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESObjectREFR;
class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;   // PlayerCharacter::singleton (src: CommonLibF4 PlayerCharacter.h, id 303410)

class PlayerCharacter
{
public:
    static PlayerCharacter* GetSingleton() { return DAT_145aa4388; }   // src: CommonLibF4 PlayerCharacter.h
};

class TESCondition
{
public:
    bool FUN_14072af80(PlayerCharacter* actionRef, PlayerCharacter* targetRef);   // TESCondition::IsTrue (src: CommonLibF4 id 1275731)
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack
{
public:
    bool FUN_1404ba1a0();

    unsigned char unknown000[0x10];
    TESCondition* conditions;
};

bool BGSMusicTrack::FUN_1404ba1a0()
{
    if (conditions)
    {
        PlayerCharacter* player = PlayerCharacter::GetSingleton();
        if (player)
            return conditions->FUN_14072af80(player, player);
        return false;
    }
    return true;
}
}   // namespace f4m_1404ba1a0

// @f4 0x1404ba1d0
namespace f4m_1404ba1d0 {
struct RC { virtual ~RC(); unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSMusicTrack : RC { virtual ~BGSMusicTrack(); void* m10; BGSMusicTrack(); };
// src: RTTI
BGSMusicTrack::BGSMusicTrack() : m10(0) {}
}   // namespace f4m_1404ba1d0

// @f4 0x1404ba1f0
namespace f4m_1404ba1f0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c91158[];
extern void* DAT_142c910f8[];
void FUN_14072aa20(unsigned __int64);
void FUN_141b0f450(void*, void*);

void FUN_1404ba1f0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u10;
	apThis->pVtable = DAT_142c91158;
	if (v0)
	{
	FUN_14072aa20(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->pVtable = DAT_142c910f8;
	return;
	}
	apThis->pVtable = DAT_142c910f8;
}
}   // namespace f4m_1404ba1f0

// @f4 0x1404ba280
namespace f4m_1404ba280 {
struct Part;
void FUN_14072aae0(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_1404ba280();
};

// Hands the part on when there is one.
void Owner::FUN_1404ba280()
{
    if (part)
        FUN_14072aae0(part);
}
}   // namespace f4m_1404ba280

// @f4 0x1404ba2a0
namespace f4m_1404ba2a0 {
bool FUN_1404ba2a0(void*, uint32_t value2)
{
    return value2 == 0x43544943;
}
}   // namespace f4m_1404ba2a0

// @f4 0x1404ba2b0
namespace f4m_1404ba2b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_14072aa20(unsigned __int64);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_14072aa00(unsigned __int64);
void FUN_14072ab20(unsigned __int64, unsigned __int64);

void FUN_1404ba2b0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	FUN_14072aa20(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(8, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = FUN_14072aa00(r4);
	v1 = r5;
	}
	apThis->u10 = v1;
	FUN_14072ab20(v1, auiArg1);
}
}   // namespace f4m_1404ba2b0

// @f4 0x1404ba380
namespace f4m_1404ba380 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404ba380(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ba380

// @f4 0x1404ba400
namespace f4m_1404ba400 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404ba400(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ba400

// @f4 0x1404ba490
namespace f4m_1404ba490 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404ba490(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404ba490

// @f4 0x1404ba4b0
namespace f4m_1404ba4b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404ba4b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404ba4b0

// @f4 0x1404ba500
namespace f4m_1404ba500 {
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

bool FUN_1404ba500(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ba500

// @f4 0x1404ba550
namespace f4m_1404ba550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404ba550(ManagedObject* const& object)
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
}   // namespace f4m_1404ba550

// @f4 0x1404ba5e0
namespace f4m_1404ba5e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404ba1f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404ba5e0(void* object, uint32_t flags)
{
    FUN_1404ba1f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404ba5e0

// @f4 0x1404ba640
namespace f4m_1404ba640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c910f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404ba640(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c910f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404ba640

// @f4 0x1404ba690
namespace f4m_1404ba690 {
class BSIMusicTrack;

bool FUN_1404ba690(const BSIMusicTrack*)
{
    return true;
}
}   // namespace f4m_1404ba690

// @f4 0x1404ba6a0
namespace f4m_1404ba6a0 {
struct TESForm
{
  TESForm();
  virtual void UpdateForm();
  uint64_t field08;
  uint64_t field10;
  uint8_t field18;
  uint8_t field19;
  uint8_t field1a;
  uint8_t field1b;
  uint32_t field1c;
};

struct BSIMusicTrack
{
  BSIMusicTrack() : field28(0) {}
  virtual void UpdateTrack();
  uint32_t field28;
};

struct BGSMusicTrackFormWrapper : TESForm, BSIMusicTrack
{
  BGSMusicTrackFormWrapper();
  uint64_t field30;
};

// src: RTTI
BGSMusicTrackFormWrapper::BGSMusicTrackFormWrapper() : TESForm(), BSIMusicTrack()
{
  field30 = 0;
  field1a = 0x78;
}
}   // namespace f4m_1404ba6a0

// @f4 0x1404ba6e0
namespace f4m_1404ba6e0 {
extern "C" void* DAT_142c911c8;
extern "C" void* DAT_142c91428;
extern "C" void* DAT_142c910f8;
extern "C" void FUN_1404baa10(void* self);
extern "C" void FUN_140152030(void* self);

extern "C" void FUN_1404ba6e0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c911c8;
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c91428;
    FUN_1404baa10(self);
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c910f8;
    FUN_140152030(self);
}
}   // namespace f4m_1404ba6e0

// @f4 0x1404ba730
namespace f4m_1404ba730 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void Load(TESFile* file);                             // slot 12
};

class MusicTrackCreator
{
public:
    virtual ~MusicTrackCreator();
    virtual BSIMusicTrack* Create();                              // slot 1
};

struct MusicTrackCreatorEntry
{
    uint32_t key;
    MusicTrackCreator* value;
    MusicTrackCreatorEntry* next;
};

struct MusicTrackCreatorHash;
void FUN_141b107a0(MusicTrackCreatorHash* hash, uint32_t key, uint32_t seed);

struct MusicTrackCreatorHash
{
    MusicTrackCreatorHash() {}
    uint32_t m_value;
};

class MusicTrackFactory
{
public:
    static MusicTrackFactory* FUN_1404b8250();                    // singleton

    MusicTrackCreatorEntry* Find(const uint32_t& key)
    {
        MusicTrackCreatorHash hash;
        FUN_141b107a0(&hash, key, 0);
        if (!m_entries)
            return 0;
        MusicTrackCreatorEntry* entry = &m_entries[hash.m_value & (m_capacity - 1)];
        MusicTrackCreatorEntry* found = 0;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != m_eolist);
        }
        return found;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;                // 0c
    uint8_t pad10[0x18 - 0x10];
    MusicTrackCreatorEntry* m_eolist;   // 18
    uint8_t pad20[0xe0 - 0x20];
    MusicTrackCreatorEntry* m_entries;  // e0
};



class BGSMusicTrackFormWrapper : public TESForm
{
public:
    bool Load(TESFile* file);

    uint8_t pad20[0x30 - 0x20];
    BSIMusicTrack* m_track;             // 30
};

// src: RTTI (BGSMusicTrackFormWrapper vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSMusicTrackFormWrapper::Load(TESFile* file)
{
    bool result = true;
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_CNAM: {
            uint32_t type = 0;
            file->FUN_1401317f0(&type, 4);
            BSIMusicTrack* track = 0;
            MusicTrackCreatorEntry* entry = MusicTrackFactory::FUN_1404b8250()->Find(type);
            if (entry && entry->value)
                track = entry->value->Create();
            m_track = track;
            if (track)
                track->Load(file);
            else
                result = false;
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return result;
}
}   // namespace f4m_1404ba730

// @f4 0x1404ba9d0
namespace f4m_1404ba9d0 {
// Finishes initializing a music track wrapper the first time: unless form flag bit 3 is already set, hands this
// form to its track's slot 0B and then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void FUN_140153d70(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

// BSIMusicTrack's slots 00-0A after CommonLibF4 TESForms.h; slot 0B named by its offset.
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual uint32_t GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(uint16_t ducking);
    virtual void DoClearDucking();
    virtual void unknown058(TESForm* form);

    unsigned char unknown008[0x8];
};

class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicTrackFormWrapper); bases and trackImpl after CommonLibF4 TESForms.h.
class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    void FUN_1404ba9d0();

    BGSMusicTrack* trackImpl;
};

void BGSMusicTrackFormWrapper::FUN_1404ba9d0()
{
    if (!TestFlag(3) && trackImpl)
    {
        trackImpl->unknown058(this);
        FUN_140153d70(true);
    }
}
}   // namespace f4m_1404ba9d0

// @f4 0x1404baa10
namespace f4m_1404baa10 {
void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

class Listener;

class Subject
{
public:
    virtual ~Subject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint32_t GetID();
};

class Listener
{
public:
    virtual ~Listener();
    virtual void Unk01();
    virtual void OnRelease(Subject* subject);
};

struct ListenerEntry
{
    uint32_t key;
    Listener* value;
    ListenerEntry* next;
};

struct ListenerIterator
{
    ListenerEntry* entry;

    ListenerIterator(ListenerEntry* e) : entry(e) {}
};

struct ListenerMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ListenerEntry* sentinel;
    ListenerEntry storage[8];
    ListenerEntry* entries;

    ListenerIterator Find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(hash, key, 0);
        ListenerEntry* found = 0;
        if (entries) {
            ListenerEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return ListenerIterator(found);
    }
};

struct ListenerManager
{
    uint64_t unk00;
    ListenerMap listeners;
};

ListenerManager* FUN_1404b8250();

struct SubjectHolder
{
    uint8_t unk00[0x30];
    Subject* subject;

    void FUN_1404baa10();
};

// Tells the listener registered for the held subject's id that it is released, then forgets the subject.
void SubjectHolder::FUN_1404baa10()
{
    if (subject) {
        uint32_t id = subject->GetID();
        Subject* released = subject;
        ListenerManager* manager = FUN_1404b8250();
        ListenerIterator it = manager->listeners.Find(id);
        if (it.entry && it.entry->value)
            it.entry->value->OnRelease(released);
        subject = 0;
    }
}
}   // namespace f4m_1404baa10

// @f4 0x1404baae0
namespace f4m_1404baae0 {
// FUN_1404baae0: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404baae0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1404baae0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404baae0* inner;  // 10

    void FUN_1404baae0();
};

void Object_1404baae0::FUN_1404baae0()
{
    inner->Unk01();
}
}   // namespace f4m_1404baae0

// @f4 0x1404bab00
namespace f4m_1404bab00 {
// FUN_1404bab00: calls virtual function 2 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1404bab00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab00* inner;  // 10

    void FUN_1404bab00();
};

void Object_1404bab00::FUN_1404bab00()
{
    inner->Unk02();
}
}   // namespace f4m_1404bab00

// @f4 0x1404bab20
namespace f4m_1404bab20 {
// FUN_1404bab20: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_1404bab20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab20* inner;  // 10

    void FUN_1404bab20();
};

void Object_1404bab20::FUN_1404bab20()
{
    inner->Unk03();
}
}   // namespace f4m_1404bab20

// @f4 0x1404bab40
namespace f4m_1404bab40 {
// FUN_1404bab40: calls virtual function 4 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab40 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_1404bab40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab40* inner;  // 10

    void FUN_1404bab40();
};

void Object_1404bab40::FUN_1404bab40()
{
    inner->Unk04();
}
}   // namespace f4m_1404bab40

// @f4 0x1404bab60
namespace f4m_1404bab60 {
// FUN_1404bab60: calls virtual function 5 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_1404bab60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab60* inner;  // 10

    void FUN_1404bab60();
};

void Object_1404bab60::FUN_1404bab60()
{
    inner->Unk05();
}
}   // namespace f4m_1404bab60

// @f4 0x1404bab80
namespace f4m_1404bab80 {
// FUN_1404bab80: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bab80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_1404bab80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bab80* inner;  // 10

    void FUN_1404bab80();
};

void Object_1404bab80::FUN_1404bab80()
{
    inner->Unk06();
}
}   // namespace f4m_1404bab80

// @f4 0x1404baba0
namespace f4m_1404baba0 {
// FUN_1404baba0: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404baba0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_1404baba0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404baba0* inner;  // 10

    void FUN_1404baba0();
};

void Object_1404baba0::FUN_1404baba0()
{
    inner->Unk07();
}
}   // namespace f4m_1404baba0

// @f4 0x1404babc0
namespace f4m_1404babc0 {
// FUN_1404babc0: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404babc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_1404babc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404babc0* inner;  // 10

    void FUN_1404babc0();
};

void Object_1404babc0::FUN_1404babc0()
{
    inner->Unk08();
}
}   // namespace f4m_1404babc0

// @f4 0x1404babe0
namespace f4m_1404babe0 {
// FUN_1404babe0: calls virtual function 9 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404babe0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct Object_1404babe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404babe0* inner;  // 10

    void FUN_1404babe0();
};

void Object_1404babe0::FUN_1404babe0()
{
    inner->Unk09();
}
}   // namespace f4m_1404babe0

// @f4 0x1404bac00
namespace f4m_1404bac00 {
// FUN_1404bac00: calls virtual function 10 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1404bac00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();  // 50
};

struct Object_1404bac00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1404bac00* inner;  // 10

    void FUN_1404bac00();
};

void Object_1404bac00::FUN_1404bac00()
{
    inner->Unk0A();
}
}   // namespace f4m_1404bac00

// @f4 0x1404bac10
namespace f4m_1404bac10 {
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
bool FUN_1404bac10(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_1404bac10

// @f4 0x1404bac80
namespace f4m_1404bac80 {
class TESForm;
class BGSMusicTrackFormWrapper;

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
ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(120, this);
}
}   // namespace f4m_1404bac80

// @f4 0x1404bacf0
namespace f4m_1404bacf0 {
class TESForm;
class BGSMusicTrackFormWrapper;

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
ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::~ConcreteFormFactory()
{
    FUN_140151c30(120);
    FUN_140151af0(this);
}
}   // namespace f4m_1404bacf0

// @f4 0x1404bad60
namespace f4m_1404bad60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSMusicTrackFormWrapper (form type 0x78).
struct BGSMusicTrackFormWrapperFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c91488; // ConcreteFormFactory<BGSMusicTrackFormWrapper, 120> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSMusicTrackFormWrapperFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMusicTrackFormWrapper,120> (scalar deleting destructor)
BGSMusicTrackFormWrapperFormFactory* BGSMusicTrackFormWrapperFormFactory_DeletingDestructor(BGSMusicTrackFormWrapperFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c91488;
    FUN_140151c30(0x78);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404bad60

// @f4 0x1404badd0
namespace f4m_1404badd0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_140151af0(void* factory);
void FUN_140151c30(uint8_t formType);

class BGSMusicTrackFormWrapper;

template<class Form, uint32_t FormType>
struct ConcreteFormFactory
{
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }

    virtual Form* Create();
};

struct MusicTrackFactory : ConcreteFormFactory<BGSMusicTrackFormWrapper, 0x78>
{
    MusicTrackFactory* FUN_1404badd0(uint32_t flags);
};

MusicTrackFactory* MusicTrackFactory::FUN_1404badd0(uint32_t flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404badd0

// @f4 0x1404bae40
namespace f4m_1404bae40 {
extern "C" void* DAT_142c911c8;
extern "C" void* DAT_142c91428;
extern "C" void* DAT_142c910f8;
extern "C" void FUN_1404baa10(void* self);
extern "C" void FUN_140152030(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct BGSMusicTrackFormWrapper_1404bae40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
};

extern "C" void* FUN_1404bae40(BGSMusicTrackFormWrapper_1404bae40* self, int flags)
{
    self->vtable = &DAT_142c911c8;
    self->vtable20 = &DAT_142c91428;
    FUN_1404baa10(self);
    self->vtable20 = &DAT_142c910f8;
    FUN_140152030(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1404bae40

// @f4 0x1404baef0
namespace f4m_1404baef0 {
class BSFixedString;
class FactoryManager_1404baef0;

class FactoryCreator_1404baef0
{
public:
    virtual ~FactoryCreator_1404baef0();
    virtual void* Create();
};

FactoryManager_1404baef0* FUN_1404b8250();
FactoryCreator_1404baef0* FUN_1404bb110(FactoryManager_1404baef0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1404baef0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1404baef0* creator = FUN_1404bb110(FUN_1404b8250(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1404baef0

// @f4 0x1404bafb0
namespace f4m_1404bafb0 {
extern "C" void* FUN_1404b8250();
extern "C" void* FUN_1404bb110(void* self, void* key);

extern "C" void FUN_1404bafb0(void* self, void* arg)
{
    void* ctx = FUN_1404b8250();
    void* obj = FUN_1404bb110(ctx, self);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(vtable[2]);
        func(obj, arg);
    }
}
}   // namespace f4m_1404bafb0
