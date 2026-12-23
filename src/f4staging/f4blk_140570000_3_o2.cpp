// src/f4staging/f4blk_140570000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140573090
namespace f4m_140573090 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cb6618[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSPerk; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSPerk(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb6618;
    FUN_140151c30(95);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140573090

// @f4 0x140573100
namespace f4m_140573100 {
// FUN_140573100: virtual slot 0 of ?$ConcreteObjectFormFactory@VBGSPerk@@$0FP@$0CH@$0A@ (src: RTTI).
// The stored vftable belongs to ?$ConcreteFormFactory@VBGSPerk@@$0FP@@ (src: RTTI).

extern "C" {
    void FUN_140151c30(unsigned char a);
    void FUN_140151af0(void* self);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142cb6618;

struct ConcreteFormFactoryBase {
    void* vftable;
};

ConcreteFormFactoryBase* FUN_140573100(ConcreteFormFactoryBase* self, int flags)
{
    self->vftable = (void*)&DAT_142cb6618;
    FUN_140151c30(0x5f);
    FUN_140151af0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140573100

// @f4 0x140573170
namespace f4m_140573170 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb6108;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140573170(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb6108;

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
}   // namespace f4m_140573170

// @f4 0x1405731c0
namespace f4m_1405731c0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142cb6258[];
    extern char DAT_142cb6108[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_14056fe60(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1405731c0 {
    void* vptr;

    FUN_1405731c0(int flag);
};

FUN_1405731c0::FUN_1405731c0(int flag)
{
    vptr = DAT_142cb6258;
    FUN_14056fe60(this);
    vptr = DAT_142cb6108;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1405731c0

// @f4 0x140573230
namespace f4m_140573230 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405704c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140573230(void* object, uint32_t flags)
{
    FUN_1405704c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140573230

// @f4 0x140573290
namespace f4m_140573290 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb6108;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140573290(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb6108;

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
}   // namespace f4m_140573290

// @f4 0x1405732e0
namespace f4m_1405732e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb6108;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405732e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb6108;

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
}   // namespace f4m_1405732e0

// @f4 0x140573330
namespace f4m_140573330 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4df38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140573330(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4df38;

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
}   // namespace f4m_140573330

// @f4 0x140573380
namespace f4m_140573380 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140573380(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140573380

// @f4 0x1405733e0
namespace f4m_1405733e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405733e0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405733e0

// @f4 0x140573440
namespace f4m_140573440 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkAdded_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkAdded_Event*));
}
}   // namespace f4m_140573440

// @f4 0x140573480
namespace f4m_140573480 {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent*));
}
}   // namespace f4m_140573480

// @f4 0x1405734c0
namespace f4m_1405734c0 {
class BGSPerkEntry;

bool FUN_1405734c0(const BGSPerkEntry*)
{
    return false;
}
}   // namespace f4m_1405734c0

// @f4 0x1405734d0
namespace f4m_1405734d0 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkAdded_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405734d0

// @f4 0x140573500
namespace f4m_140573500 {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140573500

// @f4 0x140573530
namespace f4m_140573530 {
struct BGSPerkEntry;  // BGSPerkEntry

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSPerkEntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140573530

// @f4 0x140573560
namespace f4m_140573560 {
struct Element_140573560
{
    virtual ~Element_140573560();
    char pad08[0x20];
};

struct Container_140573560
{
    char pad00[8];
    Element_140573560* data;          // 0x08
    char pad10[8];
    uint32_t size;                    // 0x18

    void FUN_140573560(bool freeMemory);
};

void FUN_141b114b0(Container_140573560* self);

void Container_140573560::FUN_140573560(bool freeMemory)
{
    Element_140573560* p = data;
    if (p)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t k = n;
            Element_140573560* e = p;
            do { e->~Element_140573560(); ++e; --k; } while (k);
        }
        if (freeMemory)
            FUN_141b114b0(this);
        size = 0;
    }
}
}   // namespace f4m_140573560

// @f4 0x1405735d0
namespace f4m_1405735d0 {
// Does nothing (an empty override or callback).
void FUN_1405735d0()
{
}
}   // namespace f4m_1405735d0

// @f4 0x1405735e0
namespace f4m_1405735e0 {
// ExtraInstanceData (40 bytes)
struct ExtraInstanceData {
    // ExtraInstanceData::ExtraInstanceData  // src: modding community (Buffout 4 PDB)
    void FUN_1400c5bf0();

    uint8_t bytes[40];
};
class ScrapHeap;

// BSTArray<ExtraInstanceData, BSScrapArrayAllocator>
struct ExtraInstanceDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void ExtraInstanceDataArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    ExtraInstanceData* item = &static_cast<ExtraInstanceData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_1400c5bf0();
        }
        ++item;
    }
}
}   // namespace f4m_1405735e0

// @f4 0x140573630
namespace f4m_140573630 {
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

class TESForm;

// BGSPerk: a form class (0x98 bytes).
class BGSPerk {
public:
    // BGSPerk::BGSPerk  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_1405703f0();
};

// ConcreteFormFactory<BGSPerk, 95>: makes the forms of type 95.
class BGSPerkFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSPerk.
TESForm* BGSPerkFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x98, 0, false);  // sizeof(BGSPerk)
    if (memory) {
        return static_cast<BGSPerk*>(memory)->FUN_1405703f0();
    }
    return nullptr;
}
}   // namespace f4m_140573630

// @f4 0x140573680
namespace f4m_140573680 {
// Does nothing (an empty override or callback).
void FUN_140573680()
{
}
}   // namespace f4m_140573680

// @f4 0x140573690
namespace f4m_140573690 {
// Does nothing (an empty override or callback).
void FUN_140573690()
{
}
}   // namespace f4m_140573690

// @f4 0x1405736a0
namespace f4m_1405736a0 {
// Does nothing (an empty override or callback).
void FUN_1405736a0()
{
}
}   // namespace f4m_1405736a0

// @f4 0x1405736b0
namespace f4m_1405736b0 {
struct Element_1405736b0
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Owner_1405736b0
{
    void* field00;
    Element_1405736b0* elements;
};

void FUN_1405736b0(Owner_1405736b0* owner, uint32_t index, uint32_t count)
{
    Element_1405736b0* element = (Element_1405736b0*)((char*)owner->elements + (uint64_t)index * 40);
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_1405736b0

// @f4 0x140573730
namespace f4m_140573730 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSPerk;

const ENUM_FORM_ID kPERK = static_cast<ENUM_FORM_ID>(0x5F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSPerk, kPERK>*)
{
    return kPERK;
}
}   // namespace f4m_140573730

// @f4 0x140573740
namespace f4m_140573740 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140573740(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140573740

// @f4 0x140573750
namespace f4m_140573750 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
};

unsigned int FUN_140573750(UnkObject* self) {
    return self->unk11;
}
}   // namespace f4m_140573750

// @f4 0x140573760
namespace f4m_140573760 {
class BGSPerkEntry;

bool FUN_140573760(const BGSPerkEntry*)
{
    return false;
}
}   // namespace f4m_140573760

// @f4 0x140573770
namespace f4m_140573770 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140573770(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140573770

// @f4 0x140573780
namespace f4m_140573780 {
class BGSPerkEntry;

int FUN_140573780(const BGSPerkEntry*)
{
    return 0;
}
}   // namespace f4m_140573780

// @f4 0x140573790
namespace f4m_140573790 {
struct ObjectWithByte59 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  uint8_t unk58;
  uint8_t value59;
};

int FUN_140573790(const ObjectWithByte59 *object) { return object->value59; }
}   // namespace f4m_140573790

// @f4 0x1405737a0
namespace f4m_1405737a0 {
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
    uint64_t unk50;
    uint16_t unk58;
    uint8_t unk5A;
};

unsigned int FUN_1405737a0(UnkObject* self) {
    return self->unk5A;
}
}   // namespace f4m_1405737a0

// @f4 0x1405737b0
namespace f4m_1405737b0 {
int FUN_1405737b0(void* self)
{
    return 0;
}
}   // namespace f4m_1405737b0

// @f4 0x1405737c0
namespace f4m_1405737c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405737c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405737c0

// @f4 0x1405737d0
namespace f4m_1405737d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSPerk;

const OBJECT_TYPE kBGSPerkObjectType = static_cast<OBJECT_TYPE>(39);
typedef ConcreteObjectFormFactory<
    BGSPerk, static_cast<ENUM_FORM_ID>(0x5F),
    kBGSPerkObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSPerkObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSPerkObjectFactory*)
{
    return kBGSPerkObjectType;
}
}   // namespace f4m_1405737d0

// @f4 0x1405737e0
namespace f4m_1405737e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
};

unsigned int FUN_1405737e0(UnkObject* self) {
    return self->unk09;
}
}   // namespace f4m_1405737e0

// @f4 0x1405737f0
namespace f4m_1405737f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_1405737f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405737f0

// @f4 0x140573800
namespace f4m_140573800 {
// src: RTTI .?AVBGSAbilityPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSAbilityPerkEntry {
public:
    virtual uint32_t FUN_140573800();  // vtable slot 4
};

// Returns the constant 1 for this class.
uint32_t BGSAbilityPerkEntry::FUN_140573800()
{
    return 1;
}
}   // namespace f4m_140573800

// @f4 0x140573810
namespace f4m_140573810 {
// src: RTTI .?AVBGSEntryPointPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointPerkEntry {
public:
    virtual uint32_t FUN_140573810();  // vtable slot 4
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointPerkEntry::FUN_140573810()
{
    return 2;
}
}   // namespace f4m_140573810

// @f4 0x140573820
namespace f4m_140573820 {
class BGSQuestPerkEntry;

int FUN_140573820(const BGSQuestPerkEntry*)
{
    return 0;
}
}   // namespace f4m_140573820

// @f4 0x140573830
namespace f4m_140573830 {
// src: RTTI .?AVBGSPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPerkEntry {
public:
    virtual void FUN_140573830();  // vtable slot 6
    virtual bool FUN_1405738f0();  // vtable slot 7
};

// Does nothing in this class.
void BGSPerkEntry::FUN_140573830()
{
}
}   // namespace f4m_140573830

// @f4 0x140573840
namespace f4m_140573840 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140573840(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140573840

// @f4 0x1405738b0
namespace f4m_1405738b0 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t FUN_1405738b0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_1405738b0

// @f4 0x1405738f0
namespace f4m_1405738f0 {
// src: RTTI .?AVBGSPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPerkEntry {
public:
    virtual void FUN_140573830();  // vtable slot 6
    virtual bool FUN_1405738f0();  // vtable slot 7
};

// Always answers true for this class.
bool BGSPerkEntry::FUN_1405738f0()
{
    return true;
}
}   // namespace f4m_1405738f0

// @f4 0x140573900
namespace f4m_140573900 {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkAdded_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkAdded_Event*));
}
}   // namespace f4m_140573900

// @f4 0x140573930
namespace f4m_140573930 {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent*));
}
}   // namespace f4m_140573930

// @f4 0x140573960
namespace f4m_140573960 {
struct BGSPerkEntry;  // BGSPerkEntry

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPerkEntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSPerkEntry*));
}
}   // namespace f4m_140573960

// @f4 0x140573990
namespace f4m_140573990 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140573990Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140573990Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140573990;
class Unknown140573990;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140573990 {
public:
    virtual ~UnknownSink140573990();
    virtual int ProcessEvent(const UnknownEvent140573990* event, Unknown140573990* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140573990 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140573990*> sinks;
    BSTArray<UnknownSink140573990*> pendingRegisters;
    BSTArray<UnknownSink140573990*> pendingUnregisters;
    int8_t notifying;

    void FUN_140573990(const UnknownEvent140573990* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140573990::FUN_140573990(const UnknownEvent140573990* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140573990

// @f4 0x140573c90
namespace f4m_140573c90 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140573c90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140573c90Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140573c90;
class Unknown140573c90;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140573c90 {
public:
    virtual ~UnknownSink140573c90();
    virtual int ProcessEvent(const UnknownEvent140573c90* event, Unknown140573c90* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140573c90 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140573c90*> sinks;
    BSTArray<UnknownSink140573c90*> pendingRegisters;
    BSTArray<UnknownSink140573c90*> pendingUnregisters;
    int8_t notifying;

    void FUN_140573c90(const UnknownEvent140573c90* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140573c90::FUN_140573c90(const UnknownEvent140573c90* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140573c90

// @f4 0x140573f90
namespace f4m_140573f90 {
void FUN_140570610(void* object, const uint32_t& value);

int FUN_140573f90(void* object, const uint32_t& value)
{
    if (value == 2)
        FUN_140570610(object, value);
    return 0;
}
}   // namespace f4m_140573f90

// @f4 0x140573fe0
namespace f4m_140573fe0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140573fe0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140573fe0
