// src/f4staging/f4blk_140560000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14056f050
namespace f4m_14056f050 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSNote (form type 0x32).
struct BGSNoteFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb5f18; // ConcreteFormFactory<BGSNote, 50> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSNoteFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSNote, 50, 54, 1> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSNoteFormFactory* ConcreteObjectFormFactory_BGSNote_ScalarDeletingDestructor(BGSNoteFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb5f18;
    FUN_140151c30(0x32);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14056f050

// @f4 0x14056f0c0
namespace f4m_14056f0c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14056e440(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14056f0c0(void* object, uint32_t flags)
{
    FUN_14056e440(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056f0c0

// @f4 0x14056f120
namespace f4m_14056f120 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

class TESForm;

// BGSNote: a form class (0x108 bytes).
class BGSNote {
public:
    // BGSNote::BGSNote  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_14056e330();
};

// ConcreteFormFactory<BGSNote, 50>: makes the forms of type 50.
class BGSNoteFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSNote.
TESForm* BGSNoteFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x108, 0, false);  // sizeof(BGSNote)
    if (memory) {
        return static_cast<BGSNote*>(memory)->FUN_14056e330();
    }
    return nullptr;
}
}   // namespace f4m_14056f120

// @f4 0x14056f170
namespace f4m_14056f170 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSNote;

const ENUM_FORM_ID kNOTE = static_cast<ENUM_FORM_ID>(0x32);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSNote, kNOTE>*)
{
    return kNOTE;
}
}   // namespace f4m_14056f170

// @f4 0x14056f180
namespace f4m_14056f180 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14056f180(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056f180

// @f4 0x14056f190
namespace f4m_14056f190 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSNote;

const OBJECT_CATEGORY_TYPE kBGSNoteObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSNote, static_cast<ENUM_FORM_ID>(0x32),
    static_cast<OBJECT_TYPE>(54), kBGSNoteObjectCategory> BGSNoteObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSNoteObjectFactory*)
{
    return kBGSNoteObjectCategory;
}
}   // namespace f4m_14056f190

// @f4 0x14056f1a0
namespace f4m_14056f1a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14056f1a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056f1a0

// @f4 0x14056f1b0
namespace f4m_14056f1b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSNote;

const OBJECT_TYPE kBGSNoteObjectType = static_cast<OBJECT_TYPE>(54);
typedef ConcreteObjectFormFactory<
    BGSNote, static_cast<ENUM_FORM_ID>(0x32),
    kBGSNoteObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> BGSNoteObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSNoteObjectFactory*)
{
    return kBGSNoteObjectType;
}
}   // namespace f4m_14056f1b0

// @f4 0x14056f1c0
namespace f4m_14056f1c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14056f1c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14056f1c0

// @f4 0x14056f1e0
namespace f4m_14056f1e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14056f1e0(void **item);
};

bool HolderStub::FUN_14056f1e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14056f1e0

// @f4 0x14056f220
namespace f4m_14056f220 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14056f220(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14056f220

// @f4 0x14056f230
namespace f4m_14056f230 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14056f230(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14056f230

// @f4 0x14056f280
namespace f4m_14056f280 {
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

bool FUN_14056f280(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14056f280

// @f4 0x14056f2d0
namespace f4m_14056f2d0 {
struct Object;
struct Owner;
Owner* FUN_140571890(Object* object);
void FUN_140573fe0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14056f2d0(Object* object)
{
    FUN_140573fe0(FUN_140571890(object), object);
}
}   // namespace f4m_14056f2d0

// @f4 0x14056f300
namespace f4m_14056f300 {
struct Object;
struct Owner;
Owner* FUN_140571890(Object* object);
void FUN_1405743c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14056f300(Object* object)
{
    FUN_1405743c0(FUN_140571890(object), object);
}
}   // namespace f4m_14056f300

// @f4 0x14056f330
namespace f4m_14056f330 {
// The lookup key handed to the registry call.  src: reasoned name
struct RegistryKey {
    void* owner;    // +0x00
    void* value;    // +0x08
    uint8_t kind;   // +0x10
};

void* FUN_140571890(void);
void FUN_140573990(void* registry, RegistryKey* key);

// Builds a lookup key and hands it to the registry.  src: reasoned name
void FUN_14056f330(void* owner, void* value, uint8_t kind)
{
    RegistryKey key;
    key.owner = owner;
    key.value = value;
    key.kind = kind;
    FUN_140573990(FUN_140571890(), &key);
}
}   // namespace f4m_14056f330

// @f4 0x14056f530
namespace f4m_14056f530 {
// Does nothing (an empty override or callback).
void FUN_14056f530()
{
}
}   // namespace f4m_14056f530

// @f4 0x14056f540
namespace f4m_14056f540 {
class BGSPerkEntry;

unsigned int FUN_14056f540(const BGSPerkEntry*)
{
    return 0xffffu;
}
}   // namespace f4m_14056f540

// @f4 0x14056f550
namespace f4m_14056f550 {
struct ByteStream_14056f550 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;   
};

struct ParsedValue_14056f550 {
    uint64_t value;    
    uint8_t unk08;     
    uint8_t unk09;     
};

void FUN_14056f550(ParsedValue_14056f550* out, ByteStream_14056f550* stream)
{
    uint8_t* cursor = stream->cursor;
    ParsedValue_14056f550* result = out;

    uint32_t packed = 0;
    uint8_t* bytes = (uint8_t*)&packed;

    bytes[0] = *cursor;
    cursor++;
    stream->cursor = cursor;

    bytes[1] = *cursor;
    cursor++;
    stream->cursor = cursor;

    bytes[2] = *cursor;
    cursor++;
    stream->cursor = cursor;

    bytes[3] = *cursor;

    uint8_t* next = cursor + 1;
    stream->cursor = next;

    result->unk08 = *next;
    stream->cursor++;

    uint8_t* after = stream->cursor;
    uint8_t byte9 = *after;
    result->unk09 = byte9;
    stream->cursor++;

    result->value = packed;
}
}   // namespace f4m_14056f550

// @f4 0x14056f5d0
namespace f4m_14056f5d0 {
struct TESQuest;

class BGSPerkEntry
{
public:
    BGSPerkEntry() : rank(0), priority(0) {}
    virtual ~BGSPerkEntry();

    uint8_t rank;     // 0x08
    uint8_t priority; // 0x09
};

// Reasoned: a perk entry that sets a quest stage.
class BGSQuestPerkEntry : public BGSPerkEntry
{
public:
    BGSQuestPerkEntry();
    virtual ~BGSQuestPerkEntry();

    TESQuest* quest;  // 0x10
    uint16_t  stage;  // 0x18
};

BGSQuestPerkEntry::BGSQuestPerkEntry() : quest(NULL), stage(0)
{
}
}   // namespace f4m_14056f5d0

// @f4 0x14056f600
namespace f4m_14056f600 {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef_14056f600
{
    void* item;
    unsigned int id;
};

struct Holder_14056f600
{
    char unk00[0x10];
    CompiledRef_14056f600 ref;
};

// The game's own type descriptors: TESForm (the source type) and TESQuest (the target).
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436d1598[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* FUN_140152c90(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void FUN_14056f600(Holder_14056f600* a_self, TESForm* a_form)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = a_form->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = (void*)FUN_142936c62(FUN_140152c90(id), 0,
                                               (const void*)DAT_1436cb140,
                                               (const void*)DAT_1436d1598, 0);
        if (a_self->ref.item == nullptr) {
            a_form->vt1c8();
        }
    }
}
}   // namespace f4m_14056f600

// @f4 0x14056f690
namespace f4m_14056f690 {
// Scrap buffer holding one record chunk while it is parsed.
struct ChunkBuffer_14056f690
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    uint8_t* data;      // 0x10: read cursor
    uint16_t id;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *data++;
    }
};

ChunkBuffer_14056f690* FUN_141b47f50(ChunkBuffer_14056f690* self) throw();
void FUN_141b47fb0(ChunkBuffer_14056f690* self) throw();

class TESFile
{
public:
    uint32_t FUN_1401316e0() throw();                       // current chunk type
    bool FUN_140131730() throw();                           // next chunk
    bool FUN_1401317f0(void* buffer, uint32_t size) throw(); // read chunk data

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

class TESQuest;

class BGSQuestPerkEntry     // src: RTTI (owner of virtual slot 7)
{
public:
    bool FUN_14056f690(TESFile* file);

    char pad00[0x10];
    TESQuest* quest;        // 0x10: form ID until resolved
    uint8_t stage;          // 0x18
    uint8_t pad19;          // 0x19
};

bool BGSQuestPerkEntry::FUN_14056f690(TESFile* file)
{
    uint32_t type = file->FUN_1401316e0();
    while (type) {
        switch (type) {
        case 'ATAD': {
            ChunkBuffer_14056f690 buffer;
            buffer.count = file->chunkSize;
            FUN_141b47f50(&buffer);
            buffer.data = static_cast<uint8_t*>(buffer.ptr);
            buffer.id = file->id;
            if (file->FUN_1401317f0(buffer.ptr, buffer.count)) {
                uint32_t questID = 0;
                buffer.Read(&questID);
                buffer.Read(&stage);
                buffer.Read(&pad19);
                quest = reinterpret_cast<TESQuest*>(static_cast<uint64_t>(questID));
            }
            FUN_141b47fb0(&buffer);
            break;
        }
        case 'FKRP':
            return true;
        }
        if (!file->FUN_140131730())
            break;
        type = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_14056f690

// @f4 0x14056f7b0
namespace f4m_14056f7b0 {
struct Quest;
struct ObjectiveState;
struct QuestObjective
{
    void* dispatch;
    const char* text;
    Quest* quest;
    uint16_t objectiveIndex;
};

struct QuestUpdate
{
    uint32_t actorHandle;
    QuestObjective* objective;
};

struct Actor
{
    unsigned char referenceAndActorState[0x220];
    ObjectiveState* objectives;
};

bool FUN_1405d70c0(Quest* quest, bool* changed, bool activate);
void FUN_1405d71e0(Quest* quest, uint16_t objectiveIndex);
uint32_t* FUN_140d89690(Actor* actor, uint32_t* handle);
void FUN_140573c90(ObjectiveState** objectives, const QuestUpdate* update);

void FUN_14056f7b0(QuestObjective* objective, Actor* actor)
{
    Quest* quest = objective->quest;
    if (quest)
    {
        bool changed = false;
        if (FUN_1405d70c0(quest, &changed, true))
        {
            FUN_1405d71e0(objective->quest, objective->objectiveIndex);
            uint32_t handle;
            QuestUpdate update = { *FUN_140d89690(actor, &handle), objective };
            FUN_140573c90(&actor->objectives, &update);
        }
    }
}
}   // namespace f4m_14056f7b0

// @f4 0x14056f830
namespace f4m_14056f830 {
extern "C" void* FUN_140d89690(void* self, void* out);
extern "C" void FUN_140573c90(void* self, void* out, uint32_t value);

struct Cls_14056f830 {
    uint8_t unk00[0x220];
};

extern "C" void FUN_14056f830(Cls_14056f830* self, void* arg)
{
    void* out;
    uint32_t value = *static_cast<uint32_t*>(FUN_140d89690(arg, &out));
    struct {
        uint32_t value;
        uint32_t pad04;
        void* ptr;
    } local;
    local.value = value;
    local.ptr = self;
    FUN_140573c90(reinterpret_cast<uint8_t*>(arg) + 0x220, &local, value);
}
}   // namespace f4m_14056f830

// @f4 0x14056f8b0
namespace f4m_14056f8b0 {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef_14056f8b0
{
    void* item;
    unsigned int id;
};

struct Holder_14056f8b0
{
    char unk00[0x10];
    CompiledRef_14056f8b0 ref;
};

// The game's own type descriptors: TESForm (the source type) and SpellItem (the target).
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436cec50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* FUN_140152c90(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void FUN_14056f8b0(Holder_14056f8b0* a_self, TESForm* a_form)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = a_form->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = (void*)FUN_142936c62(FUN_140152c90(id), 0,
                                               (const void*)DAT_1436cb140,
                                               (const void*)DAT_1436cec50, 0);
        if (a_self->ref.item == nullptr) {
            a_form->vt1c8();
        }
    }
}
}   // namespace f4m_14056f8b0

// @f4 0x14056f940
namespace f4m_14056f940 {
// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_DATA = 0x41544144,
    CHUNK_PRKF = 0x464b5250
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown14056f940Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown14056f940FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown14056f940FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown14056f940Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

class SpellItem;

// A perk entry.  src: PC_PDB_2019 BGSPerkEntry
class BGSPerkEntry {
public:
    virtual bool Load(TESFile* apFile);

    uint8_t cRank;
    uint8_t cPriority;
};

// A perk entry that grants an ability.  src: PC_PDB_2019 BGSAbilityPerkEntry
class BGSAbilityPerkEntry : public BGSPerkEntry {
public:
    virtual bool Load(TESFile* apFile);

    SpellItem* pAbility;
};

// Reads the entry's chunks up to the end-of-entry marker: the ability's form ID, resolved later.
// src: PC_PDB_2019 0x14056f940
bool BGSAbilityPerkEntry::Load(TESFile* apFile)
{
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_DATA: {
            if (apFile->m_actualChunkSize != 4) {
                return false;
            }
            uint32_t iabilityID = 0;
            apFile->GetChunkData(&iabilityID, 4);
            pAbility = reinterpret_cast<SpellItem*>(static_cast<uintptr_t>(iabilityID));
            break;
        }
        case CHUNK_PRKF:
            return true;
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_14056f940

// @f4 0x14056f9f0
namespace f4m_14056f9f0 {
struct Object_14056f9f0;
struct Object2_14056f9f0;
struct Object3_14056f9f0;

struct Object_14056f9f0
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2_14056f9f0
{
    uint8_t pad0[0x220];
    unsigned char m220; // +0x220
};

struct Object3_14056f9f0
{
    int m0; // +0x0
};

struct StackObj20_14056f9f0
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_140573c90(void*, void*, int);
Object3_14056f9f0* FUN_140d89690(void*, void*);
void FUN_140e10890(void*, void*);

void FUN_14056f9f0(Object_14056f9f0* apArg1, Object2_14056f9f0* apArg2)
{
    __int64 tmp;
    StackObj20_14056f9f0 tmp2;
    if (apArg1->m10 != 0)
    {
        FUN_140e10890(apArg2, apArg1->m10);
        int value = (FUN_140d89690(apArg2, &tmp))->m0;
        tmp2.m8 = apArg1;
        tmp2.m0 = value;
        FUN_140573c90(&apArg2->m220, &tmp2, value);
    }
}
}   // namespace f4m_14056f9f0

// @f4 0x14056fa50
namespace f4m_14056fa50 {
// src: PC_PDB_2019 0x14056fa50

class Actor;
class SpellItem;
class BGSAbilityPerkEntry;

void FUN_140e10a60(Actor* apActor, SpellItem* apSpell);
uint32_t* FUN_140d89690(Actor* apActor, uint32_t* apOut);
void FUN_140573c90(void* apSource, void* apEvent);

struct PerkEntryUpdatedEvent {
    uint32_t handle;
    BGSAbilityPerkEntry* entry;
};

class BGSAbilityPerkEntry {
public:
    virtual void RemovePerkEntry(Actor* apActor);

    char pad_08[8];
    SpellItem* pAbility; // +0x10
};

void BGSAbilityPerkEntry::RemovePerkEntry(Actor* apActor) {
    if (pAbility) {
        FUN_140e10a60(apActor, pAbility);
        uint32_t tmp;
        PerkEntryUpdatedEvent evt;
        evt.handle = *FUN_140d89690(apActor, &tmp);
        evt.entry = this;
        FUN_140573c90(reinterpret_cast<char*>(apActor) + 0x220, &evt);
    }
}
}   // namespace f4m_14056fa50

// @f4 0x14056fae0
namespace f4m_14056fae0 {
extern void* DAT_142cb6258[];
extern void* DAT_142cb6108[];
void FUN_14056fe60(void* apThis);

void FUN_14056fae0(void** apThis)
{
	*apThis = DAT_142cb6258;
	FUN_14056fe60(apThis);
	*apThis = DAT_142cb6108;
}
}   // namespace f4m_14056fae0

// @f4 0x14056fe60
namespace f4m_14056fe60 {
// src: PC_PDB_2019 0x14056fe60
// BGSEntryPointPerkEntry::ClearData  --  virtual function slot 5
struct TESCondition {
    void* unused;
    ~TESCondition();
};

class MemoryManager {
    friend class BGSEntryPointPerkEntry;
public:
    void Deallocate(void* block, bool release);
protected:
    static void UpdateInitState(char* context, unsigned int* state);
};

struct BGSEntryPointFunctionData {
    virtual ~BGSEntryPointFunctionData();
};

struct EntryPointPerkEntryData {
    unsigned char bytes[8];
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class BGSEntryPointPerkEntry {
public:
    virtual void ClearData();
private:
    char base[8];
    EntryPointPerkEntryData Data;
    BGSEntryPointFunctionData* pFunctionData;
    TESCondition* pConditionsArray;
    void* pParent;
};

void BGSEntryPointPerkEntry::ClearData()
{
    if (pConditionsArray) {
        TESCondition* conditions = pConditionsArray;
        char* block = reinterpret_cast<char*>(conditions) - 8;
        int count = *reinterpret_cast<int*>(block);
        TESCondition* item = conditions + count;
        while (--count >= 0)
            (--item)->~TESCondition();

        if (DAT_1438cce00 != 2u)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

        DAT_1438cc980.Deallocate(block, false);
    }

    if (pFunctionData)
        delete pFunctionData;

    Data.bytes[0] = 0;
    Data.bytes[1] = 0;
    Data.bytes[2] = 0;
    pConditionsArray = nullptr;
    pFunctionData = nullptr;
}
}   // namespace f4m_14056fe60

// @f4 0x14056ff20
namespace f4m_14056ff20 {
// A perk-entry effect object.  src: reasoned name
class Effect
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00
    virtual void Unused1();                     // 0x08
    virtual void Apply(void* pArg);             // 0x10
    virtual void Unused3();                     // 0x18
    virtual Effect* Clone(bool bFlag);          // 0x20
};

// One per-entry data item.  src: reasoned name
struct EntryData
{
    void* m_pValue;  // 0x00
};

// The perk entry point.  src: RTTI owner (BGSEntryPointPerkEntry)
class BGSEntryPointPerkEntry
{
public:
    virtual void Unused0();      // 0x00
    virtual bool ShouldRun();    // 0x08

    uint8_t m_auUnk008[0x0a];    // 0x08
    uint8_t m_uiCount;           // 0x12
    uint8_t m_auUnk013[0x05];    // 0x13
    Effect* m_pEffect;           // 0x18
    EntryData* m_pData;          // 0x20
};

// Applies the per-entry data and runs the effect.  src: reasoned name
extern "C" void FUN_14072aae0(EntryData* pData, void* pArg);

// Runs the perk entry point.  src: reasoned name
void FUN_14056ff20(BGSEntryPointPerkEntry* pThis, void* pArg)
{
    for (uint32_t i = 0; i < pThis->m_uiCount; ++i)
        FUN_14072aae0(&pThis->m_pData[i], pArg);
    if (pThis->m_pEffect != NULL)
    {
        Effect* pNew = pThis->m_pEffect->Clone(pThis->ShouldRun());
        if (pNew != NULL)
        {
            if (pThis->m_pEffect != NULL)
                pThis->m_pEffect->DeleteThis(1);
            pThis->m_pEffect = pNew;
        }
        pThis->m_pEffect->Apply(pArg);
    }
}
}   // namespace f4m_14056ff20
