// src/f4staging/f4blk_140480000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x14048b080
namespace f4m_14048b080 {
extern "C" void FUN_14285ffa0(void* manager, void* ptr);
extern "C" void* DAT_1459d96a0;

struct RefCounted_14048b080 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" void FUN_14048b080(void* self, RefCounted_14048b080* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    RefCounted_14048b080* old = *reinterpret_cast<RefCounted_14048b080**>(p + 0x1F8);
    if (old != value) {
        if (old != nullptr) {
            FUN_14285ffa0(DAT_1459d96a0, old);
        }
        *reinterpret_cast<RefCounted_14048b080**>(p + 0x1F8) = value;
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
    }
}
}   // namespace f4m_14048b080

// @f4 0x14048b0d0
namespace f4m_14048b0d0 {
extern "C" void* DAT_1459d96a0;
extern "C" void FUN_14285ffa0(void* self, void* ptr);

struct Target_14048b0d0 {
    uint8_t unk00[0x1f8];
    void* unk1f8;
};

extern "C" void FUN_14048b0d0(Target_14048b0d0* self)
{
    void* ptr = self->unk1f8;
    if (ptr != nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 8) == 1) {
        FUN_14285ffa0(DAT_1459d96a0, ptr);
        self->unk1f8 = nullptr;
    }
}
}   // namespace f4m_14048b0d0

// @f4 0x14048b110
namespace f4m_14048b110 {
struct ResultObject;

struct SourceObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual ResultObject* unknown3e0(int value);
};

struct ResultObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* target, int first, int second, float third, bool fourth, float fifth, void* sixth);
};

struct Owner
{
    uint8_t unknown000[0x1c0];
    void* unknown1c0;
};

extern float DAT_142c48d60;

bool FUN_14048b110(Owner* owner, void* context, SourceObject* source)
{
    if (owner->unknown1c0 == NULL || source == NULL)
        return false;
    ResultObject* result = source->unknown3e0(3);
    if (result == NULL)
        return false;
    result->unknown010(owner->unknown1c0, 0, 0, DAT_142c48d60, true, 0.0f, NULL);
    return true;
}
}   // namespace f4m_14048b110

// @f4 0x14048b1a0
namespace f4m_14048b1a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14048b1a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048b1a0

// @f4 0x14048b220
namespace f4m_14048b220 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14048b220(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048b220

// @f4 0x14048b2a0
namespace f4m_14048b2a0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14048b2a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048b2a0

// @f4 0x14048b330
namespace f4m_14048b330 {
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

bool FUN_14048b330(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14048b330

// @f4 0x14048b380
namespace f4m_14048b380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14048b380(ManagedObject* const& object)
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
}   // namespace f4m_14048b380

// @f4 0x14048b400
namespace f4m_14048b400 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14048b400(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14048b400

// @f4 0x14048b420
namespace f4m_14048b420 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14048b420(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14048b420

// @f4 0x14048b450
namespace f4m_14048b450 {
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

bool FUN_14048b450(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14048b450

// @f4 0x14048b4a0
namespace f4m_14048b4a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14048b4a0(ManagedObject* const& object)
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
}   // namespace f4m_14048b4a0

// @f4 0x14048b5e0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialType_DEFINED")
namespace f4m_14048b5e0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialType_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialType_DEFINED
class BGSMaterialType : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14048b5e0(FormReference<BGSMaterialType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSMaterialType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14048b5e0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialType_DEFINED")

// @f4 0x14048b660
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESImageSpace_DEFINED")
namespace f4m_14048b660 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESImageSpace_DEFINED
#define F4_FORM_REFERENCE_TESImageSpace_DEFINED
class TESImageSpace : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14048b660(FormReference<TESImageSpace>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESImageSpace*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14048b660
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESImageSpace_DEFINED")

// @f4 0x14048b6e0
namespace f4m_14048b6e0 {
class TESForm;
class TESWaterForm;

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
ConcreteFormFactory<TESWaterForm, 87>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(87, this);
}
}   // namespace f4m_14048b6e0

// @f4 0x14048b750
namespace f4m_14048b750 {
class TESForm;
class TESWaterForm;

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
ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory()
{
    FUN_140151c30(87);
    FUN_140151af0(this);
}
}   // namespace f4m_14048b750

// @f4 0x14048b7b0
namespace f4m_14048b7b0 {
// src: RTTI
class BGSMaterialType : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMaterialType.
BGSMaterialType* FUN_14048b7b0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMaterialType*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14048b7b0

// @f4 0x14048b7e0
namespace f4m_14048b7e0 {
// src: RTTI
class TESImageSpace : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESImageSpace.
TESImageSpace* FUN_14048b7e0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESImageSpace*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14048b7e0

// @f4 0x14048b820
namespace f4m_14048b820 {
struct WaterFormFactory
{
    const void* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c8a2d8[];

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(WaterFormFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

WaterFormFactory* FUN_14048b820(WaterFormFactory* factory, uint32_t deleteFlags)
{
    const uint8_t waterFormType = 0x57;
    factory->vtable = DAT_142c8a2d8;
    FUN_140151c30(waterFormType);
    FUN_140151af0(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14048b820

// @f4 0x14048b890
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048b890 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESWaterForm;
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

ConcreteFormFactory<TESWaterForm, 87>* FUN_14048b890(ConcreteFormFactory<TESWaterForm, 87>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048b890
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048b900
namespace f4m_14048b900 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140489cd0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14048b900(void* object, uint32_t flags)
{
    FUN_140489cd0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14048b900

// @f4 0x14048b960
namespace f4m_14048b960 {
class MemoryManager;
class TESWaterForm;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWaterForm* FUN_140489ba0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWaterForm, static_cast<ENUM_FORM_ID>(87)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWaterForm* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWaterForm* ConcreteFormFactory<TESWaterForm, static_cast<ENUM_FORM_ID>(87)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x228;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140489ba0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14048b960

// @f4 0x14048b9b0
namespace f4m_14048b9b0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWaterFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x57);
}
}   // namespace f4m_14048b9b0

// @f4 0x14048b9c0
namespace f4m_14048b9c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14048b9c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048b9c0

// @f4 0x14048b9d0
namespace f4m_14048b9d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWaterFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14048b9d0

// @f4 0x14048b9e0
namespace f4m_14048b9e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14048b9e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048b9e0

// @f4 0x14048b9f0
namespace f4m_14048b9f0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESWaterFormFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1d);
}
}   // namespace f4m_14048b9f0

// @f4 0x14048ba00
namespace f4m_14048ba00 {
// FUN_14048ba00: the difference of two 32-bit words at the head of a block,
// the second sitting 0x10 bytes ahead of the first.
int FUN_14048ba00(uint32_t* block) { return block[4] - block[0]; }
}   // namespace f4m_14048ba00

// @f4 0x14048ba10
namespace f4m_14048ba10 {
float FUN_142936d92(float, float);

extern float DAT_142c5fdb4;

uint64_t FUN_14048ba10(uint64_t arg1, uint64_t arg2)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = *reinterpret_cast<const float*>(arg1);
    const float callResult1 = FUN_142936d92(value2, value1);
    const float value4 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float callResult2 = FUN_142936d92(value6, value4);
    const float value8 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
    const float callResult3 = FUN_142936d92(value10, value8);
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value12;
    return arg2;
}
}   // namespace f4m_14048ba10

// @f4 0x14048bd70
namespace f4m_14048bd70 {
uint32_t FUN_14048bd70(uint32_t first, uint32_t second)
{
    uint32_t result = 0;
    uint32_t shift = 24;
    uint32_t mask;

    for (mask = 0xff000000; mask != 0; mask >>= 8)
    {
        uint32_t firstChannel = (first & mask) >> shift;
        uint32_t secondChannel = (second & mask) >> shift;
        uint32_t averaged = (firstChannel + secondChannel) >> 1;

        result = (result << 8) | averaged;
        shift -= 8;
    }

    return result;
}
}   // namespace f4m_14048bd70

// @f4 0x14048be80
namespace f4m_14048be80 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class TESWeather
{
public:
    struct WeatherSound;
    class WeatherSoundList : public BSSimpleList<WeatherSound*>
    {
    public:
        void FlushList();
    };
};

void FUN_14048f1b0(BSSimpleList<TESWeather::WeatherSound*>* list, void (*fn)(void*, void*), void* context);

// src: PC_PDB_2019 0x14048be80
void TESWeather::WeatherSoundList::FlushList()
{
    BSSimpleList<WeatherSound*>* it = this;
    while (it && it->m_item)
    {
        WeatherSound* sound = it->m_item;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(sound, false);
        it = it->m_pkNext;
    }
    while (m_pkNext)
    {
        BSSimpleList<WeatherSound*>* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        BSSimpleList<WeatherSound*>* node = m_pkNext;
        if (node)
        {
            FUN_14048f1b0(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        m_pkNext = next;
    }
    m_item = 0;
}
}   // namespace f4m_14048be80

// @f4 0x14048bf70
namespace f4m_14048bf70 {
struct RecordReader
{
    const uint8_t* buffer;
    size_t bufferSize;
    const uint8_t* cursor;
    uint16_t version;

    void ReadByte(uint8_t& value)
    {
        value = *cursor++;
    }

    void ReadProperties(uint8_t (&properties)[4])
    {
        ReadByte(properties[0]);
        ReadByte(properties[1]);
        ReadByte(properties[2]);
        ReadByte(properties[3]);
    }

    void ReadId(uint32_t& id)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&id);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct RecordData
{
    uint64_t id;
    uint8_t properties[4];
};

void FUN_14048bf70(RecordData* record, RecordReader* reader)
{
    uint32_t id = 0;
    if (reader->version >= 130)
    {
        reader->ReadId(id);
        reader->ReadProperties(record->properties);
    }
    else
    {
        reader->ReadId(id);
        reader->cursor += 4;
        reader->ReadProperties(record->properties);
    }
    record->id = id;
}
}   // namespace f4m_14048bf70
