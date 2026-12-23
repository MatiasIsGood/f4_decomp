// src/f4staging/f4blk_1402c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "TESForm.h"

// @f4 0x1402c1150
namespace f4m_1402c1150 {
// The array member: allocator at 0, base at 0x10.  src: reasoned name
struct ArrayMember
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The object holding the array at 0x68.  src: reasoned name
struct Owner
{
    char pad000[0x68];
    ArrayMember m_array;  // 0x68
};

// Releases the array's block and clears its size.
// src: reasoned name
void FUN_1402c1150(Owner* self)
{
    ArrayMember* array = &self->m_array;
    if (array->alloc.data != NULL)
    {
        array->alloc.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_1402c1150

// @f4 0x1402c1180
namespace f4m_1402c1180 {
class TESTopic;
class BGSKeyword;
class BGSSoundOutput;

// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class DialogueTargetIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    void FUN_140597760(const BGSSceneAction& other);              // BGSSceneAction::Copy (slot 5), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    virtual void Copy(const BGSSceneActionConversationBase& other); // slot 5

    void FUN_1402c1220(DialogueTargetIDArray& targets) const;     // copies the dialogue target IDs into targets

    TESTopic* m_topics[4];                  // 20 PTOP NTOP NETO QTOP
    BGSKeyword* m_keywords[4];              // 40 VENC PLVD JOUT DALC
    BGSSoundOutput* m_soundOutput;          // 60 ONAM
    DialogueTargetIDArray m_dialogueTargets; // 68 DTID
};

// src: reasoned name (vtable slot 5 of BGSSceneActionConversationBase: copies another action's data)
void BGSSceneActionConversationBase::Copy(const BGSSceneActionConversationBase& other)
{
    FUN_140597760(other);
    for (uint32_t i = 0; i < 4; ++i) {
        m_topics[i] = other.m_topics[i];
        m_keywords[i] = other.m_keywords[i];
    }
    m_dialogueTargets.Clear();
    other.FUN_1402c1220(m_dialogueTargets);
    m_soundOutput = other.m_soundOutput;
}
}   // namespace f4m_1402c1180

// @f4 0x1402c1220
namespace f4m_1402c1220 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402c1220Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x1402c1220 (parameter type)
class Unknown1402c1220Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown1402c1220Functor functor;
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

// The shared part of the scene's dialogue actions.  src: PC_PDB_2019 BGSSceneActionConversationBase
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    void CopyHeadTrackArray(Unknown1402c1220Array& aiCopyTo);

    TESTopic* pResponseTopicsA[4];
    BGSKeyword* pResponseSubtypeKeywordsA[4];
    BGSSoundOutput* pOutputModel;
    Unknown1402c1220Array iHeadTrackTargetA;
    uint32_t iHeadTargetValue;
    float fHeadTrackChangeTimer;
    TESTopic* pCurrentTopic;
};

// src: PC_PDB_2019 0x1402c1220
void BGSSceneActionConversationBase::CopyHeadTrackArray(Unknown1402c1220Array& aiCopyTo)
{
    for (uint32_t i = 0; i < iHeadTrackTargetA.size; ++i) {
        uint32_t* items = static_cast<uint32_t*>(iHeadTrackTargetA.data);
        aiCopyTo.Add(items[i]);
    }
}
}   // namespace f4m_1402c1220

// @f4 0x1402c12d0
namespace f4m_1402c12d0 {
// stand-in: ObjectRefHandle (a reference handle)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

extern uint32_t DAT_1438cce04;          // the invalid handle

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

class TESBoundObject;

class TESFurniture {
public:
    bool QMustExitToTalk();
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
    BSHandleRefObject m_handleRefObject; // 20
    uint8_t pad30[0xe0 - 0x30];
    TESBoundObject* m_baseForm;         // e0
};

class AIProcess {
public:
    ObjectRefHandle FUN_140e753a0();    // handle of the occupied furniture
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t padf0[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
};

bool FUN_14000ac90(const ObjectRefHandle& handle, TESObjectREFR*& ref);  // looks up a reference by handle (adds a reference)

inline TESObjectREFR* LookupReference(const ObjectRefHandle& handle)
{
    TESObjectREFR* ref = 0;
    FUN_14000ac90(handle, ref);
    return ref;
}

class TESQuest {
public:
    ObjectRefHandle FUN_1405dcf60(uint32_t aliasID);              // handle of the reference filling the alias
};

class BGSScene {
public:
    uint8_t pad00[0xa8];
    TESQuest* m_parentQuest;            // a8
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    uint32_t m_actorID;     // 08 ALID
    uint8_t pad0c[0x10 - 0x0c];
    uint32_t m_flags;       // 10 FNAM
    uint8_t pad14[0x20 - 0x14];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool ShouldFaceTarget(BGSScene* scene);
};

// src: reasoned name (vtable slot 7 of BGSSceneActionConversationBase: the face-target flag 0x8000, cleared when the actor sits in furniture it need not leave to talk)
bool BGSSceneActionConversationBase::ShouldFaceTarget(BGSScene* scene)
{
    bool result = false;
    if (m_flags & 0x8000)
        result = true;
    if (scene) {
        TESObjectREFR* ref = LookupReference(scene->m_parentQuest->FUN_1405dcf60(m_actorID));
        if (ref) {
            Actor* actor = ref->m_formType == 0x41 ? (Actor*)ref : 0;
            if (actor && actor->m_currentProcess && actor->m_currentProcess->FUN_140e753a0().m_handle != DAT_1438cce04) {
                TESObjectREFR* furniture = LookupReference(actor->m_currentProcess->FUN_140e753a0());
                if (!((TESFurniture*)furniture->m_baseForm)->QMustExitToTalk())
                    result = false;
                furniture->m_handleRefObject.DecRefHandle();
            }
            ref->m_handleRefObject.DecRefHandle();
        }
    }
    return result;
}
}   // namespace f4m_1402c12d0

// @f4 0x1402c1580
namespace f4m_1402c1580 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c1580(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1402c1580

// @f4 0x1402c15b0
namespace f4m_1402c15b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c15b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1402c15b0

// @f4 0x1402c15e0
namespace f4m_1402c15e0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c15e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c15e0

// @f4 0x1402c1660
namespace f4m_1402c1660 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c1660(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c1660

// @f4 0x1402c16f0
namespace f4m_1402c16f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c16f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c16f0

// @f4 0x1402c1740
namespace f4m_1402c1740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c1740(ManagedObject* const& object)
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
}   // namespace f4m_1402c1740

// @f4 0x1402c17c0
namespace f4m_1402c17c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402c17c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c17c0

// @f4 0x1402c17e0
namespace f4m_1402c17e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1402c17e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c17e0

// @f4 0x1402c1850
namespace f4m_1402c1850 {
class TESForm;
class FormEntryArray;

struct FormEntry1402c1850 {
    TESForm* form;
};

struct FormTypeCollector1402c1850 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1402c1850* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c1850(FormTypeCollector1402c1850* collector, const FormEntry1402c1850& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402c1850

// @f4 0x1402c1890
namespace f4m_1402c1890 {
void FUN_1400115b0(void* apArg1);

int FUN_1402c1890(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1402c1890

// @f4 0x1402c18d0
namespace f4m_1402c18d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1402c18d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402c18d0

// @f4 0x1402c1900
namespace f4m_1402c1900 {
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
bool ScatterTable64_Remove_1402c1900(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1402c1900

// @f4 0x1402c19f0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundOutput_DEFINED")
namespace f4m_1402c19f0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundOutput_DEFINED
#define F4_FORM_REFERENCE_BGSSoundOutput_DEFINED
class BGSSoundOutput : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402c19f0(FormReference<BGSSoundOutput>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSSoundOutput*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402c19f0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundOutput_DEFINED")

// @f4 0x1402c1a70
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESTopic_DEFINED")
namespace f4m_1402c1a70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESTopic_DEFINED
#define F4_FORM_REFERENCE_TESTopic_DEFINED
class TESTopic : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402c1a70(FormReference<TESTopic>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESTopic*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402c1a70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESTopic_DEFINED")

// @f4 0x1402c1af0
namespace f4m_1402c1af0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1402c2070(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool FUN_1402c1af0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = FUN_1402c2070(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_1402c1af0

// @f4 0x1402c1c70
namespace f4m_1402c1c70 {
extern bool FUN_1402c1af0(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_1402c2270(void* table);

void FUN_1402c1c70(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_1402c1af0(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_1402c2270(table);
    }
}
}   // namespace f4m_1402c1c70

// @f4 0x1402c1da0
namespace f4m_1402c1da0 {
extern "C" void* DAT_142c6b658[];
extern "C" void FUN_141b10fc0(void* p);
extern "C" void FUN_141b11250(void* p);

struct _1402c1da0_Arr {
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

struct _1402c1da0_ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    _1402c1da0_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_1402c1da0_ExtraObj();
};

_1402c1da0_ExtraObj::~_1402c1da0_ExtraObj() {
    arr.Clear();
    FUN_141b10fc0(&arr.base);
    FUN_141b11250(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_1402c1da0

// @f4 0x1402c1e00
namespace f4m_1402c1e00 {
// src: RTTI
class BGSSoundOutput : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundOutput.
BGSSoundOutput* FUN_1402c1e00(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSSoundOutput*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402c1e00

// @f4 0x1402c1e30
namespace f4m_1402c1e30 {
// src: RTTI
class TESTopic : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESTopic.
TESTopic* FUN_1402c1e30(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESTopic*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402c1e30

// @f4 0x1402c1e70
namespace f4m_1402c1e70 {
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

// BSTScatterTableEntry<TESTopic*, BGSScene*>: one slot of the hash table.
struct TESTopicBGSSceneEntry {
    void* key;
    void* value;
    TESTopicBGSSceneEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESTopicBGSSceneEntry* FUN_1402c1e70(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESTopicBGSSceneEntry* TESTopicBGSSceneEntry::FUN_1402c1e70(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402c1e70

// @f4 0x1402c1ec0
namespace f4m_1402c1ec0 {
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
void* FUN_1402c1ec0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1402c1ec0

// @f4 0x1402c1f10
namespace f4m_1402c1f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1402c1f10(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        FUN_141b111f0(&apArg1->m68, apArg2);
        apArg1->m78 = 0;
    }
    FUN_141b10fc0(&apArg1->m78);
    FUN_141b11250(&apArg1->m68);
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
}   // namespace f4m_1402c1f10

// @f4 0x1402c1fa0
namespace f4m_1402c1fa0 {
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

// BSTScatterTableEntry<TESTopic*, BGSScene*>: one slot of the hash table.
struct TESTopicBGSSceneEntry {
    void* key;
    void* value;
    TESTopicBGSSceneEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic*, BGSScene*>>
struct TESTopicBGSSceneEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402c1fa0(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESTopicBGSSceneEntryAllocator::FUN_1402c1fa0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESTopicBGSSceneEntry), 0, false);
}
}   // namespace f4m_1402c1fa0
