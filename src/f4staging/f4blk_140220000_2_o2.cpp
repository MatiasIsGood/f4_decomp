// src/f4staging/f4blk_140220000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"

// @f4 0x140222060
namespace f4m_140222060 {
// FUN_140222060: hands each item of an array that passes the filter to FUN_140200590 with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind DAT_1458e0b40 and FUN_1401fec90 matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* DAT_1458e0b40;
bool FUN_1401fec90(Name* name, ItemKey* key);
uint32_t FUN_140200590(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == DAT_1458e0b40 && FUN_1401fec90(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = FUN_140200590(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t FUN_140222060(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140222060(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222060

// @f4 0x140222130
namespace f4m_140222130 {
// FUN_140222130: hands each item of an array that passes the filter to FUN_1402001f0 with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind DAT_1458e0b30 and FUN_1401fec90 matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* DAT_1458e0b30;
bool FUN_1401fec90(Name* name, ItemKey* key);
uint32_t FUN_1402001f0(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == DAT_1458e0b30 && FUN_1401fec90(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = FUN_1402001f0(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t FUN_140222130(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140222130(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222130

// @f4 0x140222200
namespace f4m_140222200 {
// FUN_140222200: hands each item of an array that passes the filter to FUN_1401ff910 with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind DAT_1458e0b20 and FUN_1401fec90 matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* DAT_1458e0b20;
bool FUN_1401fec90(Name* name, ItemKey* key);
uint32_t FUN_1401ff910(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == DAT_1458e0b20 && FUN_1401fec90(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = FUN_1401ff910(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t FUN_140222200(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140222200(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222200

// @f4 0x1402222d0
namespace f4m_1402222d0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_1402029c0(void* context, Slot* slot);
int FUN_1402222d0(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_1402029c0(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_1402222d0

// @f4 0x140222380
namespace f4m_140222380 {
struct Elem_140222380
{
    void* ptr;
    int value;
    int pad;
};

struct ElemArray_140222380
{
    Elem_140222380* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    Elem_140222380* begin() { return size == 0 ? 0 : data; }
    Elem_140222380* end() { return size == 0 ? 0 : data + size; }
};

struct Slot_140222380
{
    void* ptr;
    int value;
};

struct Form_140222380
{
    char pad[0x1a];
    uint8_t type;
};

struct Ctx_140222380
{
    Slot_140222380* slot;
    int* result;
    int** out;
};

extern void* DAT_1459dd7b8;
Form_140222380* FUN_140152c90(int id);
int* FUN_140411410(Form_140222380* form, void* tmp);

int FUN_140222380(ElemArray_140222380* arr, Ctx_140222380* ctx)
{
    Elem_140222380* it = arr->begin();
    Elem_140222380* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        ctx->slot->ptr = it->ptr;
        ctx->slot->value = it->value;
        int r = 1;
        Slot_140222380* slot = ctx->slot;
        int** out = ctx->out;
        if (DAT_1459dd7b8 && slot->ptr == DAT_1459dd7b8)
        {
            Form_140222380* form = FUN_140152c90(slot->value);
            if (form && form->type == 0x40)
            {
                char tmp[8];
                **out = *FUN_140411410(form, tmp);
            }
            r = 0;
        }
        *ctx->result = r;
        result = *ctx->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222380

// @f4 0x140222460
namespace f4m_140222460 {
void FUN_1402252f0(void* self, void** value);

void FUN_140222460(void* self, void* value)
{
    void* saved = value;
    FUN_1402252f0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140222460

// @f4 0x140222480
namespace f4m_140222480 {
struct Item_FUN_140221f20 {
    char pad[0x10];
    void* tag;
};

struct List_FUN_140221f20 {
    Item_FUN_140221f20** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_FUN_140221f20** begin() { return size == 0 ? 0 : data; }
    Item_FUN_140221f20** end() { return size == 0 ? 0 : data + size; }
};

extern void* DAT_1458d5470;
int FUN_1401ff200(void* ctx, Item_FUN_140221f20** item);

int FUN_140222480(List_FUN_140221f20* list, void** ctx)
{
    Item_FUN_140221f20** it = list->begin();
    Item_FUN_140221f20** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == DAT_1458d5470)
            r = FUN_1401ff200(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222480

// @f4 0x140222520
namespace f4m_140222520 {
// addr: 0x140222520
// src: reasoned

struct Arena_140222520 {
    uint8_t pad[8];
    uint8_t* page;
    uint8_t pad2[0x20];
    uint64_t** cursor;
    uint32_t count;
};

uint32_t FUN_140222520(Arena_140222520* self, uint64_t*** functor)
{
    uint32_t result = 1;
    uint8_t* page = self->page;
    uint32_t count = self->count;
    uint64_t** cur = self->cursor;
    uint8_t* end = page + 0x100;
    while (count != 0) {
        count--;
        if (result != 1)
            break;
        **functor = *cur;
        result = (**functor == 0);
        cur++;
        if (reinterpret_cast<uint8_t*>(cur) >= end) {
            page = *reinterpret_cast<uint8_t**>(page + 0x100);
            if (page) {
                cur = reinterpret_cast<uint64_t**>(page);
                end = page + 0x100;
            }
        }
    }
    return result;
}
}   // namespace f4m_140222520

// @f4 0x140222590
namespace f4m_140222590 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t FUN_1402138c0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140222590(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140222590(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_1402138c0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222590

// @f4 0x140222660
namespace f4m_140222660 {
// src: PC_PDB_2019 0x140222660

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    uint32_t threadId;
    uint32_t lockCount;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    BSAutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

class TESBoundObject {
public:
    void* vfptr;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

struct InvItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSInventoryItem* begin() { if (!size) return 0; return static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { if (!size) return 0; return static_cast<BGSInventoryItem*>(data) + size; }
};

struct FindFirstLambda {
    TESBoundObject** pResult;
};

class BGSInventoryList {
public:
    void FUN_140222660(const FindFirstLambda& arFunctor) const;

    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    InvItemArray DataA;
    float fCachedWeight;
    unsigned int hOwner;
    mutable BSReadWriteLock RWLock;
};

void BGSInventoryList::FUN_140222660(const FindFirstLambda& arFunctor) const
{
    BSAutoReadLock kLock(&RWLock);
    BGSInventoryItem* it = const_cast<InvItemArray&>(DataA).begin();
    BGSInventoryItem* last = const_cast<InvItemArray&>(DataA).end();
    if (it != last) {
        TESBoundObject* pObj = it->pObject;
        if (pObj && pObj->cFormType == 0x32)
            *arFunctor.pResult = pObj;
    }
}
}   // namespace f4m_140222660

// @f4 0x1402226e0
namespace f4m_1402226e0 {
struct InternedName
{
    const char* value;
};

struct SceneObject
{
    long referenceCount;
    const char* category;
    InternedName name;
};

struct SceneObjectArray
{
    SceneObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct SceneCollector
{
    SceneObjectArray* Objects()
    {
        return reinterpret_cast<SceneObjectArray*>(reinterpret_cast<uint8_t*>(this) + 0x38);
    }
};
struct ArrayOperations;
extern const ArrayOperations DAT_142c4a948;
extern const ArrayOperations DAT_142c496c8;

struct ArrayAllocation
{
    const ArrayOperations* operations;
    SceneObjectArray* storage;

    explicit ArrayAllocation(SceneObjectArray* array) : operations(&DAT_142c4a948), storage(array) {}
};

struct SceneFilter
{
    const InternedName* name;
};

struct CollectionContext
{
    const SceneFilter* filter;
    SceneCollector** output;
};

extern const char* DAT_1458e0c10;

bool FUN_1401fec90(const InternedName* filter, const InternedName* name);
bool FUN_1401fc4e0(SceneObject** entry);
uint32_t FUN_141b10d80(uint32_t* count, ArrayAllocation* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t FUN_1402226e0(SceneObjectArray* source, CollectionContext* context)
{
    SceneObject** entry = 0;
    if (source->count)
        entry = source->entries;
    SceneObject** end = 0;
    if (source->count)
        end = source->entries + source->count;

    for (; entry != end; ++entry)
    {
        const InternedName* name = context->filter->name;
        if ((name && (*entry)->category == DAT_1458e0c10 && FUN_1401fec90(name, &(*entry)->name)) ||
            !context->filter->name)
        {
            SceneCollector** output = context->output;
            if (FUN_1401fc4e0(entry))
            {
                SceneObjectArray* destination = (*output)->Objects();
                uint32_t capacity = destination->capacity;
                ArrayAllocation allocator(destination);
                uint32_t index = FUN_141b10d80(&destination->count, &allocator, capacity, sizeof(SceneObject*));
                allocator.operations = &DAT_142c496c8;
                if (index != uint32_t(-1))
                {
                    SceneObject** slot = destination->entries + index;
                    if (slot)
                    {
                        *slot = *entry;
                        SceneObject* object = *entry;
                        if (object)
                            _InterlockedIncrement(&object->referenceCount);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402226e0

// @f4 0x140222800
namespace f4m_140222800 {
extern "C" {
    void FUN_140229510(void* param_rcx, void* param_rdx);
}

void FUN_140222800(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_140229510(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140222800

// @f4 0x140222830
namespace f4m_140222830 {
// addr: 0x140222830
// src: reasoned from disassembly

struct Arena_140222830 {
    uint8_t pad[8];
    uint8_t* page;
    uint8_t pad2[0x20];
    uint64_t** cursor;
    uint32_t count;
};

uint32_t FUN_140222830(Arena_140222830* self, uint64_t*** functor)
{
    uint32_t result = 1;
    uint8_t* page = self->page;
    uint32_t count = self->count;
    uint64_t** cur = self->cursor;
    uint8_t* end = page + 0x100;
    while (count != 0) {
        count--;
        if (result != 1)
            break;
        **functor = *cur;
        result = (**functor == 0);
        cur++;
        if (reinterpret_cast<uint8_t*>(cur) >= end) {
            page = *reinterpret_cast<uint8_t**>(page + 0x100);
            if (page) {
                cur = reinterpret_cast<uint64_t**>(page);
                end = page + 0x100;
            }
        }
    }
    return result;
}
}   // namespace f4m_140222830

// @f4 0x1402228a0
namespace f4m_1402228a0 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t FUN_140218fd0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1402228a0(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1402228a0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140218fd0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402228a0

// @f4 0x140222910
namespace f4m_140222910 {
extern "C" int FUN_140229630(void* self, void** out);
extern "C" void FUN_140203c80(void* a, void* b, void* c);

struct Cls_140222910 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void FUN_140222910(Cls_140222910* self, void* value)
{
    uint8_t* rdi = self->unk10;
    void* rax = value;
    void* slot = value;
    if (rdi == nullptr) {
        return;
    }
    uint32_t esi = *reinterpret_cast<uint32_t*>(rdi + 0x68);
    if (esi == 0) {
        return;
    }
    uint8_t* rbx = rdi + 0x30;
    ptrdiff_t delta = rdi - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (FUN_140229630(rcx, &slot) != 1) {
                break;
            }
            rax = slot;
        }
        void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        void* rdx = *reinterpret_cast<void**>(rbx + delta);
        void* rcx2 = *reinterpret_cast<void**>(rax);
        FUN_140203c80(rcx2, rdx, r8);
        rbx += 8;
        --esi;
        if (esi == 0) {
            void* rcx3 = *reinterpret_cast<void**>(rbx);
            if (rcx3 != nullptr) {
                FUN_140229630(rcx3, &slot);
            }
            break;
        }
        rax = slot;
    } while (true);
}
}   // namespace f4m_140222910

// @f4 0x1402229a0
namespace f4m_1402229a0 {
extern "C" {
    void FUN_1402296d0(void* param_rcx, void* param_rdx);
}

void FUN_1402229a0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_1402296d0(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_1402229a0

// @f4 0x1402229d0
namespace f4m_1402229d0 {
void FUN_1402253e0(void* self, void** value);

void FUN_1402229d0(void* self, void* value)
{
    void* saved = value;
    FUN_1402253e0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402229d0

// @f4 0x1402229f0
namespace f4m_1402229f0 {
struct Item_FUN_140221f20 {
    char pad[0x10];
    void* tag;
};

struct List_FUN_140221f20 {
    Item_FUN_140221f20** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_FUN_140221f20** begin() { return size == 0 ? 0 : data; }
    Item_FUN_140221f20** end() { return size == 0 ? 0 : data + size; }
};

extern void* DAT_1458d5470;
int FUN_1401ff750(void* ctx, Item_FUN_140221f20** item);

int FUN_1402229f0(List_FUN_140221f20* list, void** ctx)
{
    Item_FUN_140221f20** it = list->begin();
    Item_FUN_140221f20** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == DAT_1458d5470)
            r = FUN_1401ff750(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402229f0

// @f4 0x140222a90
namespace f4m_140222a90 {
// FUN_140222a90: hands each 16-byte entry of a small array to FUN_1402172b0 with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps one entry in
// place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class EntryVisitor;

struct SmallEntry
{
    uint8_t unknown000[0x10];
};

uint32_t FUN_1402172b0(EntryVisitor& visitor, SmallEntry& entry);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[0x10];
    };
};

struct SmallEntryArray
{
    uint32_t FUN_140222a90(EntryVisitor& visitor);

    bool empty() const { return base.size == 0; }
    SmallEntry* begin() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()); }
    SmallEntry* end() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallEntryArray::FUN_140222a90(EntryVisitor& visitor)
{
    uint32_t result = 1;
    for (SmallEntry& entry : *this)
    {
        result = FUN_1402172b0(visitor, entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222a90

// @f4 0x140222b30
namespace f4m_140222b30 {
struct Item_140222b30
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* DAT_1458d5470;

bool FUN_1401fc4e0(Item_140222b30** item);

struct Result_140222b30
{
    bool* pValid;
};

struct Visitor_140222b30
{
    Result_140222b30* pResult;
};

struct ItemList_140222b30
{
    Item_140222b30** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_140222b30** begin() { return size == 0 ? 0 : data; }
    Item_140222b30** end() { return size == 0 ? 0 : data + size; }
};

inline int Visit_140222b30(Visitor_140222b30* visitor, Item_140222b30** it)
{
    int result = 1;
    if ((*it)->type == DAT_1458d5470)
    {
        Result_140222b30* r = visitor->pResult;
        *r->pValid = FUN_1401fc4e0(it);
        result = *r->pValid == 0;
    }
    return result;
}

int FUN_140222b30(ItemList_140222b30* list, Visitor_140222b30* visitor)
{
    Item_140222b30** it = list->begin();
    Item_140222b30** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit_140222b30(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222b30

// @f4 0x140222bf0
namespace f4m_140222bf0 {
// FUN_140222bf0: hands each item of an array that passes the filter to FUN_1401ff200 with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind DAT_1458e0af0 and FUN_1401fec90 matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* DAT_1458e0af0;
bool FUN_1401fec90(Name* name, ItemKey* key);
uint32_t FUN_1401ff200(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == DAT_1458e0af0 && FUN_1401fec90(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = FUN_1401ff200(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t FUN_140222bf0(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140222bf0(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140222bf0

// @f4 0x140222d00
namespace f4m_140222d00 {
void FUN_1402254e0(void* self, void** value);

void FUN_140222d00(void* self, void* value)
{
    void* saved = value;
    FUN_1402254e0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140222d00

// @f4 0x140222d20
namespace f4m_140222d20 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList::GetInstanceData 0x14008a430)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// IKeywordFormBase.h layout, plus its HasKeyword (slot 1; the shared header leaves the slot unnamed)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (BGSKeywordForm : BaseFormComponent, IKeywordFormBase)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);   // 0x1401414d0
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (BSTSmartPointer<T>: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BGSInventoryItem, 0x10)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack : BSIntrusiveRefCounted)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack> spNextStack;        // 0x10
        BSTSmartPointer<ExtraDataList> spExtra;    // 0x18
        unsigned int iCount;                       // 0x20
    };

    // Calls the functor on every stack until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = spStackData.get();
        while (eResult == BSContainer::kContinue && pStack)   // Q14: result test first keeps the stack walk top-tested, as in the game
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->spNextStack.get();
        }
        return eResult;
    }

    TESBoundObject* pObject;            // 0x00
    BSTSmartPointer<Stack> spStackData; // 0x08
};

class TESBoundObject : public TESForm
{
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: reasoned name (the inner lambda: adds one stack's count to the keyword it carries)
struct CountStackLambda
{
    BGSKeywordForm*& rpKeywordForm;
    const BGSKeyword*& rpKeyword1;
    unsigned int& ruiCount1;
    const BGSKeyword*& rpKeyword2;
    unsigned int& ruiCount2;

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        if (rpKeywordForm->HasKeyword(rpKeyword1, arStack.spExtra->GetInstanceData()))
            ruiCount1 += arStack.iCount;
        else if (rpKeywordForm->HasKeyword(rpKeyword2, arStack.spExtra->GetInstanceData()))
            ruiCount2 += arStack.iCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (<lambda_b936e10c806ebe91ac6aee7897ab0cd1>, Workshop.cpp: counts the items that carry either keyword)
struct lambda_b936e10c806ebe91ac6aee7897ab0cd1
{
    const BGSKeyword*& rpKeyword1;   // 0x00 src: reasoned name
    unsigned int& ruiCount1;         // 0x08 src: reasoned name
    const BGSKeyword*& rpKeyword2;   // 0x10 src: reasoned name
    unsigned int& ruiCount2;         // 0x18 src: reasoned name

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (pKeywordForm)
        {
            const CountStackLambda kCount = { pKeywordForm, rpKeyword1, ruiCount1, rpKeyword2, ruiCount2 };
            arItem.ForEachStack(kCount);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140222d20
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<lambda_b936e10c806ebe91ac6aee7897ab0cd1>(
    const lambda_b936e10c806ebe91ac6aee7897ab0cd1& functor) const;
}   // namespace f4m_140222d20

// @f4 0x140222e80
namespace f4m_140222e80 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140222e80 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140222e80* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140222e80* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140222e80 {
    explicit ReadLockGuard140222e80(ReadWriteLock140222e80* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140222e80() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140222e80* lock;
};

struct Collection140222e80 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140222e80 lock;  // 78

    void FUN_140222e80(void* argument);
};
// Work on the items with `argument`.
void FUN_140222d20(void* items, void* argument) throw();

// Run FUN_140222d20 on the items under the read lock.
void Collection140222e80::FUN_140222e80(void* argument)
{
    ReadLockGuard140222e80 guard(&lock);
    FUN_140222d20(items, argument);
}
}   // namespace f4m_140222e80

// @f4 0x140222ed0
namespace f4m_140222ed0 {
extern "C" unsigned __int64 DAT_1458d5470;

struct TargetEntry {
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 type;
};

struct TargetCollection {
    void* data;
    unsigned __int64 field08;
    unsigned int size;

    bool empty() const { return size == 0; }
    TargetEntry** begin() const { return empty() ? 0 : static_cast<TargetEntry**>(data); }
    TargetEntry** end() const { return empty() ? 0 : static_cast<TargetEntry**>(data) + size; }
};

struct TargetContext {
    void* value;
};

extern "C" int FUN_140200590(void* value, TargetEntry** entry);

int FUN_140222ed0(TargetCollection* collection, TargetContext* context)
{
    TargetEntry** begin = collection->begin();
    TargetEntry** end = collection->end();

    int result = 1;
    while (begin != end) {
        TargetEntry* entry = *begin;
        int current = 1;
        if (entry->type == DAT_1458d5470)
            current = FUN_140200590(context->value, begin);
        result = current;
        if (result != 1)
            break;
        ++begin;
    }
    return result;
}
}   // namespace f4m_140222ed0
