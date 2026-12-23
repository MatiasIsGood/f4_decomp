// src/f4staging/f4blk_140410000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x14041b010
namespace f4m_14041b010 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_14041b010(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_14041b010

// @f4 0x14041b060
namespace f4m_14041b060 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_14041b060(SearchArray* array, SearchValue* target)
{
    int found = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i].value == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_14041b060

// @f4 0x14041b0b0
namespace f4m_14041b0b0 {
int32_t FUN_14041b0b0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14041b0b0

// @f4 0x14041b100
namespace f4m_14041b100 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_14041b100(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14041b100

// @f4 0x14041b150
namespace f4m_14041b150 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock14041b150 {
    void* items[32];
    PointerBlock14041b150* next;
};

struct SegmentIterator14041b150 {
    void** current;
    PointerBlock14041b150* block;

    SegmentIterator14041b150(void** position, PointerBlock14041b150* owner) : current(position), block(owner) {}
    SegmentIterator14041b150(const SegmentIterator14041b150& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray14041b150 {
    void* unk00;
    PointerBlock14041b150* readBlock;
    void* unk10;
    PointerBlock14041b150* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock14041b150* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator14041b150 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14041b150(Normalize(writeCursor), 0)
                                         : SegmentIterator14041b150(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_14041b150(SegmentedPointerArray14041b150* array, void* const* value)
{
    int index = 0;
    SegmentIterator14041b150 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock14041b150* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_14041b150

// @f4 0x14041b230
namespace f4m_14041b230 {
struct Item;
struct Context;

uint32_t FUN_1405ae730(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14041b230(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405ae730(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14041b230

// @f4 0x14041b2a0
namespace f4m_14041b2a0 {
struct Node_14041b2a0 {
    void* vtable;
    Node_14041b2a0* next;
};

extern "C" void FUN_14041b2a0(Node_14041b2a0* node, void** value)
{
    if (node == nullptr)
        return;
    do {
        void* vtable = node->vtable;
        void* arg = *value;
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 8));
        func(node, arg);
        node = node->next;
    } while (node != nullptr);
}
}   // namespace f4m_14041b2a0

// @f4 0x14041b3b0
namespace f4m_14041b3b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041b3b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041b3b0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041b3b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041b3b0 {
    explicit ReadLockGuard14041b3b0(ReadWriteLock14041b3b0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041b3b0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041b3b0* lock;
};

struct Collection14041b3b0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041b3b0 lock;  // 78

    void FUN_14041b3b0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041b2f0(void* items, void* argument) throw();

// Run FUN_14041b2f0 on the items under the read lock.
void Collection14041b3b0::FUN_14041b3b0(void* argument)
{
    ReadLockGuard14041b3b0 guard(&lock);
    FUN_14041b2f0(items, argument);
}
}   // namespace f4m_14041b3b0

// @f4 0x14041b400
namespace f4m_14041b400 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140417b90(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_14041b400(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_14041b400(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140417b90(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041b400

// @f4 0x14041b470
namespace f4m_14041b470 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_1401ab2c0(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_1401ab2c0(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_14041b470(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041b470

// @f4 0x14041b500
namespace f4m_14041b500 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041b500 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041b500* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041b500* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041b500 {
    explicit ReadLockGuard14041b500(ReadWriteLock14041b500* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041b500() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041b500* lock;
};

struct Collection14041b500 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041b500 lock;  // 78

    void FUN_14041b500(void* argument);
};
// Work on the items with `argument`.
void FUN_14041b470(void* items, void* argument) throw();

// Run FUN_14041b470 on the items under the read lock.
void Collection14041b500::FUN_14041b500(void* argument)
{
    ReadLockGuard14041b500 guard(&lock);
    FUN_14041b470(items, argument);
}
}   // namespace f4m_14041b500

// @f4 0x14041b550
namespace f4m_14041b550 {
struct Inner_14041b550;

struct Form_14041b550
{
    char pad00[0x1a];
    uint8_t formType;                 // 0x1a
    char pad1b[0x2a8 - 0x1b];
    uint32_t flags;                   // 0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    Inner_14041b550* inner;           // 0x2e0

    bool IsFlagged() const { return (flags >> 19) & 1; }
};

struct Args_14041b550
{
    void* a;                          // 0x00
    void* b;                          // 0x08
};

void FUN_1402f2cd0(Inner_14041b550* inner, void* a, void* b, uint32_t c);

struct Entry_14041b550
{
    Form_14041b550* form;             // 0x00
    void* extra;                      // 0x08
};

struct Holder_14041b550
{
    Entry_14041b550* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry_14041b550* begin() const { return size == 0 ? 0 : data; }
    Entry_14041b550* end() const { return size == 0 ? 0 : data + size; }

    int FUN_14041b550(Args_14041b550* args);
};

int Holder_14041b550::FUN_14041b550(Args_14041b550* args)
{
    Entry_14041b550* it = begin();
    Entry_14041b550* last = end();
    for (; it != last; ++it)
    {
        Form_14041b550* form = it->form;
        if (form->formType == 0x2b && form->IsFlagged() && form->inner)
            FUN_1402f2cd0(form->inner, args->a, args->b, 0);
    }
    return 1;
}
}   // namespace f4m_14041b550

// @f4 0x14041b5d0
namespace f4m_14041b5d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041b5d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041b5d0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041b5d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041b5d0 {
    explicit ReadLockGuard14041b5d0(ReadWriteLock14041b5d0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041b5d0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041b5d0* lock;
};

struct Collection14041b5d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041b5d0 lock;  // 78

    void FUN_14041b5d0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041b550(void* items, void* argument) throw();

// Run FUN_14041b550 on the items under the read lock.
void Collection14041b5d0::FUN_14041b5d0(void* argument)
{
    ReadLockGuard14041b5d0 guard(&lock);
    FUN_14041b550(items, argument);
}
}   // namespace f4m_14041b5d0

// @f4 0x14041b620
namespace f4m_14041b620 {
struct Element
{
    unsigned char unknown000[0x10];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_140424370(Element* element, const void* source);

uint32_t FUN_14041b620(const ElementArray* array, const void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        FUN_140424370(element, source);
    return 1;
}
}   // namespace f4m_14041b620

// @f4 0x14041b810
namespace f4m_14041b810 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041b810 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041b810* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041b810* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041b810 {
    explicit ReadLockGuard14041b810(ReadWriteLock14041b810* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041b810() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041b810* lock;
};

struct Collection14041b810 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041b810 lock;  // 78

    void FUN_14041b810(void* argument);
};
// Work on the items with `argument`.
void FUN_14041b710(void* items, void* argument) throw();

// Run FUN_14041b710 on the items under the read lock.
void Collection14041b810::FUN_14041b810(void* argument)
{
    ReadLockGuard14041b810 guard(&lock);
    FUN_14041b710(items, argument);
}
}   // namespace f4m_14041b810

// @f4 0x14041b860
namespace f4m_14041b860 {
// Each element is tested against two values carried by the caller's context.
int FUN_14041dad0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_14041b860(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_14041dad0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041b860

// @f4 0x14041b8e0
namespace f4m_14041b8e0 {
struct Cls_14041b8e0 {
    Cls_14041b8e0* next;
    uint8_t unk08[8];
};

extern "C" void FUN_14041b8e0(Cls_14041b8e0* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    do {
        void** vtable = *reinterpret_cast<void***>(self);
        void* a = *reinterpret_cast<void**>(arg);
        typedef void (*Fn)(Cls_14041b8e0*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[2]);
        fn(self, a);
        Cls_14041b8e0* nxt = reinterpret_cast<Cls_14041b8e0*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8));
        self = nxt;
    } while (self != nullptr);
}
}   // namespace f4m_14041b8e0

// @f4 0x14041b930
namespace f4m_14041b930 {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    enum { EquipStateMask = 7 };

    bool IsEquipped() const { return (flags & EquipStateMask) != 0; }

    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    uint64_t unk18;
    uint32_t count;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool FUN_1401a6c20(uint32_t unk) const;

    TESBoundObject* object;
    InventoryStack* stackData;
};

// What the search looks for and what it has found so far.
struct EquippedStackSearch {
    TESBoundObject* object;
    int32_t equippedIndex;
    int32_t stackIndex;
};

// Finds the first equipped stack of the searched object and stops the walk at that object.
struct FindEquippedStack {
    uint32_t operator()(const BGSInventoryItem& item) const
    {
        if (!item.FUN_1401a6c20(0)) {
            return 1;
        }
        EquippedStackSearch& state = *search;
        uint32_t result = 1;
        if (item.object == state.object) {
            InventoryStack* stack = item.stackData;
            do {
                if (!stack) {
                    break;
                }
                if (stack->IsEquipped()) {
                    state.equippedIndex = state.stackIndex;
                } else {
                    ++state.stackIndex;
                }
                stack = stack->nextStack;
            } while (state.equippedIndex == -1);
            result = 0;
        }
        return result;
    }

    EquippedStackSearch* search;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }

    uint32_t FUN_14041b930(FindEquippedStack& functor);
};

// Calls the functor for each item until it answers something other than 1 (go on); returns the last answer.
uint32_t InventoryItemArray::FUN_14041b930(FindEquippedStack& functor)
{
    uint32_t result = 1;
    BGSInventoryItem* item = begin();
    BGSInventoryItem* last = end();
    for (; item != last; ++item) {
        result = functor(*item);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14041b930

// @f4 0x14041b9f0
namespace f4m_14041b9f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041b9f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041b9f0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041b9f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041b9f0 {
    explicit ReadLockGuard14041b9f0(ReadWriteLock14041b9f0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041b9f0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041b9f0* lock;
};

struct Collection14041b9f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041b9f0 lock;  // 78

    void FUN_14041b9f0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041b930(void* items, void* argument) throw();

// Run FUN_14041b930 on the items under the read lock.
void Collection14041b9f0::FUN_14041b9f0(void* argument)
{
    ReadLockGuard14041b9f0 guard(&lock);
    FUN_14041b930(items, argument);
}
}   // namespace f4m_14041b9f0

// @f4 0x14041ba40
namespace f4m_14041ba40 {
struct Item;
struct Context;

uint32_t FUN_140417320(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14041ba40(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140417320(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14041ba40

// @f4 0x14041bb20
namespace f4m_14041bb20 {
class TESObject;

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BGSInventoryItem
{
    TESObject* pObject;         // 0x00
    void* spStackData;          // 0x08
    uint32_t SumStackCounts() const throw();
};

bool FUN_14014f320(const TESObject* apObject) throw();     // TESContainer::IsGold

struct GoldCountFunctor
{
    uint32_t* pCount;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (FUN_14014f320(item.pObject))
        {
            *pCount = item.SumStackCounts();
            result = BSContainer::kStop;
        }
        return result;
    }
};

struct ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    const BGSInventoryItem* begin() const { return size == 0 ? 0 : (const BGSInventoryItem*)data; }
    const BGSInventoryItem* end() const { return size == 0 ? 0 : (const BGSInventoryItem*)data + size; }

    BSContainer::ForEachResult FUN_14041bb20(const GoldCountFunctor& functor) const;
};

BSContainer::ForEachResult ItemArray::FUN_14041bb20(const GoldCountFunctor& functor) const
{
    const BGSInventoryItem* it = begin();
    const BGSInventoryItem* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_14041bb20

// @f4 0x14041bbc0
namespace f4m_14041bbc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041bbc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041bbc0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041bbc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041bbc0 {
    explicit ReadLockGuard14041bbc0(ReadWriteLock14041bbc0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041bbc0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041bbc0* lock;
};

struct Collection14041bbc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041bbc0 lock;  // 78

    void FUN_14041bbc0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041bb20(void* items, void* argument) throw();

// Run FUN_14041bb20 on the items under the read lock.
void Collection14041bbc0::FUN_14041bbc0(void* argument)
{
    ReadLockGuard14041bbc0 guard(&lock);
    FUN_14041bb20(items, argument);
}
}   // namespace f4m_14041bbc0

// @f4 0x14041bd40
namespace f4m_14041bd40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041bd40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041bd40* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041bd40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041bd40 {
    explicit ReadLockGuard14041bd40(ReadWriteLock14041bd40* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041bd40() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041bd40* lock;
};

struct Collection14041bd40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041bd40 lock;  // 78

    void FUN_14041bd40(void* argument);
};
// Work on the items with `argument`.
void FUN_14041bc10(void* items, void* argument) throw();

// Run FUN_14041bc10 on the items under the read lock.
void Collection14041bd40::FUN_14041bd40(void* argument)
{
    ReadLockGuard14041bd40 guard(&lock);
    FUN_14041bc10(items, argument);
}
}   // namespace f4m_14041bd40

// @f4 0x14041bd90
namespace f4m_14041bd90 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TBO_InstanceData;
class TESBoundObject;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRHS) const { return pEntry != arRHS.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESForm {
public:
    virtual ~TESForm();

    // bit 5 of the in-game form flags (name guessed: the keyword is skipped without it)
    bool QInGameFlag5() const { return (usInGameFormFlags >> 5) & 1; }

    void* pSourceFiles;          // 08
    uint32_t uiFormFlags;        // 10
    uint32_t uiFormID;           // 14
    uint16_t usInGameFormFlags;  // 18
    uint8_t ucFormType;          // 1A
};

class BGSKeyword : public TESForm {
};

class ExtraDataList {
public:
    bool QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSHandleRefObject : public NiRefObject {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> sinks;               // 00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingRegisters;    // 18
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingUnregisters;  // 30
    BSSpinLock kLock;                                                          // 48
    bool bNotifying;                                                           // 50
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

struct OBJ_REFR {
    NiPoint3A kAngle;                   // 00
    NiPoint3A kLocation;                // 10
    TESBoundObject* pObjectReference;   // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    TESObjectCELL* pParentCell;                  // B8
    OBJ_REFR kData;                              // C0
    LOADED_REF_DATA* pLoadedData;                // F0
    BGSInventoryList* pInventoryList;            // F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // 100
};

// The closure of the lambda in TESObjectREFR.cpp that looks for the first keyword the extra source
// does not ignore and the keyword source has.
struct KeywordFinder {
    TESObjectREFR& rExtraSource;
    TESObjectREFR& rKeywordSource;
    const BGSKeyword*& rpFoundKeyword;

    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apKeyword && apKeyword->QInGameFlag5()) {
            if (!rExtraSource.spExtraList->QAttractionKeywordIgnored(apKeyword)) {
                if (rKeywordSource.HasKeyword(apKeyword, 0)) {
                    eResult = BSContainer::kStop;
                    rpFoundKeyword = apKeyword;
                }
            }
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x14041bd90
template <>
template <>
BSContainer::ForEachResult BSTArray<const BGSKeyword*, BSScrapArrayAllocator>::ForEach<KeywordFinder>(const KeywordFinder& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; item != last; ++item) {
        eResult = functor(*item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14041bd90

// @f4 0x14041be80
namespace f4m_14041be80 {
struct Form;
struct FormResolver;

struct FormEntry
{
    Form* form;
    uintptr_t value;
};

void* FUN_1400ba4a0(FormResolver* resolver, FormEntry* entry, bool resolve);

struct FormMatch
{
    bool* matched;
    Form* const* target;

    void Apply(const FormEntry& entry)
    {
        *matched = entry.form == *target;
    }
};

struct FormVisitor
{
    FormMatch* match;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t Visit(FormEntry& entry)
    {
        FUN_1400ba4a0(resolver, &entry, *resolve);
        FormMatch* predicate = match;
        predicate->Apply(entry);
        return *predicate->matched ? 1u : 0u;
    }
};

struct FormArray
{
    uint32_t capacityAndFlags;
    union
    {
        FormEntry inlineEntry;
        FormEntry* allocatedEntries;
    };
    uint32_t count;

    FormEntry* IteratorAt(uint32_t index)
    {
        if (!count)
            return 0;
        FormEntry* entries = capacityAndFlags & 0x80000000u ? &inlineEntry : allocatedEntries;
        return entries + index;
    }

    uint32_t FUN_14041be80(FormVisitor& visitor);
};

uint32_t FormArray::FUN_14041be80(FormVisitor& visitor)
{
    FormEntry* entry = IteratorAt(0);
    FormEntry* end = IteratorAt(count);
    uint32_t status = 1;
    for (; entry != end; ++entry)
    {
        status = visitor.Visit(*entry);
        if (status != 1)
            break;
    }
    return status;
}
}   // namespace f4m_14041be80

// @f4 0x14041bf50
namespace f4m_14041bf50 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140415890(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14041bf50(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140415890(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14041bf50

// @f4 0x14041bfc0
namespace f4m_14041bfc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14041bfc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14041bfc0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14041bfc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14041bfc0 {
    explicit ReadLockGuard14041bfc0(ReadWriteLock14041bfc0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14041bfc0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14041bfc0* lock;
};

struct Collection14041bfc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14041bfc0 lock;  // 78

    void FUN_14041bfc0(void* argument);
};
// Work on the items with `argument`.
void FUN_14041bf50(void* items, void* argument) throw();

// Run FUN_14041bf50 on the items under the read lock.
void Collection14041bfc0::FUN_14041bfc0(void* argument)
{
    ReadLockGuard14041bfc0 guard(&lock);
    FUN_14041bf50(items, argument);
}
}   // namespace f4m_14041bfc0
