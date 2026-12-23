// src/f4staging/f4blk_140820000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1408200a0
namespace f4m_1408200a0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1408200a0(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1408200a0

// @f4 0x140820110
namespace f4m_140820110 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140820110(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140820110

// @f4 0x140820180
namespace f4m_140820180 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140820180(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140820180

// @f4 0x1408201f0
namespace f4m_1408201f0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1408201f0(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1408201f0

// @f4 0x140820260
namespace f4m_140820260 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140820260(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140820260

// @f4 0x140820330
namespace f4m_140820330 {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x8, flag +0xc).
struct NamedOptionalValue_8 {
    char name[0x8];   // 00
    uint32_t value;    // 8
    bool present;      // c
};

void FUN_141b41d70(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_8* FUN_140820330(NamedOptionalValue_8* object, const void* source, const uint32_t* value)
{
    FUN_141b41d70(object->name, source);
    uint32_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_140820330

// @f4 0x140820360
namespace f4m_140820360 {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x8, flag +0xc).
struct NamedOptionalValue_8 {
    char name[0x8];   // 00
    uint32_t value;    // 8
    bool present;      // c
};

void FUN_141b41d70(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_8* FUN_140820360(NamedOptionalValue_8* object, const void* source, const uint32_t* value)
{
    FUN_141b41d70(object->name, source);
    uint32_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_140820360

// @f4 0x140820390
namespace f4m_140820390 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140820390 {
    void* data;
};

struct Result_140820390 {
    BSFixedString_140820390 str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
};

extern "C" Result_140820390* FUN_140820390(Result_140820390* self, const void* src, const uint32_t* extra)
{
    FUN_141b41d70(&self->str, src);
    self->unk08 = extra[0];
    self->unk0c = extra[1];
    self->unk10 = extra[2];
    self->unk14 = 1;
    return self;
}
}   // namespace f4m_140820390

// @f4 0x1408203d0
namespace f4m_1408203d0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct FUN_1408203d0_Struct {
    BSFixedString name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" FUN_1408203d0_Struct* FUN_1408203d0(FUN_1408203d0_Struct* self, const BSFixedString* name, const uint32_t* src)
{
    FUN_141b41d70(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_1408203d0

// @f4 0x140820410
namespace f4m_140820410 {
// src: reasoned name. A name followed by an optional byte (+8, flag +9).
struct NamedOptionalByte {
    void* name;    // 00
    uint8_t value; // 08
    bool present;  // 09
};

void FUN_141b41d70(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name and takes the byte; returns the object.
NamedOptionalByte* FUN_140820410(NamedOptionalByte* object, const void* source, const uint8_t* value)
{
    FUN_141b41d70(&object->name, source);
    uint8_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_140820410

// @f4 0x140820490
namespace f4m_140820490 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b114b0(BSTRefArray* array);
extern void* FUN_141b10fc0(void* sizeField);

void* FUN_140820490(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        FUN_141b114b0(self);
        self->base.size = 0;
    }
    return FUN_141b10fc0(&self->base.size);
}
}   // namespace f4m_140820490

// @f4 0x140820500
namespace f4m_140820500 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_140820500 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct Item_140820500 {
    RefObj_140820500* ptr;

    ~Item_140820500() {
        RefObj_140820500* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Page_140820500 {
    Item_140820500 items[32];
    Page_140820500* next;
};

struct ChunkQueue_140820500 {
    uint64_t unk00;
    Page_140820500* head;
    Page_140820500** tailNext;
    Page_140820500* tail;
    Page_140820500* freeList;
    Item_140820500* headPtr;
    Item_140820500* curItem;
    uint32_t count;

    void PopFrontPage(Page_140820500* cur, Page_140820500* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_140820500();
};

// Releases queued reference-counted object pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140820500::~ChunkQueue_140820500() {
    while (count != 0) {
        curItem->~Item_140820500();
        Page_140820500* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140820500* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140820500

// @f4 0x1408206d0
namespace f4m_1408206d0 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool FUN_141626b10(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void FUN_1408206d0(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = FUN_141626b10(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_1408206d0

// @f4 0x140820700
namespace f4m_140820700 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool FUN_141626b00(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void FUN_140820700(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = FUN_141626b00(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_140820700

// @f4 0x140820730
namespace f4m_140820730 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool FUN_141626b20(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void FUN_140820730(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = FUN_141626b20(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_140820730

// @f4 0x140820760
namespace f4m_140820760 {
class TestedObject;

// src: reasoned name. A functor holding two arguments and the last answer.
struct TestWithArgsFunctor {
    void* first;   // 00
    void* second;  // 08
    bool result;   // 10
};

bool FUN_141626af0(TestedObject* object, void* first, void* second);  // the test

// src: reasoned name (one instance of a functor template). Tests the object with the stored arguments when there
// is one and keeps the answer.
void FUN_140820760(TestWithArgsFunctor* functor, TestedObject** object)
{
    if (*object) {
        functor->result = FUN_141626af0(*object, functor->first, functor->second);
    }
}
}   // namespace f4m_140820760

// @f4 0x140820790
namespace f4m_140820790 {
struct Source_140820790;
struct Check_140820790;

bool FUN_141626a20(Source_140820790* source, Check_140820790* check, uint32_t value); // tests the source

struct Check_140820790
{
    uint32_t FUN_140820790(Source_140820790* const* source);

    uint64_t unk00;
    uint32_t value;  // 0x08
    bool     passed; // 0x0C
};

// Records whether any source passed so far; always returns 1.
uint32_t Check_140820790::FUN_140820790(Source_140820790* const* source)
{
    if (*source)
    {
        passed = FUN_141626a20(*source, this, value) || passed;
    }
    return 1;
}
}   // namespace f4m_140820790

// @f4 0x1408207e0
namespace f4m_1408207e0 {
struct Target;
struct TargetCheck;
bool FUN_141626a10(Target* target, TargetCheck* check, float range);

struct TargetCheck {
    uint32_t FUN_1408207e0(Target** target);

    uint64_t unk00;
    float range;
    bool found;
};

// Updates the found flag for the target; always continues.
uint32_t TargetCheck::FUN_1408207e0(Target** target) {
    Target* current = *target;
    if (current) {
        found = FUN_141626a10(current, this, range) || found;
    }
    return 1;
}
}   // namespace f4m_1408207e0

// @f4 0x140820830
namespace f4m_140820830 {
class TestedElement;

// src: reasoned name. A visitor: what the test fills at +8 and whether any element passed, at +0x14.
struct AccumulatingVisitor {
    void* unk00;      // 00
    char result[0xc]; // 08
    bool any;         // 14
};

bool FUN_141626a30(TestedElement* element, AccumulatingVisitor* visitor, void* result);  // the test

// src: reasoned name (one instance of a visitor template). Runs the test on every element and remembers whether any
// passed; always asks for the next one.
uint32_t FUN_140820830(AccumulatingVisitor* visitor, TestedElement** element)
{
    if (*element) {
        visitor->any = FUN_141626a30(*element, visitor, visitor->result) || visitor->any;
    }
    return 1;
}
}   // namespace f4m_140820830

// @f4 0x140820880
namespace f4m_140820880 {
extern "C" bool FUN_141626a80(void* a1, void* a2, void* a3);

struct WorkItem
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    bool flag18;
};

int FUN_140820880(WorkItem* item, void** handle)
{
    if (*handle)
        item->flag18 = FUN_141626a80(*handle, item, &item->unk08) || item->flag18;
    return 1;
}
}   // namespace f4m_140820880

// @f4 0x1408208d0
namespace f4m_1408208d0 {
struct AnimationGraph;

struct FixedString
{
    const char* data;
};

bool FUN_141626a00(AnimationGraph* graph, const FixedString& eventName, bool immediate);

struct AnimationEventVisitor
{
    FixedString eventName;
    bool immediate;
    bool handled;

    uint32_t FUN_1408208d0(AnimationGraph* const& graph);
};

uint32_t AnimationEventVisitor::FUN_1408208d0(AnimationGraph* const& graph)
{
    if (graph)
        handled = FUN_141626a00(graph, eventName, immediate) || handled;
    return 1;
}
}   // namespace f4m_1408208d0

// @f4 0x140820920
namespace f4m_140820920 {
// src: reasoned name. An object asked a yes/no question (vtable slot 8).
class AskedObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual bool Ask();  // 40
};

// src: reasoned name. A visitor: the object asked and a running "all" answer.
struct AllAnswersVisitor {
    AskedObject* object;  // 00
    bool all;             // 08
};

// src: reasoned name (one instance of a visitor template). Keeps the answer true only while the object says yes;
// always asks for the next one.
uint32_t FUN_140820920(AllAnswersVisitor* visitor)
{
    visitor->all = visitor->object->Ask() && visitor->all;
    return 1;
}
}   // namespace f4m_140820920

// @f4 0x140820970
namespace f4m_140820970 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_140820970(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140820970

// @f4 0x1408209e0
namespace f4m_1408209e0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_1408209e0(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408209e0

// @f4 0x140820a50
namespace f4m_140820a50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d05d68;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140820a50(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d05d68;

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
}   // namespace f4m_140820a50

// @f4 0x140820aa0
namespace f4m_140820aa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x3b0];
    unsigned char m418; // +0x418
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d05e48[];
extern unsigned char DAT_142d05f10[];
extern unsigned char DAT_1438cc980[];
void* FUN_1414a6fa0(void*, int, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140820aa0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d05e48;
    apArg1->m60 = DAT_142d05f10;
    int cur = 1;
    void* cur2 = &apArg1->m418;
    do
    {
        Object2* sub = (Object2*)((uint8_t*)cur2 - 0x118);
        if (sub->m0 != 0)
        {
            sub->m0 = 0;
        }
        cur = cur - 1;
        cur2 = sub;
    } while ((cur) >= 0);
    FUN_1414a6fa0(apArg1, apArg2, cur);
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
}   // namespace f4m_140820aa0

// @f4 0x140820b40
namespace f4m_140820b40 {
// One stored element: a single pointer.
struct PointerEntry
{
    void* value;
};

// The allocator state of a scrap-heap array: the heap, the block and how many elements fit.
class BSScrapArrayAllocator
{
public:
    void* scratchHeap;       // 0x00
    PointerEntry* entries;   // 0x08
    uint32_t capacity;       // 0x10
};

// The array object: the allocator state followed by the element count.
struct PointerArray
{
    BSScrapArrayAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x18
};

// Appends a copy of `entry`, growing the array first when it is full, and returns its index.
uint32_t FUN_140820b40(PointerArray* array, const PointerEntry& entry)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(entry));
    PointerEntry* slot = array->storage.entries + index;
    new (slot) PointerEntry(entry);
    return index;
}
}   // namespace f4m_140820b40

// @f4 0x140820ba0
namespace f4m_140820ba0 {
char* FUN_140820fe0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140820ba0(char* arg0, char* arg1)
{
    char* result1 = FUN_140820fe0();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_140820ba0

// @f4 0x140820be0
namespace f4m_140820be0 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A reference-counted object deleted through its virtual destructor.
class ScrapArrayRefObject {
public:
    virtual ~ScrapArrayRefObject();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void FUN_140820be0(RefObjectScrapArray* array, bool freeMemory)
{
    ScrapArrayRefObject** entry = static_cast<ScrapArrayRefObject**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                ScrapArrayRefObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            FUN_141b114b0(array);
        array->base.size = 0;
    }
}
}   // namespace f4m_140820be0

// @f4 0x140820c60
namespace f4m_140820c60 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_140820c60 {
    virtual ~RefObj_140820c60();
    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct Item_140820c60 {
    RefObj_140820c60* ptr;

    ~Item_140820c60() {
        RefObj_140820c60* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_140820c60 {
    Item_140820c60 items[32];
    Page_140820c60* next;
};

struct ChunkQueue_140820c60 {
    uint64_t unk00;
    Page_140820c60* head;
    Page_140820c60** tailNext;
    Page_140820c60* tail;
    Page_140820c60* freeList;
    Item_140820c60* headPtr;
    Item_140820c60* curItem;
    uint32_t count;

    void PopFrontPage(Page_140820c60* cur, Page_140820c60* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140820c60::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140820c60();
        Page_140820c60* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140820c60* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140820c60

// @f4 0x140820dc0
namespace f4m_140820dc0 {
// src: reasoned name. A counted object (count at +8), deleted through its virtual destructor at zero.
class StackedCounted0 {
public:
    virtual ~StackedCounted0();
    long refCount;  // 08
};

// src: reasoned name. A stack of counted pointers kept in 0x100-byte blocks: the block at +8, the top at +0x30 and
// the count at +0x38.
struct CountedPointerStack0 {
    void* unk00;                  // 00
    char* block;                  // 08
    char unk10[0x20];
    StackedCounted0** top;  // 30
    uint32_t count;               // 38
};

void FUN_140820f60(CountedPointerStack0* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Drops the top pointer's reference, steps past it (moving to
// the next block at the end of this one) and counts one entry less.
void FUN_140820dc0(CountedPointerStack0* stack, bool flag)
{
    StackedCounted0* object = *stack->top;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x100) {
        FUN_140820f60(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140820dc0

// @f4 0x140820e20
namespace f4m_140820e20 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void FUN_140820e20(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::FUN_140820e20(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_140820e20

// @f4 0x140820e80
namespace f4m_140820e80 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140820e80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140820e80(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140820e80::FUN_140820e80(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140820e80

// @f4 0x140820ec0
namespace f4m_140820ec0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140820ec0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140820ec0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140820ec0::FUN_140820ec0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140820ec0

// @f4 0x140820f60
namespace f4m_140820f60 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140820f60(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140820f60

// @f4 0x140820fe0
namespace f4m_140820fe0 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* FUN_141b138a0(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* FUN_140820fe0(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.FUN_141b138a0(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace f4m_140820fe0
