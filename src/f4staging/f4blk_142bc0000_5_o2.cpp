// src/f4staging/f4blk_142bc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bc5000
namespace f4m_142bc5000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6e0;
void FUN_141b41e60(void *object);

void FUN_142bc5000() { FUN_141b41e60(&DAT_145a5c6e0); }
}   // namespace f4m_142bc5000

// @f4 0x142bc5010
namespace f4m_142bc5010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c710;
void FUN_141b41e60(void *object);

void FUN_142bc5010() { FUN_141b41e60(&DAT_145a5c710); }
}   // namespace f4m_142bc5010

// @f4 0x142bc5020
namespace f4m_142bc5020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c600;
void FUN_141b41e60(void *object);

void FUN_142bc5020() { FUN_141b41e60(&DAT_145a5c600); }
}   // namespace f4m_142bc5020

// @f4 0x142bc5030
namespace f4m_142bc5030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c720;
void FUN_141b41e60(void *object);

void FUN_142bc5030() { FUN_141b41e60(&DAT_145a5c720); }
}   // namespace f4m_142bc5030

// @f4 0x142bc5040
namespace f4m_142bc5040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c620;
void FUN_141b41e60(void *object);

void FUN_142bc5040() { FUN_141b41e60(&DAT_145a5c620); }
}   // namespace f4m_142bc5040

// @f4 0x142bc5050
namespace f4m_142bc5050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c640;
void FUN_141b41e60(void *object);

void FUN_142bc5050() { FUN_141b41e60(&DAT_145a5c640); }
}   // namespace f4m_142bc5050

// @f4 0x142bc5060
namespace f4m_142bc5060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6c0;
void FUN_141b41e60(void *object);

void FUN_142bc5060() { FUN_141b41e60(&DAT_145a5c6c0); }
}   // namespace f4m_142bc5060

// @f4 0x142bc5070
namespace f4m_142bc5070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6b0;
void FUN_141b41e60(void *object);

void FUN_142bc5070() { FUN_141b41e60(&DAT_145a5c6b0); }
}   // namespace f4m_142bc5070

// @f4 0x142bc5080
namespace f4m_142bc5080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c700;
void FUN_141b41e60(void *object);

void FUN_142bc5080() { FUN_141b41e60(&DAT_145a5c700); }
}   // namespace f4m_142bc5080

// @f4 0x142bc5090
namespace f4m_142bc5090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c680;
void FUN_141b41e60(void *object);

void FUN_142bc5090() { FUN_141b41e60(&DAT_145a5c680); }
}   // namespace f4m_142bc5090

// @f4 0x142bc50a0
namespace f4m_142bc50a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c7b8;
void FUN_141b41e60(void *object);

void FUN_142bc50a0() { FUN_141b41e60(&DAT_145a5c7b8); }
}   // namespace f4m_142bc50a0

// @f4 0x142bc50b0
namespace f4m_142bc50b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c7c8;
void FUN_141b41e60(void *object);

void FUN_142bc50b0() { FUN_141b41e60(&DAT_145a5c7c8); }
}   // namespace f4m_142bc50b0

// @f4 0x142bc50c0
namespace f4m_142bc50c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59508;
void FUN_141b41e60(void *object);

void FUN_142bc50c0() { FUN_141b41e60(&DAT_145a59508); }
}   // namespace f4m_142bc50c0

// @f4 0x142bc50d0
namespace f4m_142bc50d0 {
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
void DestroyNiPtrArray_142bc50d0() {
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
}   // namespace f4m_142bc50d0

// @f4 0x142bc5130
namespace f4m_142bc5130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5130()
{
}
}   // namespace f4m_142bc5130

// @f4 0x142bc5140
namespace f4m_142bc5140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5140()
{
}
}   // namespace f4m_142bc5140

// @f4 0x142bc5150
namespace f4m_142bc5150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5150()
{
}
}   // namespace f4m_142bc5150

// @f4 0x142bc5160
namespace f4m_142bc5160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c820;
void FUN_141b41e60(void *object);

void FUN_142bc5160() { FUN_141b41e60(&DAT_145a5c820); }
}   // namespace f4m_142bc5160

// @f4 0x142bc5170
namespace f4m_142bc5170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c838;
void FUN_1410c9550(void *object);

void FUN_142bc5170() { FUN_1410c9550(&DAT_145a5c838); }
}   // namespace f4m_142bc5170

// @f4 0x142bc5180
namespace f4m_142bc5180 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5c8c0;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc5180()
{
    if (DAT_145a5c8c0.heap.data) {
        FUN_14086eb80(&DAT_145a5c8c0, 0, DAT_145a5c8c0.base.size);
        DAT_145a5c8c0.heap.Deallocate();
        DAT_145a5c8c0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5c8c0.base);
    FUN_141b11250(&DAT_145a5c8c0.heap);
}
}   // namespace f4m_142bc5180

// @f4 0x142bc51e0
namespace f4m_142bc51e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5c830;

void FUN_142bc51e0()
{
    DAT_145a5c830 = &DAT_142d096b8;
}
}   // namespace f4m_142bc51e0

// @f4 0x142bc51f0
namespace f4m_142bc51f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c8e8;
void FUN_141b41e60(void *object);

void FUN_142bc51f0() { FUN_141b41e60(&DAT_145a5c8e8); }
}   // namespace f4m_142bc51f0

// @f4 0x142bc5200
namespace f4m_142bc5200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c890;
void FUN_141b41e60(void *object);

void FUN_142bc5200() { FUN_141b41e60(&DAT_145a5c890); }
}   // namespace f4m_142bc5200

// @f4 0x142bc5210
namespace f4m_142bc5210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c8a0;
void FUN_141b41e60(void *object);

void FUN_142bc5210() { FUN_141b41e60(&DAT_145a5c8a0); }
}   // namespace f4m_142bc5210

// @f4 0x142bc5220
namespace f4m_142bc5220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c8b0;
void FUN_141b41e60(void *object);

void FUN_142bc5220() { FUN_141b41e60(&DAT_145a5c8b0); }
}   // namespace f4m_142bc5220

// @f4 0x142bc5230
namespace f4m_142bc5230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c880;
void FUN_141b41e60(void *object);

void FUN_142bc5230() { FUN_141b41e60(&DAT_145a5c880); }
}   // namespace f4m_142bc5230

// @f4 0x142bc5240
namespace f4m_142bc5240 {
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
void DestroyNiPtrArray_142bc5240() {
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
}   // namespace f4m_142bc5240

// @f4 0x142bc52a0
namespace f4m_142bc52a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc52a0()
{
}
}   // namespace f4m_142bc52a0

// @f4 0x142bc52b0
namespace f4m_142bc52b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc52b0()
{
}
}   // namespace f4m_142bc52b0

// @f4 0x142bc52c0
namespace f4m_142bc52c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc52c0()
{
}
}   // namespace f4m_142bc52c0

// @f4 0x142bc52d0
namespace f4m_142bc52d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c930;
void FUN_1410c9550(void *object);

void FUN_142bc52d0() { FUN_1410c9550(&DAT_145a5c930); }
}   // namespace f4m_142bc52d0

// @f4 0x142bc52e0
namespace f4m_142bc52e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c920;
void FUN_141001390(void *object);

void FUN_142bc52e0() { FUN_141001390(&DAT_145a5c920); }
}   // namespace f4m_142bc52e0

// @f4 0x142bc52f0
namespace f4m_142bc52f0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5c9f8;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc52f0()
{
    if (DAT_145a5c9f8.heap.data) {
        FUN_14086eb80(&DAT_145a5c9f8, 0, DAT_145a5c9f8.base.size);
        DAT_145a5c9f8.heap.Deallocate();
        DAT_145a5c9f8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5c9f8.base);
    FUN_141b11250(&DAT_145a5c9f8.heap);
}
}   // namespace f4m_142bc52f0

// @f4 0x142bc5350
namespace f4m_142bc5350 {
struct GlobalObject;
extern GlobalObject DAT_145a5c9c8;
void FUN_14088b4b0(GlobalObject* object);
void FUN_145a5c998();
int FUN_14088b570(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142bc5350()
{
    FUN_14088b4b0(&DAT_145a5c9c8);
    return FUN_14088b570(FUN_145a5c998);
}
}   // namespace f4m_142bc5350

// @f4 0x142bc5370
namespace f4m_142bc5370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca50;
void FUN_141b41e60(void *object);

void FUN_142bc5370() { FUN_141b41e60(&DAT_145a5ca50); }
}   // namespace f4m_142bc5370

// @f4 0x142bc5380
namespace f4m_142bc5380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca60;
void FUN_141b41e60(void *object);

void FUN_142bc5380() { FUN_141b41e60(&DAT_145a5ca60); }
}   // namespace f4m_142bc5380

// @f4 0x142bc5390
namespace f4m_142bc5390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca30;
void FUN_141b41e60(void *object);

void FUN_142bc5390() { FUN_141b41e60(&DAT_145a5ca30); }
}   // namespace f4m_142bc5390

// @f4 0x142bc53a0
namespace f4m_142bc53a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca20;
void FUN_141b41e60(void *object);

void FUN_142bc53a0() { FUN_141b41e60(&DAT_145a5ca20); }
}   // namespace f4m_142bc53a0

// @f4 0x142bc53b0
namespace f4m_142bc53b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca40;
void FUN_141b41e60(void *object);

void FUN_142bc53b0() { FUN_141b41e60(&DAT_145a5ca40); }
}   // namespace f4m_142bc53b0

// @f4 0x142bc53c0
namespace f4m_142bc53c0 {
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
void DestroyNiPtrArray_142bc53c0() {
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
}   // namespace f4m_142bc53c0

// @f4 0x142bc5420
namespace f4m_142bc5420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5420()
{
}
}   // namespace f4m_142bc5420

// @f4 0x142bc5430
namespace f4m_142bc5430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5430()
{
}
}   // namespace f4m_142bc5430

// @f4 0x142bc5440
namespace f4m_142bc5440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5440()
{
}
}   // namespace f4m_142bc5440

// @f4 0x142bc5450
namespace f4m_142bc5450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca90;
void FUN_1410c9550(void *object);

void FUN_142bc5450() { FUN_1410c9550(&DAT_145a5ca90); }
}   // namespace f4m_142bc5450

// @f4 0x142bc5460
namespace f4m_142bc5460 {
void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

struct Array_142bc5460 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_14086eb80(uint32_t first, uint32_t count); // destroys a range of elements
};

extern Array_142bc5460 DAT_145a5cae0;

// Static destructor of the array: destroys the elements and frees the storage.
void FUN_142bc5460()
{
    if (DAT_145a5cae0.data)
    {
        DAT_145a5cae0.FUN_14086eb80(0, DAT_145a5cae0.size);
        DAT_145a5cae0.Deallocate();
        DAT_145a5cae0.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5cae0);
    FUN_141b11250(&DAT_145a5cae0);
}
}   // namespace f4m_142bc5460

// @f4 0x142bc54c0
namespace f4m_142bc54c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cba8;
void FUN_141b41e60(void *object);

void FUN_142bc54c0() { FUN_141b41e60(&DAT_145a5cba8); }
}   // namespace f4m_142bc54c0

// @f4 0x142bc54d0
namespace f4m_142bc54d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cbb8;
void FUN_141b41e60(void *object);

void FUN_142bc54d0() { FUN_141b41e60(&DAT_145a5cbb8); }
}   // namespace f4m_142bc54d0

// @f4 0x142bc54e0
namespace f4m_142bc54e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb08;
void FUN_141b41e60(void *object);

void FUN_142bc54e0() { FUN_141b41e60(&DAT_145a5cb08); }
}   // namespace f4m_142bc54e0

// @f4 0x142bc54f0
namespace f4m_142bc54f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb18;
void FUN_141b41e60(void *object);

void FUN_142bc54f0() { FUN_141b41e60(&DAT_145a5cb18); }
}   // namespace f4m_142bc54f0

// @f4 0x142bc5500
namespace f4m_142bc5500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb48;
void FUN_141b41e60(void *object);

void FUN_142bc5500() { FUN_141b41e60(&DAT_145a5cb48); }
}   // namespace f4m_142bc5500

// @f4 0x142bc5510
namespace f4m_142bc5510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb28;
void FUN_141b41e60(void *object);

void FUN_142bc5510() { FUN_141b41e60(&DAT_145a5cb28); }
}   // namespace f4m_142bc5510

// @f4 0x142bc5520
namespace f4m_142bc5520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb68;
void FUN_141b41e60(void *object);

void FUN_142bc5520() { FUN_141b41e60(&DAT_145a5cb68); }
}   // namespace f4m_142bc5520

// @f4 0x142bc5530
namespace f4m_142bc5530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb98;
void FUN_141b41e60(void *object);

void FUN_142bc5530() { FUN_141b41e60(&DAT_145a5cb98); }
}   // namespace f4m_142bc5530

// @f4 0x142bc5540
namespace f4m_142bc5540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb88;
void FUN_141b41e60(void *object);

void FUN_142bc5540() { FUN_141b41e60(&DAT_145a5cb88); }
}   // namespace f4m_142bc5540

// @f4 0x142bc5550
namespace f4m_142bc5550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb58;
void FUN_141b41e60(void *object);

void FUN_142bc5550() { FUN_141b41e60(&DAT_145a5cb58); }
}   // namespace f4m_142bc5550

// @f4 0x142bc5560
namespace f4m_142bc5560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb38;
void FUN_141b41e60(void *object);

void FUN_142bc5560() { FUN_141b41e60(&DAT_145a5cb38); }
}   // namespace f4m_142bc5560

// @f4 0x142bc5570
namespace f4m_142bc5570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cb78;
void FUN_141b41e60(void *object);

void FUN_142bc5570() { FUN_141b41e60(&DAT_145a5cb78); }
}   // namespace f4m_142bc5570

// @f4 0x142bc5590
namespace f4m_142bc5590 {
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
void DestroyNiPtrArray_142bc5590() {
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
}   // namespace f4m_142bc5590

// @f4 0x142bc55f0
namespace f4m_142bc55f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc55f0()
{
}
}   // namespace f4m_142bc55f0

// @f4 0x142bc5600
namespace f4m_142bc5600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5600()
{
}
}   // namespace f4m_142bc5600

// @f4 0x142bc5610
namespace f4m_142bc5610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5610()
{
}
}   // namespace f4m_142bc5610

// @f4 0x142bc5620
namespace f4m_142bc5620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cbf0;
void FUN_1410c9550(void *object);

void FUN_142bc5620() { FUN_1410c9550(&DAT_145a5cbf0); }
}   // namespace f4m_142bc5620

// @f4 0x142bc5630
namespace f4m_142bc5630 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5cc38;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc5630()
{
    if (DAT_145a5cc38.heap.data) {
        FUN_14086eb80(&DAT_145a5cc38, 0, DAT_145a5cc38.base.size);
        DAT_145a5cc38.heap.Deallocate();
        DAT_145a5cc38.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5cc38.base);
    FUN_141b11250(&DAT_145a5cc38.heap);
}
}   // namespace f4m_142bc5630

// @f4 0x142bc5690
namespace f4m_142bc5690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cc70;
void FUN_141b41e60(void *object);

void FUN_142bc5690() { FUN_141b41e60(&DAT_145a5cc70); }
}   // namespace f4m_142bc5690

// @f4 0x142bc56a0
namespace f4m_142bc56a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cc60;
void FUN_141b41e60(void *object);

void FUN_142bc56a0() { FUN_141b41e60(&DAT_145a5cc60); }
}   // namespace f4m_142bc56a0

// @f4 0x142bc56b0
namespace f4m_142bc56b0 {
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
void FUN_142bc56b0()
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
}   // namespace f4m_142bc56b0

// @f4 0x142bc5710
namespace f4m_142bc5710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5710()
{
}
}   // namespace f4m_142bc5710

// @f4 0x142bc5720
namespace f4m_142bc5720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5720()
{
}
}   // namespace f4m_142bc5720

// @f4 0x142bc5730
namespace f4m_142bc5730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5730()
{
}
}   // namespace f4m_142bc5730

// @f4 0x142bc5740
namespace f4m_142bc5740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5740()
{
}
}   // namespace f4m_142bc5740

// @f4 0x142bc5750
namespace f4m_142bc5750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5750()
{
}
}   // namespace f4m_142bc5750

// @f4 0x142bc5760
namespace f4m_142bc5760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5760()
{
}
}   // namespace f4m_142bc5760

// @f4 0x142bc5770
namespace f4m_142bc5770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cca8;
void FUN_141b41e60(void *object);

void FUN_142bc5770() { FUN_141b41e60(&DAT_145a5cca8); }
}   // namespace f4m_142bc5770

// @f4 0x142bc5900
namespace f4m_142bc5900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cd10;
void FUN_141b41e60(void *object);

void FUN_142bc5900() { FUN_141b41e60(&DAT_145a5cd10); }
}   // namespace f4m_142bc5900

// @f4 0x142bc5910
namespace f4m_142bc5910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ccf8;
void FUN_141b41e60(void *object);

void FUN_142bc5910() { FUN_141b41e60(&DAT_145a5ccf8); }
}   // namespace f4m_142bc5910

// @f4 0x142bc5920
namespace f4m_142bc5920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cd08;
void FUN_141b41e60(void *object);

void FUN_142bc5920() { FUN_141b41e60(&DAT_145a5cd08); }
}   // namespace f4m_142bc5920

// @f4 0x142bc5930
namespace f4m_142bc5930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5cd28;
void FUN_1408a77c0(void *object);

void FUN_142bc5930() { FUN_1408a77c0(&DAT_145a5cd28); }
}   // namespace f4m_142bc5930

// @f4 0x142bc5940
namespace f4m_142bc5940 {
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
void DestroyNiPtrArray_142bc5940() {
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
}   // namespace f4m_142bc5940

// @f4 0x142bc59a0
namespace f4m_142bc59a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc59a0()
{
}
}   // namespace f4m_142bc59a0

// @f4 0x142bc59b0
namespace f4m_142bc59b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc59b0()
{
}
}   // namespace f4m_142bc59b0

// @f4 0x142bc59c0
namespace f4m_142bc59c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc59c0()
{
}
}   // namespace f4m_142bc59c0

// @f4 0x142bc59d0
namespace f4m_142bc59d0 {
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
void DestroyNiPtrArray_142bc59d0() {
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
}   // namespace f4m_142bc59d0

// @f4 0x142bc5a30
namespace f4m_142bc5a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5a30()
{
}
}   // namespace f4m_142bc5a30

// @f4 0x142bc5a40
namespace f4m_142bc5a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5a40()
{
}
}   // namespace f4m_142bc5a40

// @f4 0x142bc5a50
namespace f4m_142bc5a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5a50()
{
}
}   // namespace f4m_142bc5a50

// @f4 0x142bc5a60
namespace f4m_142bc5a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a5cde0;

void FUN_142bc5a60()
{
    DAT_145a5cde0 = &DAT_142c69d18;
}
}   // namespace f4m_142bc5a60

// @f4 0x142bc5a70
namespace f4m_142bc5a70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a5cde8;

void FUN_142bc5a70()
{
    DAT_145a5cde8 = &DAT_142c69d00;
}
}   // namespace f4m_142bc5a70

// @f4 0x142bc5a80
namespace f4m_142bc5a80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cdf8;

void FUN_142bc5a80()
{
    DAT_145a5cdf8 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5a80

// @f4 0x142bc5a90
namespace f4m_142bc5a90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cdf0;

void FUN_142bc5a90()
{
    DAT_145a5cdf0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5a90

// @f4 0x142bc5aa0
namespace f4m_142bc5aa0 {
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
void DestroyNiPtrArray_142bc5aa0() {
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
}   // namespace f4m_142bc5aa0

// @f4 0x142bc5b00
namespace f4m_142bc5b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5b00()
{
}
}   // namespace f4m_142bc5b00

// @f4 0x142bc5b10
namespace f4m_142bc5b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5b10()
{
}
}   // namespace f4m_142bc5b10

// @f4 0x142bc5b20
namespace f4m_142bc5b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5b20()
{
}
}   // namespace f4m_142bc5b20

// @f4 0x142bc5b30
namespace f4m_142bc5b30 {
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
void DestroyNiPtrArray_142bc5b30() {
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
}   // namespace f4m_142bc5b30

// @f4 0x142bc5b90
namespace f4m_142bc5b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5b90()
{
}
}   // namespace f4m_142bc5b90

// @f4 0x142bc5ba0
namespace f4m_142bc5ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5ba0()
{
}
}   // namespace f4m_142bc5ba0

// @f4 0x142bc5bb0
namespace f4m_142bc5bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5bb0()
{
}
}   // namespace f4m_142bc5bb0

// @f4 0x142bc5c00
namespace f4m_142bc5c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cef0;

void FUN_142bc5c00()
{
    DAT_145a5cef0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5c00

// @f4 0x142bc5c10
namespace f4m_142bc5c10 {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void FUN_142bc5c10()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142bc5c10

// @f4 0x142bc5c70
namespace f4m_142bc5c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5c70()
{
}
}   // namespace f4m_142bc5c70

// @f4 0x142bc5c80
namespace f4m_142bc5c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5c80()
{
}
}   // namespace f4m_142bc5c80

// @f4 0x142bc5c90
namespace f4m_142bc5c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5c90()
{
}
}   // namespace f4m_142bc5c90

// @f4 0x142bc5ca0
namespace f4m_142bc5ca0 {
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
void FUN_142bc5ca0()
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
}   // namespace f4m_142bc5ca0

// @f4 0x142bc5d00
namespace f4m_142bc5d00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5d00()
{
}
}   // namespace f4m_142bc5d00

// @f4 0x142bc5d10
namespace f4m_142bc5d10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5d10()
{
}
}   // namespace f4m_142bc5d10

// @f4 0x142bc5d20
namespace f4m_142bc5d20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5d20()
{
}
}   // namespace f4m_142bc5d20

// @f4 0x142bc5d30
namespace f4m_142bc5d30 {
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
void DestroyNiPtrArray_142bc5d30() {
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
}   // namespace f4m_142bc5d30

// @f4 0x142bc5d90
namespace f4m_142bc5d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5d90()
{
}
}   // namespace f4m_142bc5d90

// @f4 0x142bc5da0
namespace f4m_142bc5da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5da0()
{
}
}   // namespace f4m_142bc5da0

// @f4 0x142bc5db0
namespace f4m_142bc5db0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5db0()
{
}
}   // namespace f4m_142bc5db0

// @f4 0x142bc5dc0
namespace f4m_142bc5dc0 {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char DAT_1458cd038[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void FUN_142bc5dc0()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(DAT_1458cd038);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc5dc0

// @f4 0x142bc5e20
namespace f4m_142bc5e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5e20()
{
}
}   // namespace f4m_142bc5e20

// @f4 0x142bc5e30
namespace f4m_142bc5e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5e30()
{
}
}   // namespace f4m_142bc5e30

// @f4 0x142bc5e40
namespace f4m_142bc5e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5e40()
{
}
}   // namespace f4m_142bc5e40

// @f4 0x142bc5e50
namespace f4m_142bc5e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5d0b0;
void FUN_141001390(void *object);

void FUN_142bc5e50() { FUN_141001390(&DAT_145a5d0b0); }
}   // namespace f4m_142bc5e50

// @f4 0x142bc5e60
namespace f4m_142bc5e60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d0c0;

void FUN_142bc5e60()
{
    DAT_145a5d0c0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5e60

// @f4 0x142bc5e70
namespace f4m_142bc5e70 {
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
void DestroyNiPtrArray_142bc5e70() {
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
}   // namespace f4m_142bc5e70

// @f4 0x142bc5ed0
namespace f4m_142bc5ed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5ed0()
{
}
}   // namespace f4m_142bc5ed0

// @f4 0x142bc5ee0
namespace f4m_142bc5ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5ee0()
{
}
}   // namespace f4m_142bc5ee0

// @f4 0x142bc5ef0
namespace f4m_142bc5ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5ef0()
{
}
}   // namespace f4m_142bc5ef0

// @f4 0x142bc5f00
namespace f4m_142bc5f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5d130;
void FUN_141001390(void *object);

void FUN_142bc5f00() { FUN_141001390(&DAT_145a5d130); }
}   // namespace f4m_142bc5f00

// @f4 0x142bc5f10
namespace f4m_142bc5f10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d140;

void FUN_142bc5f10()
{
    DAT_145a5d140 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5f10

// @f4 0x142bc5f20
namespace f4m_142bc5f20 {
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
void DestroyNiPtrArray_142bc5f20() {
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
}   // namespace f4m_142bc5f20

// @f4 0x142bc5f80
namespace f4m_142bc5f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5f80()
{
}
}   // namespace f4m_142bc5f80

// @f4 0x142bc5f90
namespace f4m_142bc5f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5f90()
{
}
}   // namespace f4m_142bc5f90

// @f4 0x142bc5fa0
namespace f4m_142bc5fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5fa0()
{
}
}   // namespace f4m_142bc5fa0

// @f4 0x142bc5fb0
namespace f4m_142bc5fb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d1b8;

void FUN_142bc5fb0()
{
    DAT_145a5d1b8 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5fb0

// @f4 0x142bc5fc0
namespace f4m_142bc5fc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d1c0;

void FUN_142bc5fc0()
{
    DAT_145a5d1c0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5fc0

// @f4 0x142bc5fd0
namespace f4m_142bc5fd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d1b0;

void FUN_142bc5fd0()
{
    DAT_145a5d1b0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5fd0

// @f4 0x142bc5fe0
namespace f4m_142bc5fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc5fe0()
{
}
}   // namespace f4m_142bc5fe0

// @f4 0x142bc5ff0
namespace f4m_142bc5ff0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; FUN_142bc5ff0 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a5d750[30];

void FUN_142bc5ff0()
{
	NiPointer<NiRefObject>* element = DAT_145a5d750 + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bc5ff0
