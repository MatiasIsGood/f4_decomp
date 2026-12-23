// src/f4staging/f4blk_140cf0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "havok_base.h"

// @f4 0x140cf9020
namespace f4m_140cf9020 {
struct LockFreeQueue_140cf9020 {
    void* items[0x10];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_140cf9020(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140cf9020::FUN_140cf9020(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xf) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xf] = item;
    long tail = writeTail;
    if (items[tail & 0xf]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xf]);
    }
}
}   // namespace f4m_140cf9020

// @f4 0x140cf9100
namespace f4m_140cf9100 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cf9100(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cf9100

// @f4 0x140cf9150
namespace f4m_140cf9150 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cf9150(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cf9150

// @f4 0x140cf91a0
namespace f4m_140cf91a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140cf91a0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cf91a0

// @f4 0x140cf9230
namespace f4m_140cf9230 {
int BSprintf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return vprintf(format, args);
}
}   // namespace f4m_140cf9230

// @f4 0x140cf92a0
namespace f4m_140cf92a0 {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSaveLoadFileEntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cf92a0

// @f4 0x140cf92d0
namespace f4m_140cf92d0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// The first base of bhkCharProxyController; it is not identified yet.
class Unknown140cf92d0Base
{
public:
    virtual ~Unknown140cf92d0Base();
    uint64_t unk08;
};

// src: PC_PDB_2019 (class name)
class bhkCharProxyController : public Unknown140cf92d0Base, public NiRefObject
{
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140cf92d0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace f4m_140cf92d0

// @f4 0x140cf9350
namespace f4m_140cf9350 {
extern "C" void FUN_140cf8360(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140cf9350(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_140cf8360(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140cf9350

// @f4 0x140cf93e0
namespace f4m_140cf93e0 {
// FUN_140cf93e0: clears the object's 0x80-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140cf93e0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140cf93e0 {
    void FUN_140cf93e0();

    uint64_t       table[0x10];  // 0
    Bucket_140cf93e0 buckets[4];    // 80
};

void Object_140cf93e0::FUN_140cf93e0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140cf93e0

// @f4 0x140cf9430
namespace f4m_140cf9430 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cf9430(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg0) = value1;
        FUN_141b41d70((arg0 + 0x8), arg3);
        *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    }
}
}   // namespace f4m_140cf9430

// @f4 0x140cf9490
namespace f4m_140cf9490 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cf9490(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        FUN_141b41d70((arg0 + 0x8), arg3);
        *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    }
}
}   // namespace f4m_140cf9490

// @f4 0x140cf9540
namespace f4m_140cf9540 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cf9540(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cf9540

// @f4 0x140cf9580
namespace f4m_140cf9580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cf9580(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cf9580

// @f4 0x140cf95c0
namespace f4m_140cf95c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cf95c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cf95c0

// @f4 0x140cf9600
namespace f4m_140cf9600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cf9600(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cf9600

// @f4 0x140cf9640
namespace f4m_140cf9640 {
extern uint64_t DAT_145a73640;
extern __declspec(thread) uint64_t DAT_146a8c8e8;
void FUN_140cf7e00(uint64_t);

void FUN_140cf9640(int64_t argument1)

{
  DAT_146a8c8e8 = 0;
  FUN_140cf7e00((uint64_t)(argument1 + 0x10));
  DAT_145a73640 = 0;
  return;
}
}   // namespace f4m_140cf9640

// @f4 0x140cf9690
namespace f4m_140cf9690 {
extern "C" {
    void FUN_141b41e60(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void FUN_140cf9690(TargetObject* self) {
    self->unk_field_0x10 = 0;
    FUN_141b41e60((uint8_t*)self + 0x08);
    FUN_141b41e60(self);
}
}   // namespace f4m_140cf9690

// @f4 0x140cf9710
namespace f4m_140cf9710 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class NiObject : public NiRefObject {};
class NiCollisionObject : public NiObject {};
class bhkNPCollisionObjectBase : public NiCollisionObject {};
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {};
class bhkCharacterController : public bhkNPCollisionObjectUnlinked {};
class hknpCharacterProxyListener : public hkReferencedObject {};
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

private:
    T* object;
};

class ScrapHeap;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140cf9710
template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(uint32_t first, uint32_t count)
{
    T* item = static_cast<T*>(this->data) + first;
    for (uint32_t i = 0; i < count; ++i, ++item)
        item->~T();
}

template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::DestructItems(uint32_t, uint32_t);
}   // namespace f4m_140cf9710

// @f4 0x140cf9760
namespace f4m_140cf9760 {
// The same machine code as BSTArray<BSScript::Variable,BSScrapArrayAllocator>::DestructItems(uint,uint) (0x14054ea20); the declarations below are named after that copy's types.

// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void FUN_140cf8360();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140cf9760(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::FUN_140cf9760(uint32_t start, uint32_t count)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_140cf8360();
        ++item;
    }
}
}   // namespace f4m_140cf9760
