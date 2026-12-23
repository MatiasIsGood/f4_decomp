// src/f4staging/f4blk_142be0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142be9180
namespace f4m_142be9180 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be9180()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be9180

// @f4 0x142be91e0
namespace f4m_142be91e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be91e0()
{
}
}   // namespace f4m_142be91e0

// @f4 0x142be91f0
namespace f4m_142be91f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be91f0()
{
}
}   // namespace f4m_142be91f0

// @f4 0x142be9200
namespace f4m_142be9200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9200()
{
}
}   // namespace f4m_142be9200

// @f4 0x142be9210
namespace f4m_142be9210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9210()
{
}
}   // namespace f4m_142be9210

// @f4 0x142be9220
namespace f4m_142be9220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9220()
{
}
}   // namespace f4m_142be9220

// @f4 0x142be9230
namespace f4m_142be9230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9230()
{
}
}   // namespace f4m_142be9230

// @f4 0x142be9240
namespace f4m_142be9240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437b3070;
void FUN_140173ae0(void *object);

void FUN_142be9240() { FUN_140173ae0(&DAT_1437b3070); }
}   // namespace f4m_142be9240

// @f4 0x142be9250
namespace f4m_142be9250 {
extern unsigned char DAT_145ad7050[];
extern unsigned char DAT_145ad70bc;
extern unsigned char DAT_145ad70d9;
extern void* DAT_145ad7088;
extern void* DAT_145ad7090;
void FUN_1402bfcd0(void*);
void FUN_140febbd0(void*);
void FUN_1412be320(const char*);

void FUN_142be9250()
{
    if (DAT_145ad70d9 != 0)
    {
        DAT_145ad70d9 = 0;
        FUN_1412be320("UIVATSCameraOut");
    }
    DAT_145ad70bc = 0;
    if (DAT_145ad7088 != 0)
    {
        void* value = DAT_145ad7088;
        DAT_145ad7088 = 0;
        FUN_1402bfcd0(value);
    }
    if (DAT_145ad7090 != 0)
    {
        void* value2 = DAT_145ad7090;
        DAT_145ad7090 = 0;
        FUN_1402bfcd0(value2);
    }
    FUN_140febbd0(DAT_145ad7050);
    FUN_1402bfcd0(DAT_145ad7090);
    FUN_1402bfcd0(DAT_145ad7088);
}
}   // namespace f4m_142be9250

// @f4 0x142be92e0
namespace f4m_142be92e0 {
extern "C" void FUN_14000da30(void* self, int flags);
extern "C" void* DAT_145ad70e8;
extern "C" void* DAT_145ad70e0;

struct RefCounted_142be92e0 {
    void** vtable;
    volatile long refCount;
};

struct RefCounted_142be92e0b {
    volatile long refCount;
};

typedef void (*DtorFn)(void*, int);

extern "C" void FUN_142be92e0()
{
    RefCounted_142be92e0* a = static_cast<RefCounted_142be92e0*>(DAT_145ad70e8);
    if (a != nullptr) {
        if (_InterlockedDecrement(&a->refCount) == 0) {
            reinterpret_cast<DtorFn>(a->vtable[0])(a, 1);
        }
    }
    RefCounted_142be92e0b* b = static_cast<RefCounted_142be92e0b*>(DAT_145ad70e0);
    if (b != nullptr) {
        if (_InterlockedDecrement(&b->refCount) == 0) {
            FUN_14000da30(b, 1);
        }
    }
}
}   // namespace f4m_142be92e0

// @f4 0x142be9330
namespace f4m_142be9330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7048;
void FUN_141b41e60(void *object);

void FUN_142be9330() { FUN_141b41e60(&DAT_145ad7048); }
}   // namespace f4m_142be9330

// @f4 0x142be9b00
namespace f4m_142be9b00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140febc90(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad7168;
extern ElementArray DAT_145ad7150;
extern ElementArray DAT_145ad7138;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140febc90(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be9b00() {
    DestroyArray(&DAT_145ad7168);
    DestroyArray(&DAT_145ad7150);
    DestroyArray(&DAT_145ad7138);
}
}   // namespace f4m_142be9b00

// @f4 0x142be9bf0
namespace f4m_142be9bf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140febca0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad71c8;
extern ElementArray DAT_145ad71b0;
extern ElementArray DAT_145ad7198;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140febca0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be9bf0() {
    DestroyArray(&DAT_145ad71c8);
    DestroyArray(&DAT_145ad71b0);
    DestroyArray(&DAT_145ad7198);
}
}   // namespace f4m_142be9bf0

// @f4 0x142be9ce0
namespace f4m_142be9ce0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be9ce0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be9ce0

// @f4 0x142be9d40
namespace f4m_142be9d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9d40()
{
}
}   // namespace f4m_142be9d40

// @f4 0x142be9d50
namespace f4m_142be9d50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9d50()
{
}
}   // namespace f4m_142be9d50

// @f4 0x142be9d60
namespace f4m_142be9d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9d60()
{
}
}   // namespace f4m_142be9d60

// @f4 0x142be9d70
namespace f4m_142be9d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9d70()
{
}
}   // namespace f4m_142be9d70

// @f4 0x142be9d80
namespace f4m_142be9d80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7218;

void FUN_142be9d80()
{
    DAT_145ad7218 = &DAT_142d096b8;
}
}   // namespace f4m_142be9d80

// @f4 0x142be9d90
namespace f4m_142be9d90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7238;

void FUN_142be9d90()
{
    DAT_145ad7238 = &DAT_142d096b8;
}
}   // namespace f4m_142be9d90

// @f4 0x142be9da0
namespace f4m_142be9da0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7240;

void FUN_142be9da0()
{
    DAT_145ad7240 = &DAT_142d096b8;
}
}   // namespace f4m_142be9da0

// @f4 0x142be9db0
namespace f4m_142be9db0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7228;

void FUN_142be9db0()
{
    DAT_145ad7228 = &DAT_142d096b8;
}
}   // namespace f4m_142be9db0

// @f4 0x142be9dc0
namespace f4m_142be9dc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7230;

void FUN_142be9dc0()
{
    DAT_145ad7230 = &DAT_142d096b8;
}
}   // namespace f4m_142be9dc0

// @f4 0x142be9dd0
namespace f4m_142be9dd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7248;

void FUN_142be9dd0()
{
    DAT_145ad7248 = &DAT_142d096b8;
}
}   // namespace f4m_142be9dd0

// @f4 0x142be9de0
namespace f4m_142be9de0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7220;

void FUN_142be9de0()
{
    DAT_145ad7220 = &DAT_142d096b8;
}
}   // namespace f4m_142be9de0

// @f4 0x142be9df0
namespace f4m_142be9df0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be9df0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be9df0

// @f4 0x142be9e50
namespace f4m_142be9e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9e50()
{
}
}   // namespace f4m_142be9e50

// @f4 0x142be9e60
namespace f4m_142be9e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9e60()
{
}
}   // namespace f4m_142be9e60

// @f4 0x142be9e70
namespace f4m_142be9e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9e70()
{
}
}   // namespace f4m_142be9e70

// @f4 0x142be9e80
namespace f4m_142be9e80 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be9e80() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be9e80

// @f4 0x142be9ee0
namespace f4m_142be9ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9ee0()
{
}
}   // namespace f4m_142be9ee0

// @f4 0x142be9ef0
namespace f4m_142be9ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9ef0()
{
}
}   // namespace f4m_142be9ef0

// @f4 0x142be9f00
namespace f4m_142be9f00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9f00()
{
}
}   // namespace f4m_142be9f00

// @f4 0x142be9f10
namespace f4m_142be9f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7328;
void FUN_141001390(void *object);

void FUN_142be9f10() { FUN_141001390(&DAT_145ad7328); }
}   // namespace f4m_142be9f10

// @f4 0x142be9f20
namespace f4m_142be9f20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7350;

void FUN_142be9f20()
{
    DAT_145ad7350 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f20

// @f4 0x142be9f30
namespace f4m_142be9f30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7340;

void FUN_142be9f30()
{
    DAT_145ad7340 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f30

// @f4 0x142be9f40
namespace f4m_142be9f40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7338;

void FUN_142be9f40()
{
    DAT_145ad7338 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f40

// @f4 0x142be9f50
namespace f4m_142be9f50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7348;

void FUN_142be9f50()
{
    DAT_145ad7348 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f50

// @f4 0x142be9f60
namespace f4m_142be9f60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142be9f60()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be9f60

// @f4 0x142be9fc0
namespace f4m_142be9fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9fc0()
{
}
}   // namespace f4m_142be9fc0

// @f4 0x142be9fd0
namespace f4m_142be9fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9fd0()
{
}
}   // namespace f4m_142be9fd0

// @f4 0x142be9fe0
namespace f4m_142be9fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be9fe0()
{
}
}   // namespace f4m_142be9fe0
