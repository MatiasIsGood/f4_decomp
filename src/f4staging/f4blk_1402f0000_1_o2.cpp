// src/f4staging/f4blk_1402f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1402f1160
namespace f4m_1402f1160 {
uint64_t FUN_140153d70(uint64_t, uint8_t);
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_14082f6b0(uint32_t);

void FUN_1402f1160(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x118);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult361 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
            const uint32_t value541 = outputValue1;
            const uint64_t callResult581 = FUN_14082f6b0(value541);
            *reinterpret_cast<uint64_t*>(arg1 + 0x118) = callResult581;
        }
        FUN_140153d70(arg1, 1);
    }
}
}   // namespace f4m_1402f1160

// @f4 0x1402f11c0
namespace f4m_1402f11c0 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSNavmeshableObject
{
public:
    virtual ~BGSNavmeshableObject();
    uint64_t unk08, unk10, unk18;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

// The first part of the class: up to the components this function returns.
class BGSMovableStatic :
    public TESBoundObject,
    public BGSModelMaterialSwap,
    public BGSPropertySheet,
    public BGSForcedLocRefType,
    public BGSNavmeshableObject,
    public BGSDestructibleObjectForm,
    public BGSKeywordForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CDOF = 0x464f4443,   // the destruction data
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// The components of a static.
BaseFormComponent* FUN_140346970(TESForm* form, unsigned int componentID);

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a movable static, or null.
BaseFormComponent* GetComponentsMSTT(TESForm* form, unsigned int componentID)
{
    BGSMovableStatic* const item = static_cast<BGSMovableStatic*>(form);
    BaseFormComponent* component;
    if (componentID == COMPONENT_ID_CDOF)
        component = static_cast<BGSDestructibleObjectForm*>(item);
    else if (componentID == COMPONENT_ID_CKWD)
        component = static_cast<BGSKeywordForm*>(item);
    else
        component = FUN_140346970(form, componentID);
    return component;
}
}   // namespace f4m_1402f11c0

// @f4 0x1402f1200
namespace f4m_1402f1200 {
class TESForm;
class BGSMovableStatic;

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
ConcreteFormFactory<BGSMovableStatic, 38>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(38, this);
}
}   // namespace f4m_1402f1200

// @f4 0x1402f1280
namespace f4m_1402f1280 {
class TESForm;
class BGSMovableStatic;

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
ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory()
{
    FUN_140151c30(38);
    FUN_140151af0(this);
}
}   // namespace f4m_1402f1280

// @f4 0x1402f12b0
namespace f4m_1402f12b0 {
class BGSMovableStatic;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

// Destructor of the movable static factory: unregisters form type 0x26.
void FUN_1402f12b0(ConcreteFormFactory<BGSMovableStatic, 0x26>* factory)
{
    factory->ConcreteFormFactory<BGSMovableStatic, 0x26>::~ConcreteFormFactory();
}
}   // namespace f4m_1402f12b0

// @f4 0x1402f1320
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f1320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSMovableStatic;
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

ConcreteFormFactory<BGSMovableStatic, 38>* FUN_1402f1320(ConcreteFormFactory<BGSMovableStatic, 38>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f1320
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f1390
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f1390 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSMovableStatic;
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

ConcreteFormFactory<BGSMovableStatic, 38>* FUN_1402f1390(ConcreteFormFactory<BGSMovableStatic, 38>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f1390
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f1400
namespace f4m_1402f1400 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402f0ce0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402f1400(void* object, uint32_t flags)
{
    FUN_1402f0ce0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f1400

// @f4 0x1402f1460
namespace f4m_1402f1460 {
class MemoryManager;
class BGSMovableStatic;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMovableStatic* FUN_1402f0c20(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMovableStatic, static_cast<ENUM_FORM_ID>(38)> {
public:
    virtual BGSMovableStatic* FUN_1402f1460();
};

// src: RTTI identifies the form factory specialization.
BGSMovableStatic* ConcreteFormFactory<BGSMovableStatic, static_cast<ENUM_FORM_ID>(38)>::FUN_1402f1460()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x128;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402f0c20(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402f1460

// @f4 0x1402f14b0
namespace f4m_1402f14b0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMovableStatic factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMovableStaticFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x26);
}
}   // namespace f4m_1402f14b0

// @f4 0x1402f14c0
namespace f4m_1402f14c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f14c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f14c0

// @f4 0x1402f14d0
namespace f4m_1402f14d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMovableStatic factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMovableStaticFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_1402f14d0

// @f4 0x1402f14e0
namespace f4m_1402f14e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f14e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f14e0

// @f4 0x1402f14f0
namespace f4m_1402f14f0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMovableStatic factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMovableStaticFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x2a);
}
}   // namespace f4m_1402f14f0

// @f4 0x1402f1500
namespace f4m_1402f1500 {
class BGSMovableStatic;

bool FUN_1402f1500(const BGSMovableStatic*)
{
    return true;
}
}   // namespace f4m_1402f1500

// @f4 0x1402f1510
namespace f4m_1402f1510 {
// Reasoned: whether flag bit 2 (at 0x10) is set or the type (0x14) is 0x34.
struct FUN_1402f1510_Object
{
    bool FUN_1402f1510() const;
    bool IsBit2() const { return ((flags >> 2) & 1) ? true : false; }

    uint8_t  unk00[0x10];
    uint32_t flags; // 0x10
    uint32_t type;  // 0x14
};

bool FUN_1402f1510_Object::FUN_1402f1510() const
{
    if (IsBit2() || type == 0x34)
        return true;
    return false;
}
}   // namespace f4m_1402f1510

// @f4 0x1402f1530
namespace f4m_1402f1530 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_1402f1530(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_1402f1530

// @f4 0x1402f1540
namespace f4m_1402f1540 {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

void FUN_1402f1540(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1402f1540

// @f4 0x1402f1550
namespace f4m_1402f1550 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1402f1550(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402f1550

// @f4 0x1402f1570
namespace f4m_1402f1570 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1402f1570(void **item);
};

bool HolderStub::FUN_1402f1570(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402f1570

// @f4 0x1402f15b0
namespace f4m_1402f15b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402f15b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f15b0

// @f4 0x1402f15c0
namespace f4m_1402f15c0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f15c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f15c0

// @f4 0x1402f1610
namespace f4m_1402f1610 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f1610(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402f1610

// @f4 0x1402f1680
namespace f4m_1402f1680 {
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

int FUN_1402f1680(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1402f1680

// @f4 0x1402f16e0
namespace f4m_1402f16e0 {
// FUN_1402f16e0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1402f16e0;

class Checker_1402f16e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1402f16e0* a_item);  // 20
};

struct Callback_1402f16e0 {
    bool*              result;   // 00
    Checker_1402f16e0* checker;  // 08

    uint32_t FUN_1402f16e0(void* a_key, Item_1402f16e0* a_item);
};

uint32_t Callback_1402f16e0::FUN_1402f16e0(void* a_key, Item_1402f16e0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1402f16e0

// @f4 0x1402f1720
namespace f4m_1402f1720 {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Attachment {
// The first part of the class: up to the attach points.
class Mod : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    AttachParentArray attachParents;   // 0x98
};
}}

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041   // the attach parent points
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of an object modification, or null.
BaseFormComponent* GetComponentsOMOD(TESForm* form, unsigned int componentID)
{
    BGSMod::Attachment::Mod* const item = static_cast<BGSMod::Attachment::Mod*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    return 0;
}
}   // namespace f4m_1402f1720

// @f4 0x1402f1740
namespace f4m_1402f1740 {
namespace BSStreamer
{
class ScrapAllocator {};

template <class A> class BaseT
{
public:
    char pad00[0x10];
    mutable const uint8_t* pCurrent;    // 0x10
    uint16_t usVersion;                 // 0x18
    char pad1a[6];
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
public:
    template <class T> const ScrapStreamer& operator>>(T& arValue) const
    {
        uint8_t* pDest = (uint8_t*)&arValue;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            pDest[i] = *pCurrent++;
        return *this;
    }
};
}

enum ENUM_FORM_ID { FORM_ID_NONE = 0 };

struct TESForm
{
    static ENUM_FORM_ID GetFormTypeFromFormString(unsigned int auiFormString);
};

namespace BGSMod
{
namespace Container
{
struct Data
{
    void Load(BSStreamer::ScrapStreamer& arStream);
    char pad00[0x18];
};
}

namespace Attachment
{
namespace Mod
{
struct Data : public Container::Data
{
    void Load(BSStreamer::ScrapStreamer& arStream);

    unsigned char cTargetFormType;           // 0x18
    unsigned char cMaxRank;                  // 0x19
    unsigned char cLvlsPerTierScaledOffset;  // 0x1a
    bool bOptional;                          // 0x1b
    bool bChildrenExclusive;                 // 0x1c
};

// src: PC_PDB_2019 0x1402f1740
void Data::Load(BSStreamer::ScrapStreamer& arStream)
{
    Container::Data::Load(arStream);
    if (arStream.usVersion < 52)
    {
        unsigned int uiUnused;
        arStream >> uiUnused;
    }
    if (arStream.usVersion >= 48)
    {
        arStream >> bOptional;
        arStream >> bChildrenExclusive;
    }
    if (arStream.usVersion >= 63)
    {
        unsigned int uitype = 0;
        arStream >> uitype;
        cTargetFormType = (unsigned char)TESForm::GetFormTypeFromFormString(uitype);
    }
    else if (arStream.usVersion >= 53)
    {
        arStream >> cTargetFormType;
    }
    if (arStream.usVersion >= 90)
        arStream >> cMaxRank;
    if (arStream.usVersion >= 107)
        arStream >> cLvlsPerTierScaledOffset;
}
}
}
}
}   // namespace f4m_1402f1740

// @f4 0x1402f1830
namespace f4m_1402f1830 {
extern "C" void* FUN_14004a490();
void* FUN_1402f1830() { return (char*)FUN_14004a490() + 0x8; }
}   // namespace f4m_1402f1830

// @f4 0x1402f1850
namespace f4m_1402f1850 {
class BGSLocalizedString {
public:
    BGSLocalizedString() throw();
    const char* data;
};

class TESForm {
public:
    TESForm() throw();
    virtual ~TESForm();
    virtual void FormSlot1();
    uint8_t formState[0x12];
    uint8_t formType;
    uint8_t formTail[5];
};

class TESFullName {
public:
    TESFullName() throw() {}
    virtual ~TESFullName();
    BGSLocalizedString name;
};

class TESDescription {
public:
    TESDescription() throw();
    virtual ~TESDescription();
    uint8_t state[0x10];
};

class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap() throw();
    virtual ~BGSModelMaterialSwap();
    uint8_t state[0x38];
};

class BGSAttachParentArray {
public:
    BGSAttachParentArray() throw();
    uint8_t state[0x18];
};

struct TKV2_1402f1850 {
    TKV2_1402f1850() throw() : value(0xffff) {}
    uint16_t value;
};

struct FilterArray_1402f1850 {
    FilterArray_1402f1850() throw() : data(0), count(0) {}
    void* data;
    uint32_t count;
    uint32_t pad;
};

namespace BGSMod {
class Container {
public:
    Container() throw() : data(0), count(0) {}
    void* data;
    uint32_t count;
    uint32_t pad;
};

namespace Attachment {
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap, public Container {
public:
    Mod() throw();
    virtual ~Mod();
    BGSAttachParentArray AttachParents;
    FilterArray_1402f1850 FilterKeywords;
    TKV2_1402f1850 pAttachPoint;
    uint8_t cTargetFormType;
    uint8_t cMaxRank;
    uint8_t cLvlsPerTierScaledOffset;
    char cPriority;
    uint8_t flags;
};
}
}

// src: PC_PDB_2019 0x1402f1850
BGSMod::Attachment::Mod::Mod() throw()
{
    cTargetFormType = 0;
    cMaxRank = 0;
    flags &= 0xfc;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
    formType = 0x90;
}
}   // namespace f4m_1402f1850

// @f4 0x1402f1920
namespace f4m_1402f1920 {
struct AttachmentConfig;
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};
struct FullName
{
    const void* vtable;
    const char* name;
};
struct Description
{
    const void* vtable;
    uint64_t textLocation;
    uint32_t descriptionId;
};
struct Model
{
    const void* vtable;
    const char* path;
    void* textureHashes;
    void* materialHashes;
    void* alternateTextures;
    uint32_t alternateTextureCount;
    void* modelData;
    uint32_t modelFlags;
    void* materialSwaps;
    uint32_t materialSwapCount;
};
struct AttachParents
{
    const void* vtable;
    void* entries;
    uint32_t count;
};
struct AttachmentData
{
    void* entries;
    uint32_t count;
    uint32_t includedModFlags;
    uint32_t targetType;
    uint16_t rank;

    void Initialize()
    {
        entries = 0;
        count = 0;
        targetType = 0xffff;
    }
};

struct AttachmentMod
{
    Form form;
    FullName fullName;
    Description description;
    Model model;
    AttachParents attachParents;
    AttachmentData data;
};

extern const void* DAT_142c4c1b8[];
extern const void* DAT_142c71508[];
extern const void* DAT_142c71768[];
extern const void* DAT_142c717b8[];
extern const void* DAT_142c717f8[];

void FUN_140151e30(Form* form);
void FUN_1401b2cf0(const char** name);
void FUN_14014fa00(Description* description);
void FUN_140052c50(Model* model);
void FUN_140046dd0(AttachParents* parents);
void FUN_1402f1af0(AttachmentMod* mod, const AttachmentConfig* config);

inline void InitializeModel(Model* model)
{
    FUN_140052c50(model);
    model->materialSwaps = 0;
    model->materialSwapCount = 0;
}

inline void ApplyConfig(AttachmentMod* mod, const AttachmentConfig* config)
{
    mod->data.rank = 0;
    mod->form.formType = 0x90;
    FUN_1402f1af0(mod, config);
}

AttachmentMod* FUN_1402f1920(AttachmentMod* mod, const AttachmentConfig* config)
{
    FUN_140151e30(&mod->form);
    mod->fullName.vtable = DAT_142c4c1b8;
    FUN_1401b2cf0(&mod->fullName.name);
    FUN_14014fa00(&mod->description);
    InitializeModel(&mod->model);
    mod->form.vtable = DAT_142c71508;
    mod->fullName.vtable = DAT_142c71768;
    mod->description.vtable = DAT_142c717b8;
    mod->model.vtable = DAT_142c717f8;
    FUN_140046dd0(&mod->attachParents);
    mod->data.Initialize();
    ApplyConfig(mod, config);
    return mod;
}
}   // namespace f4m_1402f1920

// @f4 0x1402f1a10
namespace f4m_1402f1a10 {
extern "C" void FUN_1402f2290(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_140046df0(void* self);
extern "C" void FUN_14004e630(void* self);
extern "C" void FUN_140052c90(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_140152030(void* self);

extern "C" uint8_t DAT_142c71508;
extern "C" uint8_t DAT_142c71768;
extern "C" uint8_t DAT_142c717b8;
extern "C" uint8_t DAT_142c717f8;
extern "C" uint8_t DAT_142c4bf38;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402f1a10 {
    void* vtbl00;
    uint8_t unk08[0x18];
    void* vtbl20;
    uint8_t unk28[0x08];
    void* vtbl30;
    uint8_t unk38[0x10];
    void* vtbl48;
    uint8_t unk50[0x38];
    uint8_t unk88[0x10];
    uint8_t unk98[0x18];
    void* unk_b0;
    uint32_t unk_b8;
};

extern "C" void FUN_1402f1a10(Cls_1402f1a10* self)
{
    self->vtbl00 = &DAT_142c71508;
    self->vtbl20 = &DAT_142c71768;
    self->vtbl30 = &DAT_142c717b8;
    self->vtbl48 = &DAT_142c717f8;
    FUN_1402f2290(self);
    void* rsi = self->unk_b0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rsi, false);
    self->unk_b0 = nullptr;
    self->unk_b8 = 0;
    FUN_140046df0(&self->unk98);
    FUN_14004e630(&self->unk88);
    FUN_140052c90(&self->vtbl48);
    void* rdi = &DAT_142c4bf38;
    self->vtbl30 = rdi;
    FUN_141b427e0(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtbl20 = rdi;
    FUN_140152030(self);
}
}   // namespace f4m_1402f1a10

// @f4 0x1402f1af0
namespace f4m_1402f1af0 {
struct Arg {
    uint8_t unk00[0x18];
    uint8_t b18;
    uint8_t b19;
    uint8_t b1A;
    uint8_t b1B;
    uint8_t b1C;
};

struct Obj {
    uint8_t unk00[0x88];
    uint8_t sub88[0x3A];
    uint8_t bC2;
    uint8_t bC3;
    uint8_t bC4;
    uint8_t unkC5;
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
};

extern void FUN_14004a6c0(void* sub88, Arg* arg);

// src: reasoned from disassembly
void FUN_1402f1af0(Obj* obj, Arg* arg) {
    FUN_14004a6c0(obj->sub88, arg);
    obj->bit0 = arg->b1B;
    obj->bit1 = arg->b1C;
    obj->bC2 = arg->b18;
    obj->bC3 = arg->b19;
    obj->bC4 = arg->b1A;
}
}   // namespace f4m_1402f1af0

// @f4 0x1402f1b70
namespace f4m_1402f1b70 {
class BSExtraData;
class BGSKeyword;
class ExtraDataList;
class TBO_InstanceData;
class TESObjectMISC;

class BSIntrusiveRefCounted {
public:
    unsigned int m_uiRefCount;
};

class BSReadWriteLock {
public:
    unsigned int uiWriteThread;
    volatile unsigned int uiLock;
};

class BaseExtraList {
public:
    BSExtraData* pHead;
    BSExtraData** pTail;
    unsigned char aPresence[8];
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(unsigned char acType) const;
    TBO_InstanceData* GetInstanceData() const;

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    const void* pValues;
    unsigned short usItemIndex;
};

class BGSKeywordForm : public BaseFormComponent {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
    const BGSKeywordForm* GetInstanceKeywordData(const TBO_InstanceData* apInstanceData) const;
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        kKeywordType_None = 0,
        kKeywordType_Component = 1,
        kKeywordType_ModAssociation = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

template <int Type>
class BGSTypedKeywordValue {
public:
    unsigned short usKeywordIndex;
};

struct KeywordCallback {
    bool* pUsable;
    const BGSKeywordForm** ppKeywords;
    const ExtraDataList* pExtra;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    template <class Func>
    void ForEachKeyword(const Func& arFunc) const;
    bool HasKeyword(BGSKeyword* apKeyword) const;

    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    void* pText;
};

class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    void* aData[7];
};

namespace BGSMod {
    class Container {
    public:
        void* pEntries;
        unsigned int uiCount;
    };

    namespace Attachment {
        class Mod;
    }
}

class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArray<2> Keywords;
};

// TESForm::GetFormComponent (unbound in f4decomp_symbols.json)
void* FUN_140154b60(TESForm* apForm, unsigned int auiChunkID);

struct ModIndexInner {
    bool* pUsable;
    const BGSMod::Attachment::Mod* pMod;
};

struct ModIndexOuter {
    bool* pFound;
    ModIndexInner* pInner;
};

struct ModIndexWrapper {
    ModIndexOuter* pOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda> (unbound lambda type)
void FUN_1402f4b10(const BGSObjectInstanceExtra* apExtra, ModIndexWrapper* apCallback);

class BGSMod::Attachment::Mod :
    public TESForm,
    public TESFullName,
    public TESDescription,
    public BGSModelMaterialSwap,
    public BGSMod::Container {
public:
    bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtra) const;

private:
    BGSTypedKeywordValueArray<5>* GetModAssociationArray() const;

    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

// src: PC_PDB_2019 0x1402f1b70
bool BGSMod::Attachment::Mod::CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtra) const {
    if (cTargetFormType == 0 || (apForm && apForm->cFormType == cTargetFormType)) {
        bool busable = true;
        BGSTypedKeywordValueArray<5>* pAssocs = GetModAssociationArray();
        if (pAssocs) {
            const BGSKeywordForm* pkeywords = BGSKeywordForm::GetFormAsKeywordForm(apForm);
            if (pkeywords) {
                pkeywords = pkeywords->GetInstanceKeywordData(arExtra.GetInstanceData());
                if (pkeywords) {
                    KeywordCallback kCallback;
                    kCallback.pUsable = &busable;
                    kCallback.ppKeywords = &pkeywords;
                    kCallback.pExtra = &arExtra;
                    pAssocs->ForEachKeyword(kCallback);
                }
            }
        }

        if (busable) {
            if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kKeywordType_ModAssociation, pAttachPoint.usKeywordIndex) && apForm) {
                const BGSObjectInstanceExtra* pObjInst =
                    static_cast<const BGSObjectInstanceExtra*>(arExtra.GetExtraData(0x35));
                BGSAttachParentArray* pAttachParents =
                    static_cast<BGSAttachParentArray*>(FUN_140154b60(apForm, 0x41505041));
                if (pAttachParents &&
                    pAttachParents->Keywords.HasKeyword(
                        BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kKeywordType_ModAssociation, pAttachPoint.usKeywordIndex))) {
                    return true;
                }
                busable = false;
                if (pObjInst) {
                    ModIndexInner kInner = { &busable, this };
                    bool bFound = false;
                    ModIndexOuter kOuter = { &bFound, &kInner };
                    ModIndexWrapper kWrapper = { &kOuter };
                    FUN_1402f4b10(pObjInst, &kWrapper);
                    return busable;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1402f1b70

// @f4 0x1402f1ce0
namespace f4m_1402f1ce0 {
// src: PC_PDB_2019 class and member names
class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        kObjectModAssociation = 4 // src: reasoned from the mod filter's keyword type
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};

struct INSTANCE_FILTER {
    unsigned int GetKeywordChance(BGSKeyword* keyword) const;
};

// src: PC_PDB_2019 component types
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent {
    unsigned int fileOffset;
    unsigned int chunkOffset;
    BSFixedString descriptionText;
};

namespace BSResource {
    struct ID;
}

class BGSMaterialSwap;

// src: reasoned from the model child resource and material swap members
class TESModel : public BaseFormComponent {
    BSFixedString modelName;
    BSResource::ID* textures;
    BSResource::ID* materials;
    unsigned int* addons;
    unsigned char textureCount;
    unsigned char materialCount;
    unsigned char addonCount;
    unsigned char flags;
};

class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
    unsigned int materialSwapFlags;
};

// src: PC_PDB_2019 typed keyword containers
template <unsigned int Type>
class BGSTypedKeywordValue {
public:
    unsigned short index;
};

template <unsigned int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* values;
    unsigned int size;

    // src: PC_PDB_2019 0x1402f4910
    template <class Visitor>
    void ForEachKeyword(const Visitor& visit) const
    {
        for (unsigned int index = 0; index < size; ++index) {
            BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(
                static_cast<BGSKeyword::KeywordType>(Type), values[index].index);
            if (!visit(keyword)) {
                break;
            }
        }
    }
};

class BGSAttachParentArray : public BaseFormComponent {
    BGSTypedKeywordValueArray<2> parents;
};

namespace BGSMod {
    class Container {
        void* propertyData;
        unsigned int propertyCount;
        unsigned int attachmentCount;
    };

    namespace Attachment {
        // src: PC_PDB_2019 class layout
        class Mod : public TESForm, public TESFullName, public TESDescription,
                    public BGSModelMaterialSwap, public Container {
        public:
            unsigned int GetFilterChance(const INSTANCE_FILTER& arFilter,
                                         const Mod* apParentMod,
                                         bool& arbOutDefault) const;

        private:
            BGSAttachParentArray AttachParents;
            BGSTypedKeywordValueArray<4> FilterKeywords;
            BGSTypedKeywordValue<2> pAttachPoint;
            unsigned char cTargetFormType;
            unsigned char cMaxRank;
            unsigned char cLvlsPerTierScaledOffset;
            char cPriority;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;
        };
    }
}

// src: reasoned from the captures for ForEachKeywordChance
struct FilterChanceVisitor {
    const BGSMod::Attachment::Mod* mod;
    unsigned int* chance;
    bool* done;
    const BGSMod::Attachment::Mod* const* parentMod;

    FilterChanceVisitor(const BGSMod::Attachment::Mod* mod, unsigned int& chance, bool& done,
                        const BGSMod::Attachment::Mod*& parentMod)
        : mod(mod), chance(&chance), done(&done), parentMod(&parentMod)
    {
    }
};

extern "C" void FUN_1402f49c0(const INSTANCE_FILTER& filter, const FilterChanceVisitor& visitor);
extern "C" unsigned int DAT_1436e2178;

// src: PC_PDB_2019 0x1402f1ce0
unsigned int BGSMod::Attachment::Mod::GetFilterChance(const INSTANCE_FILTER& arFilter,
                                                     const Mod* apParentMod,
                                                     bool& arbOutDefault) const
{
    const unsigned int noChance = UINT32_MAX; // src: reasoned from the default case
    unsigned int uichance = noChance;

    FilterKeywords.ForEachKeyword([&arFilter, &uichance](BGSKeyword* keyword) {
        const unsigned int requiredKeywordFlag = 15; // src: reasoned from the rejection check
        if (keyword && (static_cast<unsigned char>(keyword->iFormFlags >> requiredKeywordFlag) & 1) &&
            arFilter.GetKeywordChance(keyword) == 0) {
            uichance = 0;
        }

        return uichance != 0;
    });

    if (uichance != 0) {
        bool bdone = false;
        FUN_1402f49c0(arFilter, FilterChanceVisitor(this, uichance, bdone, apParentMod));
    }

    if (uichance == noChance) {
        uichance = DAT_1436e2178;
        arbOutDefault = true;
    } else {
        arbOutDefault = false;
    }

    return uichance;
}
}   // namespace f4m_1402f1ce0

// @f4 0x1402f1dd0
namespace f4m_1402f1dd0 {
// src: RTTI (class key)
class TESObjectMISC;
namespace BGSMod {
namespace Attachment {
// src: RTTI (class key)
class Mod;
}
}

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the mod to its loose item hash table.  src: reasoned (key, value, next: 24 bytes)
struct LooseModEntry {
    const BGSMod::Attachment::Mod* key;
    TESObjectMISC* value;
    LooseModEntry* next;
};

// A hash table from mod to its loose item.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct LooseModMap {
    LooseModEntry* Find(const BGSMod::Attachment::Mod* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        LooseModEntry* entry = &entries[hash & (capacity - 1)];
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
    LooseModEntry* sentinel;
    uint64_t pad20;
    LooseModEntry* entries;
};

// The mod to its loose item table.  src: reasoned (read by the getter below)
extern LooseModMap DAT_1436e2140;

namespace BGSMod {
namespace Attachment {
// An object mod.  src: RTTI
class Mod {
public:
    TESObjectMISC* GetLooseMod() const;
};
}
}

// The loose (inventory) item of this mod, or none.  src: modding community (Buffout 4 PDB)
TESObjectMISC* BGSMod::Attachment::Mod::GetLooseMod() const
{
    TESObjectMISC* result = 0;
    LooseModEntry* entry = DAT_1436e2140.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402f1dd0

// @f4 0x1402f1e50
namespace f4m_1402f1e50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESObjectMISC;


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

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

typedef BSTScatterTableTraits<const BGSMod::Attachment::Mod*, TESObjectMISC*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSMod::Attachment::Mod*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSMod::Attachment::Mod*, TESObjectMISC*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    LooseModTraits;

extern BSTScatterTable<LooseModTraits> DAT_1436e2148;        // object mod -> loose mod item

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019
        class Mod
        {
        public:
            void SetLooseMod(TESObjectMISC* apMod);
        };
    }
}

// src: PC_PDB_2019 0x1402f1e50
void BGSMod::Attachment::Mod::SetLooseMod(TESObjectMISC* apMod)
{
    if (!apMod)
        DAT_1436e2148.Remove(this);
    else
        DAT_1436e2148.SetAt(this, apMod);
}
}   // namespace f4m_1402f1e50

// @f4 0x1402f1fb0
namespace f4m_1402f1fb0 {
extern uint32_t FUN_140137540(uint64_t);
extern uint32_t FUN_1402f2030(uint64_t, uint64_t, uint32_t);
extern uint32_t FUN_1402f2150(uint64_t, uint64_t, uint32_t);

char FUN_1402f1fb0(uint64_t argument1,char argument2,int64_t argument3,uint32_t argument4)
{
  char value1;

  if (argument3 != 0) {
    if (((argument2 != '\0') && (value1 = FUN_1402f2150((uint64_t)(argument1), (uint64_t)(argument3), (uint32_t)(argument4)), value1 != '\0')) &&
       (value1 = FUN_140137540((uint64_t)(argument3)), value1 != '\0')) {
      return value1;
    }
    value1 = FUN_1402f2030((uint64_t)(argument1), (uint64_t)(argument3), (uint32_t)(argument4));
    if (value1 != '\0') {
      value1 = FUN_140137540((uint64_t)(argument3));
      return value1;
    }
  }
  return '\0';
}
}   // namespace f4m_1402f1fb0
