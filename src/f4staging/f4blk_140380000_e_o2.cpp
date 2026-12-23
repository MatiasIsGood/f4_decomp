// src/f4staging/f4blk_140380000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x14038e000
namespace f4m_14038e000 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038e000(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e000

// @f4 0x14038e010
namespace f4m_14038e010 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReferenceEffect factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReferenceEffectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14038e010

// @f4 0x14038e020
namespace f4m_14038e020 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038e020(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e020

// @f4 0x14038e030
namespace f4m_14038e030 {
class ReferenceEffectFormFactory
{
public:
    unsigned int FUN_14038e030() const;
};

// The factory's registered object type for BGSReferenceEffect.
unsigned int ReferenceEffectFormFactory::FUN_14038e030() const
{
    return 89;
}
}   // namespace f4m_14038e030

// @f4 0x14038e040
namespace f4m_14038e040 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14038e040(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14038e040

// @f4 0x14038e060
namespace f4m_14038e060 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14038e060(void **item);
};

bool HolderStub::FUN_14038e060(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14038e060

// @f4 0x14038e0a0
namespace f4m_14038e0a0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c83fc8[];
void FUN_140151e30(Object* apThis);

Object* FUN_14038e0a0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142c83fc8;
	apThis->uiValue = 0x8c;
	return apThis;
}
}   // namespace f4m_14038e0a0

// @f4 0x14038e0f0
namespace f4m_14038e0f0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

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

// src: PC_PDB_2019
class BGSReferenceGroup : public TESForm
{
public:
    virtual bool Load(TESFile* file);
};

// src: PC_PDB_2019 (BGSReferenceGroup::Load)
bool BGSReferenceGroup::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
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
}   // namespace f4m_14038e0f0

// @f4 0x14038e2b0
namespace f4m_14038e2b0 {
// BGSReferenceGroup, virtual function slot 22 (src: pack metadata / RTTI).
struct BGSReferenceGroup {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;

    int FUN_140153d70(bool arg);
    int FUN_14038e2b0();
};

int BGSReferenceGroup::FUN_14038e2b0() {
    uint32_t v = flags >> 3;
    if (v & 1)
        return (int)v;
    return FUN_140153d70(true);
}
}   // namespace f4m_14038e2b0

// @f4 0x14038e2d0
namespace f4m_14038e2d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14038e2d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14038e2d0

// @f4 0x14038e2e0
namespace f4m_14038e2e0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14038e2e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14038e2e0

// @f4 0x14038e360
namespace f4m_14038e360 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14038e360(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14038e360

// @f4 0x14038e3f0
namespace f4m_14038e3f0 {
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

bool FUN_14038e3f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14038e3f0

// @f4 0x14038e440
namespace f4m_14038e440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14038e440(ManagedObject* const& object)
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
}   // namespace f4m_14038e440

// @f4 0x14038e4c0
namespace f4m_14038e4c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14038e4c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14038e4c0

// @f4 0x14038e4e0
namespace f4m_14038e4e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14038e4e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14038e4e0

// @f4 0x14038e510
namespace f4m_14038e510 {
class TESForm;
class BGSReferenceGroup;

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
ConcreteFormFactory<BGSReferenceGroup, 140>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(140, this);
}
}   // namespace f4m_14038e510

// @f4 0x14038e580
namespace f4m_14038e580 {
class TESForm;
class BGSReferenceGroup;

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
ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory()
{
    FUN_140151c30(140);
    FUN_140151af0(this);
}
}   // namespace f4m_14038e580

// @f4 0x14038e5e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038e5e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSReferenceGroup;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSReferenceGroup, 140>* FUN_14038e5e0(ConcreteFormFactory<BGSReferenceGroup, 140>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038e5e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038e650
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038e650 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSReferenceGroup;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSReferenceGroup, 140>* FUN_14038e650(ConcreteFormFactory<BGSReferenceGroup, 140>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038e650
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038e6c0
namespace f4m_14038e6c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (BGSReferenceGroup, vtable slot 0 is its scalar deleting destructor)
class BGSReferenceGroup
{
public:
	virtual ~BGSReferenceGroup() { FUN_140152030(this); }

	void* FUN_14038e6c0(unsigned int flags);
};

void* BGSReferenceGroup::FUN_14038e6c0(unsigned int flags)
{
	this->BGSReferenceGroup::~BGSReferenceGroup();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14038e6c0

// @f4 0x14038e720
namespace f4m_14038e720 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern const void* const DAT_142c83fc8;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct BGSReferenceGroup
{
	const void* const* vtable;
	void* unk08;
	uint32_t unk10;
	uint32_t unk14;
	uint16_t unk18;
	uint8_t formType;
	uint8_t unk1B;
	uint32_t unk1C;
};

void FUN_140151e30(BGSReferenceGroup* a_form);

BGSReferenceGroup* FUN_14038e720()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	BGSReferenceGroup* form = static_cast<BGSReferenceGroup*>(DAT_1438cc980.Allocate(sizeof(BGSReferenceGroup), 0, false));
	if (form)
	{
		FUN_140151e30(form);
		form->formType = 0x8C;
		form->vtable = &DAT_142c83fc8;
		return form;
	}
	return 0;
}
}   // namespace f4m_14038e720

// @f4 0x14038e790
namespace f4m_14038e790 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReferenceGroupFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8c);
}
}   // namespace f4m_14038e790

// @f4 0x14038e7a0
namespace f4m_14038e7a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038e7a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e7a0

// @f4 0x14038e7b0
namespace f4m_14038e7b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReferenceGroupFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_14038e7b0

// @f4 0x14038e7c0
namespace f4m_14038e7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14038e7c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e7c0

// @f4 0x14038e7d0
namespace f4m_14038e7d0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSReferenceGroupFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x68);
}
}   // namespace f4m_14038e7d0

// @f4 0x14038e7e0
namespace f4m_14038e7e0 {
// addr: 0x14038e7e0
// src: reasoned constructor of a particle geometry form through member constructors

extern "C" void FUN_140151e30(void *p);
extern "C" void FUN_141b10fd0(void *p);
extern "C" void FUN_141b10d00(void *p);
extern "C" void FUN_140169080(void *p);
extern "C" void FUN_141b41ca0(void *p);
extern "C" void FUN_14038ebc0(void *p);
extern "C" void *DAT_142c84378[];

struct Base_14038e7e0 {
  Base_14038e7e0() {
    FUN_140151e30(this);
    vptr = DAT_142c84378;
  }
  void *vptr;
  uint8_t pad08[0x12];
  uint8_t type;
  uint8_t pad1b[5];
};
struct M20_14038e7e0 {
  M20_14038e7e0() { FUN_141b10fd0(this); }
  uint8_t d[0x10];
};
struct M30_14038e7e0 {
  M30_14038e7e0() { FUN_141b10d00(this); }
  uint8_t d[8];
};
struct Array_14038e7e0 : M20_14038e7e0, M30_14038e7e0 {
};
struct M38_14038e7e0 {
  M38_14038e7e0() { FUN_140169080(this); }
  uint8_t d[0x10];
};
struct M48_14038e7e0 {
  M48_14038e7e0() { FUN_141b41ca0(this); }
  uint8_t d[8];
};

struct Obj_14038e7e0 : Base_14038e7e0 {
  Obj_14038e7e0();
  Array_14038e7e0 a;
  M38_14038e7e0 c;
  M48_14038e7e0 d;
};

Obj_14038e7e0::Obj_14038e7e0() {
  type = 0x3b;
  FUN_14038ebc0(this);
}
}   // namespace f4m_14038e7e0

// @f4 0x14038e840
namespace f4m_14038e840 {
struct ParticleProperties;
struct ParticleTexture;
struct ParticleTextureName
{
    const char* pooledString;
};
struct BGSShaderParticleGeometryData;

struct ParticlePropertyStorage
{
    ParticleProperties* entries;
    uint32_t capacity;
};

struct ParticlePropertyCount
{
    uint32_t count;
};

void FUN_141b111f0(ParticlePropertyStorage* storage);
void FUN_141b10fc0(ParticlePropertyCount* count);
void FUN_141b11250(ParticlePropertyStorage* storage);
void FUN_1401690c0(ParticleTexture* texture);
void FUN_141b41e60(ParticleTextureName* name);
void FUN_140152030(BGSShaderParticleGeometryData* form);
extern void* const DAT_142c84378[];

struct ParticleTexture
{
    void* vtable;
    const char* path;
};

struct ParticlePropertyArray
{
    ParticlePropertyStorage storage;
    ParticlePropertyCount size;

    void Destroy()
    {
        if (storage.entries)
        {
            FUN_141b111f0(&storage);
            size.count = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(&storage);
    }
};

struct BGSShaderParticleGeometryData
{
    void* const* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ParticlePropertyArray properties;
    ParticleTexture texture;
    ParticleTextureName textureName;

    void FUN_14038e840();
};

void BGSShaderParticleGeometryData::FUN_14038e840()
{
    vtable = DAT_142c84378;
    FUN_141b41e60(&textureName);
    FUN_1401690c0(&texture);
    properties.Destroy();
    return FUN_140152030(this);
}
}   // namespace f4m_14038e840

// @f4 0x14038e8b0
namespace f4m_14038e8b0 {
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
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_MNAM = 0x4D414E4D,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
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

// src: symbol map (BSTArray<SETTING_VALUE>::SetSize)
struct SettingArray
{
    bool FUN_140390b50(uint32_t size);                            // SetSize

    SETTING_VALUE* m_data;  // 00
    uint32_t m_capacity;    // 08
    uint32_t pad0c;
    uint32_t m_size;        // 10
};

// stand-in storage for a TESTexture temporary (constructor, LoadTextureChunk and destructor called explicitly)
struct TextureTemp
{
    void FUN_140169080();                                         // TESTexture::TESTexture
    void FUN_140169570(TESFile* file);                            // TESTexture::LoadTextureChunk
    void FUN_1401690c0();                                         // TESTexture::~TESTexture

    void* m_vtable;             // 00
    BSFixedString m_name;       // 08
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SettingArray m_settings;    // 20 DATA
    uint8_t pad38[0x48 - 0x38];
    BSFixedString m_material;   // 48 MNAM
};

// src: symbol map (BGSShaderParticleGeometryData::Load)
bool BGSShaderParticleGeometryData::Load(TESFile* file)
{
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
        case CHUNK_DATA: {
            const uint32_t count = file->m_chunkSize / sizeof(SETTING_VALUE);
            if (m_settings.m_size < count)
                m_settings.FUN_140390b50(count);
            file->FUN_1401317f0(m_settings.m_data, count * sizeof(SETTING_VALUE));
            break;
        }
        case CHUNK_ICON: {
            TextureTemp texture;
            texture.FUN_140169080();
            texture.FUN_140169570(file);
            texture.FUN_1401690c0();
            break;
        }
        case CHUNK_MNAM:
            if (file->m_chunkSize) {
                ScrapBuffer buffer;
                buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
                char* name = buffer.m_data;
                file->FUN_140131a50(name);
                const size_t length = strlen(name);
                if (length && name[0] == '\\') {
                    for (size_t i = 0; i < length; ++i)
                        name[i] = name[i + 1];
                }
                m_material = name;
                buffer.FUN_141b0ed40();
            }
            break;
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
    if (m_settings.m_data[7].u <= 0)
        m_settings.m_data[7].u = 1;
    if (m_settings.m_data[8].u <= 0)
        m_settings.m_data[8].u = 1;
    if (m_settings.m_data[10].u <= 0)
        m_settings.m_data[10].u = 0x1000;
    if (m_settings.m_data[11].f <= 1.0f)
        m_settings.m_data[11].f = 1.0f;
    return true;
}
}   // namespace f4m_14038e8b0

// @f4 0x14038ebc0
namespace f4m_14038ebc0 {
// A chunk data entry is 8 bytes.  src: PDB 1.10.155
struct SettingValue {
    uint32_t value;
    uint32_t reserved;
};

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> as laid out in the object.  src: PDB 1.10.155
struct SettingArray {
    SettingValue* pBuffer;   // +0x00
    uint32_t iAllocSize;     // +0x08
    uint32_t reserved;       // +0x0C
    uint32_t iSize;          // +0x10
};

struct BGSShaderParticleGeometryData {
    virtual void InitializeData(); // src: PC_PDB_2019 0x14038ebc0
    char placeholder[0x18];
    SettingArray Data;       // +0x20
};

// BSStringT<char, -1, DynamicMemoryManagementPol>.  src: PDB 1.10.155
struct TempString {
    char* pString;           // +0x00
    unsigned short sLen;     // +0x08
    unsigned short sMaxLen;  // +0x0A
};

extern "C" const char DAT_142c84690[];
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

extern "C" bool FUN_141b10ff0(void* pArray, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b11070(void* pArray, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void FUN_14006e490(void* dst, const char* format, int value);
extern "C" void FUN_141b0f450(void* cbuffer, void* initFence);
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, int zero);

void BGSShaderParticleGeometryData::InitializeData()
{
    uint32_t iSize = this->Data.iSize;
    SettingArray* pData = &this->Data;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (iSize == 12
        || pData->iAllocSize >= 12
        || (pData->iAllocSize == 0
            ? FUN_141b10ff0(pData, 12, 8)
            : FUN_141b11070(pData, 12, iSize, 0, 0, 8)))
    {
        pData->iSize = 12;
    }

    int index = 0;
    uint64_t offset = 0;
    do
    {
        if (index == 10)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 4096;
        }
        else if ((uint32_t)index <= 6 || index == 11 || (uint32_t)(index - 7) <= 3)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 0;
        }
        else
        {
            TempString strtmp;
            strtmp.pString = nullptr;
            strtmp.sLen = 0;
            strtmp.sMaxLen = 0;
            FUN_14006e490(&strtmp, DAT_142c84690, (int)index);
            char* pString = strtmp.pString;
            if (pString != nullptr)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, pString, 0);
                strtmp.pString = nullptr;
            }
        }
        ++index;
        offset += 8;
    } while (index < 12);
}
}   // namespace f4m_14038ebc0

// @f4 0x14038ecf0
namespace f4m_14038ecf0 {
// Clears a shader particle geometry form's data: frees its setting values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct SettingValueArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData
{
public:
    void FUN_14038ecf0();

    unsigned char unknown000[0x20];
    SettingValueArray data;
};

void BGSShaderParticleGeometryData::FUN_14038ecf0()
{
    data.FreeBlock();
}
}   // namespace f4m_14038ecf0
