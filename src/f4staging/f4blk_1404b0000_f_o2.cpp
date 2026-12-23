// src/f4staging/f4blk_1404b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1404bf030
namespace f4m_1404bf030 {
extern uint8_t DAT_1436efff8;
void* FUN_140d3e560(void*);

void* FUN_1404bf030(void) {
    return FUN_140d3e560(&DAT_1436efff8);
}
}   // namespace f4m_1404bf030

// @f4 0x1404bf050
namespace f4m_1404bf050 {
// Returns the fixed size of the buffer this class family allocates.
int32_t FUN_1404bf050()
{
    return 0x84;
}
}   // namespace f4m_1404bf050

// @f4 0x1404bf060
namespace f4m_1404bf060 {
class FUN_1404bf060_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual float GetValue(); // 0x40
};

// Reasoned: the value of the source at 0x28, or 0.
struct FUN_1404bf060_Owner
{
    float FUN_1404bf060() const;

    uint8_t               unk00[0x28];
    FUN_1404bf060_Source* source; // 0x28
};

float FUN_1404bf060_Owner::FUN_1404bf060() const
{
    if (source)
        return source->GetValue();
    return 0.0f;
}
}   // namespace f4m_1404bf060

// @f4 0x1404bf080
namespace f4m_1404bf080 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    bool FUN_1404bf080() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1404bf080() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf080

// @f4 0x1404bf0b0
namespace f4m_1404bf0b0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual bool Check() = 0;  // vtable +0x50
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    bool FUN_1404bf0b0() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1404bf0b0() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf0b0

// @f4 0x1404bf0e0
namespace f4m_1404bf0e0 {
class BGSSoundDescriptorForm;

void FUN_14082f750(const char* editorID, BGSSoundDescriptorForm* descriptor);

// src: BGSSoundDescriptorForm primary vtable and TESForm::SetFormEditorID.
bool SetSoundDescriptorFormEditorID(BGSSoundDescriptorForm* descriptor, const char* editorID)
{
    FUN_14082f750(editorID, descriptor);
    return true;
}
}   // namespace f4m_1404bf0e0

// @f4 0x1404bf100
namespace f4m_1404bf100 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool FUN_1404bf100() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1404bf100() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf100

// @f4 0x1404bf130
namespace f4m_1404bf130 {
struct FUN_1404bf130_Out
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

class FUN_1404bf130_Handler
{
public:
    virtual void Unk00();
    virtual bool Handle(FUN_1404bf130_Out* out); // 0x08
};

// Reasoned: the record holding this part at 0x0c stores a value at 0x00.
struct FUN_1404bf130_Outer
{
    uint32_t value;
};

// Fills in the record's value and asks the handler (at 0x08); false without a handler.
struct FUN_1404bf130_Inner
{
    bool FUN_1404bf130(FUN_1404bf130_Out* out);

    uint64_t                unk00;
    FUN_1404bf130_Handler* handler; // 0x08
};

bool FUN_1404bf130_Inner::FUN_1404bf130(FUN_1404bf130_Out* out)
{
    if (handler)
    {
        out->value = reinterpret_cast<const FUN_1404bf130_Outer*>(reinterpret_cast<const char*>(this) - 0xc)->value;
        return handler->Handle(out);
    }
    return false;
}
}   // namespace f4m_1404bf130

// @f4 0x1404bf160
namespace f4m_1404bf160 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool FUN_1404bf160() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1404bf160() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf160

// @f4 0x1404bf190
namespace f4m_1404bf190 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check() = 0;  // vtable +0x20
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool FUN_1404bf190() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1404bf190() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf190

// @f4 0x1404bf1c0
namespace f4m_1404bf1c0 {
struct PlayableForm;
struct PlaybackManager;
struct PlaybackCallback;
struct CommandContext;

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;
};

struct PlaybackForm : Form
{
    void* playableVtable;

    PlayableForm* Playable() { return reinterpret_cast<PlayableForm*>(&playableVtable); }
};

Form* FUN_140152c90(uint32_t formId);
PlaybackManager* FUN_141ac9a70();
void FUN_141acd290(PlaybackManager* manager, PlayableForm* playable, float delay, uint32_t flags, PlaybackCallback* callback);

uint32_t FUN_1404bf1c0(CommandContext*, uint32_t formId)
{
    Form* form = FUN_140152c90(formId);
    if (form && form->type == 0x84)
    {
        PlayableForm* playable = static_cast<PlaybackForm*>(form)->Playable();
        FUN_141acd290(FUN_141ac9a70(), playable, 0.0f, 0x200, 0);
    }
    return 1;
}
}   // namespace f4m_1404bf1c0

// @f4 0x1404bf220
namespace f4m_1404bf220 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

Object* FUN_140152c90();
void* FUN_141ac9a70();
void FUN_141acd290(void*, void*, float, int, __int64);

uint32_t FUN_1404bf220()
{
    Object* result = (Object*)FUN_140152c90();
    if (result != 0 && result->m1a == 0x84)
    {
        FUN_141acd290((FUN_141ac9a70()), &result->m20, 0.0f, 0x200, 0);
    }
    return 1;
}
}   // namespace f4m_1404bf220

// @f4 0x1404bf290
namespace f4m_1404bf290 {
void FUN_1404bf2b0(void* self, void** value);

void FUN_1404bf290(void* self, void* value)
{
    void* saved = value;
    FUN_1404bf2b0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1404bf290

// @f4 0x1404bf2b0
namespace f4m_1404bf2b0 {
// src: PC_PDB_2019 0x1404bf2b0
class BSISoundDescriptor { public: struct ExtraResolutionData; };
class TESForm {
public:
    char formState[0x1a];
    unsigned char type;
    char remaining[5];
    static TESForm* GetFormByNumericID(unsigned id);
};
class SoundDescriptorForm : public TESForm { public: BSISoundDescriptor descriptor; };
class BSAudioManager {
public:
    void PrecacheDescriptor(const BSISoundDescriptor&, float, unsigned, BSISoundDescriptor::ExtraResolutionData*);
};
BSAudioManager* FUN_141ac9a70();
struct FormEntry { unsigned id; FormEntry* next; };
struct Iterator {
    FormEntry* current;
    FormEntry* end;
    Iterator() : current(0), end(0) {}
    void Start(FormEntry* first, FormEntry* last) {
        current = first;
        end = last;
        bool found = false;
        while (!found && current < end) {
            if (current->next) found = true;
            else ++current;
        }
    }
    void Advance() { do { ++current; } while (current < end && !current->next); }
};
struct FormSet {
    unsigned freeCount;
    unsigned capacity;
    char tableState[24];
    FormEntry* entries;
    void FUN_1404bf2b0(const void* functor) const;
};
void FormSet::FUN_1404bf2b0(const void*) const {
    Iterator it;
    if (entries) it.Start(entries, entries + capacity);
    FormEntry* stop = entries ? entries + capacity : 0;
    while (it.current != stop) {
        TESForm* form = TESForm::GetFormByNumericID(it.current->id);
        if (form && form->type == 0x84)
            FUN_141ac9a70()->PrecacheDescriptor(static_cast<SoundDescriptorForm*>(form)->descriptor, 0.0f, 0x200, 0);
        it.Advance();
    }
}
}   // namespace f4m_1404bf2b0

// @f4 0x1404bf380
namespace f4m_1404bf380 {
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
bool FUN_1404bf380(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_1404bf380

// @f4 0x1404bf3f0
namespace f4m_1404bf3f0 {
class TESForm;
class BGSSoundDescriptorForm;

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
ConcreteFormFactory<BGSSoundDescriptorForm, 132>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(132, this);
}
}   // namespace f4m_1404bf3f0

// @f4 0x1404bf480
namespace f4m_1404bf480 {
class TESForm;
class BGSSoundDescriptorForm;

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
ConcreteFormFactory<BGSSoundDescriptorForm, 132>::~ConcreteFormFactory()
{
    FUN_140151c30(132);
    FUN_140151af0(this);
}
}   // namespace f4m_1404bf480

// @f4 0x1404bf4f0
namespace f4m_1404bf4f0 {
// The object looked up from the id.  src: reasoned name
struct LookedUpObject {
    char pad00[0x1a];
    uint8_t type;        // +0x1a
    char pad1b[5];
    char field20;        // +0x20
};

// The key holding the numeric id.  src: reasoned name
struct IdKey {
    uint32_t value;      // +0x00
};

extern "C" LookedUpObject* FUN_140152c90(uint32_t id);
extern "C" void* FUN_141ac9a70();
extern "C" void FUN_141acd290(void* manager, void* target, float delta, uint32_t flags, uint64_t extra);

// Looks the id up and, for the expected type, schedules the update.
// src: reasoned name
int32_t FUN_1404bf4f0(void* unused, const IdKey* key)
{
    LookedUpObject* object = FUN_140152c90(key->value);
    if (object != NULL && object->type == 0x84)
        FUN_141acd290(FUN_141ac9a70(), &object->field20, 0.0f, 0x200, 0);

    return 1;
}
}   // namespace f4m_1404bf4f0

// @f4 0x1404bf550
namespace f4m_1404bf550 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSSoundDescriptorForm (form type 0x84).
struct BGSSoundDescriptorFormFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c92438; // ConcreteFormFactory<BGSSoundDescriptorForm, 132> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSSoundDescriptorFormFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSSoundDescriptorForm,132> (scalar deleting destructor)
BGSSoundDescriptorFormFormFactory* BGSSoundDescriptorFormFormFactory_DeletingDestructor(BGSSoundDescriptorFormFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c92438;
    FUN_140151c30(0x84);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404bf550

// @f4 0x1404bf5c0
namespace f4m_1404bf5c0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c92438[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSSoundDescriptorForm; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSSoundDescriptorForm(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c92438;
    FUN_140151c30(132);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404bf5c0

// @f4 0x1404bf630
namespace f4m_1404bf630 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4df38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404bf630(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4df38;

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
}   // namespace f4m_1404bf630

// @f4 0x1404bf680
namespace f4m_1404bf680 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BGSSoundDescriptorForm (src: RTTI)
struct BGSSoundDescriptorForm {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBSISoundDescriptor;
};

// src: RTTI vtable ??_7BSISoundDescriptor@@6B@
extern const void* const DAT_142c6c228[];
// src: RTTI vtable ??_7BGSSoundDescriptorForm@@6B@
extern const void* const DAT_142c921a8[];
// src: RTTI vtable ??_7BGSSoundDescriptorForm@@6BBSISoundDescriptor@@@
extern const void* const DAT_142c92400[];
void FUN_1404beb60(void* object);
void FUN_140152030(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSSoundDescriptorForm vtable)
BGSSoundDescriptorForm* BGSSoundDescriptorForm_ScalarDeletingDestructor(BGSSoundDescriptorForm* object, uint32_t flags)
{
    object->vtable = DAT_142c921a8;
    object->vtableBSISoundDescriptor = DAT_142c92400;
    FUN_1404beb60(object);
    object->vtableBSISoundDescriptor = DAT_142c6c228;
    FUN_140152030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404bf680

// @f4 0x1404bf700
namespace f4m_1404bf700 {
class BSFixedString;
class FactoryManager_1404bf700;

class FactoryCreator_1404bf700
{
public:
    virtual ~FactoryCreator_1404bf700();
    virtual void* Create();
};

FactoryManager_1404bf700* FUN_1402ccd30();
FactoryCreator_1404bf700* FUN_1404bf910(FactoryManager_1404bf700* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1404bf700(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1404bf700* creator = FUN_1404bf910(FUN_1402ccd30(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1404bf700

// @f4 0x1404bf740
namespace f4m_1404bf740 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern const void* DAT_142c921a8[];
extern const void* DAT_142c92400[];

// A TESForm (0x20 bytes) followed by its BSISoundDescriptor interface.  src: RTTI
class BGSSoundDescriptorForm {
public:
    const void* const* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    const void* const* soundDescriptorVtable;
    void* impl;
};

void FUN_140151e30(BGSSoundDescriptorForm* form);

// The factory that creates the forms of one type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory {
public:
    virtual T* DoCreate();
};

// Allocates and constructs a BGSSoundDescriptorForm (form type 0x84).
// src: RTTI (slot 1 of the ConcreteFormFactory<BGSSoundDescriptorForm,132> vtable; named like its siblings)
template <>
BGSSoundDescriptorForm* ConcreteFormFactory<BGSSoundDescriptorForm, 132>::DoCreate()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    BGSSoundDescriptorForm* form = static_cast<BGSSoundDescriptorForm*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSSoundDescriptorForm), 0, false));
    if (form) {
        FUN_140151e30(form);
        form->impl = 0;
        form->vtable = DAT_142c921a8;
        form->formType = 0x84;
        form->soundDescriptorVtable = DAT_142c92400;
        return form;
    }
    return 0;
}
}   // namespace f4m_1404bf740

// @f4 0x1404bf7c0
namespace f4m_1404bf7c0 {
// src: RTTI (class key)
class BGSSoundDescriptor;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<uint32_t, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> BGSSoundDescriptorFactoryManager;

template <>
class BSTFactoryManager<uint32_t, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BGSSoundDescriptor>* FUN_1404bf910(uint32_t& key);
};

template <>
class BSTSingletonImplicit<BGSSoundDescriptorFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSSoundDescriptorFactoryManager* FUN_1402ccd30();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BGSSoundDescriptor with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<uint32_t, BGSSoundDescriptor, 8>::Destroy(uint32_t& key, BGSSoundDescriptor* object)
{
    IBSTCreator<BGSSoundDescriptor>* factory = BSTSingletonImplicit<BGSSoundDescriptorFactoryManager>::FUN_1402ccd30()->FUN_1404bf910(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_1404bf7c0

// @f4 0x1404bf810
namespace f4m_1404bf810 {
// One entry of the hash map: key, value, chain link.
struct Entry1404bf810 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1404bf810* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1404bf810 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1404bf810* sentinel;   // 10 (end of chain)

    Entry1404bf810* FUN_1404bf810(Entry1404bf810* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1404bf810* ScatterTable1404bf810::FUN_1404bf810(Entry1404bf810* entries, uint32_t hash, const uint32_t& key)
{
    Entry1404bf810* result = NULL;
    if (entries != NULL)
    {
        Entry1404bf810* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1404bf810

// @f4 0x1404bf870
namespace f4m_1404bf870 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_1404bf870(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0xd8);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1404bf870

// @f4 0x1404bf910
namespace f4m_1404bf910 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1404bf910 { uint32_t key; void* value; Entry_1404bf910* next; };

struct Table_1404bf910 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1404bf910* sentinel;
    uint8_t pad18[0xc0];
    Entry_1404bf910* entries;

    __forceinline Entry_1404bf910* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_1404bf910* result = 0;
        if (entries) {
            Entry_1404bf910* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1404bf910 {
    uint8_t pad0[0x8];
    Table_1404bf910 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1404bf910(Owner_1404bf910* table, const uint32_t& key)
{
    void* value = 0;
    Entry_1404bf910* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1404bf910

// @f4 0x1404bf9a0
namespace f4m_1404bf9a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundDescriptorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundDescriptorFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x84);
}
}   // namespace f4m_1404bf9a0

// @f4 0x1404bf9b0
namespace f4m_1404bf9b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bf9b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bf9b0

// @f4 0x1404bf9c0
namespace f4m_1404bf9c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_1404bf9c0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_1404bf9c0

// @f4 0x1404bf9d0
namespace f4m_1404bf9d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_1404bf9d0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_1404bf9d0

// @f4 0x1404bf9e0
namespace f4m_1404bf9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_1404bf9e0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1404bf9e0

// @f4 0x1404bf9f0
namespace f4m_1404bf9f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundDescriptorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundDescriptorFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bf9f0

// @f4 0x1404bfa00
namespace f4m_1404bfa00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404bfa00(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bfa00

// @f4 0x1404bfa10
namespace f4m_1404bfa10 {
class BGSSoundDescriptorForm;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8> {
public:
    virtual unsigned FUN_1404bfa10() const;
};

unsigned ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::FUN_1404bfa10() const
{
    return 94;
}
}   // namespace f4m_1404bfa10

// @f4 0x1404bfa20
namespace f4m_1404bfa20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void FUN_1404bfa20(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_1404bfa20

// @f4 0x1404bfa30
namespace f4m_1404bfa30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void FUN_1404bfa30(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_1404bfa30

// @f4 0x1404bfa40
namespace f4m_1404bfa40 {
extern "C" uint64_t FUN_1404bfa40(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404bfa40

// @f4 0x1404bfa60
namespace f4m_1404bfa60 {
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1404bfa60
class BSISoundDescriptor
{
public:
    struct Resolution;
    struct ExtraResolutionData;

    bool MultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const;

    // src: reasoned from the third virtual slot and the resolution arguments
    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& arResolution, ExtraResolutionData* apData) const = 0;
    virtual bool DoMultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const = 0;
};

// src: PC_PDB_2019 0x1404bfa60
bool BSISoundDescriptor::MultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const
{
    return DoMultiResolve(arResolutionA, apData);
}
}   // namespace f4m_1404bfa60

// @f4 0x1404bfa70
namespace f4m_1404bfa70 {
// addr: 0x1404bfa70
// src: reasoned; PC_PDB_2019 0x1404bfa70 (anonymous namespace AlternatesInitializer::ProcessEvent)

// The game's memory manager and the fence that tells whether it has been initialised.
class MemoryManager_1404bfa70
{
public:
    void Deallocate(void* pMemory, bool aligned);
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager_1404bfa70 DAT_1438cc980;
extern "C" void FUN_141b0f450(char* pBuffer, unsigned int* pFence);
extern "C" void FUN_141b0f2e0(void* pManager, void* pMemory, bool aligned);
extern unsigned int DAT_1438cce00;

// The thread's current state slot.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the thread's state for the scope and puts the old one back on the way out.
struct StateGuard_1404bfa70
{
    unsigned int m_saved;
    StateGuard_1404bfa70(unsigned int aState) throw() : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aState; }
    ~StateGuard_1404bfa70() throw() { DAT_146a8c9c0 = m_saved; }
};

// The set walker and the scatter table's trivial element destructor, both compiled
// out of line in this build.
extern "C" void FUN_1404bf2b0(const void* aTable, const void* aShim);
extern "C" void FUN_1400b3790(const unsigned int& aKey, const unsigned int& aValue);

// One slot of the alternate-forms set: the form id is both the key and the value of
// the set, and the link is null while the slot is unused.
struct AlternateSetEntry_1404bfa70
{
    unsigned int m_id;      // 0x00
    void* m_next;           // 0x08
};

// The storage of BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy>: the hash
// policy has no state, so the scatter table is the whole object.
class AlternateSet_1404bfa70
{
public:
    template <class Functor>
    void ForEach(const Functor& aFunctor) const
    {
        const Functor* pFunctor = &aFunctor;
        FUN_1404bf2b0(this, &pFunctor);
    }

    unsigned int m_size;            // 0x00
    unsigned int m_capacity;        // 0x04  slot count, a power of two
    unsigned int m_free;            // 0x08
    unsigned int m_limit;           // 0x0c
    void* m_chainEnd;               // 0x10
    unsigned char m_pad18[8];       // 0x18
    AlternateSetEntry_1404bfa70* m_entries;   // 0x20  slot array
};

extern AlternateSet_1404bfa70 DAT_1436effd0;

// What the visit does with one id. Its body belongs to the walker's instantiation,
// so only the empty functor is built here.
struct AlternateVisitor_1404bfa70
{
    void operator()(const unsigned int& aID) const;
};

namespace MainStatus
{
    // The main loop's stage, and the event that reports a stage change.
    struct StageEvent_1404bfa70
    {
        enum AppStage_1404bfa70
        {
            kNone = 0,
            kPreLoad = 1,
            kPostLoad = 2
        };

        AppStage_1404bfa70 eStage;    // 0x00
    };
}

enum BSEventNotifyControl_1404bfa70
{
    kContinue = 0,
    kStop = 1
};

template <class T>
class BSTEventSource_1404bfa70;

// Watches the main loop's stage: when the game has finished loading, drop the set
// of alternate sound descriptors and give its slots back.
class AlternatesInitializer_1404bfa70
{
public:
    virtual BSEventNotifyControl_1404bfa70 FUN_1404bfa70(const MainStatus::StageEvent_1404bfa70& akEvent,
                                              BSTEventSource_1404bfa70<MainStatus::StageEvent_1404bfa70>* apSource);
};

BSEventNotifyControl_1404bfa70 AlternatesInitializer_1404bfa70::FUN_1404bfa70(const MainStatus::StageEvent_1404bfa70& akEvent,
                                                         BSTEventSource_1404bfa70<MainStatus::StageEvent_1404bfa70>* apSource)
{
    StateGuard_1404bfa70 guard(0x2Fu);

    if (akEvent.eStage == MainStatus::StageEvent_1404bfa70::kPostLoad)
    {
        DAT_1436effd0.ForEach(AlternateVisitor_1404bfa70());

        AlternateSet_1404bfa70& table = DAT_1436effd0;
        if (table.m_entries)
        {
            AlternateSetEntry_1404bfa70* slot = table.m_entries;
            unsigned int remaining = table.m_capacity;
            while (remaining != 0)
            {
                --remaining;
                if (slot->m_next)
                {
                    FUN_1400b3790(slot->m_id, slot->m_id);
                    slot->m_next = 0;
                }
                ++slot;
            }

            slot = table.m_entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, slot, false);
            table.m_entries = 0;
            table.m_capacity = 0;
        }
        else
            table.m_capacity = 0;
        table.m_free = 0;
        table.m_limit = 0;
    }

    return kContinue;
}
}   // namespace f4m_1404bfa70

// @f4 0x1404bfb90
namespace f4m_1404bfb90 {
// BGSSoundOutput's constructor: builds the TESForm base, installs both vtables, sets the form type
// (0x87) and clears the output model's attenuation and channel state.
// src: RTTI (??_7BGSSoundOutput@@6B@)

class TESForm;

void FUN_140151e30(TESForm* form);   // TESForm's constructor

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();

    void* sourceFiles;    // +0x08
    uint32_t formFlags;   // +0x10
    uint32_t formID;      // +0x14
    uint16_t inGameFlags; // +0x18
    uint8_t formType;     // +0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class __declspec(novtable) BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
    BGSSoundOutput();
    virtual ~BGSSoundOutput();

    void* attenuation;    // +0x28
    void* outputValues;   // +0x30
    void* staticAttenuation; // +0x38
    void* channels;       // +0x40
    uint16_t flags;       // +0x48
};

BGSSoundOutput::BGSSoundOutput()
    : attenuation(0), outputValues(0), staticAttenuation(0), channels(0), flags(0)
{
    formType = 0x87;
}
}   // namespace f4m_1404bfb90

// @f4 0x1404bfbe0
namespace f4m_1404bfbe0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* DAT_142c92618[];
extern void* DAT_142c92878[];
void FUN_1404c0120(Object* apThis);
void FUN_141aee090(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1404bfbe0(Object* apThis)
{
	apThis->pVtable = DAT_142c92618;
	apThis->pVtable20 = DAT_142c92878;
	FUN_1404c0120(apThis);
	FUN_141aee090(&apThis->pVtable20);
	FUN_140152030(apThis);
}
}   // namespace f4m_1404bfbe0

// @f4 0x1404bfc30
namespace f4m_1404bfc30 {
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
    CHUNK_NAM1 = 0x314D414E,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_VNAM = 0x4D414E56,
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_ATTN = 0x4E545441,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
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
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void* AllocateDefaultAlignedBytes(size_t size);

// src: symbol map (BSISoundOutputModel)
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
};

class BGSAudioEffectChain;

// src: RTTI (BGSSoundOutput)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    // src: reasoned name (ATTN chunk layout)
    struct AttenuationData
    {
        void FUN_1404c0ac0(float minDistance, float maxDistance, uint8_t curve0, uint8_t curve2);   // builds the curve

        void Set(float minDistance, float maxDistance, uint8_t curve0, uint8_t curve1, uint8_t curve2, uint8_t curve3)
        {
            m_fadeInStart = 0.0f;
            m_fadeInEnd = 0.0f;
            m_fadeOutStart = minDistance;
            m_fadeOutEnd = maxDistance;
            m_fadeInCurve[0] = 0;
            m_fadeInCurve[1] = 0;
            m_fadeInCurve[2] = 0;
            m_fadeInCurve[3] = 0;
            m_fadeOutCurve[0] = curve0;
            m_fadeOutCurve[1] = curve1;
            m_fadeOutCurve[2] = curve2;
            m_fadeOutCurve[3] = curve3;
        }

        float m_fadeInStart;        // 00
        float m_fadeInEnd;          // 04
        float m_fadeOutStart;       // 08
        float m_fadeOutEnd;         // 0c
        uint8_t m_fadeInCurve[4];   // 10
        uint8_t m_fadeOutCurve[4];  // 14
    };

    // src: symbol map (BGSSoundOutput::DynamicAttenuationCharacteristics)
    struct DynamicAttenuationCharacteristics
    {
        virtual ~DynamicAttenuationCharacteristics();
        DynamicAttenuationCharacteristics* FUN_1404c01b0();       // constructor

        AttenuationData m_data; // 08
    };

    // src: symbol map (BGSSoundOutput::SpeakerArrays)
    struct SpeakerArrays
    {
        SpeakerArrays* FUN_1404c0e20();                           // constructor

        uint8_t m_data[0x18];
    };

    // src: reasoned name (old ANAM chunk layout)
    struct OldAttenuationData
    {
        uint32_t m_unknown00;   // 00
        float m_minDistance;    // 04
        float m_maxDistance;    // 08
        uint8_t m_curveSet;     // 0c
        uint8_t m_curve[4];     // 0d
    };

    // src: reasoned name (FNAM/NAM1 data)
    struct Data
    {
        uint32_t m_value;
    };

    virtual bool Load(TESFile* file);

    DynamicAttenuationCharacteristics* m_attenuation;   // 28 ANAM/ATTN
    SpeakerArrays* m_speakerArrays;                     // 30 ONAM
    BGSAudioEffectChain* m_effectChain;                 // 38 ENAM
    Data m_data;                                        // 40 FNAM/NAM1
    uint32_t m_type;                                    // 44 MNAM
    uint16_t m_staticAttenuation;                       // 48 VNAM
};

// src: symbol map (BGSSoundOutput::Load)
bool BGSSoundOutput::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x87)
        return false;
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
        case CHUNK_NAM1:
            file->FUN_1401317f0(&m_data, sizeof(m_data));
            break;
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_data, sizeof(m_data));
            m_data.m_value &= 0x00ffffff;
            m_data.m_value |= 0x32000000;
            break;
        case CHUNK_MNAM: {
            uint32_t type = 0;
            file->FUN_1401317f0(&type, sizeof(type));
            m_type = type;
            break;
        }
        case CHUNK_VNAM:
            file->FUN_1401317f0(&m_staticAttenuation, sizeof(m_staticAttenuation));
            break;
        case CHUNK_ENAM: {
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, sizeof(formID)))
                m_effectChain = (BGSAudioEffectChain*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ANAM: {
            if (!m_attenuation) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(DynamicAttenuationCharacteristics));
                m_attenuation = memory ? static_cast<DynamicAttenuationCharacteristics*>(memory)->FUN_1404c01b0() : 0;
            }
            OldAttenuationData old;
            file->FUN_1401317f0(&old, sizeof(old));
            DynamicAttenuationCharacteristics* attenuation = m_attenuation;
            if (!old.m_curveSet)
                attenuation->m_data.FUN_1404c0ac0(old.m_minDistance, old.m_maxDistance, old.m_curve[0], old.m_curve[2]);
            else
                attenuation->m_data.Set(old.m_minDistance, old.m_maxDistance, old.m_curve[0], old.m_curve[1], old.m_curve[2],
                                        old.m_curve[3]);
            break;
        }
        case CHUNK_ATTN:
            if (!m_attenuation) {
                void* memory = GetMemoryManager().Allocate(sizeof(DynamicAttenuationCharacteristics), 0, false);
                m_attenuation = memory ? static_cast<DynamicAttenuationCharacteristics*>(memory)->FUN_1404c01b0() : 0;
            }
            file->FUN_1401317f0(&m_attenuation->m_data, sizeof(m_attenuation->m_data));
            break;
        case CHUNK_ONAM: {
            void* memory = GetMemoryManager().Allocate(sizeof(SpeakerArrays), 0, false);
            m_speakerArrays = memory ? static_cast<SpeakerArrays*>(memory)->FUN_1404c0e20() : 0;
            file->FUN_1401317f0(m_speakerArrays, sizeof(SpeakerArrays));
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID = 0;    // obsolete chunk, no longer read
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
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
    return true;
}
}   // namespace f4m_1404bfc30
