// src/f4staging/f4blk_140300000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140309070
namespace f4m_140309070 {
// src: RTTI
class BGSNote : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSNote.
BGSNote* FUN_140309070(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSNote*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140309070

// @f4 0x140309110
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140309110 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTerminal;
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

ConcreteFormFactory<BGSTerminal, 55>* FUN_140309110(ConcreteFormFactory<BGSTerminal, 55>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140309110
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140309180
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140309180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTerminal;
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

ConcreteFormFactory<BGSTerminal, 55>* FUN_140309180(ConcreteFormFactory<BGSTerminal, 55>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140309180
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403091f0
namespace f4m_1403091f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b427e0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403091f0(void* object, uint32_t flags)
{
    FUN_141b427e0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403091f0

// @f4 0x140309250
namespace f4m_140309250 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

struct Object
{
    void FUN_140307480();
    Object* FUN_140309250(uint32_t flags);
};

// Scalar deleting destructor: runs the destructor and frees the block when bit 0 of the flags is set.
Object* Object::FUN_140309250(uint32_t flags)
{
    FUN_140307480();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140309250

// @f4 0x1403092b0
namespace f4m_1403092b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14072aa20(void*, int);
void FUN_141b427e0(void*);

void* FUN_1403092b0(void* apArg1, int apArg2)
{
    FUN_14072aa20((char*)apArg1 + 8, apArg2);
    FUN_141b427e0(apArg1);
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
}   // namespace f4m_1403092b0

// @f4 0x140309320
namespace f4m_140309320 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x10];
};

struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member18 k18;
};
void FUN_140307100(Object* apThis);
void FUN_14072aa20(void* apThis);
void FUN_141b427e0(void* apThis);

Object* FUN_140309320(Object* apThis, unsigned int auiFlags)
{
	FUN_140307100(apThis);
	FUN_14072aa20(&apThis->k18);
	FUN_141b427e0(&apThis->k8);
	FUN_141b427e0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140309320

// @f4 0x140309390
namespace f4m_140309390 {
struct Elem_140309390 {
    uint8_t m_o0[8];
    uint8_t m_o8[8];
};

struct S1_140309390 {
    Elem_140309390* m_o0;
    uint32_t m_o8;
    uint8_t m_oc[4];
    uint8_t m_o10;
};

struct BSTArrayAllocatorFunctor_140309390 {
    void* m_o0;
    void* m_o8;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_1401b2cf0(void*);
extern void FUN_14072aa00(void*);

uint32_t FUN_140309390(S1_140309390* a1) {
    BSTArrayAllocatorFunctor_140309390 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = a1;
    uint32_t idx = FUN_141b10d80(&a1->m_o10, &functor, a1->m_o8, 0x10);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_140309390* e = &a1->m_o0[idx];
        if (e) {
            FUN_1401b2cf0(e);
            FUN_14072aa00(e->m_o8);
        }
    }
    return idx;
}
}   // namespace f4m_140309390

// @f4 0x140309420
namespace f4m_140309420 {
extern "C" void FUN_1401b2cf0(void* object);
extern "C" void* FUN_14072aa00(void* object);

// The allocator functor's two vtables.  src: reasoned name
extern "C" char DAT_142c4a948[];
extern "C" char DAT_142c496c8[];

// One stored record: two strings, a link, a payload pointer and two flags.
// src: reasoned name
struct StoredRecord {
    void* first;       // +0x00
    void* second;      // +0x08
    void* payload;     // +0x10
    void* link;        // +0x18
    uint16_t form;     // +0x20
    uint8_t kind;      // +0x22
    char pad23[5];     // +0x23
};

// The heap-backed array of stored records.  src: reasoned name
struct RecordArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;                     // +0x00
    BSTArrayHeapAllocator* allocator; // +0x08
};

// Appends a default record and returns its index, or -1 when the array is full.
// src: reasoned name
uint32_t AddRecord(RecordArray* self)
{
    AllocatorFunctor functor;
    functor.allocator = &self->allocator;
    functor.vtable = DAT_142c4a948;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        self->allocator.capacity, sizeof(StoredRecord));
    functor.vtable = DAT_142c496c8;

    if (index != (uint32_t)-1) {
        StoredRecord* record = &reinterpret_cast<StoredRecord*>(self->allocator.data)[index];
        if (record != NULL) {
            FUN_1401b2cf0(&record->first);
            FUN_1401b2cf0(&record->second);
            FUN_14072aa00(&record->link);
            record->kind = 4;
            record->form = 0xffff;
            record->payload = NULL;
        }
    }

    return index;
}
}   // namespace f4m_140309420

// @f4 0x1403094c0
namespace f4m_1403094c0 {
struct BGSTerminal_BodyTextItem;  // BGSTerminal::BodyTextItem

// BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>
struct BGSTerminal_BodyTextItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminal_BodyTextItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSTerminal::BodyTextItem) */);
}
}   // namespace f4m_1403094c0

// @f4 0x140309500
namespace f4m_140309500 {
struct BGSTerminal_MenuItem;  // BGSTerminal::MenuItem

// BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>
struct BGSTerminal_MenuItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminal_MenuItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSTerminal::MenuItem) */);
}
}   // namespace f4m_140309500

// @f4 0x140309540
namespace f4m_140309540 {
void FUN_14072aa20(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_140309540(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_14072aa20((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140309540

// @f4 0x1403095c0
namespace f4m_1403095c0 {
void FUN_140307100(uint64_t);
void FUN_14072aa20(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_1403095c0(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_140307100((uint64_t)(value1));
        FUN_14072aa20((uint64_t)(value1 + 0x18));
        FUN_141b427e0((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x28;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1403095c0

// @f4 0x140309660
namespace f4m_140309660 {
class BGSLocalizedString {
    const char* data;
};
struct TESConditionItem;
class TESCondition {
    TESConditionItem* head;
};
extern void FUN_1401b2cf0(BGSLocalizedString* text) throw();
extern void FUN_14072aa00(TESCondition* conditions) throw();

class BGSTerminal {
public:
    class BodyTextItem {
        BGSLocalizedString itemText;
        TESCondition conditions;

    public:
        BodyTextItem() {
            FUN_1401b2cf0(&itemText);
            FUN_14072aa00(&conditions);
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140309660
void BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSTerminal::BodyTextItem Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++item)
        new (item) Item;
}
}   // namespace f4m_140309660

// @f4 0x1403096b0
namespace f4m_1403096b0 {
struct KeyA {
    uint64_t unk00;
};

struct KeyB {
    uint64_t unk00;
};

struct Name {
    uint64_t unk00;
};

struct Slot {
    KeyA first;
    KeyB second;
    void* handle;
    Name name;
    uint16_t id;
    uint8_t kind;
};

struct SlotTable {
    Slot* slots;
};

void FUN_1401b2cf0(void* part) throw();
void FUN_14072aa00(Name* name) throw();

static inline void InitSlot(Slot* e)
{
    FUN_1401b2cf0(&e->first);
    FUN_1401b2cf0(&e->second);
    FUN_14072aa00(&e->name);
    e->id = 0xffff;
    e->kind = 4;
    e->handle = 0;
}
void FUN_1403096b0(SlotTable* self, uint32_t first, uint32_t count)
{
    Slot* e = self->slots + first;
    if (count) {
        size_t n = count;
        do {
            if (e)
                InitSlot(e);
            ++e;
            --n;
        } while (n);
    }
}
}   // namespace f4m_1403096b0

// @f4 0x140309730
namespace f4m_140309730 {
class MemoryManager;
class BGSTerminal;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTerminal* FUN_140307380(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSTerminal* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSTerminal* ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x1e0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140307380(storage);
    }
    return nullptr;
}
}   // namespace f4m_140309730

// @f4 0x140309780
namespace f4m_140309780 {
struct KeyValuePair_140309780 { void* key; void* value; };
void FUN_14072aa20(void* value); void FUN_141b427e0(void* key);
struct KeyValuePairArray_140309780 { KeyValuePair_140309780* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyValuePairArray_140309780::DestroyRange(uint32_t index, uint32_t count) { KeyValuePair_140309780* p = data + index; for (uint32_t i = 0; i < count; i++) { FUN_14072aa20(&p[i].value); FUN_141b427e0(&p[i].key); } }
}   // namespace f4m_140309780

// @f4 0x1403097d0
namespace f4m_1403097d0 {
void FUN_140307100(void* element);
void FUN_14072aa20(void* member);
void FUN_141b427e0(void* member);

struct Element40_1403097d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ElementTable_1403097d0
{
    Element40_1403097d0* items;
};

void FUN_1403097d0(ElementTable_1403097d0* table, uint32_t index, uint32_t count)
{
    Element40_1403097d0* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_140307100(item);
        FUN_14072aa20(&item->unk18);
        FUN_141b427e0(&item->unk08);
        FUN_141b427e0(item);
        ++item;
    }
}
}   // namespace f4m_1403097d0

// @f4 0x140309840
namespace f4m_140309840 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTerminal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTerminalFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x37);
}
}   // namespace f4m_140309840

// @f4 0x140309850
namespace f4m_140309850 {
class BGSTerminal;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)> {
public:
    virtual const char* FUN_140309850() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)>::FUN_140309850() const
{
    return name;
}
}   // namespace f4m_140309850

// @f4 0x140309860
namespace f4m_140309860 {
// Reasoned: the object at 0x10 when flag 0x20 of the byte at 0x22 is set, else NULL.
struct FUN_140309860_Object
{
    void* FUN_140309860() const;

    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint8_t unk18[0xa];
    uint8_t flags;  // 0x22
};

void* FUN_140309860_Object::FUN_140309860() const
{
    if (flags & 0x20)
        return object;
    return NULL;
}
}   // namespace f4m_140309860

// @f4 0x140309870
namespace f4m_140309870 {
struct FUN_140309870_Entry
{
    uint8_t data[0x10];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_140309870_Array
{
    FUN_140309870_Entry* FUN_140309870();

    FUN_140309870_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

FUN_140309870_Entry* FUN_140309870_Array::FUN_140309870()
{
    return &data[size - 1];
}
}   // namespace f4m_140309870

// @f4 0x140309880
namespace f4m_140309880 {
struct FUN_140309880_Entry
{
    uint8_t data[0x28];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_140309880_Array
{
    FUN_140309880_Entry* FUN_140309880();

    FUN_140309880_Entry* data;     // 0x00
    uint64_t             capacity; // 0x08
    uint32_t             size;     // 0x10
};

FUN_140309880_Entry* FUN_140309880_Array::FUN_140309880()
{
    return &data[size - 1];
}
}   // namespace f4m_140309880

// @f4 0x1403098a0
namespace f4m_1403098a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTerminal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTerminalFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_1403098a0

// @f4 0x1403098b0
namespace f4m_1403098b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403098b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403098b0

// @f4 0x1403098c0
namespace f4m_1403098c0 {
class BGSTerminal;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3> {
public:
    virtual unsigned FUN_1403098c0() const;
};

unsigned ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::FUN_1403098c0() const
{
    return 116;
}
}   // namespace f4m_1403098c0

// @f4 0x1403098d0
namespace f4m_1403098d0 {
// Reasoned: the object at 0x10 when flag 4 of the byte at 0x22 is set, else NULL.
struct FUN_1403098d0_Object
{
    void* FUN_1403098d0() const;

    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint8_t unk18[0xa];
    uint8_t flags;  // 0x22
};

void* FUN_1403098d0_Object::FUN_1403098d0() const
{
    if (flags & 4)
        return object;
    return NULL;
}
}   // namespace f4m_1403098d0

// @f4 0x1403098e0
namespace f4m_1403098e0 {
// Reasoned: tests one bit of the flag byte at 0x22.
struct FUN_1403098e0_Object
{
    bool FUN_1403098e0(uint32_t bit) const;

    uint8_t unk00[0x22];
    uint8_t flags; // 0x22
};

bool FUN_1403098e0_Object::FUN_1403098e0(uint32_t bit) const
{
    return (flags & (1 << bit)) ? true : false;
}
}   // namespace f4m_1403098e0

// @f4 0x140309900
namespace f4m_140309900 {
// Object this getter reads; only the flags byte at 0x10 is known.
struct UnkObj309900 {
    uint64_t unk00;
    uint64_t unk08;
    char unk10;
};

// Returns bit 0 of the flags byte.
int FUN_140309900(UnkObj309900* obj) {
    return obj->unk10 & 1;
}
}   // namespace f4m_140309900

// @f4 0x140309910
namespace f4m_140309910 {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t FUN_140309910() const;
};

// The 2-bit field at bit 18.
uint32_t Flags::FUN_140309910() const
{
    return (bits >> 18) & 3;
}
}   // namespace f4m_140309910

// @f4 0x140309920
namespace f4m_140309920 {
// Reasoned: bit 2 of the signed flag byte at 0x10.
struct FUN_140309920_Object
{
    int32_t FUN_140309920() const;

    uint8_t unk00[0x10];
    char    flags; // 0x10
};

int32_t FUN_140309920_Object::FUN_140309920() const
{
    return ((uint32_t)flags & 4) >> 2;
}
}   // namespace f4m_140309920

// @f4 0x140309930
namespace f4m_140309930 {
struct Object_140309930
{
    uint32_t FUN_140309930() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 5; // 0x22
    uint8_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_140309930::FUN_140309930() const
{
    return flag;
}
}   // namespace f4m_140309930

// @f4 0x140309940
namespace f4m_140309940 {
struct Object_140309940
{
    uint32_t FUN_140309940() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 4; // 0x22
    uint8_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_140309940::FUN_140309940() const
{
    return flag;
}
}   // namespace f4m_140309940

// @f4 0x140309950
namespace f4m_140309950 {
struct Object_140309950
{
    uint32_t FUN_140309950() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 2; // 0x22
    uint8_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_140309950::FUN_140309950() const
{
    return flag;
}
}   // namespace f4m_140309950

// @f4 0x140309960
namespace f4m_140309960 {
struct Object_140309960
{
    uint32_t FUN_140309960() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 3; // 0x22
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_140309960::FUN_140309960() const
{
    return flag;
}
}   // namespace f4m_140309960

// @f4 0x140309970
namespace f4m_140309970 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140309970(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140309970(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140309970

// @f4 0x1403099b0
namespace f4m_1403099b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1403099b0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1403099b0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1403099b0

// @f4 0x140309ab0
namespace f4m_140309ab0 {
extern "C" void FUN_140151e30(void* self);
extern "C" void* DAT_142c745f8;

struct BGSZoomData_140309ab0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" BGSZoomData_140309ab0* FUN_140309ab0(BGSZoomData_140309ab0* self)
{
    FUN_140151e30(self);
    self->vtable = &DAT_142c745f8;
    self->unk20 = 0x3F800000;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk1a = 0x92;
    return self;
}
}   // namespace f4m_140309ab0

// @f4 0x140309b00
namespace f4m_140309b00 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
};

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
};

extern void* DAT_142c745f8[];
void FUN_140151e30();

Object* FUN_140309b00(Object* apThis, Arg1* apArg1)
{
	FUN_140151e30();
	apThis->pVtable = DAT_142c745f8;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u1a = 0x92;
	return apThis;
}
}   // namespace f4m_140309b00

// @f4 0x140309b70
namespace f4m_140309b70 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_140309b70(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140309b70

// @f4 0x140309b80
namespace f4m_140309b80 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1436cb140[];

void FUN_140309b80(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    outputValue1 = value2;
    if (value2 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult3 = FUN_140152c90(value6);
    const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfb18), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = callResult4;
    return;
}
}   // namespace f4m_140309b80

// @f4 0x140309bf0
namespace f4m_140309bf0 {
struct DefaultZoomParameters {
  uint64_t packedFovAndOffset;
  uint64_t packedOffsets;
  uint64_t packedAngles;
  DefaultZoomParameters()
      : packedFovAndOffset(0x3F800000), packedOffsets(0), packedAngles(0) {}
};
// src: RTTI for BGSZoomData, reasoned reset through in-place construction.
void ResetDefaultZoomParameters(void *component) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<void **>(data + 0x38) = 0;
  new (data + 0x20) DefaultZoomParameters();
}
}   // namespace f4m_140309bf0

// @f4 0x140309c20
namespace f4m_140309c20 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESImageSpaceModifier;

// src: PC_PDB_2019
class BGSZoomData : public TESForm
{
public:
    // src: PC_PDB_2019
    struct Data
    {
        float fFOVMult;             // 00
        uint32_t eOverlay;          // 04
        uint32_t iISModFormID;      // 08
        float CameraOffset[3];      // 0c
    };

    virtual bool Load(TESFile* file);

    Data ZoomData;                          // 20 GNAM
    TESImageSpaceModifier* pISMod;          // 38
};

// src: PC_PDB_2019 (BGSZoomData::Load)
bool BGSZoomData::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_GNAM:
            file->FUN_1401317f0(&ZoomData, sizeof(ZoomData));
            pISMod = (TESImageSpaceModifier*)(uintptr_t)ZoomData.iISModFormID;
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_140309c20

// @f4 0x140309e00
namespace f4m_140309e00 {
extern "C" void FUN_140154610(void* self);

struct FUN_140309e00_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
};

extern "C" void FUN_140309e00(FUN_140309e00_Struct* self, FUN_140309e00_Struct* other)
{
    if (other != nullptr) {
        self->unk20 = other->unk20;
        self->unk24 = other->unk24;
        self->unk28 = other->unk28;
        self->unk2c = other->unk2c;
        self->unk30 = other->unk30;
        self->unk34 = other->unk34;
        self->unk38 = other->unk38;
        FUN_140154610(self);
    }
}
}   // namespace f4m_140309e00

// @f4 0x140309e40
namespace f4m_140309e40 {
// A scale of one followed by three cleared words.
struct ScaleBlock140309e40 {
    ScaleBlock140309e40();

    float scale;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

ScaleBlock140309e40::ScaleBlock140309e40() : scale(1.0f), unk04(0), unk08(0), unk10(0)
{
}
}   // namespace f4m_140309e40

// @f4 0x140309e60
namespace f4m_140309e60 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* FUN_140309e60(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_140309e60

// @f4 0x140309e90
namespace f4m_140309e90 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* FUN_140309e90(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_140309e90

// @f4 0x140309ec0
namespace f4m_140309ec0 {
// Does nothing (an empty override or callback).
void FUN_140309ec0()
{
}
}   // namespace f4m_140309ec0

// @f4 0x140309ed0
namespace f4m_140309ed0 {
void FUN_1401317f0(void*, void*, int);

void FUN_140309ed0(void* apArg1, void* apArg2)
{
    FUN_1401317f0(apArg1, apArg2, 0x18);
}
}   // namespace f4m_140309ed0

// @f4 0x140309ee0
namespace f4m_140309ee0 {
class TESForm;
class BGSZoomData;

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
ConcreteFormFactory<BGSZoomData, 146>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(146, this);
}
}   // namespace f4m_140309ee0

// @f4 0x140309f50
namespace f4m_140309f50 {
class TESForm;
class BGSZoomData;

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
ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory()
{
    FUN_140151c30(146);
    FUN_140151af0(this);
}
}   // namespace f4m_140309f50

// @f4 0x140309fc0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140309fc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSZoomData;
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

ConcreteFormFactory<BGSZoomData, 146>* FUN_140309fc0(ConcreteFormFactory<BGSZoomData, 146>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140309fc0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")
