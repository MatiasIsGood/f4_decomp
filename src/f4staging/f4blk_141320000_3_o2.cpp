// src/f4staging/f4blk_141320000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141323010
namespace f4m_141323010 {
extern const char DAT_14380e1f4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141323010(Entry* entry)
{
    entry->field_10 = DAT_14380e1f4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141323010

// @f4 0x141323070
namespace f4m_141323070 {
// The BSFixedString copy constructor.  src: traced callee
extern "C" void FUN_141b41d70(void* pString, void* pSource);

// The inner object's initialiser.  src: traced callee
extern "C" void FUN_1426f0fb0(void* pInner, void* pArg);

// The inner object: two overlapping zero views and a second word.
// src: reasoned name
struct InnerObject {
    union {
        uint64_t m_uField00;   // +0x00
        uint32_t m_uField00b;  // +0x00
    };
    uint64_t m_uField08;       // +0x08
};

// The object holding the string and the inner object.  src: reasoned name
struct StringAndInner {
    uint64_t m_string;         // +0x00
    InnerObject m_inner;       // +0x08
};

// Copies the string and initialises the inner object.  src: reasoned name
StringAndInner* FUN_141323070(StringAndInner* self, void* pSource, void* pArg)
{
    FUN_141b41d70(self, pSource);

    InnerObject* pInner = &self->m_inner;
    pInner->m_uField00 = 0;
    pInner->m_uField00b = 0;
    pInner->m_uField08 = 0;

    FUN_1426f0fb0(pInner, pArg);
    return self;
}
}   // namespace f4m_141323070

// @f4 0x1413230b0
namespace f4m_1413230b0 {
uint64_t FUN_141323740(uint64_t, uint64_t);

uint64_t FUN_1413230b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    if (!(value3 != 1)) {
        if (!((arg1 + 16) == 0)) {
            FUN_141323740((arg1 + 16), arg3 + 0x8);
            return arg1;
        }
        return arg1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    return arg1;
}
}   // namespace f4m_1413230b0

// @f4 0x141323100
namespace f4m_141323100 {
// Copies a BSFixedString into the object's first member.  src: shared symbol map (0x141b41d70)
extern "C" void FUN_141b41d70(void* self, const void* other);

// Initializes the stream member at self+8 from the description at arg4.  src: reasoned name
extern "C" void FUN_1426f0fb0(void* member, void* description);

// The head of the stream member: either a pointer or a dword, whichever the source selects.
union MemberHead {
    volatile uint64_t pointer;
    volatile uint32_t value;
};

// The stream member: the head at 0x00 and its second pointer at 0x08.  src: reasoned name
struct MemberState {
    MemberHead head;        // 0x00
    volatile uint64_t tail; // 0x08
};

// The object being built: the name at 0x00, the stream member at 0x08 and the owner pointer at 0x18.
// src: reasoned name
struct InfoStreamOwner {
    void* name;           // 0x00 (BSFixedString)
    MemberState member;   // 0x08
    void* field18;        // 0x18
};

// Builds the owner around the supplied name, stream description and owner pointer.  src: reasoned name
void* InfoStreamOwner_Init(InfoStreamOwner* self, void* owner, const void* name, void* description)
{
    FUN_141b41d70(&self->name, name);

    MemberState* member = &self->member;
    member->head.pointer = 0;
    member->head.value = 0;
    member->tail = 0;
    FUN_1426f0fb0(member, description);

    self->field18 = owner;
    return self;
}
}   // namespace f4m_141323100

// @f4 0x141323150
namespace f4m_141323150 {
// BSTScatterTableEntry constructor for unsigned __int64 key and BSTSmallSharedArray value // src: PDB 1.10.155

struct BSTSmallSharedArray_QueuedObject {
    uint32_t uiSize;
    uint32_t pad04;
    uint64_t data;
};

struct BSTScatterTableEntry {
    uint64_t Key;        // +0x00
    uint32_t uiSize;     // +0x08
    uint32_t pad0c;      // +0x0c
    uint64_t Value;      // +0x10
    uint64_t pad18;      // +0x18
    uint64_t pNext;      // +0x20
    uint64_t pad28;      // +0x28
};

void FUN_141323740(void* dest, const void* src);

BSTScatterTableEntry* FUN_141323150(
    BSTScatterTableEntry* self,
    BSTScatterTableEntry* apNext,
    const uint64_t* aKey,
    const BSTSmallSharedArray_QueuedObject* aValue)
{
    self->Key = *aKey;
    uint32_t uiSize = aValue->uiSize;
    self->uiSize = uiSize;
    if (uiSize == 1) {
        void* pValue = (char*)self + 0x10;
        if (pValue != nullptr) {
            FUN_141323740(pValue, (const void*)((char*)aValue + 8));
            self->pad28 = (uint64_t)apNext;
            return self;
        }
        self->pad28 = (uint64_t)apNext;
        return self;
    }
    uint64_t value = aValue->data;
    self->Value = value;
    uint64_t* pNextSlot = &self->pad28;
    *pNextSlot = (uint64_t)apNext;
    return self;
}
}   // namespace f4m_141323150

// @f4 0x141323250
namespace f4m_141323250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141323250(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141323250

// @f4 0x141323290
namespace f4m_141323290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141323290(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141323290

// @f4 0x1413232d0
namespace f4m_1413232d0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1413232d0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1413232d0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1413232d0 handles; // 0x20
};
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f8;
void FUN_141b0f450(void*,uint32_t*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1413232d0* FUN_1413232d0(InitObject_1413232d0* self)
{
    self->vtable = &DAT_14380e1f8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);
    DatabaseHandles_1413232d0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1413232d0

// @f4 0x141323330
namespace f4m_141323330 {
void FUN_141322f20(void*);

void* FUN_141323330(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141322f20(ptr);
    return apArg1;
}
}   // namespace f4m_141323330

// @f4 0x141323350
namespace f4m_141323350 {
// The two handles the object takes from the database.
struct DatabaseHandles_141323350
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_141323350
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_141323350 handles; // 0x20
};
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f4;
void FUN_141b0f450(void*,uint32_t*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_141323350* FUN_141323350(InitObject_141323350* self)
{
    self->vtable = &DAT_14380e1f4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);
    DatabaseHandles_141323350 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141323350

// @f4 0x1413233b0
namespace f4m_1413233b0 {
uint64_t FUN_141323740(uint64_t, uint64_t);

uint64_t FUN_1413233b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (!(value1 != 1)) {
        if (!((arg1 + 8) == 0)) {
            FUN_141323740((arg1 + 8), (arg2 + 8));
            return arg1;
        }
        return arg1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return arg1;
}
}   // namespace f4m_1413233b0

// @f4 0x141323450
namespace f4m_141323450 {
extern char DAT_142d8fdb0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141323450(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fdb0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323450

// @f4 0x141323490
namespace f4m_141323490 {
extern char DAT_142d8fd98;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141323490(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fd98;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323490

// @f4 0x1413234d0
namespace f4m_1413234d0 {
extern char DAT_142d8fdf8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413234d0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fdf8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413234d0

// @f4 0x141323510
namespace f4m_141323510 {
extern char DAT_142d8fe10;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141323510(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fe10;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323510

// @f4 0x141323550
namespace f4m_141323550 {
extern char DAT_142d8fd80;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141323550(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fd80;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323550

// @f4 0x141323590
namespace f4m_141323590 {
extern char DAT_142d8fde0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141323590(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fde0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323590

// @f4 0x1413235d0
namespace f4m_1413235d0 {
extern char DAT_142d8fdc8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413235d0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fdc8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413235d0

// @f4 0x141323610
namespace f4m_141323610 {
extern char DAT_142d8fe28;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141323610(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8fe28;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141323610

// @f4 0x141323740
namespace f4m_141323740 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141323740(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value9 != 0) {
        long value10 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return arg0;
}
}   // namespace f4m_141323740

// @f4 0x1413237a0
namespace f4m_1413237a0 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1413237a0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg2);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((arg2 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((arg2 + 0x8));
    if (value9 != 0) {
        long value10 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return arg0;
}
}   // namespace f4m_1413237a0

// @f4 0x141323870
namespace f4m_141323870 {
void FUN_141324c20(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141323870(void* apArg1)
{
    FUN_141324c20(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141323870

// @f4 0x141323890
namespace f4m_141323890 {
struct ArrayEntry
{
    void FUN_1426fd350();

    void* unk00;
    void* unk08;
    void* unk10;
};

void FUN_141b10fc0(BSTArrayBase* base);

struct EntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    void FUN_141323890();
};

// Destroys every entry, frees the block and tears down the array base.
void EntryArray::FUN_141323890()
{
    ArrayEntry* items = static_cast<ArrayEntry*>(data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].FUN_1426fd350();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_141323890

// @f4 0x1413238f0
namespace f4m_1413238f0 {
void FUN_141324c20(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1413238f0(void* apArg1)
{
    FUN_141324c20(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1413238f0

// @f4 0x141323910
namespace f4m_141323910 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t* elements;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_1426fd350(uint8_t* element);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_141323910(Object* object)
{
    uint8_t* element = object->elements;
    if (element != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_1426fd350(element);
                element += 0x18;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_141323910

// @f4 0x141323a00
namespace f4m_141323a00 {
extern "C" void FUN_141325b50(void* key, void* value);
extern "C" void FUN_141b14580(void* scrapHeap, void* table);
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_1426fd350(void* value);

struct ScrapHeap;

// src: PDB 1.10.155
struct SimpleValue {
    uint32_t eType : 16;
    int32_t eDiffType : 16;
    uint64_t data[2];
};

struct Entry;

// The value and the entry's chain pointer share one storage slot.
struct ValueSlot {
    SimpleValue value;
    Entry* pNext;
};

// src: PDB 1.10.155
struct Entry {
    BSFixedString Key;
    ValueSlot slot;
};

// src: PDB 1.10.155
struct ScatterTableBase {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    Entry* pTable;
};

void FUN_141323a00(ScatterTableBase* table)
{
    Entry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        uint32_t uiSize = table->uiSize;
        if (uiSize != 0)
        {
            ValueSlot* pSlot = &pEntry->slot;
            do
            {
                --uiSize;
                if (pSlot->pNext != nullptr)
                {
                    FUN_141325b50(pEntry, &pSlot->value);
                    pSlot->pNext = nullptr;
                    FUN_1426fd350(&pSlot->value);
                    FUN_141b41e60(&pEntry->Key);
                }
                ++pEntry;
                pSlot = (ValueSlot*)((char*)pSlot + sizeof(Entry));
            } while (uiSize != 0);
        }
        FUN_141b14580(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = nullptr;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace f4m_141323a00

// @f4 0x141323ac0
namespace f4m_141323ac0 {
struct Count {
    uint32_t lo;
    uint32_t hi;
};

// A nested record held by each entry.
struct SubRecord {
    char unk00[0x10];
    void* ref;
};

// Each entry in the owner's table is 0x20 bytes.
struct Entry {
    void* unk00;
    SubRecord sub;
};

// The container that owns the entry table.
struct Owner {
    uint32_t unk00;
    Count count;
    uint32_t unk0c;
    uint64_t unk10;
    void* holder;
    Entry* entries;
};

void FUN_141325b60(Entry* entry, SubRecord* sub);
void FUN_1426f0960(SubRecord* sub);
void FUN_141b41e60(Entry* entry);
void FUN_141b14580(void* holder, Entry* entries);

void FUN_141323ac0(Owner* self)
{
    Entry* entry = self->entries;
    if (entry != nullptr) {
        uint32_t remaining = self->count.lo;
        if (remaining != 0) {
            SubRecord* sub = &entry->sub;
            while (remaining--) {
                if (sub->ref != nullptr) {
                    FUN_141325b60(entry, sub);
                    sub->ref = nullptr;
                    FUN_1426f0960(sub);
                    FUN_141b41e60(entry);
                }
                entry = (Entry*)((char*)entry + sizeof(Entry));
                sub = (SubRecord*)((char*)sub + sizeof(Entry));
            }
        }
        FUN_141b14580(self->holder, self->entries);
        self->count.lo = 0;
        self->count.hi = 0;
        self->entries = nullptr;
        self->unk0c = 0;
    } else {
        self->count.lo = 0;
        self->count.hi = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_141323ac0

// @f4 0x141323b80
namespace f4m_141323b80 {
struct FixedString141323b80 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString141323b80* string);
// Destructor of the member at +8.
void FUN_1426fd350(void* member);

// A named entry: the name, then its data.
struct NamedEntry141323b80 {
    FixedString141323b80 name;  // 00
    char data[8];               // 08

    void FUN_141323b80();
};

// Destructor: destroy the data, then the name.
void NamedEntry141323b80::FUN_141323b80()
{
    FUN_1426fd350(data);
    FUN_141b41e60(&name);
}
}   // namespace f4m_141323b80

// @f4 0x141323ba0
namespace f4m_141323ba0 {
struct FixedString141323ba0 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString141323ba0* string);
// Destructor of the member at +8.
void FUN_1426f0960(void* member);

// A named entry: the name, then its data.
struct NamedEntry141323ba0 {
    FixedString141323ba0 name;  // 00
    char data[8];               // 08

    void FUN_141323ba0();
};

// Destructor: destroy the data, then the name.
void NamedEntry141323ba0::FUN_141323ba0()
{
    FUN_1426f0960(data);
    FUN_141b41e60(&name);
}
}   // namespace f4m_141323ba0

// @f4 0x141323be0
namespace f4m_141323be0 {
void FUN_141b41e60(char*);
void FUN_1426fd350(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141323be0(char* p0)
{
    *reinterpret_cast<char**>((p0 + 0x20)) = 0;
    FUN_1426fd350((p0 + 0x8));
    FUN_141b41e60(p0);
}
}   // namespace f4m_141323be0

// @f4 0x141323c10
namespace f4m_141323c10 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct Variant_141323c10
{
    char data[0x10];
};

void FUN_1426f0960(Variant_141323c10* value) throw();

struct Entry_141323c10
{
    BSFixedString name;         // 0x00
    Variant_141323c10 value;    // 0x08
    void* extra;                // 0x18

    void FUN_141323c10() throw();
};

void Entry_141323c10::FUN_141323c10() throw()
{
    extra = 0;
    FUN_1426f0960(&value);
    name.~BSFixedString();
}
}   // namespace f4m_141323c10

// @f4 0x141323cd0
namespace f4m_141323cd0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_14271b7e0(RefCountedBlock* object);
void FUN_141b0f450(void*,uint32_t*);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141323cd0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_14271b7e0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141323cd0

// @f4 0x141323d50
namespace f4m_141323d50 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323d50(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323d50

// @f4 0x141323d70
namespace f4m_141323d70 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323d70(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323d70

// @f4 0x141323d90
namespace f4m_141323d90 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323d90(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323d90

// @f4 0x141323db0
namespace f4m_141323db0 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323db0(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323db0

// @f4 0x141323dd0
namespace f4m_141323dd0 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323dd0(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323dd0

// @f4 0x141323df0
namespace f4m_141323df0 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323df0(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323df0

// @f4 0x141323e10
namespace f4m_141323e10 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323e10(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323e10

// @f4 0x141323e30
namespace f4m_141323e30 {
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);

// src: REASONED; Destroys the embedded member before the base.
void FUN_141323e30(void* object) {
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    FUN_14270a140(object);
}
}   // namespace f4m_141323e30

// @f4 0x141323e90
namespace f4m_141323e90 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Member_FUN_140cf8360
{
public:
    ~Member_FUN_140cf8360() throw();

    void* data;
};

class Shared_FUN_1426ebfa0
{
public:
    ~Shared_FUN_1426ebfa0() throw();
    int FUN_1426ed210() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

struct Holder_141323e90
{
    Shared_FUN_1426ebfa0* shared;   // 0x00
    Member_FUN_140cf8360 member;    // 0x08
};

void FUN_141323e90(Holder_141323e90* holder)
{
    holder->member.~Member_FUN_140cf8360();
    Shared_FUN_1426ebfa0* shared = holder->shared;
    if (shared && shared->FUN_1426ed210() == 0)
        delete shared;
}
}   // namespace f4m_141323e90

// @f4 0x141323f00
namespace f4m_141323f00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141323f00(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141323f00
