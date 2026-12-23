// src/f4staging/f4blk_1402d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1402d1170
namespace f4m_1402d1170 {
// src: PC_PDB_2019 0x1402d1170
class TESForm{public:virtual~TESForm();unsigned field8,fieldc,flags,field14;void*field18;bool IsDeleted()const{return(flags>>3)&1;}void*FUN_140153690(int);void FUN_140153d70(bool);};
class MagicItem:public TESForm{};class ActorValueInfo:public TESForm{};void FUN_1401549f0(unsigned&,void*);TESForm*FUN_140152c90(unsigned);
class BGSDamageType:public TESForm{public:struct Data{ActorValueInfo*actorValue;MagicItem*spell;}kData;virtual void InitItemImpl();};
void BGSDamageType::InitItemImpl(){if(IsDeleted())return;unsigned id=0;if(kData.spell){id=(unsigned)(uintptr_t)kData.spell;if(id){FUN_1401549f0(id,FUN_140153690(-1));kData.spell=dynamic_cast<MagicItem*>(FUN_140152c90(id));}}if(kData.actorValue){id=(unsigned)(uintptr_t)kData.actorValue;if(id){FUN_1401549f0(id,FUN_140153690(-1));kData.actorValue=dynamic_cast<ActorValueInfo*>(FUN_140152c90(id));}}FUN_140153d70(true);}
}   // namespace f4m_1402d1170

// @f4 0x1402d1300
namespace f4m_1402d1300 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402d1300(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402d1300

// @f4 0x1402d1380
namespace f4m_1402d1380 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402d1380(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402d1380

// @f4 0x1402d1410
namespace f4m_1402d1410 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402d1410(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402d1410

// @f4 0x1402d1430
namespace f4m_1402d1430 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402d1430(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402d1430

// @f4 0x1402d1460
namespace f4m_1402d1460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402d1460(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402d1460

// @f4 0x1402d14b0
namespace f4m_1402d14b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402d14b0(ManagedObject* const& object)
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
}   // namespace f4m_1402d14b0

// @f4 0x1402d1510
namespace f4m_1402d1510 {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedRange
{
    int64_t base;
    uint64_t length;
};
struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void FUN_141b47f50(BufferedSubrecord* buffer);
void FUN_141b47fb0(BufferedSubrecord* buffer);
bool FUN_1401317f0(PluginFile* file, void* buffer, uint32_t size);

bool FUN_1402d1510(PluginFile* file, LoadedRange* range)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    FUN_141b47f50(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = FUN_1401317f0(file, buffer.storage.data, buffer.storage.size);
    if (loaded)
    {
        int32_t base = 0;
        uint32_t length = 0;
        buffer.reader.ReadWord(&base);
        buffer.reader.ReadWord(&length);
        range->base = base;
        range->length = length;
    }

    FUN_141b47fb0(&buffer);
    return loaded;
}
}   // namespace f4m_1402d1510

// @f4 0x1402d1730
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")
namespace f4m_1402d1730 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_MagicItem_DEFINED
#define F4_FORM_REFERENCE_MagicItem_DEFINED
class MagicItem : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402d1730(FormReference<MagicItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<MagicItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402d1730
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")

// @f4 0x1402d17b0
namespace f4m_1402d17b0 {
class TESForm;
class BGSDamageType;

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
ConcreteFormFactory<BGSDamageType, 12>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(12, this);
}
}   // namespace f4m_1402d17b0

// @f4 0x1402d1840
namespace f4m_1402d1840 {
class TESForm;
class BGSDamageType;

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
ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory()
{
    FUN_140151c30(12);
    FUN_140151af0(this);
}
}   // namespace f4m_1402d1840

// @f4 0x1402d18a0
namespace f4m_1402d18a0 {
// src: RTTI
class MagicItem : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a MagicItem.
MagicItem* FUN_1402d18a0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<MagicItem*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402d18a0

// @f4 0x1402d18d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d18d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSDamageType;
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

ConcreteFormFactory<BGSDamageType, 12>* FUN_1402d18d0(ConcreteFormFactory<BGSDamageType, 12>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d18d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d1940
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d1940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSDamageType;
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

ConcreteFormFactory<BGSDamageType, 12>* FUN_1402d1940(ConcreteFormFactory<BGSDamageType, 12>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d1940
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d19b0
namespace f4m_1402d19b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (BGSDamageType, vtable slot 0 is its scalar deleting destructor)
class BGSDamageType
{
public:
	virtual ~BGSDamageType() { FUN_140152030(this); }

	void* FUN_1402d19b0(unsigned int flags);
};

void* BGSDamageType::FUN_1402d19b0(unsigned int flags)
{
	this->BGSDamageType::~BGSDamageType();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402d19b0

// @f4 0x1402d1a10
namespace f4m_1402d1a10 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c6ca98[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);

Result1* FUN_1402d1a10()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->u1a = 0xc;
	r1->pVtable = DAT_142c6ca98;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402d1a10

// @f4 0x1402d1a80
namespace f4m_1402d1a80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDamageType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDamageTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xc);
}
}   // namespace f4m_1402d1a80

// @f4 0x1402d1a90
namespace f4m_1402d1a90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402d1a90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d1a90

// @f4 0x1402d1aa0
namespace f4m_1402d1aa0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDamageType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDamageTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402d1aa0

// @f4 0x1402d1ab0
namespace f4m_1402d1ab0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402d1ab0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d1ab0

// @f4 0x1402d1ac0
namespace f4m_1402d1ac0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSDamageType factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402d1ac0(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(118);
}
}   // namespace f4m_1402d1ac0

// @f4 0x1402d1ad0
namespace f4m_1402d1ad0 {
// src: RTTI
class MagicItem;

namespace BSStreamer
{
	// src: PC_PDB_2019 BSStreamer::ScrapStreamer
	class ScrapStreamer
	{
	public:
		template <class T>
		void Read(T& arValue) const
		{
			unsigned char* bytes = reinterpret_cast<unsigned char*>(&arValue);
			for (unsigned int i = 0; i < sizeof(T); ++i) {
				bytes[i] = *pLoc;
				++pLoc;
			}
		}

		char                         pad00[0x10];
		mutable const unsigned char* pLoc;
	};
}

// src: PC_PDB_2019 OLD_Data
struct OLD_Data
{
	void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

	int        eResistance;
	MagicItem* pSpell;
};

// src: PC_PDB_2019 0x1402d1ad0
void OLD_Data::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
	unsigned int uispell = 0;
	int iresistance = 0;
	arStreamer.Read(iresistance);
	arStreamer.Read(uispell);
	eResistance = iresistance;
	pSpell = reinterpret_cast<MagicItem*>(static_cast<unsigned __int64>(uispell));
}
}   // namespace f4m_1402d1ad0

// @f4 0x1402d1fa0
namespace f4m_1402d1fa0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    bool IsInitialized() const { return ((flags >> 3) & 1) != 0; }

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
    uint8_t unk1b[5];
};

TESForm* FUN_140152c90(uint32_t formID);

class FormReference : public TESForm {
public:
    void FUN_1402d1fa0();

    union {
        TESForm* target;
        uint32_t targetID;
    };
    uint8_t targetType;
};

// Resolves the loaded target ID to a form of the expected type.
void FormReference::FUN_1402d1fa0() {
    if (!target) {
        return;
    }
    if (IsInitialized()) {
        return;
    }
    uint32_t id = targetID;
    if (id) {
        AddCompileIndex(id, GetFile(-1));
        target = FUN_140152c90(id);
        if (!target) {
            target = 0;
            return;
        }
    }
    if (!target || target->formType != targetType) {
        target = 0;
    }
}
}   // namespace f4m_1402d1fa0
