// src/f4staging/f4blk_140050000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1400510c0
namespace f4m_1400510c0 {
class OwnedItem {
public:
    virtual ~OwnedItem();
};

struct ItemIter {
    OwnedItem** cur;
    bool operator!=(const ItemIter& other) const { return cur != other.cur; }
    ItemIter& operator++() { ++cur; return *this; }
    OwnedItem*& operator*() const { return *cur; }
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemIter begin() { ItemIter i; i.cur = size == 0 ? 0 : (OwnedItem**)data; return i; }
    ItemIter end() { ItemIter i; i.cur = size == 0 ? 0 : (OwnedItem**)data + size; return i; }
};

struct ItemOwner {
    void* field00;
    ItemArray items;
};

void FUN_1400510c0(ItemOwner* self)
{
    ItemArray* array = &self->items;
    ItemIter it = array->begin();
    ItemIter last = array->end();
    for (; it != last; ++it) {
        if (*it) {
            delete *it;
        }
    }
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace f4m_1400510c0

// @f4 0x140051370
namespace f4m_140051370 {
struct TESForm
{
    uint8_t pad00[0x20];
};

struct BGSMod_Template_Item
{
    uint8_t pad00[0x30];
    uint16_t index;
};

void FUN_140050ef0(BGSMod_Template_Item* item, TESForm* owner);

namespace BGSMod
{
namespace Template
{
class Items
{
public:
    BGSMod_Template_Item** ItemA;
    uint8_t pad10[8];
    uint32_t ItemACount;

    // src: PC_PDB_2019 0x140051370
    virtual void InitComponent(TESForm* apOwner);
};
}
}

void BGSMod::Template::Items::InitComponent(TESForm* apOwner)
{
    uint32_t count = ItemACount;
    uint32_t index = 0;
    if (count != 0)
    {
        uint16_t sentinel = 0xffff;
        do
        {
            uint16_t oldIndex = ItemA[index]->index;
            if (oldIndex != sentinel && (uint32_t)oldIndex >= count)
                ItemA[index]->index = sentinel;
            FUN_140050ef0(ItemA[index], apOwner);
            count = ItemACount;
            ++index;
        } while (index < count);
    }
}
}   // namespace f4m_140051370

// @f4 0x140051600
namespace f4m_140051600 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state) throw();

class BSFixedString;
void FUN_1401b2cf0(BSFixedString*) throw();

class BSFixedString {
public:
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { FUN_1401b2cf0(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

struct ItemData_140052390
{
    ItemData_140052390() throw()
    {
        field10 = 0;
        field18 = 0;
    }

    void* field10;              // 0x10
    uint32_t field18;           // 0x18
    char pad1c[4];
    void* field20;              // 0x20
    void* field28;              // 0x28
    char pad30[4];
    uint8_t field34;            // 0x34
    uint8_t pad35[2];
    uint8_t flags37;            // 0x37
};

namespace BGSMod
{
namespace Template
{

// src: RTTI (class name)
class Item : public TESFullName, public ItemData_140052390 {
public:
    Item(void* arg) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void*) throw() {}
    virtual void v1();

    void FUN_140050c80(void* arg) throw();
};

Item::Item(void* arg) throw()
{
    field20 = 0;
    field28 = 0;
    flags37 &= 0xfc;
    field34 = 0;
    FUN_140050c80(arg);
}

}
}

struct ItemArray_140051600
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Add(BGSMod::Template::Item* item)
    {
        uint32_t cap = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
        if (index != 0xffffffff)
            new ((BGSMod::Template::Item**)allocator.data + index) BGSMod::Template::Item*(item);
    }
};

struct Parent_140051600
{
    void* unknown00;
    ItemArray_140051600 items;          // 0x08

    BGSMod::Template::Item* FUN_140051600(void* arg);
};

BGSMod::Template::Item* Parent_140051600::FUN_140051600(void* arg)
{
    BGSMod::Template::Item* item = new BGSMod::Template::Item(arg);
    item->field20 = this;
    items.Add(item);
    return item;
}
}   // namespace f4m_140051600

// @f4 0x140051be0
namespace f4m_140051be0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140051be0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140051be0

// @f4 0x140051c30
namespace f4m_140051c30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140051c30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140051c30

// @f4 0x140051cb0
namespace f4m_140051cb0 {
class VisitedOwnedObject {
public:
    virtual ~VisitedOwnedObject();
};

// src: reasoned name; deletes the supplied object and returns the continue result.
int DeleteOwnedObjectVisitor(void* context, VisitedOwnedObject* object)
{
    (void)context;
    delete object;
    return 1;
}
}   // namespace f4m_140051cb0

// @f4 0x140051ce0
namespace f4m_140051ce0 {
class VisitedOwnedObject {
public:
    virtual ~VisitedOwnedObject();
};

// src: reasoned name; deletes the supplied object and returns the continue result.
int DeleteOwnedObjectAndContinue(VisitedOwnedObject* object)
{
    delete object;
    return 1;
}
}   // namespace f4m_140051ce0

// @f4 0x140051d40
namespace f4m_140051d40 {
struct StatusQueryContext { uint8_t* result; void* subject; };
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    bool HasQueryFlag() const { return ((formFlags >> 15) & 1) != 0; }
};
extern int FUN_14015b3d0(void* subject);

// src: reasoned name; updates the query result for a form carrying the relevant flag.
uint32_t EvaluateFlaggedFormQuery(StatusQueryContext* context, const TESForm* form)
{
    if (form && form->HasQueryFlag())
        *context->result = FUN_14015b3d0(context->subject) != 0;
    return *context->result != 0;
}
}   // namespace f4m_140051d40

// @f4 0x140051db0
namespace f4m_140051db0 {
struct StatusQueryContext { uint8_t* result; void* subject; };
extern uint8_t FUN_1400529a0(void* subject);

// src: reasoned name; updates the query when the object is present and the threshold is reached.
uint32_t EvaluateThresholdStatusQuery(StatusQueryContext* context, const void* object, uint32_t value)
{
    if (object && value >= 100)
        *context->result = FUN_1400529a0(context->subject);
    return *context->result != 0;
}
}   // namespace f4m_140051db0

// @f4 0x140051e10
namespace f4m_140051e10 {
// FUN_140051e10
// <lambda_65b5a54b8964b25f612e3b6b1459c04e>::operator()  // src: PDB 1.10.155

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int upper);
}

struct ChoiceData {
    void* holder;
    unsigned int* values;
    void* reserved;
    union {
        unsigned int count;
        unsigned int countReload;
    };
};

struct ChoiceClosure {
    ChoiceData* data;
    void* reserved;
    unsigned int* result;
};

void FUN_140051e10(ChoiceClosure* self) {
    ChoiceData* data = self->data;
    if (self->data->count == 0) {
        *self->result = 0;
        return;
    }
    unsigned int index = BSRandom::UnsignedInt(data->countReload);
    *self->result = data->values[index];
}
}   // namespace f4m_140051e10

// @f4 0x140051e80
namespace f4m_140051e80 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140051e80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140051e80

// @f4 0x140051f00
namespace f4m_140051f00 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140051f00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140051f00

// @f4 0x140051f90
namespace f4m_140051f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140051f90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140051f90

// @f4 0x140051fe0
namespace f4m_140051fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140051fe0(ManagedObject* const& object)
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
}   // namespace f4m_140051fe0
