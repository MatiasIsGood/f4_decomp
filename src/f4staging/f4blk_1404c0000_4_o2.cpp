// src/f4staging/f4blk_1404c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1404c4100
namespace f4m_1404c4100 {
extern void* DAT_1459d9c80;

void FUN_1404c4100()
{
    DAT_1459d9c80 = 0;
}
}   // namespace f4m_1404c4100

// @f4 0x1404c4120
namespace f4m_1404c4120 {
extern void* DAT_1459d9c80;

void* FUN_1404c4120()
{
    return DAT_1459d9c80;
}
}   // namespace f4m_1404c4120

// @f4 0x1404c4130
namespace f4m_1404c4130 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404c4130(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404c4130

// @f4 0x1404c4140
namespace f4m_1404c4140 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c4140(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c4140

// @f4 0x1404c41c0
namespace f4m_1404c41c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c41c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c41c0

// @f4 0x1404c4250
namespace f4m_1404c4250 {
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

bool FUN_1404c4250(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c4250

// @f4 0x1404c42a0
namespace f4m_1404c42a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404c42a0(ManagedObject* const& object)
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
}   // namespace f4m_1404c42a0

// @f4 0x1404c4320
namespace f4m_1404c4320 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404c4320(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404c4320

// @f4 0x1404c4340
namespace f4m_1404c4340 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404c4340(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404c4340

// @f4 0x1404c4370
namespace f4m_1404c4370 {
class TESForm;
class BGSTextureSet;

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
ConcreteFormFactory<BGSTextureSet, 9>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(9, this);
}
}   // namespace f4m_1404c4370

// @f4 0x1404c43e0
namespace f4m_1404c43e0 {
// A shader texture set: a vtable, then ten 8-byte texture handles.
// src: RTTI (BSShaderTextureSet)
struct BSShaderTextureSet
{
    void* m_pVtable;               // +0x00
    uint8_t m_auGap08[8];          // +0x08
    uint8_t m_auTextures[10 * 8];  // +0x10
};

extern "C" void FUN_141b94ee0(void* self);
extern "C" void FUN_141b41ca0(void* apHandle);
extern "C" unsigned char DAT_142c92da8[];  // ??_7BSShaderTextureSet@@6B@

// Constructs the texture set: initialises the base, installs the vtable and
// default-constructs the ten texture handles.  src: RTTI (BSShaderTextureSet)
BSShaderTextureSet* BSShaderTextureSet_Construct(BSShaderTextureSet* self)
{
    FUN_141b94ee0(self);
    self->m_pVtable = DAT_142c92da8;

    void** pTexture = (void**)self->m_auTextures;
    for (int i = 9; i >= 0; --i)
        FUN_141b41ca0(pTexture++);

    return self;
}
}   // namespace f4m_1404c43e0

// @f4 0x1404c4440
namespace f4m_1404c4440 {
extern char DAT_142c92c38;

struct VtableObject {
    void* vtable;
};

void FUN_141b94ee0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1404c4440(VtableObject* object)
{
    FUN_141b94ee0(object);
    object->vtable = &DAT_142c92c38;
    return object;
}
}   // namespace f4m_1404c4440

// @f4 0x1404c4470
namespace f4m_1404c4470 {
class TESForm;
class BGSTextureSet;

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
ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory()
{
    FUN_140151c30(9);
    FUN_140151af0(this);
}
}   // namespace f4m_1404c4470

// @f4 0x1404c44d0
namespace f4m_1404c44d0 {
struct FixedStringHandle_1404c44d0;
void FUN_141b41e60(FixedStringHandle_1404c44d0* str);

extern void* DAT_142c4cc38;
extern long DAT_145c08e70;

struct Derived_1404c44d0 {
    void* vtable;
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
};

void FUN_1404c44d0(Derived_1404c44d0* self)
{
    char* cursor = (char*)self + 0x60;
    int i = 9;
    do {
        cursor -= 8;
        FUN_141b41e60((FixedStringHandle_1404c44d0*)cursor);
        --i;
    } while (i >= 0);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_1404c44d0

// @f4 0x1404c4550
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404c4550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTextureSet;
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

ConcreteFormFactory<BGSTextureSet, 9>* FUN_1404c4550(ConcreteFormFactory<BGSTextureSet, 9>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404c4550
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c45c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404c45c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTextureSet;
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

ConcreteFormFactory<BGSTextureSet, 9>* FUN_1404c45c0(ConcreteFormFactory<BGSTextureSet, 9>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404c45c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c4630
namespace f4m_1404c4630 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404c2ea0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404c4630(void* object, uint32_t flags)
{
    FUN_1404c2ea0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c4630

// @f4 0x1404c4690
namespace f4m_1404c4690 {
struct FUN_1404c4690_Object {
    void** vtable;
    uint32_t refCount;
    void* textures[10];
};

void FUN_141b41e60(void* string);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern void* DAT_142c4cc38[];
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor of the texture set: releases the ten texture path strings, then the base object.
FUN_1404c4690_Object* FUN_1404c4690(FUN_1404c4690_Object* object, uint32_t flags)
{
    void** texture = object->textures + 10;
    for (int i = 9; i >= 0; --i) {
        --texture;
        FUN_141b41e60(texture);
    }
    object->vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c4690

// @f4 0x1404c4720
namespace f4m_1404c4720 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1404c4720 {
public:
    void* vtbl;         // +0x00

    Cls1404c4720* FUN_1404c4720(int flags);
};

Cls1404c4720* Cls1404c4720::FUN_1404c4720(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1404c4720

// @f4 0x1404c4780
namespace f4m_1404c4780 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404c4910(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404c4780(void* object, uint32_t flags)
{
    FUN_1404c4910(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c4780

// @f4 0x1404c47e0
namespace f4m_1404c47e0 {
struct MemoryManager;
struct AllocatedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
AllocatedObject* FUN_1404c2d70(void* memory);

AllocatedObject* FUN_1404c47e0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x350;
    void* memory = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    return memory ? FUN_1404c2d70(memory) : 0;
}
}   // namespace f4m_1404c47e0

// @f4 0x1404c4830
namespace f4m_1404c4830 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTextureSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTextureSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x9);
}
}   // namespace f4m_1404c4830

// @f4 0x1404c4840
namespace f4m_1404c4840 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404c4840(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c4840

// @f4 0x1404c4850
namespace f4m_1404c4850 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTextureSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTextureSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404c4850

// @f4 0x1404c4860
namespace f4m_1404c4860 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404c4860(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c4860

// @f4 0x1404c4870
namespace f4m_1404c4870 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTextureSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTextureSetFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x23);
}
}   // namespace f4m_1404c4870

// @f4 0x1404c4880
namespace f4m_1404c4880 {
struct NiRTTI;
extern const NiRTTI DAT_1467218c0;

class BSShaderTextureSet {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderTextureSet::GetRTTI() const
{
    return &DAT_1467218c0;
}
}   // namespace f4m_1404c4880

// @f4 0x1404c4890
namespace f4m_1404c4890 {
// src: reasoned name

extern unsigned char DAT_1467218b0[];

void* FUN_1404c4890()
{
    return DAT_1467218b0;
}
}   // namespace f4m_1404c4890

// @f4 0x1404c48a0
namespace f4m_1404c48a0 {
// FUN_1404c48a0: sets or clears flag 0x4 of the 16-bit flags at +0x108.
// src: reasoned (name unknown)
struct Object_1404c48a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint16_t flags;  // 108

    void FUN_1404c48a0(bool a_set);
};

void Object_1404c48a0::FUN_1404c48a0(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_1404c48a0

// @f4 0x1404c48c0
namespace f4m_1404c48c0 {
// src: reasoned name - init of a bounds/limits record, returns the object

struct Set1404c48c0 {
    float minX;      // 0x00
    float maxX;      // 0x04
    float minY;      // 0x08
    float maxY;      // 0x0c
    float width;     // 0x10
    float step;      // 0x14
    float scale;     // 0x18
    uint8_t  mode;   // 0x1c
    uint8_t  flags;  // 0x1d
    uint16_t reserved1e;
    uint32_t handle; // 0x20
};

Set1404c48c0* FUN_1404c48c0(Set1404c48c0* self)
{
    self->minY = 8.0f;
    self->maxY = 32.0f;
    self->minX = 8.0f;
    self->maxX = 32.0f;
    self->mode = 0x48;
    self->flags = 0;
    self->scale = 1.0f;
    self->width = 32.0f;
    self->step = 4.0f;
    self->handle = 0xffffffff;
    return self;
}
}   // namespace f4m_1404c48c0

// @f4 0x1404c4910
namespace f4m_1404c4910 {
// Does nothing (an empty override or callback).
void FUN_1404c4910()
{
}
}   // namespace f4m_1404c4910

// @f4 0x1404c4920
namespace f4m_1404c4920 {
void FUN_1404c4920(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    }
}
}   // namespace f4m_1404c4920

// @f4 0x1404c4960
namespace f4m_1404c4960 {
class DecalData;
class TESFile;
bool FUN_1401317f0(TESFile* file, void* destination, uint32_t maxSize);

// src: BGSImpactData and BGSTextureSet load their DecalData from a 36-byte chunk.
bool LoadDecalData(DecalData& decal, TESFile* file)
{
    const uint32_t decalDataSize = 36;
    return FUN_1401317f0(file, &decal, decalDataSize);
}
}   // namespace f4m_1404c4960

// @f4 0x1404c4980
namespace f4m_1404c4980 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1404c4980(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1404c4980

// @f4 0x1404c49a0
namespace f4m_1404c49a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1404c49a0(void **item);
};

bool HolderStub::FUN_1404c49a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1404c49a0

// @f4 0x1404c49e0
namespace f4m_1404c49e0 {
struct IntField
{
    int value;
};

// Stores a new value in the field this object starts with.
void FUN_1404c49e0(IntField* self, int value)
{
    self->value = value;
}
}   // namespace f4m_1404c49e0

// @f4 0x1404c49f0
namespace f4m_1404c49f0 {
struct Object
{
	volatile unsigned int u0;
	char pad04[0x500];
	volatile unsigned int u504;
	char pad508[0x100];
	volatile unsigned int u608;
};


Object* FUN_1404c49f0(Object* apThis)
{
	apThis->u504 = 0xffffffff;
	apThis->u608 = 0xffffffff;
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_1404c49f0

// @f4 0x1404c4a20
namespace f4m_1404c4a20 {
// Does nothing (an empty override or callback).
void FUN_1404c4a20()
{
}
}   // namespace f4m_1404c4a20

// @f4 0x1404c4a30
namespace f4m_1404c4a30 {
enum EXPRESSION_OPERATORS {
  OpenGroup, CloseGroup, LogicalAnd, LogicalOr, LessEqual, Less, GreaterEqual,
  Greater, Equal, NotEqual, Subtract, Add, Multiply, Divide, Modulo, Negate,
  Operand
};

struct ExpressionOperator {
  EXPRESSION_OPERATORS token;
  signed char precedence;
  char spelling[3];
};

extern ExpressionOperator DAT_1436f3140[];

struct ExpressionOperand {
  char Type;
  union { int eoLong; float eoDouble; };
};

template <class T, unsigned Capacity> struct Stack {
  T items[Capacity];
  int top;
  void clear() { top = -1; }
  bool empty() const { return top == -1; }
  bool full() const { return top + 1 == Capacity; }
  T pop() { return items[top--]; }
  void push(T value) { items[++top] = value; }
};

enum EXPRESSION_ERROR { Success = 0, StackOverflow = 2, MismatchedGroups = 5 };

class CExpression {
public:
  char *InfixToPostfix(char *apInfix, unsigned &auiSize);
  EXPRESSION_ERROR m_ExpressionError;
  char m_Infix[512], m_Postfix[512];
  Stack<EXPRESSION_OPERATORS, 64> m_charStack;
  Stack<ExpressionOperand, 32> m_operandStack;
};

extern unsigned int FUN_1404c4d40(CExpression *self, char **appInput, char *apToken,
                                    EXPRESSION_OPERATORS &aeOperator, bool abEndian,
                                    char **apScriptData);

// src: PC_PDB_2019 0x1404c4a30
char *CExpression::InfixToPostfix(char *apInfix, unsigned &auiSize) {
  m_charStack.clear();
  m_operandStack.clear();
  m_ExpressionError = Success;
  char *start = m_Infix;
  *start = '(';
  char *input = start + 1;
  memcpy(input, apInfix, auiSize);
  input += auiSize;
  char *ifptr = m_Infix;
  *input++ = ')';
  *input = 0;
  char *output = m_Postfix;
  *output = 0;
  bool afterOperand = false;

  unsigned count;
  do {
    char token[64];
    EXPRESSION_OPERATORS eNewOperator = Operand;
    count = FUN_1404c4d40(this, &ifptr, token, eNewOperator, false, 0);
    EXPRESSION_OPERATORS current;
    if (count) {
      current = eNewOperator;
      if (current < Operand) {
        switch (current) {
        case OpenGroup:
          if (m_charStack.full()) {
            m_ExpressionError = StackOverflow;
            return 0;
          }
          m_charStack.push(OpenGroup);
          break;
        case CloseGroup: {
          if (m_charStack.empty()) {
            m_ExpressionError = MismatchedGroups;
            return 0;
          }
          EXPRESSION_OPERATORS popped = m_charStack.pop();
          while (popped != OpenGroup) {
            *output++ = ' ';
            const char *op = DAT_1436f3140[popped].spelling;
            size_t size = strlen(op);
            memcpy(output, op, size);
            output += size;
            popped = m_charStack.pop();
          }
          break;
        }
        case Subtract:
          if (!afterOperand)
            current = Negate;
          // Fall through to place the operator on the stack.
        default:
          if (!m_charStack.empty()) {
            const EXPRESSION_OPERATORS incoming = current;
            while (!m_charStack.empty()) {
              EXPRESSION_OPERATORS popped = m_charStack.pop();
              if (DAT_1436f3140[popped].precedence <
                  DAT_1436f3140[incoming].precedence) {
                m_charStack.push(popped);
                break;
              }
              *output++ = ' ';
              const char *op = DAT_1436f3140[popped].spelling;
              size_t size = strlen(op);
              memcpy(output, op, size);
              output += size;
            }
          }
          if (m_charStack.full()) {
            m_ExpressionError = StackOverflow;
            return 0;
          }
          m_charStack.push(current);
          break;
        }
      } else {
        *output++ = ' ';
        memcpy(output, token, count);
        output += count;
      }
    } else {
      current = eNewOperator;
    }
    if (current == Operand)
      afterOperand = true;
    else if (current >= LogicalAnd && current <= Negate)
      afterOperand = false;
  } while (count);
  *output = 0;
  if (!m_charStack.empty()) {
    m_ExpressionError = MismatchedGroups;
    return 0;
  }
  auiSize = static_cast<unsigned>(output - m_Postfix);
  return m_Postfix;
}
}   // namespace f4m_1404c4a30

// @f4 0x1404c4d40
namespace f4m_1404c4d40 {
enum EXPRESSION_OPERATORS : int
{
    EO_OPEN_GROUP,
    EO_CLOSE_GROUP,
    EO_LOGICAL_AND,
    EO_LOGICAL_OR,
    EO_LESS_EQUAL,
    EO_LESS,
    EO_GREATER_EQUAL,
    EO_GREATER,
    EO_EQUAL,
    EO_NOT_EQUAL,
    EO_SUBTRACT,
    EO_ADD,
    EO_MULTIPLY,
    EO_DIVIDE,
    EO_MODULO,
    EO_NEGATE,
    EO_OPERAND,
    EO_COUNT = EO_OPERAND
};

enum EXPRESSION_ERROR : int
{
    EE_NONE = 0,
    EE_STACK_OVERFLOW = 2,
    EE_BAD_OPERATOR = 5
};

struct ExpressionOperator
{
    EXPRESSION_OPERATORS eOperator;
    signed char cPrecedence;
    char pSpelling[3];
};

extern ExpressionOperator DAT_1436f3140[EO_COUNT];

struct ExpressionOperand
{
    bool bFloat;
    int iValue;
};

template <class T, unsigned int Capacity>
struct Stack
{
    T Items[Capacity];
    int iTop;
};

class CExpression
{
public:
    unsigned int GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData);

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 0x1404c4d40
unsigned int CExpression::GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData)
{
    char* pInput = *appInput;
    char* pToken = apToken;
    bool bOperatorAllowed = true;
    aeOperator = EO_OPERAND;

    while (*pInput && *pInput < '!')
    {
        ++pInput;
        if (abEndian && apScriptData)
            ++*apScriptData;
    }

    while (*pInput)
    {
        char cCurrent = *pInput;
        unsigned short usCode = *reinterpret_cast<const unsigned short*>(pInput + 1);
        if (cCurrent == 'X' && ((usCode >= 0x1000 && usCode <= 0x1331) || (usCode >= 0x100 && usCode <= 0x308)))
        {
            short sLength = *reinterpret_cast<const short*>(pInput + 3) + 5;
            memcpy(pToken, pInput, sLength);
            pToken += sLength;
            pInput += sLength;
            break;
        }
        else if (cCurrent == 'G' || cCurrent == 'Z' || cCurrent == 'f' || cCurrent == 'l' || cCurrent == 'r' || cCurrent == 's')
        {
            for (int i = 0; i < 3; ++i)
                pToken[i] = pInput[i];
            pToken += 3;
            pInput += 3;
            if (cCurrent != 'r')
                break;
            bOperatorAllowed = false;
        }
        else if (cCurrent == 'n')
        {
            // Q14: this 5-byte copy is written out; the indexed loop used for the other copies gives other byte registers here.
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            break;
        }
        else if (cCurrent == 'z')
        {
            for (int i = 0; i < 9; ++i)
                pToken[i] = pInput[i];
            pToken += 9;
            pInput += 9;
            break;
        }
        else if (cCurrent == '"')
        {
            ++pInput;
            *pToken++ = '"';
            while (*pInput && *pInput != '"')
                *pToken++ = *pInput++;
            if (*pInput == '"')
                *pToken++ = *pInput++;
            break;
        }
        else if (cCurrent == ' ' || cCurrent == '\t')
        {
            break;
        }
        else
        {
            bool bPartial = false;
            bool bMatch = true;
            unsigned int uiOperator = 0;
            for (; uiOperator < EO_COUNT; ++uiOperator)
            {
                const char* pSpelling = DAT_1436f3140[uiOperator].pSpelling;
                bMatch = true;
                for (unsigned int j = 0; *pSpelling; ++j)
                {
                    if (*pSpelling != pInput[j])
                    {
                        bMatch = false;
                        break;
                    }
                    ++pSpelling;
                    bPartial = true;
                }
                if (bMatch)
                    break;
            }
            aeOperator = (EXPRESSION_OPERATORS)uiOperator;
            if (bMatch)
            {
                if (bOperatorAllowed)
                {
                    for (const char* pSpelling = DAT_1436f3140[aeOperator].pSpelling; *pSpelling; ++pSpelling)
                    {
                        *pToken++ = *pSpelling;
                        ++pInput;
                    }
                }
                else
                {
                    aeOperator = EO_OPERAND;
                }
                break;
            }
            if (bPartial)
                m_ExpressionError = EE_BAD_OPERATOR;
            *pToken++ = cCurrent;
            bOperatorAllowed = false;
            ++pInput;
        }
    }

    *pToken = '\0';
    *appInput = pInput;
    return (unsigned int)(pToken - apToken);
}
}   // namespace f4m_1404c4d40
