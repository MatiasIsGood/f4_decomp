// src/f4staging/f4blk_142bc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bc4030
namespace f4m_142bc4030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145a59198;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
uint32_t FUN_141b22460(void*);

void FUN_142bc4030()
{
    void* value = DAT_145a59198;
    if (value != 0) {
        if (FUN_141b22460(value) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142bc4030

// @f4 0x142bc4090
namespace f4m_142bc4090 {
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
void DestroyNiPtrArray_142bc4090() {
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
}   // namespace f4m_142bc4090

// @f4 0x142bc40f0
namespace f4m_142bc40f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc40f0()
{
}
}   // namespace f4m_142bc40f0

// @f4 0x142bc4100
namespace f4m_142bc4100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4100()
{
}
}   // namespace f4m_142bc4100

// @f4 0x142bc4110
namespace f4m_142bc4110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4110()
{
}
}   // namespace f4m_142bc4110

// @f4 0x142bc4120
namespace f4m_142bc4120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4120()
{
}
}   // namespace f4m_142bc4120

// @f4 0x142bc42b0
namespace f4m_142bc42b0 {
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
void DestroyNiPtrArray_142bc42b0() {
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
}   // namespace f4m_142bc42b0

// @f4 0x142bc4310
namespace f4m_142bc4310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4310()
{
}
}   // namespace f4m_142bc4310

// @f4 0x142bc4320
namespace f4m_142bc4320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4320()
{
}
}   // namespace f4m_142bc4320

// @f4 0x142bc4330
namespace f4m_142bc4330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4330()
{
}
}   // namespace f4m_142bc4330

// @f4 0x142bc4340
namespace f4m_142bc4340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4340()
{
}
}   // namespace f4m_142bc4340

// @f4 0x142bc4350
namespace f4m_142bc4350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4350()
{
}
}   // namespace f4m_142bc4350

// @f4 0x142bc4360
namespace f4m_142bc4360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4360()
{
}
}   // namespace f4m_142bc4360

// @f4 0x142bc4370
namespace f4m_142bc4370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4370()
{
}
}   // namespace f4m_142bc4370

// @f4 0x142bc4380
namespace f4m_142bc4380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4380()
{
}
}   // namespace f4m_142bc4380

// @f4 0x142bc4390
namespace f4m_142bc4390 {
struct RefObject_142bc4390
{
    virtual ~RefObject_142bc4390();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bc4390* DAT_145a592e8;

void FUN_142bc4390()
{
    RefObject_142bc4390* object = DAT_145a592e8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bc4390

// @f4 0x142bc46f0
namespace f4m_142bc46f0 {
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
void FUN_142bc46f0()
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
}   // namespace f4m_142bc46f0

// @f4 0x142bc4750
namespace f4m_142bc4750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4750()
{
}
}   // namespace f4m_142bc4750

// @f4 0x142bc4760
namespace f4m_142bc4760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4760()
{
}
}   // namespace f4m_142bc4760

// @f4 0x142bc4770
namespace f4m_142bc4770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4770()
{
}
}   // namespace f4m_142bc4770

// @f4 0x142bc4780
namespace f4m_142bc4780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4780()
{
}
}   // namespace f4m_142bc4780

// @f4 0x142bc4b10
namespace f4m_142bc4b10 {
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
void DestroyNiPtrArray_142bc4b10() {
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
}   // namespace f4m_142bc4b10

// @f4 0x142bc4b70
namespace f4m_142bc4b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4b70()
{
}
}   // namespace f4m_142bc4b70

// @f4 0x142bc4b80
namespace f4m_142bc4b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4b80()
{
}
}   // namespace f4m_142bc4b80

// @f4 0x142bc4b90
namespace f4m_142bc4b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4b90()
{
}
}   // namespace f4m_142bc4b90

// @f4 0x142bc4ba0
namespace f4m_142bc4ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4ba0()
{
}
}   // namespace f4m_142bc4ba0

// @f4 0x142bc4bb0
namespace f4m_142bc4bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4bb0()
{
}
}   // namespace f4m_142bc4bb0

// @f4 0x142bc4bc0
namespace f4m_142bc4bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4bc0()
{
}
}   // namespace f4m_142bc4bc0

// @f4 0x142bc4d10
namespace f4m_142bc4d10 {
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
void DestroyNiPtrArray_142bc4d10() {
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
}   // namespace f4m_142bc4d10

// @f4 0x142bc4d70
namespace f4m_142bc4d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4d70()
{
}
}   // namespace f4m_142bc4d70

// @f4 0x142bc4d80
namespace f4m_142bc4d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4d80()
{
}
}   // namespace f4m_142bc4d80

// @f4 0x142bc4d90
namespace f4m_142bc4d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4d90()
{
}
}   // namespace f4m_142bc4d90

// @f4 0x142bc4da0
namespace f4m_142bc4da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4da0()
{
}
}   // namespace f4m_142bc4da0

// @f4 0x142bc4db0
namespace f4m_142bc4db0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc4db0()
{
}
}   // namespace f4m_142bc4db0

// @f4 0x142bc4dc0
namespace f4m_142bc4dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59440;
void FUN_1410c9550(void *object);

void FUN_142bc4dc0() { FUN_1410c9550(&DAT_145a59440); }
}   // namespace f4m_142bc4dc0

// @f4 0x142bc4dd0
namespace f4m_142bc4dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59428;
void FUN_1410c9550(void *object);

void FUN_142bc4dd0() { FUN_1410c9550(&DAT_145a59428); }
}   // namespace f4m_142bc4dd0

// @f4 0x142bc4de0
namespace f4m_142bc4de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a59418;
void FUN_141b41e60(void *object);

void FUN_142bc4de0() { FUN_141b41e60(&DAT_145a59418); }
}   // namespace f4m_142bc4de0

// @f4 0x142bc4df0
namespace f4m_142bc4df0 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145a59460;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bc4df0()
{
    DAT_145a59460.~CreatorRegistrations();
}
}   // namespace f4m_142bc4df0

// @f4 0x142bc4e30
namespace f4m_142bc4e30 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145a59490;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bc4e30()
{
    DAT_145a59490.~CreatorRegistrations();
}
}   // namespace f4m_142bc4e30

// @f4 0x142bc4e70
namespace f4m_142bc4e70 {
// A hash map that keeps its entries in the object itself.
struct StaticHashMap;
void FUN_140861cf0(StaticHashMap* map);
extern StaticHashMap DAT_145a595d8;

// Exit-time destructor of a global hash map: calls its destructor.
void FUN_142bc4e70()
{
    FUN_140861cf0(&DAT_145a595d8);
}
}   // namespace f4m_142bc4e70

// @f4 0x142bc4e80
namespace f4m_142bc4e80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5c7d8;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bc4e80()
{
    if (DAT_145a5c7d8.heap.data) {
        FUN_14086eb80(&DAT_145a5c7d8, 0, DAT_145a5c7d8.base.size);
        DAT_145a5c7d8.heap.Deallocate();
        DAT_145a5c7d8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a5c7d8.base);
    FUN_141b11250(&DAT_145a5c7d8.heap);
}
}   // namespace f4m_142bc4e80

// @f4 0x142bc4ee0
namespace f4m_142bc4ee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a59458;

void FUN_142bc4ee0()
{
    DAT_145a59458 = &DAT_142d096b8;
}
}   // namespace f4m_142bc4ee0

// @f4 0x142bc4ef0
namespace f4m_142bc4ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c7a8;
void FUN_141b41e60(void *object);

void FUN_142bc4ef0() { FUN_141b41e60(&DAT_145a5c7a8); }
}   // namespace f4m_142bc4ef0

// @f4 0x142bc4f00
namespace f4m_142bc4f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c798;
void FUN_141b41e60(void *object);

void FUN_142bc4f00() { FUN_141b41e60(&DAT_145a5c798); }
}   // namespace f4m_142bc4f00

// @f4 0x142bc4f10
namespace f4m_142bc4f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c788;
void FUN_141b41e60(void *object);

void FUN_142bc4f10() { FUN_141b41e60(&DAT_145a5c788); }
}   // namespace f4m_142bc4f10

// @f4 0x142bc4f20
namespace f4m_142bc4f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c778;
void FUN_141b41e60(void *object);

void FUN_142bc4f20() { FUN_141b41e60(&DAT_145a5c778); }
}   // namespace f4m_142bc4f20

// @f4 0x142bc4f30
namespace f4m_142bc4f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c690;
void FUN_141b41e60(void *object);

void FUN_142bc4f30() { FUN_141b41e60(&DAT_145a5c690); }
}   // namespace f4m_142bc4f30

// @f4 0x142bc4f40
namespace f4m_142bc4f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c650;
void FUN_141b41e60(void *object);

void FUN_142bc4f40() { FUN_141b41e60(&DAT_145a5c650); }
}   // namespace f4m_142bc4f40

// @f4 0x142bc4f50
namespace f4m_142bc4f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c730;
void FUN_141b41e60(void *object);

void FUN_142bc4f50() { FUN_141b41e60(&DAT_145a5c730); }
}   // namespace f4m_142bc4f50

// @f4 0x142bc4f60
namespace f4m_142bc4f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6d0;
void FUN_141b41e60(void *object);

void FUN_142bc4f60() { FUN_141b41e60(&DAT_145a5c6d0); }
}   // namespace f4m_142bc4f60

// @f4 0x142bc4f70
namespace f4m_142bc4f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c610;
void FUN_141b41e60(void *object);

void FUN_142bc4f70() { FUN_141b41e60(&DAT_145a5c610); }
}   // namespace f4m_142bc4f70

// @f4 0x142bc4f80
namespace f4m_142bc4f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c670;
void FUN_141b41e60(void *object);

void FUN_142bc4f80() { FUN_141b41e60(&DAT_145a5c670); }
}   // namespace f4m_142bc4f80

// @f4 0x142bc4f90
namespace f4m_142bc4f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6f0;
void FUN_141b41e60(void *object);

void FUN_142bc4f90() { FUN_141b41e60(&DAT_145a5c6f0); }
}   // namespace f4m_142bc4f90

// @f4 0x142bc4fa0
namespace f4m_142bc4fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c630;
void FUN_141b41e60(void *object);

void FUN_142bc4fa0() { FUN_141b41e60(&DAT_145a5c630); }
}   // namespace f4m_142bc4fa0

// @f4 0x142bc4fb0
namespace f4m_142bc4fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c760;
void FUN_141b41e60(void *object);

void FUN_142bc4fb0() { FUN_141b41e60(&DAT_145a5c760); }
}   // namespace f4m_142bc4fb0

// @f4 0x142bc4fc0
namespace f4m_142bc4fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c6a0;
void FUN_141b41e60(void *object);

void FUN_142bc4fc0() { FUN_141b41e60(&DAT_145a5c6a0); }
}   // namespace f4m_142bc4fc0

// @f4 0x142bc4fd0
namespace f4m_142bc4fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c750;
void FUN_141b41e60(void *object);

void FUN_142bc4fd0() { FUN_141b41e60(&DAT_145a5c750); }
}   // namespace f4m_142bc4fd0

// @f4 0x142bc4fe0
namespace f4m_142bc4fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c740;
void FUN_141b41e60(void *object);

void FUN_142bc4fe0() { FUN_141b41e60(&DAT_145a5c740); }
}   // namespace f4m_142bc4fe0

// @f4 0x142bc4ff0
namespace f4m_142bc4ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5c660;
void FUN_141b41e60(void *object);

void FUN_142bc4ff0() { FUN_141b41e60(&DAT_145a5c660); }
}   // namespace f4m_142bc4ff0
