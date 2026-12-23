// src/f4staging/f4blk_140590000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140598010
namespace f4m_140598010 {
extern "C" void* DAT_142c6b658[];
extern "C" void FUN_141b10fc0(void* p);
extern "C" void FUN_141b11250(void* p);

struct _140598010_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140598010_ExtraObj {
    void* vtbl;
    uint64_t pad08[4];
    _140598010_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140598010_ExtraObj();
};

_140598010_ExtraObj::~_140598010_ExtraObj() {
    arr.Clear();
    FUN_141b10fc0(&arr.base);
    FUN_141b11250(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_140598010

// @f4 0x140598080
namespace f4m_140598080 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct LinkedObject
{
    void* dispatchTable;
    void* owner;
    void* link;

    LinkedObject* FUN_140598080(uint32_t deleteFlags);
};

LinkedObject* LinkedObject::FUN_140598080(uint32_t deleteFlags)
{
    link = 0;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140598080

// @f4 0x1405980d0
namespace f4m_1405980d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140597e90(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405980d0(void* object, uint32_t flags)
{
    FUN_140597e90(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405980d0

// @f4 0x140598130
namespace f4m_140598130 {
// Unnamed engine helpers called by this routine.
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);

// Engine globals: the base-class vtable and the scene-action registration lists.
extern "C" {
extern void* DAT_142c6b658;   // src: RTTI, BGSSceneAction vtable
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct BGSSceneActionNPCResponseDialogue {
    void* vtable;                       // +0x00
    uint8_t reserved[0x60];             // +0x08
    BSTArrayHeapAllocator items;        // +0x68
    uint32_t count;                     // +0x78
};

void* FUN_140598130(BGSSceneActionNPCResponseDialogue* self, uint32_t flags) {
    if (self->items.data) {
        self->items.Deallocate();
        self->count = 0;
    }
    FUN_141b10fc0(&self->count);
    FUN_141b11250(&self->items);
    self->vtable = &DAT_142c6b658;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140598130

// @f4 0x1405981c0
namespace f4m_1405981c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1405981c0(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        FUN_141b111f0(&apArg1->m28, apArg2);
        apArg1->m38 = 0;
    }
    FUN_141b10fc0(&apArg1->m38);
    FUN_141b11250(&apArg1->m28);
    apArg1->m0 = DAT_142c6b658;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1405981c0

// @f4 0x140598250
namespace f4m_140598250 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6b658;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140598250(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6b658;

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
}   // namespace f4m_140598250

// @f4 0x1405982d0
namespace f4m_1405982d0 {
struct UnkTable_1405982d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405982d0
{
    uint64_t unk00;
    UnkTable_1405982d0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140597c40(UnkTable_1405982d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1405982d0(UnkOwner_1405982d0* owner, uint64_t* key)
{
    UnkTable_1405982d0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140597c40(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405982d0

// @f4 0x140598320
namespace f4m_140598320 {
uintptr_t FUN_140597c40(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140598320(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140597c40(self, a, b, c, scratch);
}
}   // namespace f4m_140598320

// @f4 0x140598340
namespace f4m_140598340 {
struct HashMap_140598340
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140597c40(HashMap_140598340* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140598340(HashMap_140598340* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140597c40(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140598340

// @f4 0x140598410
namespace f4m_140598410 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140598410(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140598410

// @f4 0x140598460
namespace f4m_140598460 {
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

bool FUN_140598460(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140598460

// @f4 0x1405984b0
namespace f4m_1405984b0 {
enum ChunkID
{
    CHUNK_HTID = 0x44495448,
    CHUNK_VENC = 0x434E4556,
    CHUNK_DATA = 0x41544144,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_DMIN = 0x4E494D44,
    CHUNK_CRIS = 0x53495243,
    CHUNK_DMAX = 0x58414D44,
};

class TESFile
{
public:
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool FUN_140131730();                                         // moves to the next chunk
    bool FUN_1401317f0(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);            // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

class TESForm;

// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class HeadTrackingIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void FUN_1400dd160(uint32_t count);                           // resizes the array to count elements

    uint32_t* data_() const { return static_cast<uint32_t*>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool FUN_1405975e0(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool Load(TESFile* file);                             // slot 1

    void FUN_14059b6d0(float value);                              // CRIS first value
    void FUN_14059b580(float value);                              // CRIS second value

    TESForm* m_topic;                   // 20 DATA
    float m_maxDistance;                // 28 DMAX
    float m_minDistance;                // 2c DMIN
    HeadTrackingIDArray m_headTrackIDs; // 30 HTID
    uint64_t unk48;                     // 48
    TESForm* m_pnam;                    // 50 PNAM
    TESForm* m_venc;                    // 58 VENC
    TESForm* m_onam;                    // 60 ONAM
};

// src: RTTI (vtable slot 1 of BGSSceneActionDialogue)
bool BGSSceneActionDialogue::Load(TESFile* file)
{
    bool result = FUN_1405975e0(file);
    bool done = false;
    while (!done && result) {
        file->FUN_140131730();
        switch (file->FUN_1401316e0()) {
        case CHUNK_ANAM:
            done = true;
            break;
        case CHUNK_DATA: {
            uint32_t formID = 0;
            result = file->FUN_1401317f0(&formID, 4);
            m_topic = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_HTID: {
            const uint32_t count = file->m_chunkSize >> 2;
            if (count) {
                ScrapBuffer buffer;
                buffer.FUN_141b0ecc0(count * sizeof(uint32_t), 8);
                uint32_t* ids = (uint32_t*)buffer.m_data;
                file->FUN_1401317f0(ids, count * sizeof(uint32_t));
                m_headTrackIDs.FUN_1400dd160(count);
                for (uint32_t i = 0; i < count; ++i)
                    m_headTrackIDs.data_()[i] = ids[i];
                buffer.FUN_141b0ed40();
            }
            break;
        }
        case CHUNK_VENC: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_venc = (TESForm*)(uintptr_t)(formID == 2 ? 0 : formID);
            break;
        }
        case CHUNK_ONAM: {
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, 4))
                m_onam = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_pnam = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DMIN:
            file->FUN_1401317f0(&m_minDistance, 4);
            break;
        case CHUNK_DMAX:
            file->FUN_1401317f0(&m_maxDistance, 4);
            break;
        case CHUNK_CRIS: {
            float values[2] = { 0.0f, 0.0f };
            file->FUN_1401317f0(values, sizeof(values));
            if (values[0] > 0.0f) {
                FUN_14059b6d0(values[0]);
                FUN_14059b580(values[1]);
            }
            break;
        }
        }
    }
    return result;
}
}   // namespace f4m_1405984b0

// @f4 0x140598740
namespace f4m_140598740 {
// src: RTTI .?AVBGSSoundOutput@@ (a TESForm)
class BGSSoundOutput : public TESForm {
};

// src: RTTI .?AVBGSKeyword@@ (a TESForm)
class BGSKeyword : public TESForm {
};

// A topic as this code reads it: its type at +0x1A and its quest at +0x40.
struct A8740Topic {
    char unk00[0x1A];        // 00
    uint8_t formType;        // 1A
    char unk1B[0x25];        // 1B
    void* quest;             // 40
};

// The quest the action belongs to: its owner at +0xA8.
struct A8740Quest {
    char unk00[0xA8];        // 00
    void* owner;             // A8
};

// A dialogue scene action as this fixup reads it: form ids until they are resolved.
struct A8740Action {
    char unk00[0x20];             // 00
    A8740Topic* topic;            // 20
    char unk28[0x28];             // 28
    BGSKeyword* keyword2;         // 50
    BGSKeyword* keyword1;         // 58
    BGSSoundOutput* sound;        // 60
};

void FUN_140597710(A8740Action* action, A8740Quest* quest);   // the base action's fixup
void* FUN_140153690(A8740Quest* form, int32_t unk);            // the form's id map
void FUN_1401549f0(uint32_t* formID, void* map);               // remaps a form id
TESForm* FUN_140152c90(uint32_t formID);                       // looks a form up
void FUN_1402c26e0(A8740Topic* topic, A8740Quest* quest);      // attaches the topic to the quest

// Resolves a stored form id to a form of the wanted kind (NULL for none or another kind).
template <class T>
__forceinline T* A8740Resolve(A8740Quest* quest, uint32_t& formID)
{
    FUN_1401549f0(&formID, FUN_140153690(quest, -1));
    return dynamic_cast<T*>(FUN_140152c90(formID));
}

// src: reasoned name (a dialogue scene action's fixup after loading; the real name is not known yet).
// Resolves the topic (type 0x4E, attached to the quest), the sound output and the two keywords from their ids.
void FUN_140598740(A8740Action* action, A8740Quest* quest)
{
    FUN_140597710(action, quest);
    uint32_t topicID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->topic));
    FUN_1401549f0(&topicID, FUN_140153690(quest, -1));
    if (topicID) {
        A8740Topic* topic = reinterpret_cast<A8740Topic*>(FUN_140152c90(topicID));
        if (topic && topic->formType == 0x4E) {
            action->topic = topic;
            topic->quest = quest->owner;
            FUN_1402c26e0(action->topic, quest);
        } else {
            action->topic = NULL;
        }
    }
    BGSSoundOutput* sound = action->sound;
    uint32_t formID;
    if (sound) {
        formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sound));
        if (formID && quest) {
            sound = A8740Resolve<BGSSoundOutput>(quest, formID);
        }
        action->sound = sound;
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->keyword1));
    if (formID && quest) {
        action->keyword1 = A8740Resolve<BGSKeyword>(quest, formID);
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->keyword2));
    if (formID && quest) {
        action->keyword2 = A8740Resolve<BGSKeyword>(quest, formID);
    }
    action->sound = sound;
}
}   // namespace f4m_140598740

// @f4 0x1405988d0
namespace f4m_1405988d0 {
// One registered buffer slot: its heap block, its allocator state and a live flag.
struct TrackedSlot {
    void* block;
    void* allocator;
    uint64_t liveFlag;
};

extern "C" {
extern TrackedSlot* DAT_1437149a0;
extern uint64_t DAT_143714984;
extern uint32_t DAT_14371498c;
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_14059b180(TrackedSlot* slot, void* allocator);
void FUN_141b0f450(void* destination, void* state);
void FUN_141b0f2e0(void* destination, void* source, void* unused);
}

// Releases every registered buffer slot and resets the tracking globals.
void FUN_1405988d0()
{
    TrackedSlot* slot = DAT_1437149a0;
    if (slot == 0)
        goto finish;

    {
        unsigned int remaining = (unsigned int)DAT_143714984;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->liveFlag != 0) {
                    FUN_14059b180(slot, &slot->allocator);
                    slot->liveFlag = 0;
                }
                ++slot;
            } while (remaining != 0);
            slot = DAT_1437149a0;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, slot, 0);
        DAT_1437149a0 = 0;
    }

finish:
    DAT_143714984 = 0;
    DAT_14371498c = 0;
}
}   // namespace f4m_1405988d0

// @f4 0x140598980
namespace f4m_140598980 {
class BGSSceneAction {
public:
    virtual void Copy(BGSSceneAction* source);

    void* subject;
    uint32_t actionKind;
    uint32_t actionFlags;
    void* scene;
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    uint32_t size;
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
    void FUN_140598980(BGSSceneActionDialogue* source);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator>& array);
    float GetMaxDialogueFOV() const;
    void SetMaxDialogueFOV(float value);
    float GetFOVChangeRate() const;
    void SetFOVChangeRate(float value);

    void* dialogueTarget;                                             // 0x20
    uint32_t startFrame;                                              // 0x28
    uint32_t endFrame;                                                // 0x2c
    BSTArray<unsigned int, BSTArrayHeapAllocator> headTracks;         // 0x30
    uint32_t dialogueFlags;                                           // 0x48
    uint32_t trackFlags;                                              // 0x4c
    void* cameraHandle;                                               // 0x50
    void* cameraRef;                                                  // 0x58
    void* targetRef;                                                  // 0x60
};

void BGSSceneActionDialogue::FUN_140598980(BGSSceneActionDialogue* source)
{
    BGSSceneAction::Copy(source);
    this->dialogueTarget = source->dialogueTarget;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* tracks = &this->headTracks;
    if (tracks->data != 0) {
        tracks->Deallocate();
        tracks->size = 0;
    }
    source->CopyHeadTrackArray(*tracks);
    this->startFrame = source->startFrame;
    this->endFrame = source->endFrame;
    this->cameraHandle = source->cameraHandle;
    this->SetMaxDialogueFOV(source->GetMaxDialogueFOV());
    this->SetFOVChangeRate(source->GetFOVChangeRate());
    this->cameraRef = source->cameraRef;
    this->targetRef = source->targetRef;
}
}   // namespace f4m_140598980

// @f4 0x140598a30
namespace f4m_140598a30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140598a30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140598a30 (parameter type)
class Unknown140598a30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown140598a30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

class TESTopic;
class BGSKeyword;
class BGSSoundOutput;

// One action of a scene.  src: PC_PDB_2019 BGSSceneAction
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

class BSInputEnableLayer;

// A scene action in which an actor speaks a topic.  src: PC_PDB_2019 BGSSceneActionDialogue
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    void CopyHeadTrackArray(Unknown140598a30Array& aiCopyTo);

    TESTopic* pTopic;
    float fMaxLoopTime;
    float fMinLoopTime;
    Unknown140598a30Array iHeadTrackTargetA;
    float fCurrentLoopTimer;
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    BSInputEnableLayer* pInputLayer;
    uint32_t iHeadTargetValue;
    float fHeadTrackChangeTimer;
};

// src: PC_PDB_2019 0x140598a30
void BGSSceneActionDialogue::CopyHeadTrackArray(Unknown140598a30Array& aiCopyTo)
{
    for (uint32_t i = 0; i < iHeadTrackTargetA.size; ++i) {
        uint32_t* items = static_cast<uint32_t*>(iHeadTrackTargetA.data);
        aiCopyTo.Add(items[i]);
    }
}
}   // namespace f4m_140598a30

// @f4 0x140598ae0
namespace f4m_140598ae0 {
struct FUN_140598ae0_Array
{
    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
    BSTArrayHeapAllocator allocator; // +0x00
    BSTArrayBase          base;      // +0x10 (size)
};

// Reasoned: frees the array at 0x30 and empties it.
struct FUN_140598ae0_Object
{
    void FUN_140598ae0();

    uint8_t             unk00[0x30];
    FUN_140598ae0_Array array; // 0x30
};

void FUN_140598ae0_Object::FUN_140598ae0()
{
    array.Free();
}
}   // namespace f4m_140598ae0

// @f4 0x140598b10
namespace f4m_140598b10 {
class BGSSceneActionDialogue;

int FUN_140598b10(const BGSSceneActionDialogue*)
{
    return 0;
}
}   // namespace f4m_140598b10

// @f4 0x140598b20
namespace f4m_140598b20 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt12By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[9]) & 0x1;
}
}   // namespace f4m_140598b20
