// src/f4staging/f4blk_1402e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <stddef.h>
#include "BSSimpleList.h"

// @f4 0x1402ec050
namespace f4m_1402ec050 {
// A growable array header: element storage, its allocator state and the element count.
struct ElementArray
{
    void* storage;
    void* allocator;
    uint32_t count;
    uint32_t pad14;
};

struct ArrayTriple
{
    ElementArray first;
    ElementArray second;
    ElementArray third;

    void FUN_1402ec050();
};

void FUN_141b111f0(ElementArray* array);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ElementArray* array);

inline void DestroyArray(ElementArray* array)
{
    if (array->storage)
    {
        FUN_141b111f0(array);
        array->count = 0;
    }
    FUN_141b10fc0(&array->count);
    FUN_141b11250(array);
}

// Releases the three arrays, last member first.
void ArrayTriple::FUN_1402ec050()
{
    DestroyArray(&third);
    DestroyArray(&second);
    DestroyArray(&first);
}
}   // namespace f4m_1402ec050

// @f4 0x1402ec100
namespace f4m_1402ec100 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1402ec890(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402ec100 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1402ec100* FUN_1402ec100(int flags);
};

Cls1402ec100* Cls1402ec100::FUN_1402ec100(int flags)
{
    FUN_1402ec890(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402ec100

// @f4 0x1402ec160
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ec160 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSDebris;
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

ConcreteFormFactory<BGSDebris, 91>* FUN_1402ec160(ConcreteFormFactory<BGSDebris, 91>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ec160
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ec1d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ec1d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSDebris;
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

ConcreteFormFactory<BGSDebris, 91>* FUN_1402ec1d0(ConcreteFormFactory<BGSDebris, 91>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ec1d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ec240
namespace f4m_1402ec240 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BGSDebris (src: RTTI)
struct BGSDebris {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBGSPreloadable;
    char member28[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7BGSDebris@@6B@
extern const void* const DAT_142c6fda8[];
// src: RTTI vtable ??_7BGSDebris@@6BBGSPreloadable@@@
extern const void* const DAT_142c70008[];
void FUN_1402eb2b0(void* object);
void FUN_1402ebf10(void* object);
void FUN_140152030(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSDebris vtable)
BGSDebris* BGSDebris_ScalarDeletingDestructor(BGSDebris* object, uint32_t flags)
{
    object->vtable = DAT_142c6fda8;
    object->vtableBGSPreloadable = DAT_142c70008;
    FUN_1402eb2b0(object);
    FUN_1402ebf10(object->member28);
    object->vtableBGSPreloadable = DAT_142c4bf38;
    FUN_140152030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ec240

// @f4 0x1402ec2d0
namespace f4m_1402ec2d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402ec050(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402ec2d0(void* object, uint32_t flags)
{
    FUN_1402ec050(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ec2d0

// @f4 0x1402ec330
namespace f4m_1402ec330 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402ec330(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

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
}   // namespace f4m_1402ec330

// @f4 0x1402ec380
namespace f4m_1402ec380 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1402ec380(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1402ec380

// @f4 0x1402ec420
namespace f4m_1402ec420 {
struct BSResource_ID;  // BSResource::ID

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSResource_IDArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402ec420

// @f4 0x1402ec450
namespace f4m_1402ec450 {
// Does nothing (an empty override or callback).
void FUN_1402ec450()
{
}
}   // namespace f4m_1402ec450

// @f4 0x1402ec460
namespace f4m_1402ec460 {
// Does nothing (an empty override or callback).
void FUN_1402ec460()
{
}
}   // namespace f4m_1402ec460

// @f4 0x1402ec510
namespace f4m_1402ec510 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDebrisFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5b);
}
}   // namespace f4m_1402ec510

// @f4 0x1402ec520
namespace f4m_1402ec520 {
struct Object_1402ec520
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_1402ec520(const Object_1402ec520* object)
{
    return object->value;
}
}   // namespace f4m_1402ec520

// @f4 0x1402ec530
namespace f4m_1402ec530 {
struct Record_1402ec530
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
    signed char flags;
};

int FUN_1402ec530(const Record_1402ec530* record)
{
    return record->flags & 1;
}
}   // namespace f4m_1402ec530

// @f4 0x1402ec540
namespace f4m_1402ec540 {
// Returns the object itself.
void* FUN_1402ec540(void* self) { return self; }
}   // namespace f4m_1402ec540

// @f4 0x1402ec550
namespace f4m_1402ec550 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ec550(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ec550

// @f4 0x1402ec560
namespace f4m_1402ec560 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDebrisFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402ec560

// @f4 0x1402ec570
namespace f4m_1402ec570 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402ec570(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ec570

// @f4 0x1402ec580
namespace f4m_1402ec580 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSDebrisFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x24);
}
}   // namespace f4m_1402ec580

// @f4 0x1402ec590
namespace f4m_1402ec590 {
// Does nothing (an empty override or callback).
void FUN_1402ec590()
{
}
}   // namespace f4m_1402ec590

// @f4 0x1402ec5a0
namespace f4m_1402ec5a0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* initState);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_1402ec5a0)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_1402ec5a0)(void* item, void* userData);

extern "C" void FUN_1402ec380(BSSimpleList<void*>* self, void* const* item, AllocFn_1402ec5a0 alloc, void* userData);

namespace sl_1402ec5a0 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_1402ec5a0

extern "C" void FUN_1402ec5a0(BSSimpleList<void*>* self, void* const item, CmpFn_1402ec5a0 cmp, AllocFn_1402ec5a0 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                FUN_1402ec380(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_1402ec5a0::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_1402ec5a0::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_1402ec5a0

// @f4 0x1402ec760
namespace f4m_1402ec760 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_1402ec890(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1402ec760(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_1402ec890(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_1402ec890(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1402ec760

// @f4 0x1402ec890
namespace f4m_1402ec890 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1402ec890(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_1402ec890(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1402ec890

// @f4 0x1402ec960
namespace f4m_1402ec960 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1402ec890(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1402ec960(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1402ec890(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1402ec960

// @f4 0x1402eca60
namespace f4m_1402eca60 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402eca60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402eca60

// @f4 0x1402ecab0
namespace f4m_1402ecab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402ecab0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ecab0

// @f4 0x1402ecbe0
namespace f4m_1402ecbe0 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint64_t forms[6];
    uint32_t extendedAttributes[5];
    uint32_t attributes[10];

    void FUN_1402ecbe0(SavedRecordReader* reader);
};

void SavedRecord::FUN_1402ecbe0(SavedRecordReader* reader) {
    uint32_t formID1 = 0;
    uint32_t formID2 = 0;
    uint32_t formID3 = 0;
    uint32_t formID4 = 0;
    uint32_t formID5 = 0;
    uint32_t formID6 = 0;
    reader->ReadBytes(&formID1, 4);
    reader->ReadBytes(&formID2, 4);
    reader->ReadBytes(&formID3, 4);
    reader->ReadBytes(&formID4, 4);
    reader->ReadBytes(&formID5, 4);
    reader->ReadBytes(&formID6, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    if (reader->version >= 97)
        reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&attributes[6], 4);
    reader->ReadBytes(&attributes[7], 4);
    if (reader->version >= 70)
        reader->ReadBytes(&attributes[8], 4);
    if (reader->version >= 91)
        reader->ReadBytes(&attributes[9], 4);
    if (reader->version >= 112) {
        reader->ReadBytes(&extendedAttributes[0], 4);
        reader->ReadBytes(&extendedAttributes[1], 4);
        reader->ReadBytes(&extendedAttributes[2], 4);
        reader->ReadBytes(&extendedAttributes[3], 4);
        reader->ReadBytes(&extendedAttributes[4], 4);
    }
    forms[0] = formID1;
    forms[1] = formID2;
    forms[2] = formID3;
    forms[3] = formID4;
    forms[4] = formID5;
    forms[5] = formID6;
}
}   // namespace f4m_1402ecbe0
