// src/f4staging/f4blk_1404c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1404c2020
namespace f4m_1404c2020 {
struct SoundSub_1404c2020 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

struct SoundRef_1404c2020 {
    char pad[0x20];
    SoundSub_1404c2020 sub;
};

extern void* DAT_145aa4388;
bool FUN_14072af80(void* self, void* a, void* b);

class BGSStandardSoundDef {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool FUN_1404c2020();
    char pad[0x40 - 8];
    void* ref40;
    SoundRef_1404c2020* ref48;
};

bool BGSStandardSoundDef::FUN_1404c2020()
{
    if (ref48 && ref48->sub.v7()) {
        if (ref40 && !FUN_14072af80(ref40, DAT_145aa4388, DAT_145aa4388))
            return false;
        return true;
    }
    return false;
}
}   // namespace f4m_1404c2020

// @f4 0x1404c23f0
namespace f4m_1404c23f0 {
// The argument reset.  src: traced callee
extern "C" void FUN_1402cd190(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct SoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool FUN_1404c23f0(SoundDef* self, SoundArg* arg, void* a3)
{
    FUN_1402cd190(arg, 1);

    void* field8 = arg->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, a3);
}
}   // namespace f4m_1404c23f0

// @f4 0x1404c2440
namespace f4m_1404c2440 {
class BGSStandardSoundDef;

bool FUN_1404c2440(const BGSStandardSoundDef*)
{
    return false;
}
}   // namespace f4m_1404c2440

// @f4 0x1404c2450
namespace f4m_1404c2450 {
extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_14072af80(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned char FUN_1404c2450(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned char r0 = FUN_14072af80(auiArg0, DAT_145aa4388, DAT_145aa4388);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_1404c2450

// @f4 0x1404c2500
namespace f4m_1404c2500 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c2500(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c2500

// @f4 0x1404c2580
namespace f4m_1404c2580 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c2580(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c2580

// @f4 0x1404c2610
namespace f4m_1404c2610 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404c2610(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404c2610

// @f4 0x1404c2630
namespace f4m_1404c2630 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404c2630(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404c2630

// @f4 0x1404c2680
namespace f4m_1404c2680 {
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

bool FUN_1404c2680(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c2680

// @f4 0x1404c26d0
namespace f4m_1404c26d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404c26d0(ManagedObject* const& object)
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
}   // namespace f4m_1404c26d0

// @f4 0x1404c2760
namespace f4m_1404c2760 {
struct SoundCreatorMethods;
struct SoundCreator
{
    const SoundCreatorMethods* methods;
};

struct FactoryTable
{
    void* storage;
};

struct FactoryRegistry
{
    uint64_t registrationState;
    FactoryTable soundFactories;
};

extern const SoundCreatorMethods DAT_142c92bd8; // Base factory methods.
extern const SoundCreatorMethods DAT_142c92bf8; // Standard sound creator methods.

FactoryRegistry* FUN_1402ccd30();
void FUN_1402cd100(FactoryTable* factories, const uint32_t* key, SoundCreator* const* creator);

SoundCreator* FUN_1404c2760(SoundCreator* creator, const uint32_t& key)
{
    creator->methods = &DAT_142c92bd8;
    SoundCreator* factory = creator;
    FactoryRegistry* registry = FUN_1402ccd30();
    FUN_1402cd100(&registry->soundFactories, &key, &factory);
    creator->methods = &DAT_142c92bf8;
    return creator;
}
}   // namespace f4m_1404c2760

// @f4 0x1404c27b0
namespace f4m_1404c27b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
extern const void* const DAT_142c92bd8;

void* FUN_1402ccd30();
void FUN_1402cd100(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// (constructor): registers the creator under its key with the BGSSoundDescriptor factory manager.
const void** AutoRegisterFactory_BGSStandardSoundDef(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c92bd8;
    const void* self = creator;
    FUN_1402cd100(static_cast<char*>(FUN_1402ccd30()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1404c27b0

// @f4 0x1404c28e0
namespace f4m_1404c28e0 {
struct MemoryManager;
class BGSSoundDescriptor;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<BGSSoundDescriptor>* FUN_1404c28e0(IBSTCreator<BGSSoundDescriptor>* creator, uint8_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace f4m_1404c28e0

// @f4 0x1404c2930
namespace f4m_1404c2930 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* StandardSoundDefCreator_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404c2930

// @f4 0x1404c2980
namespace f4m_1404c2980 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSStandardSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404c2980

// @f4 0x1404c29d0
namespace f4m_1404c29d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class BGSStandardSoundDef
{
public:
    BGSStandardSoundDef* FUN_1404c29d0(uint32_t flags);
};

void FUN_1404c1ac0(BGSStandardSoundDef* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSStandardSoundDef* BGSStandardSoundDef::FUN_1404c29d0(uint32_t flags)
{
    FUN_1404c1ac0(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1404c29d0

// @f4 0x1404c2a30
namespace f4m_1404c2a30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c92ae8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404c2a30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c92ae8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404c2a30

// @f4 0x1404c2a80
namespace f4m_1404c2a80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c92ae8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404c2a80(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c92ae8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404c2a80

// @f4 0x1404c2ad0
namespace f4m_1404c2ad0 {
// vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// An entry of a resource identifier list: file, extension and directory indices.
// BSResource::ID  src: PDB 1.10.155
namespace BSResource {
    struct ID {
        unsigned int uiFile;   // +0x00
        unsigned int uiExt;    // +0x04
        unsigned int uiDir;    // +0x08
    };
}

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>  src: PDB 1.10.155
struct IDArray : BSTArrayHeapAllocator {
    BSTArrayBase base;  // size and the shared add logic
};

// The allocator callback value BSTArrayBase::AddUninitialized works through; it points
// back at the array whose element block it grows.  src: PDB 1.10.155
struct IDArrayFunctor {
    const void* vftable;
    IDArray* allocator;
};

// Appends one entry at the end of the array and returns its index.
// BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_1404c2ad0(IDArray* array, BSResource::ID* amValue)
{
    unsigned int iAllocSize = array->capacity;

    IDArrayFunctor arFunctor;
    arFunctor.allocator = array;
    arFunctor.vftable = DAT_142c4a948;

    uint32_t result = array->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), iAllocSize,
        sizeof(BSResource::ID));

    BSResource::ID* entry = static_cast<BSResource::ID*>(array->data) + result;
    if (entry != nullptr) {
        entry->uiFile = amValue->uiFile;
        entry->uiExt = amValue->uiExt;
        entry->uiDir = amValue->uiDir;
    }
    return result;
}
}   // namespace f4m_1404c2ad0

// @f4 0x1404c2b40
namespace f4m_1404c2b40 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? static_cast<void*>(&storage) : storage.heap;
    }

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[Size];
    } storage;
};

class TESForm;

struct FormSmallArray : BSTSmallArrayHeapAllocator<0x18>, BSTArrayBase {
    uint32_t FUN_1404c2b40(TESForm* const& form);
};

// Appends form; returns its index.
uint32_t FormSmallArray::FUN_1404c2b40(TESForm* const& form) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityFlags & 0x7fffffff, sizeof(TESForm*));
    new (&static_cast<TESForm**>(Data())[index]) TESForm*(form);
    return index;
}
}   // namespace f4m_1404c2b40

// @f4 0x1404c2bb0
namespace f4m_1404c2bb0 {
class MemoryManager;
class BGSStandardSoundDef;
class BGSSoundDescriptor;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSStandardSoundDef* FUN_1404c1a40(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSStandardSoundDef* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSStandardSoundDef* BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x58;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1404c1a40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404c2bb0

// @f4 0x1404c2c00
namespace f4m_1404c2c00 {
class BGSStandardSoundDef
{
public:
    virtual ~BGSStandardSoundDef();
};

class BGSStandardSoundDefCreator
{
public:
    void FUN_1404c2c00(BGSStandardSoundDef* item);
};

void BGSStandardSoundDefCreator::FUN_1404c2c00(BGSStandardSoundDef* item)
{
    delete item;
}
}   // namespace f4m_1404c2c00

// @f4 0x1404c2c20
namespace f4m_1404c2c20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void FUN_1404c2c20(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_1404c2c20

// @f4 0x1404c2c30
namespace f4m_1404c2c30 {
struct Child
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Holder
{
    uint8_t unknown000[0x28];
    Child* unknown028;
};

extern float DAT_142c48d68;

float FUN_1404c2c30(Holder* object)
{
    Child* child = object->unknown028;
    if (child != 0)
        return child->unknown008();
    return DAT_142c48d68;
}
}   // namespace f4m_1404c2c30

// @f4 0x1404c2c50
namespace f4m_1404c2c50 {
struct ObjectState_1404c2c50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t flags;
};

bool FUN_1404c2c50(const ObjectState_1404c2c50* state) {
    return (state->flags & 0x3800) != 0;
}
}   // namespace f4m_1404c2c50

// @f4 0x1404c2c60
namespace f4m_1404c2c60 {
struct Object {
    uint8_t pad0[0x50];
    uint32_t field;
};

uint32_t FUN_1404c2c60(Object* obj)
{
    uint8_t high = (uint8_t)(obj->field >> 28);
    return high & 0xf;
}
}   // namespace f4m_1404c2c60

// @f4 0x1404c2c70
namespace f4m_1404c2c70 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404c2c70(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c2c70

// @f4 0x1404c2c80
namespace f4m_1404c2c80 {
struct Object_1404c2c80
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t FUN_1404c2c80(const Object_1404c2c80* object)
{
    return object->value;
}
}   // namespace f4m_1404c2c80

// @f4 0x1404c2c90
namespace f4m_1404c2c90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_1404c2c90(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1404c2c90

// @f4 0x1404c2ca0
namespace f4m_1404c2ca0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint16_t unk50;
    uint8_t unk52;
};

unsigned int FUN_1404c2ca0(UnkObject* self) {
    return self->unk52;
}
}   // namespace f4m_1404c2ca0

// @f4 0x1404c2cb0
namespace f4m_1404c2cb0 {
struct Record_1404c2cb0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned short unk50;
    unsigned char unk52;
    unsigned char flags;
};

unsigned int FUN_1404c2cb0(const Record_1404c2cb0* record)
{
    return record->flags & 0x0fu;
}
}   // namespace f4m_1404c2cb0

// @f4 0x1404c2cc0
namespace f4m_1404c2cc0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404c2cc0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404c2cc0

// @f4 0x1404c2cd0
namespace f4m_1404c2cd0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c2cd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c2cd0

// @f4 0x1404c2d20
namespace f4m_1404c2d20 {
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

bool FUN_1404c2d20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c2d20

// @f4 0x1404c2ea0
namespace f4m_1404c2ea0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x60];
    void* __restrict m68; // +0x68
    int m70; // +0x70
    uint8_t pad74[0x4];
    unsigned char m78; // +0x78
    uint8_t pad79[0x87];
    unsigned char m100; // +0x100
    uint8_t pad101[0x6f];
    unsigned char m170; // +0x170
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c92f18[];
extern unsigned char DAT_142c93258[];
void FUN_1401690c0(void*);
void FUN_140324400(void*);
void FUN_1403901f0(void*);
void FUN_1404c2fb0(Object*);
void FUN_141b41e60(void*);

void FUN_1404c2ea0(Object* apArg1)
{
    (&apArg1->m0)[0] = DAT_142c92f18;
    (&apArg1->m68)[0] = DAT_142c93258;
    FUN_1404c2fb0(apArg1);
    apArg1->m70 = 0;
    FUN_1403901f0(&apArg1->m170);
    void* __restrict cur = &apArg1->m100;
    int cur2;
    cur2 = 7;
    do
    {
        auto t1 = (uint8_t*)cur;
        cur = (uint8_t*)cur - 0x10;
        FUN_1401690c0(t1 - 0x10);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_141b41e60(&apArg1->m78);
    apArg1->m68 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    FUN_140324400(apArg1);
}
}   // namespace f4m_1404c2ea0

// @f4 0x1404c2f40
namespace f4m_1404c2f40 {
typedef void (*StoredCallback1)(uint64_t);

void FUN_1404c2f40(int64_t argument1)



{

  int64_t *value1;

  int64_t value2;

  int64_t *value3;

  

  value1 = (int64_t *)(argument1 + 0x80);

  value2 = 8;

  value3 = value1;

  do {

    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x10)))((uint64_t)(value3));

    value3 = value3 + 2;

    value1 = value1 + 2;

    value2 = value2 + -1;

  } while (value2 != 0);

  *(uint64_t *)(argument1 + 0x100) = 0;

  *(uint16_t *)(argument1 + 0x108) = 0;

  return;

}
}   // namespace f4m_1404c2f40
