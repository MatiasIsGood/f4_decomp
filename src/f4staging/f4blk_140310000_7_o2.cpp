// src/f4staging/f4blk_140310000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140317050
namespace f4m_140317050 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140317050(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140317050

// @f4 0x1403170e0
namespace f4m_1403170e0 {
// Table of callbacks indexed by the dispatch code stored in the event argument.
extern "C" {
extern void* DAT_1436e33e8[];
}

// The reference carries its kind byte at +0xc2; only kind 42 (and 0 / absent)
// are allowed through to the dispatch logic.
struct RefData {
    char pad[0xc2];
    uint8_t kind;
};

// Holds the dispatch code at +8.
struct DispatchArgs {
    char pad[8];
    uint32_t code;
};

// A pair of indirect pointers used as the callback's first and third arguments.
struct CallbackTargets {
    void** first;
    void** second;
};

typedef void (*Callback)(void* first, void* middle, void* third, void* extra);

// Routes an event to the registered callback for its dispatch code.
// Returns 1 after dispatch (or when the event is filtered out).
extern "C" int FUN_1403170e0(CallbackTargets* targets, RefData* ref, DispatchArgs* args, void* extra)
{
    if (ref) {
        uint8_t kind = ref->kind;
        if (kind && kind != 0x2a)
            return 1;
    }

    uint32_t code = args->code & 0x7ff;
    if (code < 1) {
        Callback callback = (Callback)DAT_1436e33e8[(uintptr_t)code * 6];
        if (callback) {
            void* third = *targets->second;
            void* first = *targets->first;
            callback(first, args, third, extra);
        }
    }
    return 1;
}
}   // namespace f4m_1403170e0

// @f4 0x140317190
namespace f4m_140317190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140317190(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140317190

// @f4 0x1403171e0
namespace f4m_1403171e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403171e0(ManagedObject* const& object)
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
}   // namespace f4m_1403171e0

// @f4 0x140317260
namespace f4m_140317260 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140317260(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140317260

// @f4 0x140317280
namespace f4m_140317280 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140317280(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140317280

// @f4 0x1403172b0
namespace f4m_1403172b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403172b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403172b0

// @f4 0x140317300
namespace f4m_140317300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140317300(ManagedObject* const& object)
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
}   // namespace f4m_140317300

// @f4 0x1403173c0
namespace f4m_1403173c0 {
class TESForm;
class FormEntryArray;

struct FormEntry1403173c0 {
    TESForm* form;
};

struct FormTypeCollector1403173c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1403173c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1403173c0(FormTypeCollector1403173c0* collector, const FormEntry1403173c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1403173c0

// @f4 0x140317400
namespace f4m_140317400 {
void FUN_1400115b0(void* apArg1);

int FUN_140317400(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140317400

// @f4 0x140317450
namespace f4m_140317450 {
// addr: 0x140317450
// src: public symbol TESFurniture lambda operator(), PC_PDB_2019 0x140317450

struct ConditionTarget_140317450;
struct ConditionSubject_140317450;

struct ConditionItem_140317450
{
    void* pData;
    uint32_t uiFunctionIndex : 11;
    uint32_t uiKind : 2;
};

struct ConditionForm_140317450
{
    uint8_t aucHeader[0xc2];
    uint8_t ucType;
};

typedef void (*ConditionCallback_140317450)(ConditionTarget_140317450* apTarget, ConditionItem_140317450* apItem, ConditionSubject_140317450* apSubject, bool abFlag);

struct ConditionFunctionEntry_140317450
{
    ConditionCallback_140317450 pCallback;
    const char* pName;
    uint64_t auiUnused[4];
};

extern ConditionFunctionEntry_140317450 DAT_1436e33e8[1];

struct ConditionContext_140317450
{
    ConditionTarget_140317450** ppTarget;
    ConditionSubject_140317450** ppSubject;
};

struct ConditionVisitor_140317450
{
    uint32_t* puiMode;
    bool* pbSawKindOne;
    bool* pbSawKindTwo;
    ConditionContext_140317450* pContext;
    ConditionForm_140317450** ppForm;
    bool* pbFlag;

    int32_t FUN_140317450(ConditionItem_140317450* apItem);
};

int32_t ConditionVisitor_140317450::FUN_140317450(ConditionItem_140317450* apItem)
{
    if (*puiMode != 3)
    {
        uint32_t kind = apItem->uiKind;
        if (kind == 1)
            *pbSawKindOne = true;
        else if (kind == 2)
            *pbSawKindTwo = true;
    }
    uint32_t mode = *puiMode;
    if (mode == 3 || apItem->uiKind == mode)
    {
        bool flag = *pbFlag;
        ConditionForm_140317450* form = *ppForm;
        ConditionContext_140317450* context = pContext;
        if (!form || !form->ucType || form->ucType == 0x2a)
        {
            uint32_t index = apItem->uiFunctionIndex;
            if (index < 1)
            {
                ConditionCallback_140317450 callback = DAT_1436e33e8[index].pCallback;
                if (callback)
                    callback(*context->ppTarget, apItem, *context->ppSubject, flag);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140317450

// @f4 0x1403175f0
namespace f4m_1403175f0 {
struct CategorizedEntry {
    uint8_t unknown00[0x88];
    uint8_t children[0x3d];
    uint8_t category;
};

struct CategorizedEntryVisitor {
    const bool* filterByCategory;
    const uint8_t* category;
    CategorizedEntry** currentEntry;
    bool* currentFlag;
    void* context;

    uint32_t Visit(CategorizedEntry* entry, void* unused, bool flag);
};

void FUN_140318200(void* children, void* context);

// src: reasoned name (visits each entry, optionally only those of one category, with the current entry published)
uint32_t CategorizedEntryVisitor::Visit(CategorizedEntry* entry, void* unused, bool flag)
{
    if (!*filterByCategory || entry->category == *category) {
        *currentEntry = entry;
        *currentFlag = flag;
        FUN_140318200(entry->children, context);
        *currentEntry = 0;
        *currentFlag = true;
    }
    return 1;
}
}   // namespace f4m_1403175f0

// @f4 0x140317680
namespace f4m_140317680 {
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
int FUN_140317680(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140317680

// @f4 0x140317740
namespace f4m_140317740 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void FUN_140318200(WorkSection* section, void* context);

int FUN_140317740(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    FUN_140318200(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140317740

// @f4 0x1403177e0
namespace f4m_1403177e0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_140317520(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_140317520(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1403177e0(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1403177e0(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1403177e0

// @f4 0x140317860
namespace f4m_140317860 {
struct Form;
struct VisitorContext;

struct FormRecord
{
    uint32_t formId;
    uint8_t flags;
    uint8_t type;
    bool excluded;
};

enum VisitResult { Continue = 1 };

struct FormVisitor
{
    VisitorContext* context;

    VisitResult FUN_140317860(const FormRecord& record) const;
};

Form* FUN_14003ca20(uint32_t formId);
VisitResult FUN_140317740(VisitorContext* context, Form* form, const FormRecord& record);

VisitResult FormVisitor::FUN_140317860(const FormRecord& record) const
{
    Form* form = FUN_14003ca20(record.formId);
    if (form)
        return FUN_140317740(context, form, record);
    return Continue;
}
}   // namespace f4m_140317860

// @f4 0x1403178b0
namespace f4m_1403178b0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1403178b0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1403178b0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403178b0

// @f4 0x1403178d0
namespace f4m_1403178d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1403178d0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1403178d0

// @f4 0x1403178f0
namespace f4m_1403178f0 {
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
bool ScatterTable64_Remove_1403178f0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1403178f0

// @f4 0x140317a20
namespace f4m_140317a20 {
namespace BSContainer
{
	enum ForEachResult
	{
		kAbort = 0,
		kContinue = 1
	};
}

class TESFile;

class TESForm
{
public:
	virtual ~TESForm();
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm
{
};

struct BSFurnitureMarker
{
	float fPosX;
	float fPosY;
	float fPosZ;
	float fHeading;
	BGSKeyword* pKeyword;
	uint32_t uiEntryTypes;
	uint32_t uiPad1C;
};

struct FurnitureMarkerKeywordFixup
{
	TESForm* pForm;
	unsigned int& ruiFormID;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSContainer::ForEachResult FUN_140317a20(const FurnitureMarkerKeywordFixup& functor);
};

// src: PC_PDB_2019 0x140317a20
BSContainer::ForEachResult BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::FUN_140317a20(const FurnitureMarkerKeywordFixup& functor)
{
	BSFurnitureMarker* pIt = 0;
	if (size)
	{
		pIt = static_cast<BSFurnitureMarker*>(data);
	}
	BSFurnitureMarker* pEnd = !size ? 0 : pIt + size;
	for (; pIt != pEnd; ++pIt)
	{
		BGSKeyword* pKeyword = pIt->pKeyword;
		unsigned int& ruiFormID = functor.ruiFormID;
		TESForm* pForm = functor.pForm;
		unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pKeyword));
		ruiFormID = uiID;
		if (uiID && pForm)
		{
			TESFile* pFile = pForm->GetFile(-1);
			TESForm::AddCompileIndex(ruiFormID, pFile);
			pKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(ruiFormID));
		}
		pIt->pKeyword = pKeyword;
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_140317a20

// @f4 0x140317af0
namespace f4m_140317af0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140317b90(void* object, Holder** holder);

void FUN_140317af0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140317b90(object, &holderPtr);
}
}   // namespace f4m_140317af0

// @f4 0x140317b20
namespace f4m_140317b20 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140317c80(void* object, Holder** holder);

void FUN_140317b20(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140317c80(object, &holderPtr);
}
}   // namespace f4m_140317b20

// @f4 0x140317b50
namespace f4m_140317b50 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140317b90(void* owner, void* value);

void FUN_140317b50(void* owner, void* value)
{
    void* saved = value;
    FUN_140317b90(owner, &saved);
}
}   // namespace f4m_140317b50

// @f4 0x140317b70
namespace f4m_140317b70 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140317c80(void* owner, void* value);

void FUN_140317b70(void* owner, void* value)
{
    void* saved = value;
    FUN_140317c80(owner, &saved);
}
}   // namespace f4m_140317b70

// @f4 0x140317b90
namespace f4m_140317b90 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_140317520(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_140317b90(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_140317520(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_140317b90

// @f4 0x140317c80
namespace f4m_140317c80 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_140317c80 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140317c80 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140317c80 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140317c80* table;   
};

int FUN_140317740(void* context, void* record, TableEntry_140317c80* entry);

void FUN_140317c80(void* object, void* contextPtr)
{
    TableOwner_140317c80* owner = (TableOwner_140317c80*)object;
    void** context = (void**)contextPtr;
    RecordTable_140317c80* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140317c80* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140317c80*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140317c80* entry = &entries[index];
        void* record = FUN_14003ca20(entry->formId);
        if (record != 0)
        {
            if (FUN_140317740(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140317c80
