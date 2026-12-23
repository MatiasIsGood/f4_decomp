// src/f4staging/f4blk_140370000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>

// @f4 0x140373130
namespace f4m_140373130 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140373130(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140373130

// @f4 0x1403731b0
namespace f4m_1403731b0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403731b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403731b0

// @f4 0x140373280
namespace f4m_140373280 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140373280(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140373280

// @f4 0x1403732a0
namespace f4m_1403732a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1403732a0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403732a0

// @f4 0x1403732f0
namespace f4m_1403732f0 {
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

bool FUN_1403732f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403732f0

// @f4 0x140373340
namespace f4m_140373340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140373340(ManagedObject* const& object)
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
}   // namespace f4m_140373340

// @f4 0x140373520
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLocation_DEFINED")
namespace f4m_140373520 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLocation_DEFINED
#define F4_FORM_REFERENCE_BGSLocation_DEFINED
class BGSLocation : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140373520(FormReference<BGSLocation>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSLocation*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140373520
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLocation_DEFINED")

// @f4 0x1403735a0
namespace f4m_1403735a0 {
class TESForm;
class BGSEncounterZone;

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
ConcreteFormFactory<BGSEncounterZone, 106>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(106, this);
}
}   // namespace f4m_1403735a0

// @f4 0x140373680
namespace f4m_140373680 {
// src: RTTI
class BGSLocation : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLocation.
BGSLocation* FUN_140373680(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSLocation*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140373680

// @f4 0x1403736b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403736b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSEncounterZone;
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

ConcreteFormFactory<BGSEncounterZone, 106>* FUN_1403736b0(ConcreteFormFactory<BGSEncounterZone, 106>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403736b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140373720
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140373720 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSEncounterZone;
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

ConcreteFormFactory<BGSEncounterZone, 106>* FUN_140373720(ConcreteFormFactory<BGSEncounterZone, 106>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140373720
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140373790
namespace f4m_140373790 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (BGSEncounterZone, vtable slot 0 is its scalar deleting destructor)
class BGSEncounterZone
{
public:
	virtual ~BGSEncounterZone() { FUN_140152030(this); }

	void* FUN_140373790(unsigned int flags);
};

void* BGSEncounterZone::FUN_140373790(unsigned int flags)
{
	this->BGSEncounterZone::~BGSEncounterZone();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140373790

// @f4 0x140373800
namespace f4m_140373800 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool) throw();
class TESForm;
extern void FUN_140151e30(TESForm*) throw();
class TESFileArray;
struct TESFileContainer { const TESFileArray* array; };
class __declspec(novtable) TESForm {
public:
    virtual ~TESForm() throw();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    TESForm() { FUN_140151e30(this); }
};

class BGSLocation;
struct ENCOUNTER_ZONE_DATA {
    TESForm* zoneOwner;
    BGSLocation* location;
    signed char ownerRank, minLevel;
    unsigned char flags;
    signed char maxLevel;
    ENCOUNTER_ZONE_DATA() : zoneOwner(0), location(0), ownerRank(0), minLevel(0), flags(0), maxLevel(0) {}
};
struct ENCOUNTER_ZONE_GAME_DATA {
    unsigned detachTime, attachTime, resetTime;
    unsigned short zoneLevel;
};
class BGSEncounterZone : public TESForm {
public:
    virtual ~BGSEncounterZone() throw();
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
    BGSEncounterZone() {
        cFormType = 106;
        memset(&Data, 0, sizeof(Data));
        memset(&GameData, 0, sizeof(GameData));
    }
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};
template<>
// src: PC_PDB_2019 0x140373800
TESForm* ConcreteFormFactory<BGSEncounterZone, 106>::Create() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSEncounterZone), 0, false);
    return new (storage) BGSEncounterZone;
}
}   // namespace f4m_140373800

// @f4 0x1403738a0
namespace f4m_1403738a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSEncounterZone factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSEncounterZoneFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6a);
}
}   // namespace f4m_1403738a0

// @f4 0x1403738b0
namespace f4m_1403738b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403738b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403738b0

// @f4 0x1403738c0
namespace f4m_1403738c0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSEncounterZone factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSEncounterZoneFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_1403738c0

// @f4 0x1403738d0
namespace f4m_1403738d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403738d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403738d0

// @f4 0x1403738e0
namespace f4m_1403738e0 {
class EncounterZoneFormFactory
{
public:
    unsigned int FUN_1403738e0() const;
};

// The factory's registered object type for BGSEncounterZone.
unsigned int EncounterZoneFormFactory::FUN_1403738e0() const
{
    return 61;
}
}   // namespace f4m_1403738e0

// @f4 0x1403738f0
namespace f4m_1403738f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403738f0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1403738f0(Owner_1403738f0* p) { return p->value; }
}   // namespace f4m_1403738f0

// @f4 0x140373900
namespace f4m_140373900 {
// movzx eax, byte ptr [rcx + 0x134]. // src: reasoned name

unsigned char FUN_140373900(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x134);
}
}   // namespace f4m_140373900

// @f4 0x140373910
namespace f4m_140373910 {
struct Record_140373910
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    unsigned short field30;
    signed char flags;
};

// src: reasoned - extracts the second bit of the signed flag byte.
unsigned char GetSecondFlagBit(const Record_140373910* record)
{
    unsigned char bits = static_cast<unsigned char>(static_cast<unsigned int>(record->flags) >> 1);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace f4m_140373910

// @f4 0x140373920
namespace f4m_140373920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
    uint8_t unk33;
};

unsigned int FUN_140373920(UnkObject* self) {
    return self->unk33;
}
}   // namespace f4m_140373920

// @f4 0x140373930
namespace f4m_140373930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

unsigned int FUN_140373930(UnkObject* self) {
    return self->unk31;
}
}   // namespace f4m_140373930

// @f4 0x140373940
namespace f4m_140373940 {
struct Record_140373940
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    bool flag : 1;
};
bool FUN_140373940(const Record_140373940* record)
{
    return record->flag;
}
}   // namespace f4m_140373940

// @f4 0x140373950
namespace f4m_140373950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void FUN_140373950(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_140373950

// @f4 0x140373960
namespace f4m_140373960 {
// FUN_140373960: BGSGodRays constructor: builds the form base, then sets the default ray
// colours and parameters and the form type, and initialises the form.

class BGSGodRays
{
public:
    virtual ~BGSGodRays() {}

    BGSGodRays* FUN_140373960();
    void FUN_140151e30();
    void FUN_140152130();

    unsigned char pad08[0x12];
    unsigned char formType;
    unsigned char pad1b[0x5];
    float params[15];
};

BGSGodRays* BGSGodRays::FUN_140373960()
{
    FUN_140151e30();
    this->BGSGodRays::~BGSGodRays();
    params[0] = 0.18f;
    params[1] = 0.46f;
    params[2] = 1.0f;
    params[3] = 1.0f;
    params[4] = 1.0f;
    params[5] = 1.0f;
    params[6] = 1.0f;
    params[7] = 0.5f;
    params[8] = 0.25f;
    params[9] = 1.0f;
    params[10] = 3.0f;
    params[11] = 2.0f;
    params[12] = 4.0f;
    params[13] = 0.0f;
    params[14] = 0.75f;
    formType = 0x9d;
    FUN_140152130();
    return this;
}
}   // namespace f4m_140373960

// @f4 0x140373a00
namespace f4m_140373a00 {
struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142c82c98[];
void FUN_1403742d0(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_140373a00(Object* apThis)
{
	apThis->pVtable = DAT_142c82c98;
	FUN_1403742d0(&apThis->k20);
	FUN_140152030(apThis);
}
}   // namespace f4m_140373a00

// @f4 0x140373a30
namespace f4m_140373a30 {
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
class BGSGodRays : public TESForm
{
public:
    // src: PC_PDB_2019 (size only)
    struct GodRaysData
    {
        uint8_t pad[0x40];
    };

    virtual bool Load(TESFile* file);

    GodRaysData Data;                       // 20 DATA
};

// src: PC_PDB_2019 (BGSGodRays::Load)
bool BGSGodRays::Load(TESFile* file)
{
    if (file->FUN_1401312a0() == 0x9d) {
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
            case CHUNK_DATA:
                file->GetChunkDataStructStream(Data);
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
    return false;
}
}   // namespace f4m_140373a30

// @f4 0x140373c10
namespace f4m_140373c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1403742d0(void*);

void FUN_140373c10(Object* apArg1)
{
    FUN_1403742d0(&apArg1->m20);
}
}   // namespace f4m_140373c10

// @f4 0x140373c20
namespace f4m_140373c20 {
struct RayColor {
    float red, green, blue;
};

struct GodRaysData {
    RayColor colorAir, colorBack, colorFwd;
    float intensity, scatterAir, scatterBack, scatterFwd, phaseBack, phaseFwd;
};

struct FormDataReader {
    unsigned char* buffer;
    unsigned size;
    const unsigned char* cursor;

    void Read(float& value) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }

};

// src: RTTI BGSGodRays and the DATA subrecord layout
void ReadGodRaysData(GodRaysData* data, FormDataReader* reader)
{
    reader->Read(data->colorBack.red);
    reader->Read(data->colorBack.green);
    reader->Read(data->colorBack.blue);
    reader->Read(data->colorFwd.red);
    reader->Read(data->colorFwd.green);
    reader->Read(data->colorFwd.blue);
    reader->Read(data->intensity);
    reader->Read(data->scatterAir);
    reader->Read(data->scatterBack);
    reader->Read(data->scatterFwd);
    reader->Read(data->phaseBack);
    if (reader->size >= 56) {
        reader->Read(data->colorAir.red);
        reader->Read(data->colorAir.green);
        reader->Read(data->colorAir.blue);
    }
    if (reader->size >= 60)
        reader->Read(data->phaseFwd);
}
}   // namespace f4m_140373c20
