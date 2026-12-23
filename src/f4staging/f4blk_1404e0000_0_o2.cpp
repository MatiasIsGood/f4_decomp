// src/f4staging/f4blk_1404e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>

// @f4 0x1404e0040
namespace f4m_1404e0040 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404e0040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e0040

// @f4 0x1404e00d0
namespace f4m_1404e00d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404e00d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404e00d0

// @f4 0x1404e00f0
namespace f4m_1404e00f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404e00f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404e00f0

// @f4 0x1404e0140
namespace f4m_1404e0140 {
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

bool FUN_1404e0140(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404e0140

// @f4 0x1404e0190
namespace f4m_1404e0190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404e0190(ManagedObject* const& object)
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
}   // namespace f4m_1404e0190

// @f4 0x1404e0220
namespace f4m_1404e0220 {
class TESForm;
class TESLoadScreen;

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
ConcreteFormFactory<TESLoadScreen, 84>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(84, this);
}
}   // namespace f4m_1404e0220

// @f4 0x1404e0290
namespace f4m_1404e0290 {
struct Member10
{
	char data[0x30];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};
void FUN_14015fd20(void* apThis);

Object* FUN_1404e0290(Object* apThis)
{
	apThis->u0 = 0;
	FUN_14015fd20(&apThis->k10);
	apThis->u40 = 0;
	apThis->u8 = 0xb4ff4c;
	apThis->u48 = 0xbf800000;
	apThis->u4c = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1404e0290

// @f4 0x1404e02d0
namespace f4m_1404e02d0 {
class TESForm;
class TESLoadScreen;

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
ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory()
{
    FUN_140151c30(84);
    FUN_140151af0(this);
}
}   // namespace f4m_1404e02d0

// @f4 0x1404e0340
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e0340 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLoadScreen;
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

ConcreteFormFactory<TESLoadScreen, 84>* FUN_1404e0340(ConcreteFormFactory<TESLoadScreen, 84>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e0340
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e03b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e03b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLoadScreen;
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

ConcreteFormFactory<TESLoadScreen, 84>* FUN_1404e03b0(ConcreteFormFactory<TESLoadScreen, 84>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e03b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e0420
namespace f4m_1404e0420 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct OwnedState
{
    void* storage;
};

void FUN_14015fd60(OwnedState* state);

struct StateOwner
{
    void* vtable;
    void* owner;
    OwnedState state;

    StateOwner* FUN_1404e0420(unsigned deletionFlags);
};

StateOwner* StateOwner::FUN_1404e0420(unsigned deletionFlags)
{
    FUN_14015fd60(&state);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404e0420

// @f4 0x1404e0480
namespace f4m_1404e0480 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x10];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member30 k30;
};
extern void* DAT_142c977f8[];
void FUN_1404df880(Object* apThis);
void FUN_141b427e0(void* apThis);
void FUN_14072aa20(void* apThis);
void FUN_140152030(Object* apThis);

Object* FUN_1404e0480(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c977f8;
	FUN_1404df880(apThis);
	FUN_141b427e0(&apThis->k30);
	FUN_14072aa20(&apThis->k20);
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1404e0480

// @f4 0x1404e0500
namespace f4m_1404e0500 {
struct Result1;

struct Member20_Result1
{
	char data[0x8];
};

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 u28;
	Member30_Result1 k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c977f8[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);
void FUN_14072aa00(void*);
void FUN_1401b2cf0(void*);
void FUN_140153d70(Result1*, unsigned char);

Result1* FUN_1404e0500()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->pVtable = DAT_142c977f8;
	FUN_14072aa00(&r1->k20);
	r1->u28 = 0;
	FUN_1401b2cf0(&r1->k30);
	r1->u1a = 0x54;
	FUN_140153d70(r1, 1);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1404e0500

// @f4 0x1404e0590
namespace f4m_1404e0590 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLoadScreen factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLoadScreenFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x54);
}
}   // namespace f4m_1404e0590

// @f4 0x1404e05a0
namespace f4m_1404e05a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e05a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e05a0

// @f4 0x1404e05b0
namespace f4m_1404e05b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLoadScreen factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLoadScreenFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404e05b0

// @f4 0x1404e05c0
namespace f4m_1404e05c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404e05c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e05c0

// @f4 0x1404e05d0
namespace f4m_1404e05d0 {
class TESLoadScreen;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4> {
public:
    virtual unsigned FUN_1404e05d0() const;
};

unsigned ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::FUN_1404e05d0() const
{
    return 26;
}
}   // namespace f4m_1404e05d0

// @f4 0x1404e05e0
namespace f4m_1404e05e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1404e05e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1404e05e0

// @f4 0x1404e0600
namespace f4m_1404e0600 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1404e0600(void **item);
};

bool HolderStub::FUN_1404e0600(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1404e0600

// @f4 0x1404e0640
namespace f4m_1404e0640 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404e0640(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404e0640

// @f4 0x1404e0650
namespace f4m_1404e0650 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404e0650(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e0650

// @f4 0x1404e06a0
namespace f4m_1404e06a0 {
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

bool FUN_1404e06a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404e06a0

// @f4 0x1404e06f0
namespace f4m_1404e06f0 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};


Object* FUN_1404e06f0(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u0 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1404e06f0

// @f4 0x1404e0710
namespace f4m_1404e0710 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_1404e0a80(void);
extern void FUN_1404e0bb0(uint64_t);
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_1404e0710(int64_t argument1)
{
  int64_t value1;

  FUN_1404e0a80();
  FUN_1404e0bb0((uint64_t)(argument1));
  value1 = *(int64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    return;
  }
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  return;
}
}   // namespace f4m_1404e0710

// @f4 0x1404e0770
namespace f4m_1404e0770 {
struct Target
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
};

struct Entry
{
    Target* first;
    Entry* next;
};

struct Owner
{
    uint8_t unknown000[0x10];
    Entry* entries;
};

void FUN_1404e0770(Owner* owner)
{
    Entry* entry = owner->entries;
    if (entry)
    {
        uint32_t zero = 0;
        do
        {
            Target* target = entry->first;
            if (target)
            {
                Entry* next = entry->next;
                target->unknown008 = zero;
                entry = next;
            }
            else
                break;
        } while (entry);
    }
}
}   // namespace f4m_1404e0770

// @f4 0x1404e07a0
namespace f4m_1404e07a0 {
class TESForm;class Script;struct SCRIPT_LOCAL;struct SCRIPT_EFFECT_DATA;
struct ACTION_OBJECT {TESForm* pForm;unsigned int iFlags;};
class ScriptLocals {
public:
 Script* m_pMasterScript;char m_cFlags;BSSimpleList<ACTION_OBJECT*>* m_pActionList;
 BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;SCRIPT_EFFECT_DATA* m_pScriptEffectData;
 ACTION_OBJECT* SelectActionObject(TESForm* form)const {
  ACTION_OBJECT* empty=0;
  const BSSimpleList<ACTION_OBJECT*>* node=m_pActionList;
  while(node&&node->m_item){
   ACTION_OBJECT* action=node->m_item;
   if(action->pForm==form)return action;
   if(!action->pForm)empty=action;
   node=node->m_pkNext;
  }
  return empty;
 }
 bool SetActionFlag(TESForm*,unsigned int);
};
// src: PC_PDB_2019 0x1404e07a0
bool ScriptLocals::SetActionFlag(TESForm* apActionForm,unsigned int aiFlag) {
 bool result=false;
 if(!m_pActionList)return false;
 {
  ACTION_OBJECT* action=SelectActionObject(apActionForm);
  if(action){action->iFlags|=aiFlag;result=true;}
  action=SelectActionObject(0);
  if(action){action->iFlags|=aiFlag;result=true;}
 }
 return result;
}
}   // namespace f4m_1404e07a0

// @f4 0x1404e0840
namespace f4m_1404e0840 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name for the allocation context restored on exit.
struct ScopedAllocationContext {
    explicit ScopedAllocationContext(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedAllocationContext()
    {
        DAT_146a8c9c0 = previous;
    }

    uint32_t previous;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// src: reasoned names from the record's key, initial state, and list links.
struct Registration {
    const void* object;
    uint32_t state;
};

struct RegistrationNode {
    RegistrationNode(Registration* registration = nullptr) throw() : registration(registration), next(nullptr) {}

    Registration* registration;
    RegistrationNode* next;
};

// src: reasoned name for an object with a lazily allocated registration list.
struct RegistrationOwner {
    void* ownerData;
    void* registrationData;
    RegistrationNode* registrations;
};

// src: reasoned name from the duplicate-key check and insertion at the list head.
void FUN_1404e0840(RegistrationOwner* owner, const void* object)
{
    ScopedAllocationContext context(20);

    if (!owner->registrations) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        owner->registrations = new (FUN_141b0efd0(&DAT_1438cc980, sizeof(RegistrationNode), 0, false))
            RegistrationNode();
    }

    for (RegistrationNode* node = owner->registrations; node && node->registration; node = node->next) {
        if (node->registration->object == object) {
            return;
        }
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Registration* registration = static_cast<Registration*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(Registration), 0, false));
    registration->object = object;
    registration->state = 0;

    RegistrationNode* head = owner->registrations;
    if (head->registration) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        RegistrationNode* previousHead =
            new (FUN_141b0efd0(&DAT_1438cc980, sizeof(RegistrationNode), 0, false))
                RegistrationNode(head->registration);
        previousHead->next = head->next;
        head->next = previousHead;
    } else {
        head->registration = registration;
        return;
    }
    head->registration = registration;
}
}   // namespace f4m_1404e0840

// @f4 0x1404e09d0
namespace f4m_1404e09d0 {
extern "C" void FUN_1404e0840(void* self, void* a2, unsigned int a3);

struct Node { void* m_p0; void* m_p8; };
struct Entry { void* m_p0; unsigned int m_u8; };
struct Self { char pad000[0x10]; Node* m_p10; };

bool FUN_1404e09d0(Self* self, void* a2, unsigned int a3)
{
    for (Node* n = self->m_p10; n != NULL; n = (Node*)n->m_p8)
    {
        Entry* e = (Entry*)n->m_p0;
        if (e == NULL)
            break;
        if (e->m_p0 == a2)
        {
            if ((e->m_u8 & a3) != 0)
                return true;
            goto fail;
        }
    }
    FUN_1404e0840(self, a2, a3);
fail:
    return false;
}
}   // namespace f4m_1404e09d0

// @f4 0x1404e0bb0
namespace f4m_1404e0bb0 {
// Script local variable storage used by a running script instance.

struct SCRIPT_LOCAL;

// Singly linked list node owning one item.
template <typename T>
struct BSSimpleList
{
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// Per-instance script variable and action storage.  // src: PDB 1.10.155
struct ScriptLocals
{
    void* m_pMasterScript;
    char m_cFlags;
    BSSimpleList<void*>* m_pActionList;
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;
    void* m_pScriptEffectData;

    void ClearVariableList();  // src: PDB 1.10.155
};

extern unsigned char DAT_1438cc980[];  // allocator state
extern unsigned DAT_1438cce00;         // allocator init fence

void FUN_141b0f450(char* initialized, unsigned* pFence);
void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

void FUN_1404e5c50(BSSimpleList<SCRIPT_LOCAL*>* node);

// Empties the variable list, freeing every stored value and the list nodes.
void ScriptLocals::ClearVariableList()
{
    BSSimpleList<SCRIPT_LOCAL*>* list = m_pLocalList;
    if (list != nullptr)
    {
        while (m_pLocalList->m_item != nullptr)
        {
            BSSimpleList<SCRIPT_LOCAL*>* node = m_pLocalList;
            BSSimpleList<SCRIPT_LOCAL*>* next = node->m_pkNext;
            SCRIPT_LOCAL* item = node->m_item;
            if (next != nullptr)
            {
                node->m_pkNext = next->m_pkNext;
                node->m_item = next->m_item;
                next->m_pkNext = nullptr;
                FUN_1404e5c50(next);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, next, false);
            }
            else
            {
                node->m_item = nullptr;
            }
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, item, false);
        }
        BSSimpleList<SCRIPT_LOCAL*>* headNode = m_pLocalList;
        if (headNode != nullptr)
        {
            FUN_1404e5c50(headNode);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, headNode, false);
        }
        m_pLocalList = nullptr;
    }
}
}   // namespace f4m_1404e0bb0

// @f4 0x1404e0ce0
namespace f4m_1404e0ce0 {
class MemoryManager {
public:
  void *Allocate(unsigned __int64, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
static inline void *AllocateSmall() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(16, 0, false);
}

class TESForm;
struct ACTION_OBJECT {
  TESForm *pForm;
  unsigned int uiFlags;
  static void *operator new(size_t) { return AllocateSmall(); }
  static void operator delete(void *);
};
typedef BSSimpleList<ACTION_OBJECT *> ActionList;
struct ActionNode : ActionList {
  ActionNode() {
    m_item = 0;
    m_pkNext = 0;
  }
  ActionNode(ACTION_OBJECT *item) {
    m_item = item;
    m_pkNext = 0;
  }
  static void *operator new(size_t) throw() { return AllocateSmall(); }
  static void operator delete(void *);
};
static __forceinline void AddHead(ActionList *list, ACTION_OBJECT *item) {
  if (list->m_item) {
    ActionList *copy = new ActionNode(list->m_item);
    copy->m_pkNext = list->m_pkNext;
    list->m_pkNext = copy;
  }
  list->m_item = item;
}
static __forceinline void AddTail(ActionList *list, ACTION_OBJECT *item) {
  ActionList *node = list;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new ActionNode(item);
  else
    node->m_item = item;
}

class Script;
struct SCRIPT_LOCAL;
struct SCRIPT_EFFECT_DATA;
class ScriptLocals {
public:
  Script *m_pMasterScript;
  char m_cFlags;
  ActionList *m_pActionList;
  BSSimpleList<SCRIPT_LOCAL *> *m_pLocalList;
  SCRIPT_EFFECT_DATA *m_pScriptEffectData;
  void ClearActionList();
  void CopyActionList(ScriptLocals *pCopy);
};

// src: PC_PDB_2019 0x1404e0ce0
void ScriptLocals::CopyActionList(ScriptLocals *pCopy) {
  if (m_pActionList)
    ClearActionList();
  if (!pCopy)
    return;
  ActionList *source = pCopy->m_pActionList;
  if (!source || (!source->m_pkNext && !source->m_item))
    return;
  ActionList *current = m_pActionList;
  for (ActionList *node = source; node; node = node->m_pkNext) {
    ACTION_OBJECT *item = node->m_item;
    if (!item)
      break;
    ACTION_OBJECT *copy = new ACTION_OBJECT;
    copy->pForm = item->pForm;
    copy->uiFlags = item->uiFlags;
    if (!current) {
      m_pActionList = new ActionNode;
      AddHead(m_pActionList, copy);
      current = m_pActionList;
    } else {
      AddTail(current, copy);
      current = current->m_pkNext;
    }
  }
}
}   // namespace f4m_1404e0ce0

// @f4 0x1404e0ef0
namespace f4m_1404e0ef0 {
// The first base initialiser.  src: traced callee
extern "C" void FUN_1404e0a80(void* pObject);

// The second base initialiser.  src: traced callee
extern "C" void FUN_1404e0bb0(void* pObject);

// Resolves the argument to a stored object.  src: traced callee
extern "C" void* FUN_1404e2410(void* pObject);

// The object being initialised.  src: reasoned name
struct InitObject {
    void* m_pField00;   // +0x00
    uint8_t m_pad008[0x10];
    void* m_pField18;   // +0x18
};

// Initialises the object and stores the resolved argument.  src: reasoned name
void FUN_1404e0ef0(InitObject* self, void* pArg)
{
    FUN_1404e0a80(self);
    FUN_1404e0bb0(self);

    self->m_pField00 = pArg;
    if (pArg)
        self->m_pField18 = FUN_1404e2410(pArg);
}
}   // namespace f4m_1404e0ef0

// @f4 0x1404e0f40
namespace f4m_1404e0f40 {
struct ValueEntry
{
    uint32_t id;
    float value;
};

struct ValueLink
{
    ValueEntry* entry;
    ValueLink* next;
};

struct ValueStore
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint64_t unknown10;
    ValueLink* values;
};

struct ValueCacheEntry
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t id;
};

extern __declspec(thread) ValueStore* DAT_146a8c858;
extern __declspec(thread) ValueCacheEntry* DAT_146a8c848;
extern __declspec(thread) void* DAT_146a8c838;
extern __declspec(thread) int32_t DAT_146a8c844;

inline void InvalidateValueCache(ValueStore* store, uint32_t id)
{
    if (DAT_146a8c858 == store)
    {
        ValueCacheEntry* cached = DAT_146a8c848;
        if (cached && cached->id == id)
        {
            DAT_146a8c838 = 0;
            DAT_146a8c858 = 0;
            DAT_146a8c844 = -1;
            DAT_146a8c848 = 0;
        }
    }
}

void FUN_1404e0f40(ValueStore* store, uint32_t id, float value)
{
    ValueLink* link = store->values;
    while (link)
    {
        ValueEntry* entry = link->entry;
        if (!entry)
        {
            return;
        }
        link = link->next;
        if (entry->id == id)
        {
            entry->value = value;
            InvalidateValueCache(store, id);
            return;
        }
    }
}
}   // namespace f4m_1404e0f40

// @f4 0x1404e0fd0
namespace f4m_1404e0fd0 {
// src: PC_PDB_2019 0x1404e0fd0

struct ScriptVariable {
    uint32_t uiID;
    float fValue;
};

struct ScriptVariableNode {
    ScriptVariable* pItem;
    ScriptVariableNode* pNext;
};

class Script;

class ScriptLocals {
public:
    uint8_t pad00[0x18];
    ScriptVariableNode* pVarList;

    float GetVariable(uint32_t auiID, const Script* apScript) const;
};

extern __declspec(thread) const ScriptLocals* DAT_146a8c868;
extern __declspec(thread) uint32_t DAT_146a8c840;
extern __declspec(thread) ScriptVariable* DAT_146a8c860;

float ScriptLocals::GetVariable(uint32_t auiID, const Script* apScript) const {
    (void)apScript;
    ScriptVariable* pVar = nullptr;

    if (DAT_146a8c868 == this && DAT_146a8c840 == auiID) {
        pVar = DAT_146a8c860;
    }

    if (!pVar) {
        for (const ScriptVariableNode* pNode = pVarList; pNode && (pNode->pNext || pNode->pItem); pNode = pNode->pNext) {
            ScriptVariable* pCur = pNode->pItem;
            if (pCur->uiID == auiID) {
                pVar = pCur;
                break;
            }
        }
    }

    DAT_146a8c868 = this;
    DAT_146a8c840 = auiID;
    DAT_146a8c860 = pVar;

    if (pVar) {
        return pVar->fValue;
    }
    return 0.0f;
}
}   // namespace f4m_1404e0fd0
