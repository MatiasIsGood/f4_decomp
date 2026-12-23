// src/f4staging/f4blk_1402c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1402c8020
namespace f4m_1402c8020 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402c8020(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c8020

// @f4 0x1402c8040
namespace f4m_1402c8040 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1402c8040(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c8040

// @f4 0x1402c80b0
namespace f4m_1402c80b0 {
class TESForm;
class FormEntryArray;

struct FormEntry1402c80b0 {
    TESForm* form;
};

struct FormTypeCollector1402c80b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1402c80b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c80b0(FormTypeCollector1402c80b0* collector, const FormEntry1402c80b0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402c80b0

// @f4 0x1402c80f0
namespace f4m_1402c80f0 {
void FUN_1400115b0(void* apArg1);

int FUN_1402c80f0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1402c80f0

// @f4 0x1402c8130
namespace f4m_1402c8130 {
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
int FUN_1402c8130(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402c8130

// @f4 0x1402c8170
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED")
namespace f4m_1402c8170 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED
#define F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED
class BGSSoundDescriptorForm : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402c8170(FormReference<BGSSoundDescriptorForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSSoundDescriptorForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402c8170
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED")

// @f4 0x1402c81f0
namespace f4m_1402c81f0 {
// src: RTTI
class BGSSoundDescriptorForm : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundDescriptorForm; returns whether the read worked.
bool FUN_1402c81f0(Reader* reader, BGSSoundDescriptorForm** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSSoundDescriptorForm*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1402c81f0

// @f4 0x1402c8250
namespace f4m_1402c8250 {
// src: RTTI
class BGSSoundDescriptorForm : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundDescriptorForm.
BGSSoundDescriptorForm* FUN_1402c8250(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSSoundDescriptorForm*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402c8250

// @f4 0x1402c8390
namespace f4m_1402c8390 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c8390(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c8390

// @f4 0x1402c83e0
namespace f4m_1402c83e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c83e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c83e0

// @f4 0x1402c8560
namespace f4m_1402c8560 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;           // 10
    uint32_t m_formID;          // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;         // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                          // looks a form up by its form ID

class TESQuest : public TESForm
{
};

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

template <class T>
__forceinline bool FixupForm(T*& form, TESForm* owner)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && owner) {
        TESForm::AddCompileIndex(formID, owner->GetFile(-1));
        form = dynamic_cast<T*>(FUN_140152c90(formID));
        return form != 0;
    }
    return true;
}

class SceneConditions
{
public:
    void FUN_14072aae0(TESQuest* quest);                          // binds the conditions to the quest
};

struct StartSceneData
{
    BGSScene* m_scene;              // 00
    uint64_t unk08;                 // 08
    TESQuest* m_quest;              // 10
    SceneConditions m_conditions;   // 18
};

// stand-in: BSTArray<StartSceneData*> (the template is not in include/ yet)
class StartSceneDataArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    StartSceneData** data_() const { return static_cast<StartSceneData**>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void FUN_140597710(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionStartScene)
class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    StartSceneDataArray m_scenes;   // 20
};

// src: RTTI (vtable slot 2 of BGSSceneActionStartScene)
void BGSSceneActionStartScene::InitItem(BGSScene* scene)
{
    FUN_140597710(scene);
    for (uint32_t i = 0; i < m_scenes.size; ++i) {
        StartSceneData* data = m_scenes.data_()[i];
        uint32_t formID = (uint32_t)(uintptr_t)data->m_scene;
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        if (formID) {
            TESForm* form = FUN_140152c90(formID);
            if (form && form->m_formType == 0x7e) {
                BGSScene* target = (BGSScene*)form;
                data->m_scene = target;
                data->m_quest = target->m_parentQuest;
                if (!target->IsInitialized() && target != scene)
                    FixupForm(data->m_quest, target);
                data->m_conditions.FUN_14072aae0(data->m_quest);
            } else {
                data->m_scene = 0;
            }
        }
    }
}
}   // namespace f4m_1402c8560

// @f4 0x1402c8850
namespace f4m_1402c8850 {
extern "C" {
    void FUN_140597750(void* param_rcx);
    void FUN_1402c9190(void* param_rcx, uint8_t param_rdx);
}

void FUN_1402c8850(void* param_rcx) {
    void* rbx = param_rcx;

    FUN_140597750(rbx);

    FUN_1402c9190((uint8_t*)rbx + 0x20, 1);
}
}   // namespace f4m_1402c8850

// @f4 0x1402c89d0
namespace f4m_1402c89d0 {
class BGSSceneActionStartScene;

unsigned int FUN_1402c89d0(const BGSSceneActionStartScene*)
{
    return 0x4u;
}
}   // namespace f4m_1402c89d0

// @f4 0x1402c8d10
namespace f4m_1402c8d10 {
struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned short u40;
};
void FUN_140597950(Object* apThis);

void FUN_1402c8d10(Object* apThis)
{
	apThis->u38 = 0;
	apThis->u40 = 0;
	FUN_140597950(apThis);
}
}   // namespace f4m_1402c8d10

// @f4 0x1402c8d30
namespace f4m_1402c8d30 {
void FUN_1405978f0();

void FUN_1402c8d30(void)
{
    FUN_1405978f0();
    return;
}
}   // namespace f4m_1402c8d30

// @f4 0x1402c8d40
namespace f4m_1402c8d40 {
class BGSScene : public TESForm { };

TESForm* FUN_140152c90(uint32_t id);
void FUN_140d06bc0(void* stream, uint32_t* out);
void FUN_140d06e20(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    FUN_140d06bc0(stream, &id);
    return id;
}

class BGSSceneActionStartScene;
void FUN_1405977c0(BGSSceneActionStartScene* self, void* arg, void* stream);

// src: RTTI (owner of vtable slot 11: loads the scene form id and two small fields)
class BGSSceneActionStartScene
{
public:
    char pad0[0x38];
    BGSScene* scene;        // 0x38
    uint16_t value;         // 0x40
    uint8_t flag;           // 0x42
    void FUN_1402c8d40(void* arg, void* stream);
};

void BGSSceneActionStartScene::FUN_1402c8d40(void* arg, void* stream)
{
    scene = dynamic_cast<BGSScene*>(FUN_140152c90(ReadFormID(stream)));
    FUN_140d06e20(stream, &value, 2, 2);
    FUN_140d06e20(stream, &flag, 1, 1);
    FUN_1405977c0(this, arg, stream);
}
}   // namespace f4m_1402c8d40

// @f4 0x1402c8df0
namespace f4m_1402c8df0 {
struct ByteBufferWriter_1402c8df0 {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

struct Source_1402c8df0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
    uint16_t unk40;
    uint8_t unk42;
};

void FUN_140d09aa0(ByteBufferWriter_1402c8df0* buffer, void* value, int flags);
void FUN_140d0a110(ByteBufferWriter_1402c8df0* buffer, uint32_t newSize);
void FUN_140597830(Source_1402c8df0* source, ByteBufferWriter_1402c8df0* buffer);

void FUN_1402c8df0(Source_1402c8df0* source, ByteBufferWriter_1402c8df0* buffer)
{
    FUN_140d09aa0(buffer, source->unk38, 0);

    uint32_t position = buffer->position + 2;
    uint16_t word = source->unk40;
    if (position > buffer->size)
        FUN_140d0a110(buffer, position);
    *(uint16_t*)(buffer->data + buffer->position) = word;
    buffer->position = position;

    uint8_t byte = source->unk42;
    ++position;
    if (position > buffer->size)
        FUN_140d0a110(buffer, position);
    buffer->data[buffer->position] = byte;
    buffer->position = position;

    FUN_140597830(source, buffer);
}
}   // namespace f4m_1402c8df0

// @f4 0x1402c8e90
namespace f4m_1402c8e90 {
struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned short u40;
};
void FUN_1405978d0(Object* apThis);

void FUN_1402c8e90(Object* apThis)
{
	apThis->u38 = 0;
	apThis->u40 = 0;
	FUN_1405978d0(apThis);
}
}   // namespace f4m_1402c8e90

// @f4 0x1402c8eb0
namespace f4m_1402c8eb0 {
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
int FUN_1402c8eb0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c8eb0

// @f4 0x1402c8ee0
namespace f4m_1402c8ee0 {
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
int FUN_1402c8ee0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c8ee0

// @f4 0x1402c8f20
namespace f4m_1402c8f20 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c8f20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c8f20

// @f4 0x1402c8fa0
namespace f4m_1402c8fa0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c8fa0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c8fa0
