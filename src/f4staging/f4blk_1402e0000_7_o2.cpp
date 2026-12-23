// src/f4staging/f4blk_1402e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1402e7160
namespace f4m_1402e7160 {
// src: PDB 1.10.155
class BGSTextureSet : public TESForm {
public:
    virtual ~BGSTextureSet();
};

struct TESFile; // src: PDB 1.10.155

// Callees // src: PDB 1.10.155
extern TESFile * __fastcall FUN_140153690(TESForm *apOwner, int32_t aIndex); // src: PDB 1.10.155 TESForm::GetFile
extern void __fastcall FUN_1401549f0(uint32_t *auiID, TESFile *apFile); // src: PDB 1.10.155 TESForm::AddCompileIndex
extern TESForm * __fastcall FUN_140152c90(uint32_t formID); // src: PDB 1.10.155 TESForm::GetFormByNumericID

// FUN_1402e7160 // src: PDB 1.10.155 TESForm::InitItemTT<BGSTextureSet,TESForm::DefaultFormIDResolver<BGSTextureSet>>
bool FUN_1402e7160(BGSTextureSet **apData, uint32_t *auiID, TESForm *apOwner) {
    uint32_t formID = *(uint32_t *)apData;
    *auiID = formID;
    if (formID == 0 || apOwner == nullptr) {
        return true;
    }

    TESFile *file = FUN_140153690(apOwner, -1);
    FUN_1401549f0(auiID, file);
    TESForm *formByNumericID = FUN_140152c90(*auiID);
    if ((*apData = dynamic_cast<BGSTextureSet *>(formByNumericID)) != nullptr) {
        return true;
    }
    return false;
}
}   // namespace f4m_1402e7160

// @f4 0x1402e71e0
namespace f4m_1402e71e0 {
class TESForm;
class BGSBendableSpline;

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
ConcreteFormFactory<BGSBendableSpline, 53>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(53, this);
}
}   // namespace f4m_1402e71e0

// @f4 0x1402e7250
namespace f4m_1402e7250 {
class TESForm;
class BGSBendableSpline;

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
ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory()
{
    FUN_140151c30(53);
    FUN_140151af0(this);
}
}   // namespace f4m_1402e7250

// @f4 0x1402e72b0
namespace f4m_1402e72b0 {
// src: RTTI
class BGSTextureSet : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSTextureSet.
BGSTextureSet* FUN_1402e72b0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSTextureSet*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402e72b0

// @f4 0x1402e72e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e72e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSBendableSpline;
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

ConcreteFormFactory<BGSBendableSpline, 53>* FUN_1402e72e0(ConcreteFormFactory<BGSBendableSpline, 53>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e72e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e7350
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e7350 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSBendableSpline;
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

ConcreteFormFactory<BGSBendableSpline, 53>* FUN_1402e7350(ConcreteFormFactory<BGSBendableSpline, 53>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e7350
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e73c0
namespace f4m_1402e73c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140324400(void* object);

// src: RTTI (BGSBendableSpline, vtable slot 0 is its scalar deleting destructor)
class BGSBendableSpline
{
public:
	virtual ~BGSBendableSpline() { FUN_140324400(this); }

	void* FUN_1402e73c0(unsigned int flags);
};

void* BGSBendableSpline::FUN_1402e73c0(unsigned int flags)
{
	this->BGSBendableSpline::~BGSBendableSpline();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402e73c0

// @f4 0x1402e7420
namespace f4m_1402e7420 {
class MemoryManager;
class BGSBendableSpline;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSBendableSpline* FUN_1402e6d00(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSBendableSpline, static_cast<ENUM_FORM_ID>(53)> {
public:
    virtual BGSBendableSpline* FUN_1402e7420();
};

// src: RTTI identifies the form factory specialization.
BGSBendableSpline* ConcreteFormFactory<BGSBendableSpline, static_cast<ENUM_FORM_ID>(53)>::FUN_1402e7420()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x90;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402e6d00(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e7420

// @f4 0x1402e7470
namespace f4m_1402e7470 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSBendableSpline factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSBendableSplineFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x35);
}
}   // namespace f4m_1402e7470

// @f4 0x1402e7480
namespace f4m_1402e7480 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e7480(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e7480

// @f4 0x1402e7490
namespace f4m_1402e7490 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSBendableSpline factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSBendableSplineFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402e7490

// @f4 0x1402e74a0
namespace f4m_1402e74a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e74a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e74a0

// @f4 0x1402e74b0
namespace f4m_1402e74b0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSBendableSpline factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402e74b0(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(105);
}
}   // namespace f4m_1402e74b0

// @f4 0x1402e74c0
namespace f4m_1402e74c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1402e74c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402e74c0

// @f4 0x1402e74e0
namespace f4m_1402e74e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1402e74e0(void **item);
};

bool HolderStub::FUN_1402e74e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402e74e0

// @f4 0x1402e7520
namespace f4m_1402e7520 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402e7520(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402e7520

// @f4 0x1402e7530
namespace f4m_1402e7530 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e7530(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e7530

// @f4 0x1402e7580
namespace f4m_1402e7580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e7580(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402e7580

// @f4 0x1402e75f0
namespace f4m_1402e75f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1402e75f0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1402e75f0

// @f4 0x1402e7650
namespace f4m_1402e7650 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1402e7650(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1402e7650

// @f4 0x1402e7690
namespace f4m_1402e7690 {
void FUN_140151e30(void* form) throw();
void FUN_140146df0(void* sounds) throw();
void FUN_14014fa00(void* description) throw();
void FUN_14072aa00(void* list) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw()
    {
        FUN_140151e30(this);
    }

    virtual void Slot0();

    char unknown8[0x12];
    uint8_t formType;
    char unknown1B[5];
};

class __declspec(novtable) BGSPickupPutdownSounds {
public:
    BGSPickupPutdownSounds() throw()
    {
        FUN_140146df0(this);
    }

    virtual void SlotA();

    char unknown8[0x10];
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw()
    {
        FUN_14014fa00(this);
    }

    virtual void SlotB();

    char unknown8[0x10];
};

struct BGSConstructibleObjectList {
    BGSConstructibleObjectList() throw()
    {
        FUN_14072aa00(this);
    }

    char unknown0[8];
};

struct BGSConstructibleObjectFields {
    BGSConstructibleObjectFields()
    {
        uint32_t* pFlag = &unknown70;
        *pFlag = 1;
        unknown78 = 0;
        unknown80 = 0;
        unknown60 = 0;
        unknown68 = 0;
        unknown50 = 0;
    }

    void* unknown50;
    BGSConstructibleObjectList list;
    void* unknown60;
    void* unknown68;
    uint32_t unknown70;
    uint32_t unknown74;
    void* unknown78;
    uint32_t unknown80;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    BGSConstructibleObject() throw();

    virtual void SlotC();

    BGSConstructibleObjectFields fields;
};

// src: RTTI
BGSConstructibleObject::BGSConstructibleObject() throw()
{
    formType = 0x8f;
}
}   // namespace f4m_1402e7690

// @f4 0x1402e7720
namespace f4m_1402e7720 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

// Base classes: their destructors are called by address.  src: RTTI (class names)
class __declspec(novtable) TESForm
{
public:
	~TESForm() { FUN_140152030(); }
	void FUN_140152030() throw();

	virtual void Unk00();

	uint8_t unk08[0x18];
};

class __declspec(novtable) BGSPickupPutdownSounds
{
public:
	~BGSPickupPutdownSounds() { FUN_140146e10(); }
	void FUN_140146e10() throw();

	virtual void Unk00();

	uint8_t unk08[0x10];
};

class BaseFormComponent  // src: RTTI
{
public:
	virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESDescription : public BaseFormComponent  // src: RTTI
{
public:
	uint8_t unk08[0x18];
};

struct ComponentList
{
	~ComponentList() { FUN_14072aa20(); }
	void FUN_14072aa20() throw();

	uint8_t storage[0x20];
};

// Heap array whose block is always freed.
struct RequirementArray
{
	~RequirementArray()
	{
		void* block = data;
		MemoryManager::GetSingleton().Deallocate(block, false);
		data = 0;
		capacity = 0;
	}

	void*    data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

// src: RTTI (BGSConstructibleObject) - destructor
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
	virtual ~BGSConstructibleObject();
	virtual void Unk00();

	void FUN_1402e77f0() throw();  // release the recipe data

	ComponentList    components;    // 58
	RequirementArray requirements;  // 78
};

BGSConstructibleObject::~BGSConstructibleObject()
{
	FUN_1402e77f0();
}
}   // namespace f4m_1402e7720

// @f4 0x1402e77d0
namespace f4m_1402e77d0 {
// Sets a constructible object form's data to its defaults: no created item, no bench keyword, no required items.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESForm;
class BGSKeyword;

// src: RTTI (BGSConstructibleObject)
class BGSConstructibleObject
{
public:
    void FUN_1402e77d0();

    unsigned char unknown000[0x50];
    void* requiredItems;
    unsigned char unknown058[0x8];
    TESForm* createdItem;
    BGSKeyword* benchKeyword;
};

void BGSConstructibleObject::FUN_1402e77d0()
{
    createdItem = 0;
    benchKeyword = 0;
    requiredItems = 0;
}
}   // namespace f4m_1402e77d0

// @f4 0x1402e77f0
namespace f4m_1402e77f0 {
struct RegistryEntry {
    void* key;
    void* value;
    RegistryEntry* next;
};

struct RegisteredObject {
    uint8_t unk00[0x50];
    uint8_t member50[8];
    uint8_t member58[0x20];
    void* buffer;
    uint32_t bufferCapacity;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1436e182c;
extern uint32_t DAT_1436e1830;
extern RegistryEntry* DAT_1436e1838;
extern RegistryEntry* DAT_1436e1848;

void FUN_141b0f450(void* manager, void* state);
void FUN_14072aec0(void* member);
void FUN_140155450(void* member);
void FUN_141b10830(uint32_t* hash, void* key, int seed);

void FUN_1402e77f0(RegisteredObject* object)
{
    FUN_14072aec0(object->member58);
    FUN_140155450(object->member50);
    uint32_t hash;
    FUN_141b10830(&hash, object, 0);
    RegistryEntry* entries = DAT_1436e1848;
    if (entries) {
        RegistryEntry* entry = &entries[hash & (DAT_1436e182c - 1)];
        if (entry->next) {
            RegistryEntry* sentinel = DAT_1436e1838;
            RegistryEntry* previous = 0;
            do {
                if (entry->key == object) {
                    RegistryEntry* next = entry->next;
                    if (next == sentinel) {
                        if (previous) {
                            previous->next = sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(RegistryEntry), next, sizeof(RegistryEntry));
                        next->next = 0;
                    }
                    ++DAT_1436e1830;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    }
    void* buffer = object->buffer;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(buffer, false);
    object->buffer = 0;
    object->bufferCapacity = 0;
}
}   // namespace f4m_1402e77f0

// @f4 0x1402e7900
namespace f4m_1402e7900 {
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
    CHUNK_YNAM = 0x4D414E59,
    CHUNK_ZNAM = 0x4D414E5A,
    CHUNK_DESC = 0x43534544,
    CHUNK_FVPA = 0x41505646,
    CHUNK_CTDA = 0x41445443,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_INTV = 0x56544E49,
    CHUNK_NAM1 = 0x314D414E,
    CHUNK_NAM2 = 0x324D414E,
    CHUNK_NAM3 = 0x334D414E,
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
    void FUN_141b0ecc0(size_t size, uint32_t alignment);       // constructor: allocates the buffer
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

class BGSSoundDescriptorForm;
class BGSKeyword;
class BGSArtObject;
class BGSConstructibleObject;

class BGSPickupPutdownSounds
{
public:
    virtual ~BGSPickupPutdownSounds();

    BGSSoundDescriptorForm* m_pickupSound;      // 08
    BGSSoundDescriptorForm* m_putdownSound;     // 10
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void FUN_14014fc20(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

// The required components (FVPA).  src: modding community (BGSConstructibleObject::requiredItems)
struct ConstructibleComponents
{
    void FUN_1401556a0(TESFile* file);                           // loads FVPA

    void* m_items;
};

// stand-in: TESCondition
struct TESCondition
{
    void FUN_14072aa30(TESFile* file);                           // loads CTDA

    void* m_head;
};

// The category keywords (FNAM).  src: reasoned name
struct ConstructibleFilterKeywords
{
    void FUN_1402ea4f0(TESFile* file, BGSConstructibleObject* owner);   // loads FNAM

    BGSKeyword** m_keywords;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    bool Load(TESFile* file);
    void FUN_1402e7eb0(BGSArtObject* menuArtObject);             // sets the menu art object

    ConstructibleComponents m_components;       // 50
    TESCondition m_conditions;                  // 58
    TESForm* m_createdItem;                     // 60
    BGSKeyword* m_benchKeyword;                 // 68
    uint32_t m_data;                            // 70
    ConstructibleFilterKeywords m_filterKeywords;   // 78
};

// src: RTTI (BGSConstructibleObject vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSConstructibleObject::Load(TESFile* file)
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
        case CHUNK_YNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_pickupSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ZNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_putdownSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->FUN_14014fc20(file);
            break;
        case CHUNK_FVPA:
            m_components.FUN_1401556a0(file);
            break;
        case CHUNK_CTDA:
            m_conditions.FUN_14072aa30(file);
            break;
        case CHUNK_CNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_createdItem = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_BNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_benchKeyword = (BGSKeyword*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ANAM: {
            BGSArtObject* menuArtObject = 0;
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, 4))
                menuArtObject = (BGSArtObject*)(uintptr_t)formID;
            FUN_1402e7eb0(menuArtObject);
            break;
        }
        case CHUNK_FNAM:
            m_filterKeywords.FUN_1402ea4f0(file, this);
            break;
        case CHUNK_INTV:
            file->FUN_1401317f0(&m_data, 4);
            break;
        case CHUNK_NAM1:
        case CHUNK_NAM2:
        case CHUNK_NAM3: {
            uint32_t unused = 0;
            file->FUN_1401317f0(&unused, 4);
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
}   // namespace f4m_1402e7900

// @f4 0x1402e7c80
namespace f4m_1402e7c80 {
class TESFile;
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
  bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class BGSKeyword : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSListForm : public TESForm {
public:
  TESForm **pFormsData;
  unsigned __int64 uiCapacity;
  unsigned uiSize;
  TESForm **begin() { return empty() ? 0 : pFormsData; }
  bool empty() const { return uiSize == 0; }
  TESForm **end() { return empty() ? 0 : pFormsData + uiSize; }
};
class TESCondition;
class BGSConstructibleObject;
extern void FUN_1401558d0(void *arpPairs, TESForm *apOwner);
extern void FUN_14072aae0(TESCondition *self, TESForm *apOwner);
extern TESFile *FUN_140153690(const TESForm *self, int aiIndex);
extern void FUN_1401549f0(unsigned int &aiID, TESFile *apFile);
extern TESForm *FUN_140152c90(unsigned int aiSearchID);
extern TESForm *FUN_1402e7e30(const BGSConstructibleObject *self);
extern void FUN_1402e7eb0(BGSConstructibleObject *self, BGSArtObject *apObj);
extern void FUN_1401547a0(TESForm *self, unsigned short ausFlags, bool abBool);
extern void FUN_140153d70(TESForm *self, bool abInit);

template <class T> inline T *LookupForm(unsigned id) { return dynamic_cast<T *>(FUN_140152c90(id)); }
template <> inline TESForm *LookupForm(unsigned id) { return FUN_140152c90(id); }
template <class T> inline void LinkForm(T *&field, TESForm *owner) {
  unsigned id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(field));
  if (id) {
    FUN_1401549f0(id, FUN_140153690(owner, -1));
    field = LookupForm<T>(id);
  }
}

class BGSConstructibleObject : public TESForm {
public:
  char components[0x50 - sizeof(TESForm)];
  void *pRequiredItemA;
  TESCondition *Conditions;
  TESForm *pCreatedItem;
  BGSKeyword *pBenchKeyword;
  virtual void InitItemImpl();
};

// src: PC_PDB_2019 0x1402e7c80
void BGSConstructibleObject::InitItemImpl() {
  if (!IsInitialized()) {
    FUN_1401558d0(&pRequiredItemA, this);
    FUN_14072aae0(reinterpret_cast<TESCondition *>(&Conditions), this);
    LinkForm(pCreatedItem, this);
    LinkForm(pBenchKeyword, this);
    if (TESForm *pArt = FUN_1402e7e30(this)) {
      BGSArtObject *pMenuArt = static_cast<BGSArtObject *>(pArt);
      LinkForm(pMenuArt, this);
      FUN_1402e7eb0(this, pMenuArt);
    }
    if (pCreatedItem && !IsDeleted()) {
      if (pCreatedItem->formType == 0x5e) {
        BGSListForm *pList = static_cast<BGSListForm *>(pCreatedItem);
        for (TESForm **it = pList->begin(), **last = pList->end(); it != last; ++it)
          if (*it)
            FUN_1401547a0(*it, 1, true);
      } else {
        FUN_1401547a0(pCreatedItem, 1, true);
      }
    }
    FUN_140153d70(this, true);
  }
}
}   // namespace f4m_1402e7c80

// @f4 0x1402e7e30
namespace f4m_1402e7e30 {
// src: RTTI (class key)
class TESForm;
// src: RTTI (class key)
class BGSConstructibleObject;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the recipe to menu art hash table.  src: reasoned (key, value, next: 24 bytes)
struct MenuArtEntry {
    const BGSConstructibleObject* key;
    TESForm* value;
    MenuArtEntry* next;
};

// A hash table from recipe to menu art.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct MenuArtMap {
    MenuArtEntry* Find(const BGSConstructibleObject* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        MenuArtEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    MenuArtEntry* sentinel;
    uint64_t pad20;
    MenuArtEntry* entries;
};

// The recipe to menu art table.  src: reasoned (read by GetMenuArt)
extern MenuArtMap DAT_1436e1820;

// A crafting recipe.  src: RTTI
class BGSConstructibleObject {
public:
    TESForm* GetMenuArt() const;
};

// The art shown for this recipe in the crafting menu, or none.  src: modding community (Buffout 4 PDB)
TESForm* BGSConstructibleObject::GetMenuArt() const
{
    TESForm* art = 0;
    MenuArtEntry* entry = DAT_1436e1820.Find(this);
    if (entry) {
        art = entry->value;
    }
    return art;
}
}   // namespace f4m_1402e7e30

// @f4 0x1402e7eb0
namespace f4m_1402e7eb0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSArtObject;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSConstructibleObject;

typedef BSTScatterTableTraits<const BGSConstructibleObject*, BGSArtObject*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, BGSArtObject*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_1436e1828;        // BGSConstructibleObject -> menu art

// src: PC_PDB_2019
class BGSConstructibleObject
{
public:
    void SetMenuArt(BGSArtObject* apObj);
};

// src: PC_PDB_2019 0x1402e7eb0
void BGSConstructibleObject::SetMenuArt(BGSArtObject* apObj)
{
    if (apObj)
        DAT_1436e1828.SetAt(this, apObj);
    else
        DAT_1436e1828.Remove(this);
}
}   // namespace f4m_1402e7eb0
