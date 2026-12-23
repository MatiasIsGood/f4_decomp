// src/f4staging/f4blk_140fe0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fea130
namespace f4m_140fea130 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140fea130(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fea130

// @f4 0x140fea180
namespace f4m_140fea180 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140fea180(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea180

// @f4 0x140fea1d0
namespace f4m_140fea1d0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140fea1d0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fea1d0

// @f4 0x140fea220
namespace f4m_140fea220 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140fea220(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea220

// @f4 0x140fea270
namespace f4m_140fea270 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock140fea270 {
    uint32_t items[32];
    DwordBlock140fea270* next;
};

struct SegmentIterator140fea270 {
    uint32_t* current;
    DwordBlock140fea270* block;

    SegmentIterator140fea270(uint32_t* position, DwordBlock140fea270* owner) : current(position), block(owner) {}
    SegmentIterator140fea270(const SegmentIterator140fea270& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray140fea270 {
    void* unk00;
    DwordBlock140fea270* readBlock;
    void* unk10;
    DwordBlock140fea270* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock140fea270* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator140fea270 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140fea270(Normalize(writeCursor), 0)
                                         : SegmentIterator140fea270(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf_140fea270(SegmentedDwordArray140fea270* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator140fea270 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock140fea270* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140fea270

// @f4 0x140fea350
namespace f4m_140fea350 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140fea350(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea350

// @f4 0x140fea3a0
namespace f4m_140fea3a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140fea3a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea3a0

// @f4 0x140fea3f0
namespace f4m_140fea3f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xc9];
    unsigned char mc9; // +0xc9
};

struct Object5
{
    uint8_t pad0[0x122];
    unsigned char m122; // +0x122
    __forceinline Object5(const Object5& rhs_) : m122(rhs_.m122) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); }
    Object5() {}
};

unsigned char FUN_140fe0300(void*);

int FUN_140fea3f0(Object* apArg1, Object3* apArg2)
{
    int ret_p2;
    int value3;
    Object2* value6;
    Object2* cur;
    void* value5;
    void* value;
    if (apArg1->m10 == 0) {
        value = 0;
    } else {
        value = apArg1->m0;
    }
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    value6 = (Object2*)value;
    if ((void*)value != (void*)value2)
    {
        value3 = apArg1->m10;
        cur = (Object2*)value;
        do
        {
            value5 = apArg2->m0;
            apArg2->m0->mc9 = FUN_140fe0300(cur->m0);
            if (!((apArg2->m0->mc9 == 0 && (cur->m0->m122 & 2) == 0) && (cur->m0->m122 & 4) == 0))
            {
                goto L_89;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value2);
        value6 = cur;
    }
    { ret_p2 = 1; goto exit_p2; }
    L_89: ;
    ret_p2 = (int)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140fea3f0

// @f4 0x140fea490
namespace f4m_140fea490 {
// src: PC_PDB_2019 0x140fea490
// BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand>>::ForEach<lambda>(const lambda&) (Game/AI/Combat/VATS.cpp)

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (VATSCommand, reduced to the fields the lambda reads)
class VATSCommand
{
public:
    enum Type
    {
        kType5 = 5,
        kType11 = 11
    };

    volatile long uiRefCount;   // 000
    uint32_t eType;             // 004
    char unk008[0x122 - 0x008];
    uint8_t ucFlags;            // 122 (bit 0 checked by the lambda)
};

// src: PC_PDB_2019
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    static void Release(T* apPtr);
};

// src: PC_PDB_2019
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray iterator: a wrapped element pointer)
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            const iterator& rIter = it;   // the game keeps the iterator in memory (reloaded after the interlocked add)
            result = functor(*rIter);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

// The lambda of the original (VATS.cpp): keeps the first command that is not of type 11 or 5 and not flagged,
// and stops once one is found.
struct FindVATSCommandFunc
{
    BSContainer::ForEachResult operator()(BSTSmartPointer<VATSCommand>& arspCommand) const
    {
        VATSCommand* pCommand = arspCommand.get();
        if (pCommand->eType != VATSCommand::kType11 && pCommand->eType != VATSCommand::kType5 && !(pCommand->ucFlags & 1))
            rspResult = arspCommand;
        return rspResult ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSTSmartPointer<VATSCommand>& rspResult;

private:
    FindVATSCommandFunc& operator=(const FindVATSCommandFunc&);
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand> >::ForEach<FindVATSCommandFunc>(const FindVATSCommandFunc& functor);
}   // namespace f4m_140fea490

// @f4 0x140fea550
namespace f4m_140fea550 {
struct Element
{
    uint8_t unknown000[0x60];
};

class Visitor
{
public:
    uint32_t FUN_140fe8750(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140fea550(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140fea550(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140fe8750(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140fea550

// @f4 0x140fea5c0
namespace f4m_140fea5c0 {
// src: reasoned (an item: its owner id at 0x08)
struct Item_140fea5c0
{
    uint64_t unk00;
    uint32_t ownerID; // 0x08
};

// src: reasoned (the accumulation context)
struct Total_140fea5c0
{
    void*    subject; // 0x00
    uint32_t ownerID; // 0x08
    float    total;   // 0x0C
};

float FUN_140fbf390(Item_140fea5c0** item);
float FUN_140d8cd20(void* subject, float value);

// src: reasoned (an array of item pointers: data at 0x00, size at 0x10)
struct ItemArray_140fea5c0
{
    int32_t FUN_140fea5c0(Total_140fea5c0* total);

    Item_140fea5c0** data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// Adds up the weighted values of the items with the context's owner. Always continues.
int32_t ItemArray_140fea5c0::FUN_140fea5c0(Total_140fea5c0* total)
{
    Item_140fea5c0** it = size == 0 ? NULL : data;
    Item_140fea5c0** end = size == 0 ? NULL : data + size;
    for (; it != end; ++it)
    {
        if (*it && (*it)->ownerID == total->ownerID)
            total->total += FUN_140d8cd20(total->subject, FUN_140fbf390(it));
    }
    return 1;
}
}   // namespace f4m_140fea5c0

// @f4 0x140fea640
namespace f4m_140fea640 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool FUN_141025f90(Item* item, void* arg);
int FUN_140feb2a0(void* visitor, Item* item);

int FUN_140fea640(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && FUN_141025f90(item, arg))
        {
            result = FUN_140feb2a0(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140fea640

// @f4 0x140fea6d0
namespace f4m_140fea6d0 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool FUN_141025f90(Item* item, void* arg);
int FUN_140feb400(void* visitor, Item* item);

int FUN_140fea6d0(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && FUN_141025f90(item, arg))
        {
            result = FUN_140feb400(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140fea6d0

// @f4 0x140fea760
namespace f4m_140fea760 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool FUN_141025f90(Item* item, void* arg);
int FUN_140feb500(void* visitor, Item* item);

int FUN_140fea760(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && FUN_141025f90(item, arg))
        {
            result = FUN_140feb500(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140fea760

// @f4 0x140fea7f0
namespace f4m_140fea7f0 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange>*, BSTEventSink<VATSEvents::ModeChange>*>: tells whether two items are the same.
struct BSTEventSinkVATSEvents_ModeChangeEqualFunctor {
    bool operator()(const BSTEventSinkVATSEvents_ModeChange* a, const BSTEventSinkVATSEvents_ModeChange* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkVATSEvents_ModeChangePtrArray& array, BSTEventSinkVATSEvents_ModeChange*& key, BSTEventSinkVATSEvents_ModeChangeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkVATSEvents_ModeChange**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea7f0

// @f4 0x140fea850
namespace f4m_140fea850 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkVATSEvents_ModeChangePtrArray& array, BSTEventSinkVATSEvents_ModeChange*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkVATSEvents_ModeChange**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea850

// @f4 0x140fea8b0
namespace f4m_140fea8b0 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<VATSCommand>*, BSTEventSink<VATSCommand>*>: tells whether two items are the same.
struct BSTEventSinkVATSCommandEqualFunctor {
    bool operator()(const BSTEventSinkVATSCommand* a, const BSTEventSinkVATSCommand* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkVATSCommandPtrArray& array, BSTEventSinkVATSCommand*& key, BSTEventSinkVATSCommandEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkVATSCommand**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea8b0

// @f4 0x140fea910
namespace f4m_140fea910 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkVATSCommandPtrArray& array, BSTEventSinkVATSCommand*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkVATSCommand**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea910

// @f4 0x140fea990
namespace f4m_140fea990 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fea990(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fea990

// @f4 0x140fea9b0
namespace f4m_140fea9b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fea9b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fea9b0

// @f4 0x140fea9d0
namespace f4m_140fea9d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fea9d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fea9d0

// @f4 0x140feaa80
namespace f4m_140feaa80 {
// FUN_140feaa80: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140feaa80 {
    Array_140feaa80()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140feaa80();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140feaa80 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140feaa80 {
    Object_140feaa80* FUN_140feaa80();

    Lock_140feaa80  lock;    // 00
    Array_140feaa80 first;   // 08
    Array_140feaa80 second;  // 20
    Array_140feaa80 third;   // 38
    bool            flag;    // 50
};

Object_140feaa80* Object_140feaa80::FUN_140feaa80()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140feaa80::Array_140feaa80();
    second.Array_140feaa80::Array_140feaa80();
    third.Array_140feaa80::Array_140feaa80();
    flag = false;
    return this;
}
}   // namespace f4m_140feaa80

// @f4 0x140feaaf0
namespace f4m_140feaaf0 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArraySize* FUN_141b10d00(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    FUN_141b10fd0(&array.storage);
    FUN_141b10d00(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* FUN_140feaaf0(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace f4m_140feaaf0

// @f4 0x140feac30
namespace f4m_140feac30 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_140023870(void* out, void* self);

struct FUN_140feac30_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_140feac30_Struct* FUN_140feac30(FUN_140feac30_Struct* self)
{
    uint32_t value = DAT_1438cce04;
    self->unk00 = 0;
    uint32_t local = value;
    FUN_140023870(&local, self);
    self->unk08 = 0x4abebc20U;
    return self;
}
}   // namespace f4m_140feac30

// @f4 0x140feac70
namespace f4m_140feac70 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned int uc;
};

void FUN_140411410(unsigned __int64, void*);

Object* FUN_140feac70(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	FUN_140411410(auiArg1, &apThis->k8);
	apThis->uc = 0;
	return apThis;
}
}   // namespace f4m_140feac70

// @f4 0x140feaca0
namespace f4m_140feaca0 {
void FUN_1412be320(const char* soundName); // plays a UI sound by name
void FUN_1402bfcd0(void* object);          // releases a reference

extern const char DAT_142d58e98[]; // "UIVATSCameraOut"

// A released-on-reset reference.
struct FUN_140feaca0_Ptr
{
    void Reset()
    {
        if (void* p = ptr)
        {
            ptr = NULL;
            FUN_1402bfcd0(p);
        }
    }
    void* ptr;
};

// Reasoned: the VATS camera state, reset when VATS ends.
struct FUN_140feaca0_Camera
{
    FUN_140feaca0_Camera* FUN_140feaca0();
    void FUN_140febbd0(); // finishes the reset

    void*   unk00;        // 0x00
    uint8_t unk08[0x30];
    FUN_140feaca0_Ptr target;    // 0x38
    FUN_140feaca0_Ptr secondary; // 0x40
    uint8_t unk48[0x24];
    uint8_t unk6C;        // 0x6c
    bool    unk6D;        // 0x6d
    uint8_t unk6E[0x1b];
    bool    cameraActive; // 0x89
};

FUN_140feaca0_Camera* FUN_140feaca0_Camera::FUN_140feaca0()
{
    unk00 = NULL;
    target.ptr = NULL;
    secondary.ptr = NULL;
    unk6D = false;
    if (cameraActive)
    {
        cameraActive = false;
        FUN_1412be320(DAT_142d58e98);
    }
    unk6C = 0;
    target.Reset();
    secondary.Reset();
    FUN_140febbd0();
    return this;
}
}   // namespace f4m_140feaca0

// @f4 0x140fead50
namespace f4m_140fead50 {
extern uint32_t DAT_1438cce04;
extern bool FUN_140023870(const uint32_t *handle, void **reference);

struct ReferenceDeadlineState {
  void *owner;
  void *reference;
  float deadline;
  bool enabled;
  bool cancelled;
};

// src: reasoned reference capture initialization with a default deadline.
ReferenceDeadlineState *InitializeReferenceDeadlineState(
    ReferenceDeadlineState *state, void *owner, bool enabled) {
  state->owner = owner;
  uint32_t handle = DAT_1438cce04;
  state->reference = 0;
  FUN_140023870(&handle, &state->reference);
  state->enabled = enabled;
  state->deadline = 6250000.0f;
  state->cancelled = false;
  return state;
}
}   // namespace f4m_140fead50

// @f4 0x140feada0
namespace f4m_140feada0 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140feada0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkVATSEvents_ModeChangePtrArray::FUN_140feada0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140feada0

// @f4 0x140feade0
namespace f4m_140feade0 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140feade0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkVATSCommandPtrArray::FUN_140feade0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140feade0

// @f4 0x140feae20
namespace f4m_140feae20 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_140febcb0(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_140feae20(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_140febcb0(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_140feae20

// @f4 0x140feaed0
namespace f4m_140feaed0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140feaed0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140feaed0

// @f4 0x140feaf70
namespace f4m_140feaf70 {
// Destructor of an object holding three engine arrays: tears them down in reverse order, freeing each one's heap
// block when it has one. The array destructors are not declared in the shared header yet, so they are called by
// placeholder.

void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

struct PtrArray140feaf70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void Destroy()
	{
		if (data) {
			Deallocate();
			size = 0;
		}
		FUN_141b10fc0(this);
		FUN_141b11250(this);
	}
};

struct ArrayOwner140feaf70
{
	void FUN_140feaf70();

	uint64_t unk00;             // 00
	PtrArray140feaf70 first;   // 08
	PtrArray140feaf70 second;  // 20
	PtrArray140feaf70 third;   // 38
};

void ArrayOwner140feaf70::FUN_140feaf70()
{
	third.Destroy();
	second.Destroy();
	first.Destroy();
}
}   // namespace f4m_140feaf70
