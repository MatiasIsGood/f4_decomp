// src/f4staging/f4blk_142b70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b70040
namespace f4m_142b70040 {
extern unsigned char DAT_142cbe128[];
extern void* DAT_1459db520;

void FUN_140434490(void* object);
void FUN_140434360(void* object);

void FUN_142b70040()
{
    DAT_1459db520 = DAT_142cbe128;
    FUN_140434490(&DAT_1459db520);
    FUN_140434360(&DAT_1459db520);
}
}   // namespace f4m_142b70040

// @f4 0x142b700a0
namespace f4m_142b700a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b700a0()
{
}
}   // namespace f4m_142b700a0

// @f4 0x142b700b0
namespace f4m_142b700b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b700b0()
{
}
}   // namespace f4m_142b700b0

// @f4 0x142b700c0
namespace f4m_142b700c0 {
// A handle-table slot: the object it points at; slots are 16 bytes apart.
struct HandleEntry {
    void* object;
    uint64_t pad08;
};

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry DAT_1458cd038[];

// Releases every object still held by the global handle table.
void FUN_142b700c0()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = DAT_1458cd038;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142b700c0

// @f4 0x142b70120
namespace f4m_142b70120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70120()
{
}
}   // namespace f4m_142b70120

// @f4 0x142b70130
namespace f4m_142b70130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70130()
{
}
}   // namespace f4m_142b70130

// @f4 0x142b70140
namespace f4m_142b70140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70140()
{
}
}   // namespace f4m_142b70140

// @f4 0x142b70190
namespace f4m_142b70190 {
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
void DestroyNiPtrArray_142b70190() {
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
}   // namespace f4m_142b70190

// @f4 0x142b701f0
namespace f4m_142b701f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b701f0()
{
}
}   // namespace f4m_142b701f0

// @f4 0x142b70200
namespace f4m_142b70200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70200()
{
}
}   // namespace f4m_142b70200

// @f4 0x142b70210
namespace f4m_142b70210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70210()
{
}
}   // namespace f4m_142b70210

// @f4 0x142b70220
namespace f4m_142b70220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70220()
{
}
}   // namespace f4m_142b70220

// @f4 0x142b70230
namespace f4m_142b70230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70230()
{
}
}   // namespace f4m_142b70230

// @f4 0x142b70240
namespace f4m_142b70240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70240()
{
}
}   // namespace f4m_142b70240

// @f4 0x142b70250
namespace f4m_142b70250 {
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
void DestroyNiPtrArray_142b70250() {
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
}   // namespace f4m_142b70250

// @f4 0x142b702b0
namespace f4m_142b702b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b702b0()
{
}
}   // namespace f4m_142b702b0

// @f4 0x142b702c0
namespace f4m_142b702c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b702c0()
{
}
}   // namespace f4m_142b702c0

// @f4 0x142b702d0
namespace f4m_142b702d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b702d0()
{
}
}   // namespace f4m_142b702d0

// @f4 0x142b702e0
namespace f4m_142b702e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b702e0()
{
}
}   // namespace f4m_142b702e0

// @f4 0x142b702f0
namespace f4m_142b702f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b702f0()
{
}
}   // namespace f4m_142b702f0

// @f4 0x142b70300
namespace f4m_142b70300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70300()
{
}
}   // namespace f4m_142b70300

// @f4 0x142b70350
namespace f4m_142b70350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70350()
{
}
}   // namespace f4m_142b70350

// @f4 0x142b70360
namespace f4m_142b70360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70360()
{
}
}   // namespace f4m_142b70360

// @f4 0x142b703f0
namespace f4m_142b703f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143718758;
void FUN_140639f50(void *object);

void FUN_142b703f0() { FUN_140639f50(&DAT_143718758); }
}   // namespace f4m_142b703f0

// @f4 0x142b70400
namespace f4m_142b70400 {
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
void DestroyNiPtrArray_142b70400() {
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
}   // namespace f4m_142b70400

// @f4 0x142b70460
namespace f4m_142b70460 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1459db768;
void FUN_14063a540(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b70460()
{
    if (DAT_1459db768.heap.data) {
        FUN_14063a540(&DAT_1459db768, 0, DAT_1459db768.base.size);
        DAT_1459db768.heap.Deallocate();
        DAT_1459db768.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1459db768.base);
    FUN_141b11250(&DAT_1459db768.heap);
}
}   // namespace f4m_142b70460

// @f4 0x142b704c0
namespace f4m_142b704c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b704c0()
{
}
}   // namespace f4m_142b704c0

// @f4 0x142b704d0
namespace f4m_142b704d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b704d0()
{
}
}   // namespace f4m_142b704d0

// @f4 0x142b704e0
namespace f4m_142b704e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b704e0()
{
}
}   // namespace f4m_142b704e0

// @f4 0x142b704f0
namespace f4m_142b704f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b704f0()
{
}
}   // namespace f4m_142b704f0

// @f4 0x142b70500
namespace f4m_142b70500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70500()
{
}
}   // namespace f4m_142b70500

// @f4 0x142b70510
namespace f4m_142b70510 {
class RefObject_142b70510 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142b70510* DAT_1459db760;

// Releases the reference held at 0x1459db760 and clears it.
void FUN_142b70510()
{
    if (DAT_1459db760) {
        DAT_1459db760->RemoveReference();
    }
    DAT_1459db760 = 0;
}
}   // namespace f4m_142b70510

// @f4 0x142b70570
namespace f4m_142b70570 {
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
void DestroyNiPtrArray_142b70570() {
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
}   // namespace f4m_142b70570

// @f4 0x142b705d0
namespace f4m_142b705d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b705d0()
{
}
}   // namespace f4m_142b705d0

// @f4 0x142b705e0
namespace f4m_142b705e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b705e0()
{
}
}   // namespace f4m_142b705e0

// @f4 0x142b705f0
namespace f4m_142b705f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b705f0()
{
}
}   // namespace f4m_142b705f0

// @f4 0x142b70600
namespace f4m_142b70600 {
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
void DestroyNiPtrArray_142b70600() {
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
}   // namespace f4m_142b70600

// @f4 0x142b70660
namespace f4m_142b70660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70660()
{
}
}   // namespace f4m_142b70660

// @f4 0x142b70670
namespace f4m_142b70670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70670()
{
}
}   // namespace f4m_142b70670

// @f4 0x142b70680
namespace f4m_142b70680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70680()
{
}
}   // namespace f4m_142b70680

// @f4 0x142b70690
namespace f4m_142b70690 {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct TheType {
    virtual void v0();
    virtual void Destroy();
    long field08;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    TheType* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot DAT_1458cd038;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void FUN_142b70690() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        TheType* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->field08) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace f4m_142b70690

// @f4 0x142b706f0
namespace f4m_142b706f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b706f0()
{
}
}   // namespace f4m_142b706f0

// @f4 0x142b70700
namespace f4m_142b70700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70700()
{
}
}   // namespace f4m_142b70700

// @f4 0x142b70710
namespace f4m_142b70710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70710()
{
}
}   // namespace f4m_142b70710

// @f4 0x142b70720
namespace f4m_142b70720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70720()
{
}
}   // namespace f4m_142b70720

// @f4 0x142b70730
namespace f4m_142b70730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70730()
{
}
}   // namespace f4m_142b70730

// @f4 0x142b70740
namespace f4m_142b70740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db860;
void FUN_140643320(void *object);

void FUN_142b70740() { FUN_140643320(&DAT_1459db860); }
}   // namespace f4m_142b70740

// @f4 0x142b70750
namespace f4m_142b70750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143718958;
void FUN_140173ae0(void *object);

void FUN_142b70750() { FUN_140173ae0(&DAT_143718958); }
}   // namespace f4m_142b70750

// @f4 0x142b707e0
namespace f4m_142b707e0 {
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
void DestroyNiPtrArray_142b707e0() {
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
}   // namespace f4m_142b707e0

// @f4 0x142b70840
namespace f4m_142b70840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70840()
{
}
}   // namespace f4m_142b70840

// @f4 0x142b70850
namespace f4m_142b70850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70850()
{
}
}   // namespace f4m_142b70850

// @f4 0x142b70860
namespace f4m_142b70860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70860()
{
}
}   // namespace f4m_142b70860

// @f4 0x142b70870
namespace f4m_142b70870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70870()
{
}
}   // namespace f4m_142b70870

// @f4 0x142b70880
namespace f4m_142b70880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70880()
{
}
}   // namespace f4m_142b70880

// @f4 0x142b70890
namespace f4m_142b70890 {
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
void DestroyNiPtrArray_142b70890() {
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
}   // namespace f4m_142b70890

// @f4 0x142b708f0
namespace f4m_142b708f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b708f0()
{
}
}   // namespace f4m_142b708f0

// @f4 0x142b70900
namespace f4m_142b70900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70900()
{
}
}   // namespace f4m_142b70900

// @f4 0x142b70950
namespace f4m_142b70950 {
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
void DestroyNiPtrArray_142b70950() {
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
}   // namespace f4m_142b70950

// @f4 0x142b709d0
namespace f4m_142b709d0 {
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
void DestroyNiPtrArray_142b709d0() {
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
}   // namespace f4m_142b709d0

// @f4 0x142b70a30
namespace f4m_142b70a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70a30()
{
}
}   // namespace f4m_142b70a30

// @f4 0x142b70a40
namespace f4m_142b70a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70a40()
{
}
}   // namespace f4m_142b70a40

// @f4 0x142b70a50
namespace f4m_142b70a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70a50()
{
}
}   // namespace f4m_142b70a50

// @f4 0x142b70a60
namespace f4m_142b70a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70a60()
{
}
}   // namespace f4m_142b70a60

// @f4 0x142b70a70
namespace f4m_142b70a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70a70()
{
}
}   // namespace f4m_142b70a70

// @f4 0x142b70ac0
namespace f4m_142b70ac0 {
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
void DestroyNiPtrArray_142b70ac0() {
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
}   // namespace f4m_142b70ac0

// @f4 0x142b70b20
namespace f4m_142b70b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70b20()
{
}
}   // namespace f4m_142b70b20

// @f4 0x142b70b30
namespace f4m_142b70b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70b30()
{
}
}   // namespace f4m_142b70b30

// @f4 0x142b70b40
namespace f4m_142b70b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70b40()
{
}
}   // namespace f4m_142b70b40

// @f4 0x142b70b50
namespace f4m_142b70b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70b50()
{
}
}   // namespace f4m_142b70b50

// @f4 0x142b70b60
namespace f4m_142b70b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b70b60()
{
}
}   // namespace f4m_142b70b60

// @f4 0x142b70b70
namespace f4m_142b70b70 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "fDaytimeColorExtension" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143718bf8;

void SettingDestructor_fDaytimeColorExtension()
{
    DAT_143718bf8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143718bf8);

    FUN_141c91ef0(&DAT_143718bf8);
}
}   // namespace f4m_142b70b70

// @f4 0x142b70bb0
namespace f4m_142b70bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143718c60;
void FUN_140173ae0(void *object);

void FUN_142b70bb0() { FUN_140173ae0(&DAT_143718c60); }
}   // namespace f4m_142b70bb0

// @f4 0x142b70bc0
namespace f4m_142b70bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db9b0;
void FUN_1402d1cf0(void *object);

void FUN_142b70bc0() { FUN_1402d1cf0(&DAT_1459db9b0); }
}   // namespace f4m_142b70bc0

// @f4 0x142b70c50
namespace f4m_142b70c50 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "bPrecipitationOcclusion:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143718f40;

void SettingDestructor_bPrecipitationOcclusion_Display()
{
    DAT_143718f40 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_143718f40);

    FUN_141c91ef0(&DAT_143718f40);
}
}   // namespace f4m_142b70c50
