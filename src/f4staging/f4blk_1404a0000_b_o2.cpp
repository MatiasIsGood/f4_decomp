// src/f4staging/f4blk_1404a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x1404ab0a0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSFootstep_DEFINED")
namespace f4m_1404ab0a0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSFootstep_DEFINED
#define F4_FORM_REFERENCE_BGSFootstep_DEFINED
class BGSFootstep : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1404ab0a0(FormReference<BGSFootstep>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSFootstep*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1404ab0a0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSFootstep_DEFINED")

// @f4 0x1404ab120
namespace f4m_1404ab120 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_1404ab120(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1404ab120

// @f4 0x1404ab180
namespace f4m_1404ab180 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1404ab180(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1404ab180

// @f4 0x1404ab1c0
namespace f4m_1404ab1c0 {
class TESForm;
class BGSFootstepSet;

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
ConcreteFormFactory<BGSFootstepSet, 115>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(115, this);
}
}   // namespace f4m_1404ab1c0

// @f4 0x1404ab230
namespace f4m_1404ab230 {
struct BGSFootstep;  // BGSFootstep
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404ab230();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSFootstepPtrArray::FUN_1404ab230()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1404ab230

// @f4 0x1404ab290
namespace f4m_1404ab290 {
class TESForm;
class BGSFootstepSet;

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
ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory()
{
    FUN_140151c30(115);
    FUN_140151af0(this);
}
}   // namespace f4m_1404ab290

// @f4 0x1404ab2f0
namespace f4m_1404ab2f0 {
struct Object_1404ab2f0;
struct Object2_1404ab2f0;

struct Object_1404ab2f0
{
    uint8_t pad0[0x98];
    unsigned char m98; 
};

struct Object2_1404ab2f0
{
    void* m0; 
    uint8_t pad8[0x8];
    int m10; 
};

void FUN_140152030(void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(Object2_1404ab2f0*);
void FUN_141b11250(Object2_1404ab2f0*);

void FUN_1404ab2f0(Object_1404ab2f0* apArg1)
{
    uint8_t* cur = (uint8_t*)&apArg1->m98;
    int cur2 = 4;
    do
    {
        cur -= 0x18;
        Object2_1404ab2f0* sub = (Object2_1404ab2f0*)cur;
        if (sub->m0 != 0)
        {
            FUN_141b111f0(sub);
            sub->m10 = 0;
        }
        FUN_141b10fc0(&sub->m10);
        FUN_141b11250(sub);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_140152030(apArg1);
}
}   // namespace f4m_1404ab2f0

// @f4 0x1404ab3b0
namespace f4m_1404ab3b0 {
// src: RTTI
class BGSFootstep : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSFootstep.
BGSFootstep* FUN_1404ab3b0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSFootstep*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1404ab3b0

// @f4 0x1404ab3e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404ab3e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSFootstepSet;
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

ConcreteFormFactory<BGSFootstepSet, 115>* FUN_1404ab3e0(ConcreteFormFactory<BGSFootstepSet, 115>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404ab3e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ab450
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404ab450 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSFootstepSet;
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

ConcreteFormFactory<BGSFootstepSet, 115>* FUN_1404ab450(ConcreteFormFactory<BGSFootstepSet, 115>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstepSet, 115>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404ab450
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ab4c0
namespace f4m_1404ab4c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404ab2f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404ab4c0(void* object, uint32_t flags)
{
    FUN_1404ab2f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404ab4c0

// @f4 0x1404ab520
namespace f4m_1404ab520 {
struct BGSFootstep;  // BGSFootstep

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1404ab520(BGSFootstep* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSFootstepPtrArray::FUN_1404ab520(BGSFootstep* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSFootstep*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSFootstep**>(data)[index]) BGSFootstep*(item);
    }
    return index;
}
}   // namespace f4m_1404ab520

// @f4 0x1404ab580
namespace f4m_1404ab580 {
struct BGSFootstep;  // BGSFootstep

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSFootstepPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSFootstep*));
}
}   // namespace f4m_1404ab580

// @f4 0x1404ab5c0
namespace f4m_1404ab5c0 {
struct BGSFootstep;  // BGSFootstep

// BSTArray<BGSFootstep*, BSTArrayHeapAllocator>
struct BGSFootstepPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSFootstepPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404ab5c0

// @f4 0x1404ab5f0
namespace f4m_1404ab5f0 {
class MemoryManager;
class BGSFootstepSet;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSFootstepSet* FUN_1404aa6d0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSFootstepSet, static_cast<ENUM_FORM_ID>(115)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSFootstepSet* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSFootstepSet* ConcreteFormFactory<BGSFootstepSet, static_cast<ENUM_FORM_ID>(115)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x98;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1404aa6d0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404ab5f0

// @f4 0x1404ab650
namespace f4m_1404ab650 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSFootstepSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSFootstepSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x73);
}
}   // namespace f4m_1404ab650

// @f4 0x1404ab660
namespace f4m_1404ab660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404ab660(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404ab660

// @f4 0x1404ab670
namespace f4m_1404ab670 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSFootstepSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSFootstepSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404ab670

// @f4 0x1404ab680
namespace f4m_1404ab680 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404ab680(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404ab680

// @f4 0x1404ab690
namespace f4m_1404ab690 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSFootstepSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSFootstepSetFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4a);
}
}   // namespace f4m_1404ab690

// @f4 0x1404ab6a0
namespace f4m_1404ab6a0 {
struct DispatchView1404ab6a0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1404ab6a0* view, uint32_t index, uint32_t width);

void FUN_1404ab6a0(void* self, uint32_t index)
{
    DispatchView1404ab6a0 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1404ab6a0

// @f4 0x1404ab6f0
namespace f4m_1404ab6f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1404ab6f0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1404ab6f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1404ab6f0

// @f4 0x1404ab820
namespace f4m_1404ab820 {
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

int FUN_1404ab820(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1404ab820

// @f4 0x1404ab880
namespace f4m_1404ab880 {
// FUN_1404ab880: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404ab880;

class Checker_1404ab880 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404ab880* a_item);  // 20
};

struct Callback_1404ab880 {
    bool*              result;   // 00
    Checker_1404ab880* checker;  // 08

    uint32_t FUN_1404ab880(void* a_key, Item_1404ab880* a_item);
};

uint32_t Callback_1404ab880::FUN_1404ab880(void* a_key, Item_1404ab880* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404ab880

// @f4 0x1404ab8c0
namespace f4m_1404ab8c0 {
extern uint8_t DAT_142c8f478[];
extern uint8_t DAT_142c8f6d8[];
void FUN_140151e30();
void FUN_14015fd20(uint64_t);
void FUN_1404c48c0(uint64_t);

uint64_t * FUN_1404ab8c0(uint64_t *argument1)

{
  FUN_140151e30();
  FUN_14015fd20((uint64_t)(argument1 + 4));
  *argument1 = (uint64_t)DAT_142c8f478;
  argument1[4] = (uint64_t)DAT_142c8f6d8;
  FUN_1404c48c0((uint64_t)(argument1 + 0x13));
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x67;
  argument1[10] = 0;
  argument1[0xb] = 0;
  argument1[0xc] = 0;
  argument1[0xd] = 0;
  argument1[0xe] = 0;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  argument1[0x12] = 0;
  *(uint32_t *)((int64_t)argument1 + 0xbc) = 0;
  *(uint32_t *)(argument1 + 10) = 0x3e800000;
  *(uint32_t *)((int64_t)argument1 + 0x54) = 2;
  *(uint32_t *)(argument1 + 0xb) = 0x41700000;
  *(uint32_t *)((int64_t)argument1 + 0x5c) = 0x41800000;
  *(uint32_t *)(argument1 + 0xc) = 1;
  return argument1;
}
}   // namespace f4m_1404ab8c0

// @f4 0x1404ab970
namespace f4m_1404ab970 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x70];
	Member98 k98;
};
extern void* DAT_142c8f478[];
extern void* DAT_142c8f6d8[];
void FUN_1404c4910(void* apThis);
void FUN_14015fd60(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1404ab970(Object* apThis)
{
	apThis->pVtable = DAT_142c8f478;
	apThis->pVtable20 = DAT_142c8f6d8;
	FUN_1404c4910(&apThis->k98);
	FUN_14015fd60(&apThis->pVtable20);
	FUN_140152030(apThis);
}
}   // namespace f4m_1404ab970

// @f4 0x1404ab9d0
namespace f4m_1404ab9d0 {
// Gives a new impact data form its default data: a quarter-second effect, orientation 2, a 15 degree angle
// threshold, a 16 unit placement radius and sound level 1, no decals, sounds, explosion or hazard, and no maximum
// footstep particle distance.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class BGSTextureSet;
class BGSSoundDescriptorForm;
class BGSExplosion;
class BGSHazard;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct IMPACT_DATA_DATA
{
    float effectDuration;
    int32_t orient;       // BGSImpactData::ORIENTATION
    float angleThreshold;
    float placementRadius;
    int32_t soundLevel;   // SOUND_LEVEL
    int8_t flags;
    int8_t resultOverride;
};

// src: RTTI (BGSImpactData)
class BGSImpactData
{
public:
    virtual ~BGSImpactData();
    void FUN_1404ab9d0();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    IMPACT_DATA_DATA data;
    BGSTextureSet* decalTextureSet;
    BGSTextureSet* decalTextureSet2;
    BGSSoundDescriptorForm* sound1;
    BGSSoundDescriptorForm* sound2;
    BGSExplosion* explosion;
    BGSHazard* hazard;
    unsigned char unknown098[0x24];
    float maxFootstepParticleDist;
};

void BGSImpactData::FUN_1404ab9d0()
{
    memset(&data, 0, sizeof(data));
    data.effectDuration = 0.25f;
    data.orient = 2;
    data.angleThreshold = 15.0f;
    data.placementRadius = 16.0f;
    decalTextureSet = 0;
    decalTextureSet2 = 0;
    sound1 = 0;
    sound2 = 0;
    explosion = 0;
    hazard = 0;
    data.soundLevel = 1;
    maxFootstepParticleDist = 0.0f;
}
}   // namespace f4m_1404ab9d0

// @f4 0x1404aba30
namespace f4m_1404aba30 {
class TESFile
{
public:
    int32_t lastError;
    TESFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct ImpactModel
{
    void** dispatch;
    const char* path;
    void* textures;
    void* materials;
    void* alternateTextures;
    void* textureData;
};
class DecalData
{
public:
    float minWidth, maxWidth, minHeight, maxHeight, depth, shininess, parallaxScale;
    unsigned char passes, flags;
    unsigned color;
};
struct ImpactData
{
    float duration;
    unsigned orientation;
    float threshold, placementRadius;
    unsigned soundLevel, result;
};
struct OldImpact {
    float minWidth, duration, parallaxScale;
    unsigned orientation;
    unsigned char flags, passes;
    float maxWidth, depth, minHeight, maxHeight, shininess, threshold, placementRadius;
    unsigned color, soundLevel;
};
struct Impact : ObjectForm, ImpactModel {
    ImpactData impact;
    uint64_t primaryTexture, secondaryTexture, sound, firstSound, weaponSound, secondSound;
    DecalData decal;
    unsigned footstep;
    bool FUN_1404aba30(TESFile*);
};
bool LoadDecalData(DecalData&, TESFile*);
int FUN_1401312a0(TESFile*);
void FUN_1401523a0(Impact*, TESFile*, void*, unsigned);
extern __declspec(thread) int32_t DAT_146a8c9c0;
void FUN_140154520(Impact*, TESFile*);
int32_t FUN_1401316e0(TESFile*);
bool FUN_140131730(TESFile*);
bool FUN_1401317f0(TESFile*, void*, uint32_t);
void FUN_140154230(Impact*, TESFile*);
void FUN_1401600f0(ImpactModel*, TESFile*);
void FUN_141b0ecc0(ScratchChunk*, uint64_t, uint64_t);
void FUN_141b0ed40(ScratchChunk*);
void FUN_140051400(void*, TESFile*);
void FUN_1401544d0(Impact*, TESFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kDODT = 0x54444f44,
    kFNAM = 0x4d414e46,
    kDNAM = 0x4d414e44,
    kENAM = 0x4d414e45,
    kSNAM = 0x4d414e53,
    kNAM1 = 0x314d414e,
    kNAM3 = 0x334d414e,
    kNAM2 = 0x324d414e
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool Impact::FUN_1404aba30(TESFile* file) {
    AllocationContext allocation;
    uint32_t id = 0;
    allocation.Enter(98);
    if (FUN_1401312a0(file) != 103) {
        allocation.Leave();
        return false;
    }
    FUN_140154520(this, file);
    int32_t chunk = FUN_1401316e0(file);
    typedef void (*ReadComponent)(Impact*, TESFile*);
    typedef void (*SetEditorID)(Impact*, const char*);
    typedef void* (*GetObjectTemplate)(Impact*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            FUN_140154230(this, file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            FUN_141b0ecc0(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            FUN_1401317f0(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            FUN_141b0ed40(&text);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                FUN_140051400(objectTemplate, file);
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kDATA:
            if (file->formVersion < 10) {
                OldImpact old;
                memset(&old, 0, offsetof(OldImpact, maxWidth));
                memset(&old.maxWidth, 0, sizeof(old) - offsetof(OldImpact, maxWidth));
                FUN_1401523a0(this, file, &old, sizeof(old));
                memset(&impact, 0, sizeof(impact));
                impact.duration = old.duration;
                impact.placementRadius = old.placementRadius;
                impact.threshold = old.threshold;
                impact.orientation = old.orientation;
                impact.soundLevel = old.soundLevel;
                decal.minWidth = old.minWidth;
                decal.maxWidth = old.maxWidth;
                decal.minHeight = old.minHeight;
                decal.maxHeight = old.maxHeight;
                decal.depth = old.depth;
                decal.shininess = old.shininess;
                decal.parallaxScale = old.parallaxScale;
                decal.passes = old.passes;
                decal.flags = old.flags;
                decal.color = old.color;
            } else {
                memset(&impact, 0, sizeof(impact));
                FUN_1401523a0(this, file, &impact, sizeof(impact));
            }
            break;
        case kMODL:
        case kMODT:
            FUN_1401600f0(static_cast<ImpactModel*>(this), file);
            break;
        case kDODT:
            LoadDecalData(decal, file);
            break;
        case kFNAM:
            FUN_1401317f0(file, &footstep, 4);
            break;
        case kDNAM:
            if (FUN_1401317f0(file, &id, 4))
                primaryTexture = id;
            break;
        case kENAM:
            if (FUN_1401317f0(file, &id, 4))
                secondaryTexture = id;
            break;
        case kSNAM:
            if (FUN_1401317f0(file, &id, 4))
                sound = id;
            break;
        case kNAM1:
            if (FUN_1401317f0(file, &id, 4))
                firstSound = id;
            break;
        case kNAM3:
            if (FUN_1401317f0(file, &id, 4))
                weaponSound = id;
            break;
        case kNAM2:
            if (FUN_1401317f0(file, &id, 4))
                secondSound = id;
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }

    allocation.Leave();
    return true;
}
}   // namespace f4m_1404aba30

// @f4 0x1404abee0
namespace f4m_1404abee0 {
class TESFile;
class TESForm;
class BGSTextureSet;
struct DecalData;

void FUN_1404c4920(DecalData* target, const DecalData* source);

// Decal placement parameters shared by texture sets and impacts.
struct DecalData
{
    float minWidth;         // 0x00
    float maxWidth;         // 0x04
    float minHeight;        // 0x08
    float maxHeight;        // 0x0C
    float depth;            // 0x10
    float shininess;        // 0x14
    float parallaxScale;    // 0x18
    uint8_t parallaxPasses; // 0x1C
    uint8_t flags;          // 0x1D
    uint16_t unk1E;         // 0x1E
    uint32_t color;         // 0x20
};

TESForm* FUN_140152c90(uint32_t formID);
void FUN_1401549f0(uint32_t* formID, TESFile* file);

extern const DecalData DAT_1436f0620;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* FUN_140153690(int32_t index);
    void FUN_140153d70(bool altered);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    void* sourceFiles;      // 0x08
    uint32_t formFlags;     // 0x10
    uint32_t formID;        // 0x14
    uint16_t unk18;         // 0x18
    uint8_t unk1A;          // 0x1A
    uint8_t formType;       // 0x1B
};

class BGSSoundDescriptorForm;
class BGSExplosion : public TESForm {};
class BGSHazard : public TESForm {};

BGSSoundDescriptorForm* FUN_14082f6b0(uint32_t formID);

class BGSTextureSet : public TESForm
{
public:
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    void* unk80;            // 0x80
    void* unk88;            // 0x88
    void* unk90;            // 0x90
    void* unk98;            // 0x98
    void* unkA0;            // 0xA0
    void* unkA8;            // 0xA8
    void* unkB0;            // 0xB0
    void* unkB8;            // 0xB8
    void* unkC0;            // 0xC0
    void* unkC8;            // 0xC8
    void* unkD0;            // 0xD0
    void* unkD8;            // 0xD8
    void* unkE0;            // 0xE0
    void* unkE8;            // 0xE8
    void* unkF0;            // 0xF0
    void* unkF8;            // 0xF8
    DecalData* decalData;   // 0x100

    // The texture set's own decal data, or the shared defaults when it has none.
    const DecalData* GetDecalData() const { return decalData ? decalData : &DAT_1436f0620; }
};

class BGSImpactData : public TESForm
{
public:
    void FUN_1404abee0();

    void* unk20;                        // 0x20
    void* unk28;                        // 0x28
    void* unk30;                        // 0x30
    void* unk38;                        // 0x38
    void* unk40;                        // 0x40
    void* unk48;                        // 0x48
    void* unk50;                        // 0x50
    void* unk58;                        // 0x58
    uint32_t unk60;                     // 0x60
    uint8_t flags;                      // 0x64
    BGSTextureSet* textureSet;          // 0x68
    BGSTextureSet* secondaryTextureSet; // 0x70
    BGSSoundDescriptorForm* sound1;     // 0x78
    BGSSoundDescriptorForm* sound2;     // 0x80
    BGSExplosion* explosion;            // 0x88
    BGSHazard* hazard;                  // 0x90
    DecalData decal;                    // 0x98
};

// Resolves the form IDs loaded from the plugin into form pointers and copies the decal data of the
// texture set when the impact has decals.
void BGSImpactData::FUN_1404abee0()
{
    if (IsInitialized())
        return;

    uint32_t id = (uint32_t)(uintptr_t)textureSet;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(-1));
        textureSet = dynamic_cast<BGSTextureSet*>(FUN_140152c90(id));
    }

    id = (uint32_t)(uintptr_t)secondaryTextureSet;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(-1));
        secondaryTextureSet = dynamic_cast<BGSTextureSet*>(FUN_140152c90(id));
    }

    id = (uint32_t)(uintptr_t)sound1;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(-1));
        sound1 = FUN_14082f6b0(id);
    }

    id = (uint32_t)(uintptr_t)sound2;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(-1));
        sound2 = FUN_14082f6b0(id);
    }

    id = (uint32_t)(uintptr_t)explosion;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(-1));
        explosion = dynamic_cast<BGSExplosion*>(FUN_140152c90(id));
    }

    id = (uint32_t)(uintptr_t)hazard;
    if (id) {
        FUN_1401549f0(&id, FUN_140153690(-1));
        hazard = dynamic_cast<BGSHazard*>(FUN_140152c90(id));
    }

    if (flags & 1) {
        if (textureSet)
            FUN_1404c4920(&decal, textureSet->GetDecalData());
        else
            FUN_1404c4920(&decal, &DAT_1436f0620);
    }

    FUN_140153d70(true);
}
}   // namespace f4m_1404abee0
