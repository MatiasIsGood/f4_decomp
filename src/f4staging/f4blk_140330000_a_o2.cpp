// src/f4staging/f4blk_140330000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"

// @f4 0x14033a020
namespace f4m_14033a020 {
uint64_t FUN_1404108a0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14033a020(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint8_t>(arg4) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
        if (!(value1 == 0)) {
            if (!(arg2 == 0)) {
                return FUN_1404108a0(arg2, value1, arg3, arg4);
            }
            return arg2;
        }
        return arg2;
    }
    return arg2;
}
}   // namespace f4m_14033a020

// @f4 0x14033a050
namespace f4m_14033a050 {
extern void* DAT_1459d6fd0;
void FUN_1401435d0(void* object);

void FUN_14033a050(void* unused, void* first, void* second)
{
    if (first != NULL && second != NULL && second != DAT_1459d6fd0 && second == first)
    {
        FUN_1401435d0(first);
    }
}
}   // namespace f4m_14033a050

// @f4 0x14033a1c0
namespace f4m_14033a1c0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14033a1c0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14033a1c0

// @f4 0x14033a1f0
namespace f4m_14033a1f0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14033a1f0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14033a1f0

// @f4 0x14033a210
namespace f4m_14033a210 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESWeightForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSOpenCloseForm
{
public:
    virtual ~BGSOpenCloseForm();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectCONT :
    public TESBoundObject,
    public TESContainer,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESWeightForm,
    public BGSDestructibleObjectForm,
    public BGSOpenCloseForm,
    public BGSKeywordForm,
    public BGSForcedLocRefType,
    public BGSPropertySheet,
    public BGSNativeTerminalForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CCNT = 0x544e4343,   // the container contents
    COMPONENT_ID_CFLR = 0x524c4643,   // the forced location reference type
    COMPONENT_ID_CNTR = 0x52544e43,   // the native terminal
    COMPONENT_ID_CPRS = 0x53525043,   // the property sheet
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a container, or null.
BaseFormComponent* GetComponentsCONT(TESForm* form, unsigned int componentID)
{
    TESObjectCONT* const item = static_cast<TESObjectCONT*>(form);
    BaseFormComponent* component = 0;
    if (componentID == COMPONENT_ID_CCNT)
        component = static_cast<TESContainer*>(item);
    else if (componentID == COMPONENT_ID_CFLR)
        component = static_cast<BGSForcedLocRefType*>(item);
    else if (componentID == COMPONENT_ID_CNTR)
        component = static_cast<BGSNativeTerminalForm*>(item);
    else if (componentID == COMPONENT_ID_CPRS)
        component = static_cast<BGSPropertySheet*>(item);
    return component;
}
}   // namespace f4m_14033a210

// @f4 0x14033a280
namespace f4m_14033a280 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14033a280(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a280

// @f4 0x14033a300
namespace f4m_14033a300 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14033a300(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a300

// @f4 0x14033a380
namespace f4m_14033a380 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14033a380(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a380

// @f4 0x14033a400
namespace f4m_14033a400 {
extern void* DAT_1458d0800;

void FUN_14010d0b0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14033a400(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010d0b0(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a400

// @f4 0x14033a480
namespace f4m_14033a480 {
extern void* DAT_1458cf070;

void FUN_14010ced0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14033a480(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14010ced0(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033a480

// @f4 0x14033a530
namespace f4m_14033a530 {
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

bool FUN_14033a530(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14033a530

// @f4 0x14033a580
namespace f4m_14033a580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14033a580(ManagedObject* const& object)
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
}   // namespace f4m_14033a580

// @f4 0x14033a600
namespace f4m_14033a600 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14033a600(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14033a600

// @f4 0x14033a620
namespace f4m_14033a620 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14033a620(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14033a620

// @f4 0x14033a650
namespace f4m_14033a650 {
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

bool FUN_14033a650(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14033a650

// @f4 0x14033a6a0
namespace f4m_14033a6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14033a6a0(ManagedObject* const& object)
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
}   // namespace f4m_14033a6a0

// @f4 0x14033a700
namespace f4m_14033a700 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14033a700(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14033a700

// @f4 0x14033a720
namespace f4m_14033a720 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14033a720(void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14033a720

// @f4 0x14033a750
namespace f4m_14033a750 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14033a750(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14033a750

// @f4 0x14033a770
namespace f4m_14033a770 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14033a770(void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14033a770

// @f4 0x14033a7c0
namespace f4m_14033a7c0 {
class TESForm;
class FormEntryArray;

struct FormEntry14033a7c0 {
    TESForm* form;
};

struct FormTypeCollector14033a7c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14033a7c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14033a7c0(FormTypeCollector14033a7c0* collector, const FormEntry14033a7c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14033a7c0

// @f4 0x14033a800
namespace f4m_14033a800 {
void FUN_1400115b0(void* apArg1);

int FUN_14033a800(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14033a800

// @f4 0x14033a840
namespace f4m_14033a840 {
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
int FUN_14033a840(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14033a840

// @f4 0x14033a870
namespace f4m_14033a870 {
bool FUN_1401317f0(void* source, uint32_t* out, uint32_t size);

bool FUN_14033a870(void* source, uint64_t* out)
{
    uint32_t value = 0;
    bool ok = FUN_1401317f0(source, &value, 4);
    if (ok)
        *out = value;
    return ok;
}
}   // namespace f4m_14033a870

// @f4 0x14033a8b0
namespace f4m_14033a8b0 {
class TESForm;
class TESObjectCONT;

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
ConcreteFormFactory<TESObjectCONT, 31>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(31, this);
}
}   // namespace f4m_14033a8b0

// @f4 0x14033a920
namespace f4m_14033a920 {
class TESForm;
class TESObjectCONT;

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
ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory()
{
    FUN_140151c30(31);
    FUN_140151af0(this);
}
}   // namespace f4m_14033a920

// @f4 0x14033aa00
namespace f4m_14033aa00 {
class TESObjectCONT;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(void* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

template <class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

typedef ConcreteFormFactory<TESObjectCONT, 0x1f> ContainerFormFactory;

ContainerFormFactory* FUN_14033aa00(ContainerFormFactory* factory, unsigned int flags)
{
    factory->ContainerFormFactory::~ContainerFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14033aa00

// @f4 0x14033aa70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14033aa70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectCONT;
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

ConcreteFormFactory<TESObjectCONT, 31>* FUN_14033aa70(ConcreteFormFactory<TESObjectCONT, 31>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14033aa70
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14033aae0
namespace f4m_14033aae0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140338e60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14033aae0(void* object, uint32_t flags)
{
    FUN_140338e60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14033aae0

// @f4 0x14033ab40
namespace f4m_14033ab40 {
class MemoryManager;
class TESObjectCONT;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCONT* FUN_140338cb0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCONT, static_cast<ENUM_FORM_ID>(31)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCONT* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCONT* ConcreteFormFactory<TESObjectCONT, static_cast<ENUM_FORM_ID>(31)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x170;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140338cb0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14033ab40

// @f4 0x14033aba0
namespace f4m_14033aba0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCONT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCONTFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1f);
}
}   // namespace f4m_14033aba0

// @f4 0x14033abb0
namespace f4m_14033abb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14033abb0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14033abb0

// @f4 0x14033abc0
namespace f4m_14033abc0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectCONT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectCONTFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_14033abc0

// @f4 0x14033abd0
namespace f4m_14033abd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14033abd0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14033abd0

// @f4 0x14033abe0
namespace f4m_14033abe0 {
class ContainerFormFactory
{
public:
    unsigned int FUN_14033abe0() const;
};

// The factory's registered object type for TESObjectCONT.
unsigned int ContainerFormFactory::FUN_14033abe0() const
{
    return 3;
}
}   // namespace f4m_14033abe0

// @f4 0x14033abf0
namespace f4m_14033abf0 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* FUN_14033abf0(Obj* self) { return self->m_value; }
}   // namespace f4m_14033abf0

// @f4 0x14033ac00
namespace f4m_14033ac00 {
// Reasoned: bit 2 of the signed flag byte at 0x149.
struct FUN_14033ac00_Object
{
    uint32_t FUN_14033ac00() const;

    uint8_t unk000[0x149];
    char    flags; // 0x149
};

uint32_t FUN_14033ac00_Object::FUN_14033ac00() const
{
    return ((uint32_t)flags & 4) >> 2;
}
}   // namespace f4m_14033ac00

// @f4 0x14033ac10
namespace f4m_14033ac10 {
struct Obj {
    char m_pad_0x0[0x158];
    void* m_value;
};

void FUN_14033ac10(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14033ac10

// @f4 0x14033ac20
namespace f4m_14033ac20 {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void FUN_14033ac20(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::FUN_14033ac20(BGSVoiceType* voiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = voiceType;
}
}   // namespace f4m_14033ac20

// @f4 0x14033ac30
namespace f4m_14033ac30 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void FUN_14033ac30(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14033ac30

// @f4 0x14033ac40
namespace f4m_14033ac40 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14033ac40(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14033ac40

// @f4 0x14033ac60
namespace f4m_14033ac60 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14033ac60(void **item);
};

bool HolderStub::FUN_14033ac60(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14033ac60

// @f4 0x14033aca0
namespace f4m_14033aca0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14033aca0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14033aca0

// @f4 0x14033acb0
namespace f4m_14033acb0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14033acb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14033acb0

// @f4 0x14033ad00
namespace f4m_14033ad00 {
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

bool FUN_14033ad00(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14033ad00

// @f4 0x14033ad70
namespace f4m_14033ad70 {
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

int FUN_14033ad70(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_14033ad70

// @f4 0x14033add0
namespace f4m_14033add0 {
struct Item;

// Item test; slot 4 reports whether an item passes.
class ItemCheck
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual bool Passes(Item* item);
};

// Visitor that folds an item check over every item into one result.
struct AllItemsPassVisitor
{
    bool* result;      // 0x00
    ItemCheck* check;  // 0x08

    int FUN_14033add0(void* unused, Item* item);
};

// Clears the result when an item fails; always continues the visit.
int AllItemsPassVisitor::FUN_14033add0(void* unused, Item* item)
{
    if (item)
    {
        *result &= check->Passes(item);
    }
    return 1;
}
}   // namespace f4m_14033add0

// @f4 0x14033ae10
namespace f4m_14033ae10 {
struct Object;
struct Owner;
Owner* FUN_14033f7e0(Object* object);
void FUN_140343b60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14033ae10(Object* object)
{
    FUN_140343b60(FUN_14033f7e0(object), object);
}
}   // namespace f4m_14033ae10

// @f4 0x14033ae40
namespace f4m_14033ae40 {
struct Object;
struct Owner;
Owner* FUN_14033f7e0(Object* object);
void FUN_140344000(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14033ae40(Object* object)
{
    FUN_140344000(FUN_14033f7e0(object), object);
}
}   // namespace f4m_14033ae40

// @f4 0x14033ae70
namespace f4m_14033ae70 {
uint64_t FUN_140326c70();
uint64_t FUN_1401b2cf0(uint64_t);
uint64_t FUN_140052c50(uint64_t);
uint64_t FUN_140139560(uint64_t);
uint64_t FUN_140140f00(uint64_t);
uint64_t FUN_1400544c0(uint64_t);
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c790c8[];
extern unsigned char DAT_142c7d5c8[];
extern unsigned char DAT_142c7d908[];
extern unsigned char DAT_142c7d958[];
extern unsigned char DAT_142c7d9b8[];
extern unsigned char DAT_142c7d9f8[];
extern unsigned char DAT_142c7da28[];
extern unsigned char DAT_142c7da70[];
extern unsigned char DAT_142c7da98[];

uint64_t FUN_14033ae70(uint64_t arg1)
{
    FUN_140326c70();
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    FUN_1401b2cf0(arg1 + 0x70);
    FUN_140052c50(arg1 + 0x78);
    FUN_140139560(arg1 + 0xb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c790c8);
    FUN_140140f00(arg1 + 0xd0);
    FUN_1400544c0(arg1 + 0xf0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7d5c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c7d908);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c7d958);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c7d9b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c7d9f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c7da28);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c7da70);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c7da98);
    FUN_1401b2cf0(arg1 + 0x108);
    FUN_1401b2cf0(arg1 + 0x110);
    FUN_141b10fd0(arg1 + 0x138);
    FUN_141b10d00(arg1 + 0x148);
    *reinterpret_cast<uint64_t*>(arg1 + 0x118) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x120) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x130) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x20;
    return arg1;
}
}   // namespace f4m_14033ae70

// @f4 0x14033afc0
namespace f4m_14033afc0 {
extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c790c8[];
extern uint8_t DAT_142c7d5c8[];
extern uint8_t DAT_142c7d908[];
extern uint8_t DAT_142c7d958[];
extern uint8_t DAT_142c7d9b8[];
extern uint8_t DAT_142c7d9f8[];
extern uint8_t DAT_142c7da28[];
extern uint8_t DAT_142c7da70[];
extern uint8_t DAT_142c7da98[];
extern void FUN_140052c90(uint64_t);
extern void FUN_140139580(uint64_t);
extern void FUN_140140f30(uint64_t);
extern void FUN_140326ca0(uint64_t);
extern void FUN_14033b140(void);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_141b427e0(uint64_t);

void FUN_14033afc0(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c7d5c8);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c7d908);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c7d958);
  argument1[0x17] = reinterpret_cast<uint64_t>(DAT_142c7d9b8);
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c7d9f8);
  argument1[0x1a] = reinterpret_cast<uint64_t>(DAT_142c7da28);
  argument1[0x1b] = reinterpret_cast<uint64_t>(DAT_142c7da70);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c7da98);
  FUN_14033b140();
  if (argument1[0x27] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x27));
    *(uint32_t *)(argument1 + 0x29) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x29));
  FUN_141b11250((uint64_t)(argument1 + 0x27));
  FUN_141b427e0((uint64_t)(argument1 + 0x22));
  FUN_141b427e0((uint64_t)(argument1 + 0x21));
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140140f30((uint64_t)(argument1 + 0x1a));
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c790c8);
  FUN_140139580((uint64_t)(argument1 + 0x17));
  FUN_140052c90((uint64_t)(argument1 + 0xf));
  FUN_141b427e0((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  FUN_140326ca0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14033afc0
