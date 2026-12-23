// src/f4staging/f4blk_140310000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140319020
namespace f4m_140319020 {
// addr: 0x140319020
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool FUN_140319020(const void *object, const char *name) {
  const char *stored = *reinterpret_cast<const char *const *>(
      static_cast<const uint8_t *>(object) + 0x10);
  return (stored && name) ? (_stricmp(stored, name) == 0) : false;
}
}   // namespace f4m_140319020

// @f4 0x140319100
namespace f4m_140319100 {
extern "C" void FUN_140319100(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace f4m_140319100

// @f4 0x140319160
namespace f4m_140319160 {
extern "C" {
    extern void* DAT_145aa4388;
}

extern "C" void FUN_140319160(void* rcx, uint8_t flag);

extern "C" void FUN_140319160(void* rcx, uint8_t flag)
{
    if (flag == 0)
    {
        void** vtable = *reinterpret_cast<void***>(DAT_145aa4388);
        typedef void (*Func)(void*);
        Func f = reinterpret_cast<Func>(vtable[0x6D8 / 8]);
        f(DAT_145aa4388);
    }
}
}   // namespace f4m_140319160

// @f4 0x140319190
namespace f4m_140319190 {
// src: modding community, bound object components preceding the full name
class TESBoundObject : public TESForm
{
public:
    struct Bounds
    {
        short x, y, z;
    };

    Bounds minimum;
    Bounds maximum;
    struct ObjectTemplate
    {
        void* items;
        unsigned int capacity;
        unsigned int count;
        void* defaultInstance;
        void* combinations;
    } objectTemplate;
    struct Preview
    {
        const void* componentTable;
        TESForm* transform;
    } preview;
    const void* soundTagTable;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString* name;
};

static_assert(sizeof(TESBoundObject) == 0x68, "Furniture full name offset");

// src: RTTI TESFurniture
class TESFurniture : public TESBoundObject, public TESFullName
{
public:
    virtual ~TESFurniture();
};

// src: reasoned from the secondary virtual destructor of TESFurniture
TESFurniture::~TESFurniture()
{
}
}   // namespace f4m_140319190

// @f4 0x14031919c
namespace f4m_14031919c {
struct TESFurniturePrimaryBase_14031919c {
    virtual ~TESFurniturePrimaryBase_14031919c();
    char pad[0x70];
};

struct TESFurnitureSecondaryBase_14031919c {
    virtual ~TESFurnitureSecondaryBase_14031919c();
};

class TESFurniture : public TESFurniturePrimaryBase_14031919c, public TESFurnitureSecondaryBase_14031919c {
public:
    // src: RTTI 0x14031919c
    virtual ~TESFurniture();
};


template <class T>
void InstantiateVtable_14031919c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031919c<TESFurniture>();
}   // namespace f4m_14031919c

// @f4 0x1403191f0
namespace f4m_1403191f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* FUN_1403191f0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntry::FUN_1403191f0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403191f0

// @f4 0x140319240
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140319240 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESFurniture;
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

ConcreteFormFactory<TESFurniture, 42>* FUN_140319240(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319240
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403192b0
namespace f4m_1403192b0 {
struct FurnitureFormFactory
{
    const void* const* vtable;
};

struct FormMemoryManager;
extern const void* const DAT_142c77008[];
extern FormMemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(FurnitureFormFactory* factory);
extern void FUN_141b0f450(FormMemoryManager* manager, unsigned int* state);
extern void FUN_141b0f2e0(FormMemoryManager* manager, void* object, bool aligned);

FurnitureFormFactory* FUN_1403192b0(FurnitureFormFactory* factory, unsigned int flags)
{
    factory->vtable = DAT_142c77008;
    FUN_140151c30(42);
    FUN_140151af0(factory);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1403192b0

// @f4 0x140319320
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140319320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESFurniture;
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

ConcreteFormFactory<TESFurniture, 42>* FUN_140319320(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319320
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140319390
namespace f4m_140319390 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

ManagedObject* FUN_140319390(ManagedObject* object, uint32_t deletionFlags)
{
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140319390

// @f4 0x1403193e0
namespace f4m_1403193e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403193e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632f8;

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
}   // namespace f4m_1403193e0

// @f4 0x140319430
namespace f4m_140319430 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403143b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140319430(void* object, uint32_t flags)
{
    FUN_1403143b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140319430

// @f4 0x140319490
namespace f4m_140319490 {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(char&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CharArrayScrap::Add(char&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char));
    new (&static_cast<char*>(data)[index]) char(static_cast<char&&>(item));
    return index;
}
}   // namespace f4m_140319490

// @f4 0x1403194f0
namespace f4m_1403194f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1403194f0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1403194f0

// @f4 0x140319550
namespace f4m_140319550 {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(char) */);
}
}   // namespace f4m_140319550

// @f4 0x140319590
namespace f4m_140319590 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFurniture_EntryPointDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace f4m_140319590

// @f4 0x1403195d0
namespace f4m_1403195d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture*, TESContainer*>>
struct TESFurnitureTESContainerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1403195d0(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFurnitureTESContainerEntryAllocator::FUN_1403195d0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESFurnitureTESContainerEntry), 0, false);
}
}   // namespace f4m_1403195d0

// @f4 0x1403196c0
namespace f4m_1403196c0 {
struct Object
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
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void FUN_140317d50(void* context, ArgList* args, void* value, bool flag);

void FUN_1403196c0(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    FUN_140317d50(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_1403196c0

// @f4 0x140319720
namespace f4m_140319720 {
struct Object_140319720
{
    uint64_t unk00;                       
    uint32_t type;                        
    uint32_t unk0c;                       
};

class Target_140319720
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90(void* context);
};

typedef void (*Callback_140319720)(Target_140319720* target, Object_140319720* entry, void* context, bool flag);

extern Callback_140319720 DAT_1436e33e8[];

void FUN_140319720(void* unused, Target_140319720* target, Object_140319720* entries, void* context, uint32_t count)
{
    Object_140319720* entry = entries;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t index = entry->type & 0x7ff;
        if (index < 1)
        {
            size_t slot = (size_t)index * 6;
            Callback_140319720 callback = DAT_1436e33e8[slot];
            if (callback != 0)
                callback(target, entry, context, true);
        }
        ++entry;
    }

    if (target != 0)
        target->unk90(context);
}
}   // namespace f4m_140319720

// @f4 0x1403197c0
namespace f4m_1403197c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1403197c0(bool enable);
};

void NiCamera::FUN_1403197c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403197c0

// @f4 0x1403197f0
namespace f4m_1403197f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1403197f0(bool enable);
};

void NiCamera::FUN_1403197f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403197f0

// @f4 0x140319820
namespace f4m_140319820 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140319820(bool enable);
};

void NiCamera::FUN_140319820(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140319820

// @f4 0x140319850
namespace f4m_140319850 {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFurniture_EntryPointDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140319850

// @f4 0x140319880
namespace f4m_140319880 {
struct BSFurnitureMarker;  // BSFurnitureMarker

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFurnitureMarkerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140319880

// @f4 0x1403198d0
namespace f4m_1403198d0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 DAT_145c08da0;
class BGSKeyword;

class BSFurnitureMarker {
public:
    BSFurnitureMarker() : offset(DAT_145c08da0), keyword(nullptr), flags(0), markerIndex(-1) {}

    NiPoint3 offset;
    BGSKeyword* keyword;
    unsigned flags;
    int markerIndex;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x1403198d0
template <>
void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSFurnitureMarker* next = static_cast<BSFurnitureMarker*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFurnitureMarker;
}
}   // namespace f4m_1403198d0

// @f4 0x140319930
namespace f4m_140319930 {
void FUN_140319930(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140319930

// @f4 0x140319950
namespace f4m_140319950 {
class MemoryManager;
class TESFurniture;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFurniture* FUN_140314270(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFurniture* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFurniture* ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1a0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140314270(storage);
    }
    return nullptr;
}
}   // namespace f4m_140319950

// @f4 0x1403199a0
namespace f4m_1403199a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403199a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403199a0

// @f4 0x140319a80
namespace f4m_140319a80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140319a80(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140319a80(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140319a80

// @f4 0x140319ae0
namespace f4m_140319ae0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140319ae0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140319ae0

// @f4 0x140319b80
namespace f4m_140319b80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFurnitureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2a);
}
}   // namespace f4m_140319b80

// @f4 0x140319b90
namespace f4m_140319b90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140319b90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140319b90

// @f4 0x140319ba0
namespace f4m_140319ba0 {
// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableKernel for keys TESFurniture* and values TESContainer*: the counts of a hash table.
struct TESFurnitureTESContainerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* FUN_140319ba0(TESFurnitureTESContainerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntryKernel::FUN_140319ba0(TESFurnitureTESContainerEntry* entries)
{
    TESFurnitureTESContainerEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140319ba0

// @f4 0x140319c00
namespace f4m_140319c00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFurnitureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140319c00

// @f4 0x140319c10
namespace f4m_140319c10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140319c10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140319c10

// @f4 0x140319c20
namespace f4m_140319c20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESFurnitureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x16);
}
}   // namespace f4m_140319c20

// @f4 0x140319c30
namespace f4m_140319c30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140319c30(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140319c30

// @f4 0x140319c40
namespace f4m_140319c40 {
// Reports whether this form takes part in the action being queried.
int FUN_140319c40()
{
    return 1;
}
}   // namespace f4m_140319c40

// @f4 0x140319c50
namespace f4m_140319c50 {
class TESBoundObject;
class TBO_InstanceData;
class TESFurniture {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry DAT_1436e33e8[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140319c50
template <>
const char* Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = DAT_1436e33e8[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_140319c50

// @f4 0x140319c90
namespace f4m_140319c90 {
extern "C" {
    extern const void* DAT_1436e3400[];
}

void* FUN_140319c90(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e3400[offset];
}
}   // namespace f4m_140319c90

// @f4 0x140319cb0
namespace f4m_140319cb0 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_140319cb0
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_140319cb0
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_140319cb0* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_140319cb0 DAT_1436e33e8[];

// The owner of the lookup (its members are not used here).
struct TableReader_140319cb0
{
	float FUN_140319cb0(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_140319cb0::FUN_140319cb0(uint32_t a_index) const
{
	return DAT_1436e33e8[a_index].GetFloat();
}
}   // namespace f4m_140319cb0

// @f4 0x140319ce0
namespace f4m_140319ce0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_1436e3410[];

uint8_t FUN_140319ce0(void* object, uint32_t index)
{
    return DAT_1436e3410[index].unknown000;
}
}   // namespace f4m_140319ce0

// @f4 0x140319d00
namespace f4m_140319d00 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

struct Entry_140319d00 {
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" Entry_140319d00 DAT_1436e33f8[1];

extern "C" int32_t FUN_140319d00(void* self, const char* name)
{
    uint32_t index = 0;
    Entry_140319d00* entry = DAT_1436e33f8;
    do {
        const char* entryName = entry->name;
        if (entryName != nullptr && name != nullptr) {
            if (_stricmp(entryName, name) == 0) {
                return (int32_t)index;
            }
        }
        ++index;
        ++entry;
    } while (index < 1);
    return -1;
}
}   // namespace f4m_140319d00

// @f4 0x140319d70
namespace f4m_140319d70 {
extern "C" {
    extern const void* DAT_1436e33f8[];
}

void* FUN_140319d70(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e33f8[offset];
}
}   // namespace f4m_140319d70

// @f4 0x140319d90
namespace f4m_140319d90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry DAT_1436e33e8[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue_140319d90(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140319d90
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue_140319d90(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(DAT_1436e33e8[auiIndex], instance, value);
}
}
}
}   // namespace f4m_140319d90

// @f4 0x140319dc0
namespace f4m_140319dc0 {
struct FUN_140319dc0_Result
{
    uint8_t unknown000;
};

class FUN_140319dc0_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual FUN_140319dc0_Result* unknown010() = 0;
};

FUN_140319dc0_Result* FUN_140319dc0(FUN_140319dc0_Object* object)
{
    FUN_140319dc0_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace f4m_140319dc0

// @f4 0x140319df0
namespace f4m_140319df0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140319df0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140319df0

// @f4 0x140319e60
namespace f4m_140319e60 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140319e60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140319e60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 1);
}
}   // namespace f4m_140319e60

// @f4 0x140319ea0
namespace f4m_140319ea0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140319ea0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140319ea0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_140319ea0

// @f4 0x140319ee0
namespace f4m_140319ee0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140319ee0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140319ee0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 20);
}
}   // namespace f4m_140319ee0

// @f4 0x140319f20
namespace f4m_140319f20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base140319f20 {
    uint32_t size;          // +0x00
};

class Cls140319f20 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base140319f20 f18;      // +0x18

    void FUN_140319f20(uint32_t a2, uint32_t a3);
};

struct FunctorF_140319f20 {
    void* vtbl;
    void* owner;
};

extern bool FUN_141b10d50(Base140319f20*, FunctorF_140319f20*, uint32_t, uint32_t);

void Cls140319f20::FUN_140319f20(uint32_t a2, uint32_t a3)
{
    FunctorF_140319f20 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = FUN_141b10d50(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_140319f20

// @f4 0x140319f80
namespace f4m_140319f80 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor14ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x14) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140319f80
