// src/f4staging/f4blk_1402e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1402ee060
namespace f4m_1402ee060 {
class TESForm;
class BGSExplosion;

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
ConcreteFormFactory<BGSExplosion, 90>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(90, this);
}
}   // namespace f4m_1402ee060

// @f4 0x1402ee0d0
namespace f4m_1402ee0d0 {
class TESForm;
class BGSExplosion;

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
ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory()
{
    FUN_140151c30(90);
    FUN_140151af0(this);
}
}   // namespace f4m_1402ee0d0

// @f4 0x1402ee170
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ee170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSExplosion;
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

ConcreteFormFactory<BGSExplosion, 90>* FUN_1402ee170(ConcreteFormFactory<BGSExplosion, 90>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ee170
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ee1e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ee1e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSExplosion;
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

ConcreteFormFactory<BGSExplosion, 90>* FUN_1402ee1e0(ConcreteFormFactory<BGSExplosion, 90>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ee1e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ee250
namespace f4m_1402ee250 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402ed340(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402ee250(void* object, uint32_t flags)
{
    FUN_1402ed340(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ee250

// @f4 0x1402ee2b0
namespace f4m_1402ee2b0 {
class MemoryManager;
class BGSExplosion;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSExplosion* FUN_1402ed140(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSExplosion, static_cast<ENUM_FORM_ID>(90)> {
public:
    virtual BGSExplosion* FUN_1402ee2b0();
};

// src: RTTI identifies the form factory specialization.
BGSExplosion* ConcreteFormFactory<BGSExplosion, static_cast<ENUM_FORM_ID>(90)>::FUN_1402ee2b0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x148;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402ed140(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ee2b0

// @f4 0x1402ee300
namespace f4m_1402ee300 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSExplosion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSExplosionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5a);
}
}   // namespace f4m_1402ee300

// @f4 0x1402ee310
namespace f4m_1402ee310 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ee310(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ee310

// @f4 0x1402ee320
namespace f4m_1402ee320 {
struct Obj {
    char m_pad_0x0[0xf0];
    void* m_value;
};

void* FUN_1402ee320(Obj* self) { return self->m_value; }
}   // namespace f4m_1402ee320

// @f4 0x1402ee330
namespace f4m_1402ee330 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSExplosion factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSExplosionFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402ee330

// @f4 0x1402ee340
namespace f4m_1402ee340 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ee340(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ee340

// @f4 0x1402ee350
namespace f4m_1402ee350 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSExplosion factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402ee350(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(34);
}
}   // namespace f4m_1402ee350

// @f4 0x1402ee360
namespace f4m_1402ee360 {
bool FUN_1402ee360(const void *object, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 0x5f8) & mask) != 0;
}
}   // namespace f4m_1402ee360

// @f4 0x1402ee370
namespace f4m_1402ee370 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1402ee370(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402ee370

// @f4 0x1402ee390
namespace f4m_1402ee390 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1402ee390(void **item);
};

bool HolderStub::FUN_1402ee390(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402ee390

// @f4 0x1402ee3d0
namespace f4m_1402ee3d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402ee3d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402ee3d0

// @f4 0x1402ee3e0
namespace f4m_1402ee3e0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402ee3e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ee3e0

// @f4 0x1402ee430
namespace f4m_1402ee430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ee430(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ee430

// @f4 0x1402ee4a0
namespace f4m_1402ee4a0 {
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

int FUN_1402ee4a0(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1402ee4a0

// @f4 0x1402ee500
namespace f4m_1402ee500 {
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
int FUN_1402ee500(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1402ee500

// @f4 0x1402ee580
namespace f4m_1402ee580 {
namespace packed_record {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;

    void ReadWord(void* value) {
        uint8_t* output = static_cast<uint8_t*>(value);
        for (unsigned i = 0; i < sizeof(uint32_t); ++i) {
            *output++ = *cursor;
            ++cursor;
        }
    }
};

struct Record {
    uint32_t leading[6];
    uint64_t widened[4];
    uint32_t trailing[3];
};
}

// src: six leading words, four widened words and three trailing words in the stream.
void ReadMixedWidthRecord(packed_record::Record* output, packed_record::Reader* reader) {
    uint32_t first = 0;
    uint32_t second = 0;
    uint32_t third = 0;
    uint32_t fourth = 0;

    reader->ReadWord(&output->leading[0]);
    reader->ReadWord(&output->leading[1]);
    reader->ReadWord(&output->leading[2]);
    reader->ReadWord(&output->leading[3]);
    reader->ReadWord(&output->leading[4]);
    reader->ReadWord(&output->leading[5]);
    reader->ReadWord(&first);
    reader->ReadWord(&second);
    reader->ReadWord(&third);
    reader->ReadWord(&fourth);
    reader->ReadWord(&output->trailing[0]);
    reader->ReadWord(&output->trailing[1]);
    reader->ReadWord(&output->trailing[2]);

    output->widened[0] = first;
    output->widened[1] = second;
    output->widened[2] = third;
    output->widened[3] = fourth;
}
}   // namespace f4m_1402ee580

// @f4 0x1402ee8c0
namespace f4m_1402ee8c0 {
extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c6fd58[];
extern unsigned char DAT_142c70668[];
extern unsigned char DAT_142c709a8[];
extern unsigned char DAT_142c709f8[];
extern unsigned char DAT_142c70a58[];
extern unsigned char DAT_142c70aa8[];
extern float DAT_1436e1ad0;

void FUN_14015af70(void*);
void FUN_14015fd20(void*);
void FUN_1401b2cf0(void*);
void FUN_140324310(void*);

void* FUN_1402ee8c0(void* rsi)
{
    FUN_140324310(rsi);
    *(void**)((uint8_t*)rsi + 0x68) = (void*)DAT_142c4c1b8;
    FUN_1401b2cf0((uint8_t*)rsi + 0x70);
    FUN_14015fd20((uint8_t*)rsi + 0x78);
    *(void**)((uint8_t*)rsi + 0xa8) = (void*)DAT_142c6fd58;
    FUN_14015af70((uint8_t*)rsi + 0xb0);
    *(void**)rsi = (void*)DAT_142c70668;
    *(void**)((uint8_t*)rsi + 0x68) = (void*)DAT_142c709a8;
    *(void**)((uint8_t*)rsi + 0x78) = (void*)DAT_142c709f8;
    *(void**)((uint8_t*)rsi + 0xa8) = (void*)DAT_142c70a58;
    *(void**)((uint8_t*)rsi + 0xb0) = (void*)DAT_142c70aa8;
    uint64_t rax = 0;
    (&*(uint64_t*)((uint8_t*)rsi + 0xd0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xd8))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xe0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xe8))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xf0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xf8))[0] = rax;
    *(uint32_t*)((uint8_t*)rsi + 0x100) = 0;
    (&*(uint8_t*)((uint8_t*)rsi + 0x1a))[0] = 0x34;
    *(uint64_t*)((uint8_t*)rsi + 0xc0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xc8) = rax;
    float xmm0 = DAT_1436e1ad0;
    *(uint64_t*)((uint8_t*)rsi + 0xfc) = rax;
    *(uint32_t*)((uint8_t*)rsi + 0xf8) = 0;
    (&*(float*)((uint8_t*)rsi + 0xd0))[0] = xmm0;
    *(uint32_t*)((uint8_t*)rsi + 0xd4) = 0;
    *(uint64_t*)((uint8_t*)rsi + 0xd8) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xe0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xf0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xe8) = rax;
    return rsi;
}
}   // namespace f4m_1402ee8c0

// @f4 0x1402ee9f0
namespace f4m_1402ee9f0 {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* pString;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
    virtual void InitializeDataComponent();
};

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad[0x60];
};

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject() throw();
};

class TESFullName : public BaseFormComponent
{
public:

    BSFixedStringCS fullName;
};

class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel() throw();
    char pad[0x30 - 8];
};

class BGSPreloadable : public BaseFormComponent
{
public:
    virtual ~BGSPreloadable() throw() {}
};

class TESImageSpaceModifiableForm : public BaseFormComponent
{
public:
    virtual ~TESImageSpaceModifiableForm() throw() {}
};

class BGSHazard : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public TESImageSpaceModifiableForm
{
public:
    virtual ~BGSHazard() throw();
    char data[0xc0 - 0xb8 + 0x48];
};

// src: PC_PDB_2019 0x1402ee9f0
BGSHazard::~BGSHazard() throw()
{
}
}   // namespace f4m_1402ee9f0

// @f4 0x1402eea60
namespace f4m_1402eea60 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402eea60(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_1402eea60

// @f4 0x1402eea70
namespace f4m_1402eea70 {
// Sets a hazard form's data to its defaults: everything zero except the target interval.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; BGSHazardData after CommonLibF4 TESBoundObjects.h.
class MagicItem;
class TESObjectLIGH;
class BGSImpactDataSet;
class BGSSoundDescriptorForm;

extern float DAT_1436e1ad0;              // the default target interval

struct BGSHazardData
{
    uint32_t limit;
    float radius;
    float lifetime;
    float imageSpaceRadius;
    float targetInterval;
    uint32_t flags;
    MagicItem* spell;
    TESObjectLIGH* light;
    BGSImpactDataSet* impactDataSet;
    BGSSoundDescriptorForm* sound;
    float fullEffectRadius;
    float taperWeight;
    float taperCurve;
};

// src: RTTI (BGSHazard)
class BGSHazard
{
public:
    void FUN_1402eea70();

    unsigned char unknown000[0xC0];
    BGSHazardData data;
};

void BGSHazard::FUN_1402eea70()
{
    data.limit = 0;
    data.radius = 0.0f;
    data.lifetime = 0.0f;
    data.imageSpaceRadius = 0.0f;
    data.targetInterval = DAT_1436e1ad0;
    data.taperWeight = 0.0f;
    data.taperCurve = 0.0f;
    data.fullEffectRadius = 0.0f;
    data.flags = 0;
    data.spell = 0;
    data.light = 0;
    data.sound = 0;
    data.impactDataSet = 0;
}
}   // namespace f4m_1402eea70

// @f4 0x1402eead0
namespace f4m_1402eead0 {
// BGSHazard::Load  // src: PDB 1.10.155

// Cell's temporary loading data, stored in thread-local storage.  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

// src: PDB 1.10.155
struct TESFile
{
    char reserved00[0x2b8];
    uint32_t m_actualChunkSize; // +0x2b8
};

// src: PDB 1.10.155
struct TESFullName
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct TESModel
{
    char reserved00[0x40];
};

// src: PDB 1.10.155
struct BGSHazardData
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct BGSModTemplateItems
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct AutoScrapBuffer
{
    char* pPtr; // +0
};

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

// BGSHazard vtable order  // src: PDB 1.10.155
struct BGSHazard
{
    virtual void v00() = 0; // +0x000
    virtual void v01() = 0; // +0x008
    virtual void v02() = 0; // +0x010
    virtual void v03() = 0; // +0x018
    virtual void v04() = 0; // +0x020
    virtual void v05() = 0; // +0x028
    virtual void v06() = 0; // +0x030
    virtual void v07() = 0; // +0x038
    virtual void ClearData() = 0; // +0x040 slot 8
    virtual void v09() = 0; // +0x048
    virtual void v10() = 0; // +0x050
    virtual void v11() = 0; // +0x058
    virtual void v12() = 0; // +0x060
    virtual void v13() = 0; // +0x068
    virtual void v14() = 0; // +0x070
    virtual void v15() = 0; // +0x078
    virtual void v16() = 0; // +0x080
    virtual void v17() = 0; // +0x088
    virtual void v18() = 0; // +0x090
    virtual void v19() = 0; // +0x098
    virtual void v20() = 0; // +0x0a0
    virtual void v21() = 0; // +0x0a8
    virtual void v22() = 0; // +0x0b0
    virtual void v23() = 0; // +0x0b8
    virtual void v24() = 0; // +0x0c0
    virtual void v25() = 0; // +0x0c8
    virtual void v26() = 0; // +0x0d0
    virtual void v27() = 0; // +0x0d8
    virtual void v28() = 0; // +0x0e0
    virtual void v29() = 0; // +0x0e8
    virtual void v30() = 0; // +0x0f0
    virtual void v31() = 0; // +0x0f8
    virtual void v32() = 0; // +0x100
    virtual void v33() = 0; // +0x108
    virtual void v34() = 0; // +0x110
    virtual void v35() = 0; // +0x118
    virtual void v36() = 0; // +0x120
    virtual void v37() = 0; // +0x128
    virtual void v38() = 0; // +0x130
    virtual void v39() = 0; // +0x138
    virtual void v40() = 0; // +0x140
    virtual void v41() = 0; // +0x148
    virtual void v42() = 0; // +0x150
    virtual void LoadObjectBound(TESFile* file) = 0; // +0x158 slot 43
    virtual void v44() = 0; // +0x160
    virtual void LoadPreviewTransform(TESFile* file) = 0; // +0x168 slot 45
    virtual void v46() = 0; // +0x170
    virtual void v47() = 0; // +0x178
    virtual void v48() = 0; // +0x180
    virtual void v49() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void v52() = 0; // +0x1a0
    virtual void v53() = 0; // +0x1a8
    virtual void v54() = 0; // +0x1b0
    virtual void v55() = 0; // +0x1b8
    virtual void v56() = 0; // +0x1c0
    virtual void v57() = 0; // +0x1c8
    virtual void v58() = 0; // +0x1d0
    virtual void SetFormEditorID(const char* text) = 0; // +0x1d8 slot 59
    virtual void v60() = 0; // +0x1e0
    virtual void v61() = 0; // +0x1e8
    virtual void v62() = 0; // +0x1f0
    virtual void v63() = 0; // +0x1f8
    virtual void v64() = 0; // +0x200
    virtual void v65() = 0; // +0x208
    virtual void v66() = 0; // +0x210
    virtual void v67() = 0; // +0x218
    virtual BGSModTemplateItems* GetObjectTemplate() = 0; // +0x220 slot 68

    char reserved08[0x60]; // +0x008
    TESFullName fullName; // +0x068
    TESModel model; // +0x078
    void* pFormImageSpaceModifying; // +0x0b8
    BGSHazardData Data; // +0x0c0
};

// src: PDB 1.10.155
unsigned char FUN_1401312a0(TESFile* file);
void FUN_140154520(BGSHazard* self, TESFile* file);
void FUN_140153d70(BGSHazard* self, bool initialized);
int FUN_1401316e0(TESFile* file);
bool FUN_140131730(TESFile* file);
void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void FUN_140154230(BGSHazard* self, TESFile* file);
void FUN_1401544d0(BGSHazard* self, TESFile* file);
void FUN_140159870(TESFullName* name, TESFile* file);
void FUN_1401600f0(TESModel* model, TESFile* file);
void FUN_1402ef3a0(TESFile* file, BGSHazardData* data);
void FUN_141b0ecc0(AutoScrapBuffer* buffer, uint32_t size, uint32_t alignment);
void FUN_141b0ed40(AutoScrapBuffer* buffer);
void FUN_140051400(BGSModTemplateItems* items, TESFile* file);

char FUN_1402eead0(BGSHazard* self, TESFile* apFile)
{
    if (FUN_1401312a0(apFile) != 0x34)
        return 0;

    self->ClearData();
    FUN_140154520(self, apFile);
    FUN_140153d70(self, false);

    int chunk = FUN_1401316e0(apFile);
    if (chunk != 0)
    {
    for (;;)
    {
        switch (chunk)
        {
        case 0x44414d56: // VMData
            FUN_140154230(self, apFile);
            break;

        case 0x44494445: // EDID
        {
            AutoScrapBuffer buffer;
            AllocationTagScope scope(0x62);

            FUN_141b0ecc0(&buffer, apFile->m_actualChunkSize, 8);
            char* text = buffer.pPtr;
            FUN_1401317f0(apFile, text, apFile->m_actualChunkSize);
            self->SetFormEditorID(text);
            FUN_141b0ed40(&buffer);
            DAT_146a8c9c0 = scope.saved;
            break;
        }

        case 0x444e424f: // OBND
            self->LoadObjectBound(apFile);
            break;

        case 0x4554424f: // template
        case 0x4c4d424f: // template
        case 0x544c424f: // template
        {
            BGSModTemplateItems* items = self->GetObjectTemplate();
            if (items != nullptr)
                FUN_140051400(items, apFile);
            break;
        }

        case 0x4c444f4d: // model
        case 0x54444f4d: // model
            FUN_1401600f0(&self->model, apFile);
            break;

        case 0x4c4c5546: // FULL
            FUN_140159870(&self->fullName, apFile);
            break;

        case 0x4d414e44: // DNAM
            FUN_1402ef3a0(apFile, &self->Data);
            break;

        case 0x4d414e4d: // IMPS
        {
            uint32_t imageModifier = 0;
            FUN_1401317f0(apFile, &imageModifier, 4);
            self->pFormImageSpaceModifying = (void*)(uint64_t)imageModifier;
            break;
        }

        case 0x4e525450: // preview transform
            self->LoadPreviewTransform(apFile);
            break;

        case 0x50435453: // SCTP
            FUN_1401544d0(self, apFile);
            break;

        default:
            break;
        }

        if (FUN_140131730(apFile))
        {
            chunk = FUN_1401316e0(apFile);
            if (chunk != 0)
                continue;
        }
        break;
    }
    }
    return 1;
}
}   // namespace f4m_1402eead0

// @f4 0x1402eed40
namespace f4m_1402eed40 {
class TESForm{public:virtual ~TESForm();unsigned f8,fc,flags,f14;bool IsDeleted()const{return (flags>>3)&1;}void* FUN_140153690(int);void FUN_140153d70(bool);};
class TESObjectLIGH:public TESForm{};class MagicItem:public TESForm{};class BGSImpactDataSet:public TESForm{};
void FUN_1401549f0(unsigned&,void*);TESForm* FUN_140152c90(unsigned);void* FUN_14082f6b0(unsigned);
class Object:public TESForm{public:
void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;MagicItem* d8;TESObjectLIGH* e0;BGSImpactDataSet* e8;void* f0;void FUN_1402eed40();};
void Object::FUN_1402eed40(){if(IsDeleted())return;unsigned id;id=(unsigned)(size_t)e0;if(id){FUN_1401549f0(id,FUN_140153690(-1));e0=dynamic_cast<TESObjectLIGH*>(FUN_140152c90(id));}id=(unsigned)(size_t)f0;if(id){FUN_1401549f0(id,FUN_140153690(-1));f0=FUN_14082f6b0(id);}id=(unsigned)(size_t)d8;if(id){FUN_1401549f0(id,FUN_140153690(-1));d8=dynamic_cast<MagicItem*>(FUN_140152c90(id));}id=(unsigned)(size_t)e8;if(id){FUN_1401549f0(id,FUN_140153690(-1));e8=dynamic_cast<BGSImpactDataSet*>(FUN_140152c90(id));}FUN_140153d70(true);}
}   // namespace f4m_1402eed40

// @f4 0x1402eeed0
namespace f4m_1402eeed0 {
uint64_t FUN_1404ace70(uint64_t);

uint64_t FUN_1402eeed0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_1404ace70(value1);
        if (!(callResult1 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x68);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1402eeed0

// @f4 0x1402eef20
namespace f4m_1402eef20 {
extern "C" int FUN_141b42170(void* self);
extern "C" void FUN_1402eb200(void* self);

extern "C" void FUN_1402eef20(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (FUN_141b42170(p + 0x80)) {
        void** obj = reinterpret_cast<void**>(p + 0x78);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void* (__fastcall *VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(vtable[7])(obj);
        FUN_1402eb200(result);
    }
}
}   // namespace f4m_1402eef20

// @f4 0x1402eef60
namespace f4m_1402eef60 {
struct Primary_1402eef60 {
    virtual void unk00();
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
};

struct Secondary_1402eef60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* arg, uint32_t flags, void* data, void* extra);
};

struct Handler_1402eef60 : Primary_1402eef60, Secondary_1402eef60 {
};

struct Owner_1402eef60 {
    uint8_t unk00[0x40];
    Handler_1402eef60* handler;   
};

struct Context_1402eef60 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

int FUN_141b42170(void* object);
int FUN_1400fead0(void* object);
void* FUN_14007a5e0(void* object);
void FUN_1401376b0(void* target, void* arg, Context_1402eef60* context);

void FUN_1402eef60(uint8_t* self, void* data, uint32_t flags, void* extra)
{
    if (FUN_141b42170(self - 0x28)) {
        uint8_t* base = self - 0xa8;
        void* target;
        if (base != 0)
            target = self - 0x30;
        else
            target = 0;

        int value = FUN_1400fead0(base);

        Context_1402eef60 context;
        context.unk00 = value;
        context.unk04 = 0;
        context.unk08 = (uint8_t)((context.unk08 & 0xfd) | 0x3d);

        void* holder = FUN_14007a5e0(data);
        FUN_1401376b0(*(void**)holder, target, &context);
    }

    Handler_1402eef60* handler = ((Owner_1402eef60*)self)->handler;
    if (handler != 0) {
        handler->unk38(data, flags, extra, 0);
    }
}
}   // namespace f4m_1402eef60
