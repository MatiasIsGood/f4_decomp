// src/f4staging/f4blk_1401a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1401a0070
namespace f4m_1401a0070 {
// src: reasoned name -- constructs an object holding one raw value slot and two
// intrusive pointer slots, copying the latter from the supplied sources.
extern "C" void* FUN_141b41d70(void** destination, void* const* source);

struct SlotObject {
    void* value;        // +0x00
    void* firstRef;     // +0x08
    void* secondRef;    // +0x10
    void* tag;          // +0x18
};

extern "C" SlotObject* FUN_1401a0070(SlotObject* self, void* tag,
                                     void* const* firstSource,
                                     void* const* secondSource,
                                     void* const* valueSource)
{
    void* value = *valueSource;
    self->value = value;
    FUN_141b41d70(&self->firstRef, firstSource);
    FUN_141b41d70(&self->secondRef, secondSource);
    self->tag = tag;
    return self;
}
}   // namespace f4m_1401a0070

// @f4 0x1401a00d0
namespace f4m_1401a00d0 {
class BSScrapArrayAllocator;  // src: RTTI (class key)
void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

extern const void* const DAT_142c5c8b8[];

// An array of pointers taken from a scrap heap.
struct PointerScrapArray_1401a00d0
{
    void* heap;         // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
    BSTArrayBase base;  // 0x18
};

// Asks a visitor to fill the functor's list.
class Visitor_1401a00d0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(PointerScrapArray_1401a00d0* list, uint32_t flags);
};

// Gathers entries into a scrap array while its owner walks them.
struct Collector_1401a00d0
{
    const void* dispatch;                   // 0x00
    Visitor_1401a00d0* owner;               // 0x08
    PointerScrapArray_1401a00d0 entries;    // 0x10
    void* unk30;                            // 0x30
    void* unk38;                            // 0x38
    PointerScrapArray_1401a00d0 extra;      // 0x40
    uint32_t unk60;                         // 0x60
    uint8_t unk64;                          // 0x64
};

Collector_1401a00d0* FUN_1401a00d0(Collector_1401a00d0* collector, Visitor_1401a00d0* owner, void* first, void* second)
{
    PointerScrapArray_1401a00d0* entries = &collector->entries;
    collector->owner = owner;
    collector->dispatch = DAT_142c5c8b8;
    entries->heap = nullptr;
    entries->data = nullptr;
    entries->capacity = 0;
    FUN_141b10d00(&entries->base.size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(entries));
    FUN_141b10d50(&entries->base.size, &functor, 0x20, 8);
    collector->unk30 = first;
    collector->unk38 = second;
    PointerScrapArray_1401a00d0* extra = &collector->extra;
    extra->heap = nullptr;
    extra->data = nullptr;
    extra->capacity = 0;
    FUN_141b10d00(&extra->base.size);
    collector->unk60 = 0;
    collector->unk64 = 0;
    if (collector->owner)
        collector->owner->unk10(entries, 0);
    return collector;
}
}   // namespace f4m_1401a00d0

// @f4 0x1401a01a0
namespace f4m_1401a01a0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
};

void FUN_14019df80(Object*, unsigned __int64);

Object* FUN_1401a01a0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	FUN_14019df80(apThis, auiArg2);
	unsigned __int64 v0 = apArg1->u0;
	apThis->u28 = (unsigned int)auiArg3;
	apThis->u20 = v0;
	return apThis;
}
}   // namespace f4m_1401a01a0

// @f4 0x1401a0220
namespace f4m_1401a0220 {
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void FUN_1414a5bd0(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* FUN_1401a0220(NamedTextOwner* self, const char* name)
{
    FUN_1414a5bd0(&self->name, name);
    return self;
}
}   // namespace f4m_1401a0220

// @f4 0x1401a0280
namespace f4m_1401a0280 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void FUN_141b10d00(void*);

Object* FUN_1401a0280(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_141b10d00(&apThis->k20);
	return apThis;
}
}   // namespace f4m_1401a0280

// @f4 0x1401a0400
namespace f4m_1401a0400 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401a0400();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESIdleFormPtrArrayScrap::FUN_1401a0400()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401a0400

// @f4 0x1401a0430
namespace f4m_1401a0430 {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401a0430();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleIDLE_ANIM_ROOTUintArrayScrap::FUN_1401a0430()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401a0430

// @f4 0x1401a0490
namespace f4m_1401a0490 {
struct InteractionUtils_EntryPoint;  // InteractionUtils::EntryPoint
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>
struct InteractionUtils_EntryPointArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401a0490();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void InteractionUtils_EntryPointArrayScrap::FUN_1401a0490()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401a0490

// @f4 0x1401a04c0
namespace f4m_1401a04c0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

void FUN_1401a1aa0(Object* object, bool flag);
void FUN_141b10fc0(uint8_t* field);

void FUN_1401a04c0(Object* object)
{
    FUN_1401a1aa0(object, true);
    FUN_141b10fc0(&object->unknown018);
}
}   // namespace f4m_1401a04c0

// @f4 0x1401a04f0
namespace f4m_1401a04f0 {
extern void FUN_1407ff8b0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_1401a04f0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1407ff8b0(data);
                data += 0x20;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_1401a04f0

// @f4 0x1401a0550
namespace f4m_1401a0550 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401a0550();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401a0550()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401a0550

// @f4 0x1401a0580
namespace f4m_1401a0580 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401a0580();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401a0580()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401a0580

// @f4 0x1401a05b0
namespace f4m_1401a05b0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct Element_1401a05b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Array_1401a05b0 {
    uint64_t unk00;
    Element_1401a05b0* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void FUN_1401a05b0(Array_1401a05b0* self)
{
    Element_1401a05b0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1401a05b0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                FUN_141b41e60(reinterpret_cast<uint8_t*>(p) + 8);
                FUN_141b41e60(p);
                ++p;
            }
        }
        FUN_141b114b0(self);
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
}
}   // namespace f4m_1401a05b0

// @f4 0x1401a0620
namespace f4m_1401a0620 {
void FUN_141b10fc0(uint64_t);
void FUN_141b114b0(uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_1401a0620(int64_t arg1)
{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(arg1 + 8) != 0) {
    if (*(uint32_t *)(arg1 + 0x18) != 0) {
      value1 = *(int64_t *)(arg1 + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(arg1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(arg1));
    *(uint32_t *)(arg1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(arg1 + 0x18));
  return;
}
}   // namespace f4m_1401a0620

// @f4 0x1401a06a0
namespace f4m_1401a06a0 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);

void FUN_1401a06a0(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          FUN_141b114b0((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        FUN_141b10fc0((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1401a06a0

// @f4 0x1401a0720
namespace f4m_1401a0720 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401a0720();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401a0720()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401a0720

// @f4 0x1401a0750
namespace f4m_1401a0750 {
void FUN_1401a1aa0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1401a0750(void* apArg1)
{
    FUN_1401a1aa0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1401a0750

// @f4 0x1401a0770
namespace f4m_1401a0770 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);

void FUN_1401a0770(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          FUN_141b114b0((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        FUN_141b10fc0((uint64_t)(value1));
        value1 = value1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1401a0770

// @f4 0x1401a07f0
namespace f4m_1401a07f0 {
// One 32-byte element of the array; its destructor is not named yet.
struct Element1401a07f0 {
    void* first;
    void* second;
    uint64_t unk10;
    uint64_t unk18;
};

// The allocator in front of the array: an owning heap, the element block and its capacity.
struct ScrapAllocator1401a07f0 {
    void* heap;
    Element1401a07f0* data;
    uint32_t capacity;
};

struct Array1401a07f0 {
    ScrapAllocator1401a07f0 allocator;
    BSTArrayBase base;
};

void FUN_1407ff8b0(Element1401a07f0* element);
void FUN_141b114b0(ScrapAllocator1401a07f0* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

// Destroys every element, frees the block and tears down the array base.
void FUN_1401a07f0(Array1401a07f0* array)
{
    Element1401a07f0* element = array->allocator.data;
    if (element) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            FUN_1407ff8b0(&element[i]);
        }
        FUN_141b114b0(&array->allocator);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_1401a07f0

// @f4 0x1401a0910
namespace f4m_1401a0910 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_1401a0910(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1401a0910

// @f4 0x1401a0930
namespace f4m_1401a0930 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};
void FUN_141b41e60(void*);

// Releases both held references, the second one in tail position.
void FUN_1401a0930(RefSlotHolder* self)
{
    FUN_141b41e60((void*)&self->second);
    return FUN_141b41e60((void*)&self->first);
}
}   // namespace f4m_1401a0930

// @f4 0x1401a0950
namespace f4m_1401a0950 {
extern "C" void FUN_1401a06a0(void* self);
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct Obj_1401a0950 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

extern "C" void FUN_1401a0950(Obj_1401a0950* self)
{
    FUN_1401a06a0(reinterpret_cast<uint8_t*>(self) + 0x40);
    if (self->unk18 != 0) {
        FUN_141b114b0(&self->unk10);
        self->unk28 = 0;
    }
    FUN_141b10fc0(&self->unk28);
}
}   // namespace f4m_1401a0950

// @f4 0x1401a0990
namespace f4m_1401a0990 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401a0990();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401a0990()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401a0990

// @f4 0x1401a09d0
namespace f4m_1401a09d0 {
// The scrap-heap block of a BSTArray.
struct ScrapArrayBlock {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A 32-byte element of the list.
struct NamedListEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct NamedEntryList {
    ScrapArrayBlock allocator;
    BSTArrayBase base;
    uint64_t unk20;
    void* name;
};

void FUN_141b41e60(void* name);
void FUN_1407ff8b0(NamedListEntry* entry);
void FUN_141b114b0(ScrapArrayBlock* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

// src: reasoned name (releases the name, destroys every 32-byte entry, then frees the array)
void NamedEntryList_Destroy(NamedEntryList* list)
{
    FUN_141b41e60(&list->name);
    NamedListEntry* entry = (NamedListEntry*)list->allocator.data;
    if (entry) {
        if (list->base.size) {
            uint64_t remaining = list->base.size;
            do {
                FUN_1407ff8b0(entry);
                ++entry;
            } while (--remaining);
        }
        FUN_141b114b0(&list->allocator);
        list->base.size = 0;
    }
    FUN_141b10fc0(&list->base);
}
}   // namespace f4m_1401a09d0

// @f4 0x1401a0a40
namespace f4m_1401a0a40 {
extern "C" {
    void FUN_141b114b0(void* param);
    void FUN_141b10fc0(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void FUN_1401a0a40(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        FUN_141b114b0(sub_obj);
        sub_obj->field_18 = 0;
    }

    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_1401a0a40

// @f4 0x1401a0aa0
namespace f4m_1401a0aa0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0aa0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0aa0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_1401a0aa0(uint64_t a2);
};

void Cls1401a0aa0::FUN_1401a0aa0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_1401a0aa0* tgt = *(DispatchTarget_1401a0aa0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0aa0

// @f4 0x1401a0af0
namespace f4m_1401a0af0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0af0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0af0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_1401a0af0(uint64_t a2);
};

void Cls1401a0af0::FUN_1401a0af0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_1401a0af0* tgt = *(DispatchTarget_1401a0af0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0af0

// @f4 0x1401a0b40
namespace f4m_1401a0b40 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0b40 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0b40 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_1401a0b40(uint64_t a2);
};

void Cls1401a0b40::FUN_1401a0b40(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_1401a0b40* tgt = *(DispatchTarget_1401a0b40**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0b40

// @f4 0x1401a0ef0
namespace f4m_1401a0ef0 {
struct MemoryManager;
struct Holder;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b41e60(void* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

struct Holder
{
    void* vtable;
    uint64_t member;

    Holder* FUN_1401a0ef0(uint32_t flags);
};

// Scalar deleting destructor: tears down the member and the object, frees the memory when bit 0 of flags is set.
Holder* Holder::FUN_1401a0ef0(uint32_t flags)
{
    FUN_141b41e60(&member);
    FUN_141b41e60(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_1401a0ef0

// @f4 0x1401a0f60
namespace f4m_1401a0f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_1401a0f60(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    FUN_141b41e60((char*)apArg1 + 8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401a0f60

// @f4 0x1401a0fd0
namespace f4m_1401a0fd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b114b0(Object*, int);

Object* FUN_1401a0fd0(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_141b114b0(apArg1, apArg2);
        apArg1->m18 = 0;
    }
    FUN_141b10fc0(&apArg1->m18);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401a0fd0
