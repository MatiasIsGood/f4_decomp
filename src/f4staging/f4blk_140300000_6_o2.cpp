// src/f4staging/f4blk_140300000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140306040
namespace f4m_140306040 {
// Engine helpers.  src: reasoned name
extern "C" void FUN_140328880(void* self);
extern "C" void* FUN_140152c90(uint32_t formID);
extern "C" void FUN_140153d70(void* self, bool set);
// CRT __RTDynamicCast.  src: CRT
extern "C" void* FUN_142936c62(void* object, int vfDelta, void* srcType,
                               void* targetType, int isReference);

// RTTI type descriptors.  src: RTTI
extern "C" char DAT_1436cb140[];
extern "C" char DAT_1436d2f18[];

class TESFile;
struct BGSVoiceType;

// Form being post-loaded.  src: RTTI
struct TESForm {
    char pad000[0x10];
    uint32_t field10;       // +0x10
    char pad014[0x134];
    uint64_t field148;      // +0x148
    union {
        uint32_t id;            // +0x150
        BGSVoiceType* voiceType;
    } field150;

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// Post-load: converts the stored voice type handle.  src: reasoned name
void FUN_140306040(TESForm* self)
{
    uint32_t flags = self->field10;
    uint8_t bit = (uint8_t)(flags >> 3) & 1;
    if (bit != 0)
        return;

    FUN_140328880(self);

    uint32_t formID = self->field150.id;
    self->field148 = 0;
    if (formID != 0) {
        TESFile* file = self->GetFile(-1);
        TESForm::AddCompileIndex(formID, file);

        TESForm* form = (TESForm*)FUN_140152c90(formID);
        self->field150.voiceType = (BGSVoiceType*)FUN_142936c62(
            form, 0, DAT_1436cb140, DAT_1436d2f18, 0);
    }

    FUN_140153d70(self, true);
}
}   // namespace f4m_140306040

// @f4 0x140306340
namespace f4m_140306340 {
// src: reasoned — assigns an optional form of type 65 and updates its change
// flag.
void SetOptionalForm65(void *object, void *form) {
  if (form) {
    void *typedForm = *(static_cast<uint8_t *>(form) + 0x1A) == 65 ? form : 0;
    if (!typedForm)
      return;
  }
  *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x148) = form;
  typedef void (*ChangeFlags)(void *, uint32_t);
  ChangeFlags *methods = *static_cast<ChangeFlags **>(object);
  if (form)
    methods[13](object, 0x800000);
  else
    methods[14](object, 0x800000);
}
}   // namespace f4m_140306340

// @f4 0x140306380
namespace f4m_140306380 {
struct Obj {
    char m_pad_0x0[0x148];
    void* m_value;
};

void* FUN_140306380(Obj* self) { return self->m_value; }
}   // namespace f4m_140306380

// @f4 0x140306390
namespace f4m_140306390 {
uint64_t FUN_1403292b0();
uint64_t FUN_140d09aa0(uint64_t, uint64_t, uint32_t);

void FUN_140306390(uint64_t arg1, uint64_t arg2)
{
    FUN_1403292b0();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1b);
    if ((static_cast<uint8_t>((value2 >> 0x17)) & 1) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    FUN_140d09aa0(arg2, value3, 0);
    return;
}
}   // namespace f4m_140306390

// @f4 0x1403063e0
namespace f4m_1403063e0 {
uint64_t FUN_140329300();
uint64_t FUN_140d06bc0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cb328[];
extern unsigned char DAT_1436cb140[];

void FUN_1403063e0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_140329300();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 0x17)) & 1) == 0) {
        return;
    }
    outputValue1 = 0;
    FUN_140d06bc0(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = FUN_140152c90(value5);
    const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cb328), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = callResult4;
    return;
}
}   // namespace f4m_1403063e0

// @f4 0x140306460
namespace f4m_140306460 {
extern "C" void FUN_140152bb0(void* self);

struct Obj_140306460 {
    uint8_t unk000[0x148];
    uint64_t unk148;
};

struct Param_140306460 {
    uint8_t unk00[0x44];
    uint32_t flags44;
};

extern "C" void FUN_140306460(Obj_140306460* self, Param_140306460* param)
{
    FUN_140152bb0(self);
    uint32_t v = param->flags44;
    v = v >> 0x17;
    if ((uint8_t)v & 1) {
        self->unk148 = 0;
    }
}
}   // namespace f4m_140306460

// @f4 0x1403064a0
namespace f4m_1403064a0 {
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
int FUN_1403064a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1403064a0

// @f4 0x1403064d0
namespace f4m_1403064d0 {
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
int FUN_1403064d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1403064d0

// @f4 0x140306510
namespace f4m_140306510 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140306510(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140306510

// @f4 0x140306540
namespace f4m_140306540 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140306540(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140306540

// @f4 0x140306570
namespace f4m_140306570 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140306570(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140306570

// @f4 0x1403065f0
namespace f4m_1403065f0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403065f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403065f0

// @f4 0x140306680
namespace f4m_140306680 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140306680(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140306680

// @f4 0x1403066a0
namespace f4m_1403066a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1403066a0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403066a0

// @f4 0x1403066f0
namespace f4m_1403066f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403066f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403066f0

// @f4 0x140306740
namespace f4m_140306740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140306740(ManagedObject* const& object)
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
}   // namespace f4m_140306740

// @f4 0x1403067e0
namespace f4m_1403067e0 {
class TESForm;
class FormEntryArray;

struct FormEntry1403067e0 {
    TESForm* form;
};

struct FormTypeCollector1403067e0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1403067e0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1403067e0(FormTypeCollector1403067e0* collector, const FormEntry1403067e0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1403067e0

// @f4 0x140306820
namespace f4m_140306820 {
void FUN_1400115b0(void* apArg1);

int FUN_140306820(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140306820

// @f4 0x140306860
namespace f4m_140306860 {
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
int FUN_140306860(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140306860

// @f4 0x140306890
namespace f4m_140306890 {
class TESForm;
class BGSTalkingActivator;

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
ConcreteFormFactory<BGSTalkingActivator, 28>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(28, this);
}
}   // namespace f4m_140306890

// @f4 0x140306900
namespace f4m_140306900 {
class TESForm;
class BGSTalkingActivator;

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
ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory()
{
    FUN_140151c30(28);
    FUN_140151af0(this);
}
}   // namespace f4m_140306900

// @f4 0x1403069d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403069d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTalkingActivator;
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

ConcreteFormFactory<BGSTalkingActivator, 28>* FUN_1403069d0(ConcreteFormFactory<BGSTalkingActivator, 28>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403069d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140306a40
namespace f4m_140306a40 {
// Deleting destructor of the BGSTalkingActivator object factory: unregisters the factory for form type 0x1C, runs the
// base factory cleanup and frees the factory when asked to.

class BGSTalkingActivator;  // src: RTTI

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t a_formType) throw();

class IFormFactory  // src: RTTI
{
public:
	IFormFactory(const char* a_name) :
		name(a_name)
	{
	}

	virtual void* Create();

	void FUN_140151af0() throw();

	const char* name;  // 08
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory(const char* a_name);

	virtual ~ConcreteFormFactory()
	{
		FUN_140151c30((uint8_t)FORM_TYPE);
		FUN_140151af0();
	}

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	ConcreteObjectFormFactory(const char* a_name) :
		ConcreteFormFactory<T, FORM_TYPE>(a_name)
	{
	}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_memory, false);
	}

	virtual void* Create();
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template ConcreteObjectFormFactory<BGSTalkingActivator, 0x1C, 0x21, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140306a40

// @f4 0x140306ab0
namespace f4m_140306ab0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140305ec0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140306ab0(void* object, uint32_t flags)
{
    FUN_140305ec0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140306ab0

// @f4 0x140306b20
namespace f4m_140306b20 {
class MemoryManager;
class BGSTalkingActivator;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTalkingActivator* FUN_140305e00(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTalkingActivator, static_cast<ENUM_FORM_ID>(28)> {
public:
    virtual BGSTalkingActivator* FUN_140306b20();
};

// src: RTTI identifies the form factory specialization.
BGSTalkingActivator* ConcreteFormFactory<BGSTalkingActivator, static_cast<ENUM_FORM_ID>(28)>::FUN_140306b20()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x158;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140305e00(storage);
    }
    return nullptr;
}
}   // namespace f4m_140306b20

// @f4 0x140306b70
namespace f4m_140306b70 {
class BGSTalkingActivator;

bool FUN_140306b70(const BGSTalkingActivator*)
{
    return false;
}
}   // namespace f4m_140306b70

// @f4 0x140306b80
namespace f4m_140306b80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTalkingActivator factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTalkingActivatorFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1c);
}
}   // namespace f4m_140306b80

// @f4 0x140306b90
namespace f4m_140306b90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140306b90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140306b90

// @f4 0x140306ba0
namespace f4m_140306ba0 {
// Tells whether sandboxing ignores the activator: activator flag bit 1.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESObjectACTI)
class TESObjectACTI
{
public:
    bool FUN_140306ba0() const;

    unsigned char unknown000[0x140];
    uint16_t flags;
};

bool TESObjectACTI::FUN_140306ba0() const
{
    return ((flags >> 1) & 1) != 0;
}
}   // namespace f4m_140306ba0

// @f4 0x140306bb0
namespace f4m_140306bb0 {
// Virtual slot 6 of the talking activator object form factory; returns zero.
int FUN_140306bb0()
{
	return 0;
}
}   // namespace f4m_140306bb0

// @f4 0x140306bc0
namespace f4m_140306bc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140306bc0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140306bc0

// @f4 0x140306bd0
namespace f4m_140306bd0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTalkingActivator factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTalkingActivatorFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x21);
}
}   // namespace f4m_140306bd0

// @f4 0x140306be0
namespace f4m_140306be0 {
void *FUN_140306be0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x150);
}
}   // namespace f4m_140306be0

// @f4 0x140306bf0
namespace f4m_140306bf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_140306bf0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_140306bf0

// @f4 0x140306c00
namespace f4m_140306c00 {
class BGSTalkingActivator;

bool FUN_140306c00(const BGSTalkingActivator*)
{
    return true;
}
}   // namespace f4m_140306c00

// @f4 0x140306c10
namespace f4m_140306c10 {
class BGSTalkingActivator;

bool FUN_140306c10(const BGSTalkingActivator*)
{
    return false;
}
}   // namespace f4m_140306c10

// @f4 0x140306c20
namespace f4m_140306c20 {
uintptr_t FUN_140306c20(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_140306c20

// @f4 0x140306c30
namespace f4m_140306c30 {
// Does nothing (an empty override or callback).
void FUN_140306c30()
{
}
}   // namespace f4m_140306c30

// @f4 0x140306c40
namespace f4m_140306c40 {
// Does nothing (an empty override or callback).
void FUN_140306c40()
{
}
}   // namespace f4m_140306c40

// @f4 0x140306c50
namespace f4m_140306c50 {
// Does nothing (an empty override or callback).
void FUN_140306c50()
{
}
}   // namespace f4m_140306c50

// @f4 0x140306c60
namespace f4m_140306c60 {
// Does nothing (an empty override or callback).
void FUN_140306c60()
{
}
}   // namespace f4m_140306c60

// @f4 0x140306c70
namespace f4m_140306c70 {
class BGSTalkingActivator;

bool FUN_140306c70(const BGSTalkingActivator*)
{
    return true;
}
}   // namespace f4m_140306c70

// @f4 0x140306c80
namespace f4m_140306c80 {
struct Record_140306c80
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140306c80(const Record_140306c80* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140306c80

// @f4 0x140306c90
namespace f4m_140306c90 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_140306c90(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_140306c90

// @f4 0x140306ca0
namespace f4m_140306ca0 {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void FUN_140306ca0(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::FUN_140306ca0(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}
}   // namespace f4m_140306ca0

// @f4 0x140306cb0
namespace f4m_140306cb0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140306cb0 {
    uint8_t unknown0[86];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_140306cb0(Owner_140306cb0* p, bool value) { p->value = value; }
}   // namespace f4m_140306cb0

// @f4 0x140306cc0
namespace f4m_140306cc0 {
extern "C" void FUN_140306cc0(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xe00;

    uint8_t bit_check = static_cast<uint8_t>(edx & 1);
    uint8_t shifted_bit = static_cast<uint8_t>(bit_check << 6);

    *target = (*target & 0xbf) | shifted_bit;
}
}   // namespace f4m_140306cc0

// @f4 0x140306ce0
namespace f4m_140306ce0 {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void FUN_140306ce0(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::FUN_140306ce0(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}
}   // namespace f4m_140306ce0

// @f4 0x140306cf0
namespace f4m_140306cf0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140306cf0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140306cf0

// @f4 0x140306d10
namespace f4m_140306d10 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140306d10(void **item);
};

bool HolderStub::FUN_140306d10(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140306d10

// @f4 0x140306d50
namespace f4m_140306d50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140306d50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140306d50

// @f4 0x140306d60
namespace f4m_140306d60 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140306d60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140306d60

// @f4 0x140306db0
namespace f4m_140306db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140306db0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140306db0

// @f4 0x140306e20
namespace f4m_140306e20 {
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

int FUN_140306e20(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_140306e20

// @f4 0x140306e80
namespace f4m_140306e80 {
// Vtable of the allocator callback used by the owner below.  src: RTTI (vtable slot order)
struct AllocatorCallback {
    virtual bool allocate(unsigned int count, unsigned int itemSize) = 0;
    virtual bool reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize) = 0;
    virtual void deallocate() = 0;
    virtual void unusedEntry() = 0;
    virtual bool test(void* arg) = 0;
};

// Owner keeps a validity flag and the callback object.  src: reasoned name
struct Owner {
    bool* flag;
    AllocatorCallback* callback;
};

int FUN_140306e80(Owner* self, void* unused, void* arg) {
    if (arg) {
        *self->flag &= self->callback->test(arg);
    }
    return 1;
}
}   // namespace f4m_140306e80

// @f4 0x140306ec0
namespace f4m_140306ec0 {
struct Obj {
    void* p0;
    void* p8;
};

void FUN_141b42770(Obj* a);
void FUN_14072aa00(void* slot);
void FUN_14072ac20(void* dst, void* src, int flag);

// Initializes the object's slot from the source object's slot and returns the object.
Obj* FUN_140306ec0(Obj* a, Obj* b)
{
    FUN_141b42770(a);
    FUN_14072aa00(&a->p8);
    FUN_14072ac20(&a->p8, &b->p8, 0);
    return a;
}
}   // namespace f4m_140306ec0

// @f4 0x140306f10
namespace f4m_140306f10 {
extern "C" void FUN_1401b2cf0(void* self);
extern "C" void FUN_14072aa00(void* self);

struct Cls_140306f10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    uint16_t unk20;
    uint8_t unk22;
};

extern "C" Cls_140306f10* FUN_140306f10(Cls_140306f10* self)
{
    FUN_1401b2cf0(self);
    FUN_1401b2cf0(&self->unk08);
    FUN_14072aa00(&self->unk18);
    self->unk22 = 4;
    self->unk20 = 0xFFFF;
    self->unk10 = 0;
    return self;
}
}   // namespace f4m_140306f10
