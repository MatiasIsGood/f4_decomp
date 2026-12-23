// src/f4staging/f4blk_142b60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x142b6d070
namespace f4m_142b6d070 {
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
void DestroyNiPtrArray_142b6d070() {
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
}   // namespace f4m_142b6d070

// @f4 0x142b6d100
namespace f4m_142b6d100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437119d0;
void FUN_140173ae0(void *object);

void FUN_142b6d100() { FUN_140173ae0(&DAT_1437119d0); }
}   // namespace f4m_142b6d100

// @f4 0x142b6d110
namespace f4m_142b6d110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d110()
{
}
}   // namespace f4m_142b6d110

// @f4 0x142b6d120
namespace f4m_142b6d120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d120()
{
}
}   // namespace f4m_142b6d120

// @f4 0x142b6d130
namespace f4m_142b6d130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d130()
{
}
}   // namespace f4m_142b6d130

// @f4 0x142b6d1b0
namespace f4m_142b6d1b0 {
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
void DestroyNiPtrArray_142b6d1b0() {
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
}   // namespace f4m_142b6d1b0

// @f4 0x142b6d240
namespace f4m_142b6d240 {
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
void FUN_142b6d240()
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
}   // namespace f4m_142b6d240

// @f4 0x142b6d2a0
namespace f4m_142b6d2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d2a0()
{
}
}   // namespace f4m_142b6d2a0

// @f4 0x142b6d2b0
namespace f4m_142b6d2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d2b0()
{
}
}   // namespace f4m_142b6d2b0

// @f4 0x142b6d2c0
namespace f4m_142b6d2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d2c0()
{
}
}   // namespace f4m_142b6d2c0

// @f4 0x142b6d2d0
namespace f4m_142b6d2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d2d0()
{
}
}   // namespace f4m_142b6d2d0

// @f4 0x142b6d3a0
namespace f4m_142b6d3a0 {
extern "C" void FUN_140569fa0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" uint8_t DAT_1459da588;

struct Entry_142b6d3a0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_142b6d3a0()
{
    Entry_142b6d3a0* entry = reinterpret_cast<Entry_142b6d3a0*>(&DAT_1459da588);
    int32_t count = 0x12;
    do {
        entry = reinterpret_cast<Entry_142b6d3a0*>(reinterpret_cast<uint8_t*>(entry) - 0x18);
        if (entry->data != nullptr) {
            FUN_140569fa0(entry, 0, entry->unk10);
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(entry));
            entry->unk10 = 0;
        }
        FUN_141b10fc0(&entry->unk10);
        FUN_141b11250(entry);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142b6d3a0

// @f4 0x142b6d410
namespace f4m_142b6d410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143713b70;
void FUN_140569a20(void *object);

void FUN_142b6d410() { FUN_140569a20(&DAT_143713b70); }
}   // namespace f4m_142b6d410

// @f4 0x142b6d460
namespace f4m_142b6d460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da588;
void FUN_141b41e60(void *object);

void FUN_142b6d460() { FUN_141b41e60(&DAT_1459da588); }
}   // namespace f4m_142b6d460

// @f4 0x142b6d470
namespace f4m_142b6d470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143713cb8;
void FUN_14056d6b0(void *object);

void FUN_142b6d470() { FUN_14056d6b0(&DAT_143713cb8); }
}   // namespace f4m_142b6d470

// @f4 0x142b6d4b0
namespace f4m_142b6d4b0 {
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
void DestroyNiPtrArray_142b6d4b0() {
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
}   // namespace f4m_142b6d4b0

// @f4 0x142b6d550
namespace f4m_142b6d550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da5d0;
void FUN_1402d1cf0(void *object);

void FUN_142b6d550() { FUN_1402d1cf0(&DAT_1459da5d0); }
}   // namespace f4m_142b6d550

// @f4 0x142b6d590
namespace f4m_142b6d590 {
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
void DestroyNiPtrArray_142b6d590() {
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
}   // namespace f4m_142b6d590

// @f4 0x142b6d5f0
namespace f4m_142b6d5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d5f0()
{
}
}   // namespace f4m_142b6d5f0

// @f4 0x142b6d600
namespace f4m_142b6d600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d600()
{
}
}   // namespace f4m_142b6d600

// @f4 0x142b6d610
namespace f4m_142b6d610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d610()
{
}
}   // namespace f4m_142b6d610

// @f4 0x142b6d620
namespace f4m_142b6d620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d620()
{
}
}   // namespace f4m_142b6d620

// @f4 0x142b6d630
namespace f4m_142b6d630 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140573680(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459da6b8;
extern ElementArray DAT_1459da6a0;
extern ElementArray DAT_1459da688;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140573680(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b6d630() {
    DestroyArray(&DAT_1459da6b8);
    DestroyArray(&DAT_1459da6a0);
    DestroyArray(&DAT_1459da688);
}
}   // namespace f4m_142b6d630

// @f4 0x142b6d750
namespace f4m_142b6d750 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> DAT_1459da658;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142b6d750()
{
    DAT_1459da658.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142b6d750

// @f4 0x142b6d780
namespace f4m_142b6d780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da6f0;
void FUN_141b41e60(void *object);

void FUN_142b6d780() { FUN_141b41e60(&DAT_1459da6f0); }
}   // namespace f4m_142b6d780

// @f4 0x142b6d790
namespace f4m_142b6d790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da6e0;
void FUN_141b41e60(void *object);

void FUN_142b6d790() { FUN_141b41e60(&DAT_1459da6e0); }
}   // namespace f4m_142b6d790

// @f4 0x142b6d7a0
namespace f4m_142b6d7a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_143713f10;

void FUN_142b6d7a0()
{
    DAT_143713f10 = &DAT_142c4df38;
}
}   // namespace f4m_142b6d7a0

// @f4 0x142b6d7b0
namespace f4m_142b6d7b0 {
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
void DestroyNiPtrArray_142b6d7b0() {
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
}   // namespace f4m_142b6d7b0

// @f4 0x142b6d810
namespace f4m_142b6d810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d810()
{
}
}   // namespace f4m_142b6d810

// @f4 0x142b6d820
namespace f4m_142b6d820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d820()
{
}
}   // namespace f4m_142b6d820

// @f4 0x142b6d830
namespace f4m_142b6d830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d830()
{
}
}   // namespace f4m_142b6d830

// @f4 0x142b6d840
namespace f4m_142b6d840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d840()
{
}
}   // namespace f4m_142b6d840

// @f4 0x142b6d850
namespace f4m_142b6d850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da720;
void FUN_141b41e60(void *object);

void FUN_142b6d850() { FUN_141b41e60(&DAT_1459da720); }
}   // namespace f4m_142b6d850

// @f4 0x142b6d860
namespace f4m_142b6d860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da740;
void FUN_141b41e60(void *object);

void FUN_142b6d860() { FUN_141b41e60(&DAT_1459da740); }
}   // namespace f4m_142b6d860

// @f4 0x142b6d870
namespace f4m_142b6d870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da728;
void FUN_141b41e60(void *object);

void FUN_142b6d870() { FUN_141b41e60(&DAT_1459da728); }
}   // namespace f4m_142b6d870

// @f4 0x142b6d880
namespace f4m_142b6d880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da738;
void FUN_141b41e60(void *object);

void FUN_142b6d880() { FUN_141b41e60(&DAT_1459da738); }
}   // namespace f4m_142b6d880

// @f4 0x142b6d890
namespace f4m_142b6d890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da730;
void FUN_141b41e60(void *object);

void FUN_142b6d890() { FUN_141b41e60(&DAT_1459da730); }
}   // namespace f4m_142b6d890

// @f4 0x142b6d8a0
namespace f4m_142b6d8a0 {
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
void FUN_142b6d8a0()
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
}   // namespace f4m_142b6d8a0

// @f4 0x142b6d900
namespace f4m_142b6d900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d900()
{
}
}   // namespace f4m_142b6d900

// @f4 0x142b6d910
namespace f4m_142b6d910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d910()
{
}
}   // namespace f4m_142b6d910

// @f4 0x142b6d920
namespace f4m_142b6d920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6d920()
{
}
}   // namespace f4m_142b6d920

// @f4 0x142b6d930
namespace f4m_142b6d930 {
// A BSTArray laid out as its heap block followed by the array base.
struct StaticArray142b6d930 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern StaticArray142b6d930 DAT_1459da7b8;
extern StaticArray142b6d930 DAT_1459da7d0;
extern StaticArray142b6d930 DAT_1459da7e8;

void FUN_140579270(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

inline void DestroyArray(StaticArray142b6d930& array)
{
    if (array.allocator.data) {
        FUN_140579270(&array.allocator, 0, array.base.size);
        array.allocator.Deallocate();
        array.base.size = 0;
    }
    FUN_141b10fc0(&array.base);
    FUN_141b11250(&array.allocator);
}

// Exit-time cleanup of the three static arrays, last one first.
void FUN_142b6d930()
{
    DestroyArray(DAT_1459da7e8);
    DestroyArray(DAT_1459da7d0);
    DestroyArray(DAT_1459da7b8);
}
}   // namespace f4m_142b6d930

// @f4 0x142b6da60
namespace f4m_142b6da60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714198;
void FUN_140582f50(void *object);

void FUN_142b6da60() { FUN_140582f50(&DAT_143714198); }
}   // namespace f4m_142b6da60

// @f4 0x142b6da70
namespace f4m_142b6da70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714288;
void FUN_140582d10(void *object);

void FUN_142b6da70() { FUN_140582d10(&DAT_143714288); }
}   // namespace f4m_142b6da70

// @f4 0x142b6da80
namespace f4m_142b6da80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437141f8;
void FUN_140582a10(void *object);

void FUN_142b6da80() { FUN_140582a10(&DAT_1437141f8); }
}   // namespace f4m_142b6da80

// @f4 0x142b6da90
namespace f4m_142b6da90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714138;
void FUN_1405827d0(void *object);

void FUN_142b6da90() { FUN_1405827d0(&DAT_143714138); }
}   // namespace f4m_142b6da90

// @f4 0x142b6daa0
namespace f4m_142b6daa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714258;
void FUN_140582c50(void *object);

void FUN_142b6daa0() { FUN_140582c50(&DAT_143714258); }
}   // namespace f4m_142b6daa0

// @f4 0x142b6dab0
namespace f4m_142b6dab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437142e8;
void FUN_140582b90(void *object);

void FUN_142b6dab0() { FUN_140582b90(&DAT_1437142e8); }
}   // namespace f4m_142b6dab0

// @f4 0x142b6dac0
namespace f4m_142b6dac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714168;
void FUN_140582890(void *object);

void FUN_142b6dac0() { FUN_140582890(&DAT_143714168); }
}   // namespace f4m_142b6dac0

// @f4 0x142b6dad0
namespace f4m_142b6dad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437142b8;
void FUN_140582dd0(void *object);

void FUN_142b6dad0() { FUN_140582dd0(&DAT_1437142b8); }
}   // namespace f4m_142b6dad0

// @f4 0x142b6dae0
namespace f4m_142b6dae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714228;
void FUN_140582ad0(void *object);

void FUN_142b6dae0() { FUN_140582ad0(&DAT_143714228); }
}   // namespace f4m_142b6dae0

// @f4 0x142b6daf0
namespace f4m_142b6daf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437141c8;
void FUN_140582950(void *object);

void FUN_142b6daf0() { FUN_140582950(&DAT_1437141c8); }
}   // namespace f4m_142b6daf0

// @f4 0x142b6db00
namespace f4m_142b6db00 {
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
void FUN_142b6db00()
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
}   // namespace f4m_142b6db00

// @f4 0x142b6db60
namespace f4m_142b6db60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6db60()
{
}
}   // namespace f4m_142b6db60

// @f4 0x142b6db70
namespace f4m_142b6db70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6db70()
{
}
}   // namespace f4m_142b6db70

// @f4 0x142b6db80
namespace f4m_142b6db80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6db80()
{
}
}   // namespace f4m_142b6db80

// @f4 0x142b6db90
namespace f4m_142b6db90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6db90()
{
}
}   // namespace f4m_142b6db90

// @f4 0x142b6dba0
namespace f4m_142b6dba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dba0()
{
}
}   // namespace f4m_142b6dba0

// @f4 0x142b6dbb0
namespace f4m_142b6dbb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dbb0()
{
}
}   // namespace f4m_142b6dbb0

// @f4 0x142b6dbc0
namespace f4m_142b6dbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da838;
void FUN_141b41e60(void *object);

void FUN_142b6dbc0() { FUN_141b41e60(&DAT_1459da838); }
}   // namespace f4m_142b6dbc0

// @f4 0x142b6dbd0
namespace f4m_142b6dbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714350;
void FUN_140583010(void *object);

void FUN_142b6dbd0() { FUN_140583010(&DAT_143714350); }
}   // namespace f4m_142b6dbd0

// @f4 0x142b6dbe0
namespace f4m_142b6dbe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714380;
void FUN_140582e90(void *object);

void FUN_142b6dbe0() { FUN_140582e90(&DAT_143714380); }
}   // namespace f4m_142b6dbe0

// @f4 0x142b6dbf0
namespace f4m_142b6dbf0 {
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
void DestroyNiPtrArray_142b6dbf0() {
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
}   // namespace f4m_142b6dbf0

// @f4 0x142b6dc50
namespace f4m_142b6dc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dc50()
{
}
}   // namespace f4m_142b6dc50

// @f4 0x142b6dc60
namespace f4m_142b6dc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dc60()
{
}
}   // namespace f4m_142b6dc60

// @f4 0x142b6dc70
namespace f4m_142b6dc70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dc70()
{
}
}   // namespace f4m_142b6dc70

// @f4 0x142b6dc80
namespace f4m_142b6dc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437144f8;
void FUN_140589a40(void *object);

void FUN_142b6dc80() { FUN_140589a40(&DAT_1437144f8); }
}   // namespace f4m_142b6dc80

// @f4 0x142b6dcc0
namespace f4m_142b6dcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437146f0;
void FUN_140594620(void *object);

void FUN_142b6dcc0() { FUN_140594620(&DAT_1437146f0); }
}   // namespace f4m_142b6dcc0

// @f4 0x142b6dcd0
namespace f4m_142b6dcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714720;
void FUN_1405946e0(void *object);

void FUN_142b6dcd0() { FUN_1405946e0(&DAT_143714720); }
}   // namespace f4m_142b6dcd0

// @f4 0x142b6dce0
namespace f4m_142b6dce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714660;
void FUN_140594560(void *object);

void FUN_142b6dce0() { FUN_140594560(&DAT_143714660); }
}   // namespace f4m_142b6dce0

// @f4 0x142b6dcf0
namespace f4m_142b6dcf0 {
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
void DestroyNiPtrArray_142b6dcf0() {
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
}   // namespace f4m_142b6dcf0

// @f4 0x142b6dd50
namespace f4m_142b6dd50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dd50()
{
}
}   // namespace f4m_142b6dd50

// @f4 0x142b6dd60
namespace f4m_142b6dd60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dd60()
{
}
}   // namespace f4m_142b6dd60

// @f4 0x142b6dd70
namespace f4m_142b6dd70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dd70()
{
}
}   // namespace f4m_142b6dd70

// @f4 0x142b6dd80
namespace f4m_142b6dd80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dd80()
{
}
}   // namespace f4m_142b6dd80

// @f4 0x142b6dd90
namespace f4m_142b6dd90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dd90()
{
}
}   // namespace f4m_142b6dd90

// @f4 0x142b6dda0
namespace f4m_142b6dda0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dda0()
{
}
}   // namespace f4m_142b6dda0

// @f4 0x142b6ddb0
namespace f4m_142b6ddb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714690;
void FUN_140594560(void *object);

void FUN_142b6ddb0() { FUN_140594560(&DAT_143714690); }
}   // namespace f4m_142b6ddb0

// @f4 0x142b6ddc0
namespace f4m_142b6ddc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437146c0;
void FUN_140594560(void *object);

void FUN_142b6ddc0() { FUN_140594560(&DAT_1437146c0); }
}   // namespace f4m_142b6ddc0

// @f4 0x142b6ddd0
namespace f4m_142b6ddd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da8e0;
void FUN_141b41e60(void *object);

void FUN_142b6ddd0() { FUN_141b41e60(&DAT_1459da8e0); }
}   // namespace f4m_142b6ddd0

// @f4 0x142b6de10
namespace f4m_142b6de10 {
extern unsigned char DAT_142cb7420[];
extern void* DAT_1459da8f0;

void FUN_140434490(void* object);
void FUN_140434360(void* object);

void FUN_142b6de10()
{
    DAT_1459da8f0 = DAT_142cb7420;
    FUN_140434490(&DAT_1459da8f0);
    FUN_140434360(&DAT_1459da8f0);
}
}   // namespace f4m_142b6de10

// @f4 0x142b6de40
namespace f4m_142b6de40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6de40()
{
}
}   // namespace f4m_142b6de40

// @f4 0x142b6de50
namespace f4m_142b6de50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6de50()
{
}
}   // namespace f4m_142b6de50

// @f4 0x142b6de60
namespace f4m_142b6de60 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void FUN_142b6de60()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142b6de60

// @f4 0x142b6dec0
namespace f4m_142b6dec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dec0()
{
}
}   // namespace f4m_142b6dec0

// @f4 0x142b6ded0
namespace f4m_142b6ded0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6ded0()
{
}
}   // namespace f4m_142b6ded0

// @f4 0x142b6dee0
namespace f4m_142b6dee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dee0()
{
}
}   // namespace f4m_142b6dee0

// @f4 0x142b6def0
namespace f4m_142b6def0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6def0()
{
}
}   // namespace f4m_142b6def0

// @f4 0x142b6df00
namespace f4m_142b6df00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714980;
void FUN_14059ae90(void *object);

void FUN_142b6df00() { FUN_14059ae90(&DAT_143714980); }
}   // namespace f4m_142b6df00

// @f4 0x142b6df10
namespace f4m_142b6df10 {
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
void FUN_142b6df10()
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
}   // namespace f4m_142b6df10

// @f4 0x142b6df70
namespace f4m_142b6df70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6df70()
{
}
}   // namespace f4m_142b6df70

// @f4 0x142b6df80
namespace f4m_142b6df80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6df80()
{
}
}   // namespace f4m_142b6df80

// @f4 0x142b6df90
namespace f4m_142b6df90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6df90()
{
}
}   // namespace f4m_142b6df90

// @f4 0x142b6dfa0
namespace f4m_142b6dfa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dfa0()
{
}
}   // namespace f4m_142b6dfa0

// @f4 0x142b6dfb0
namespace f4m_142b6dfb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dfb0()
{
}
}   // namespace f4m_142b6dfb0

// @f4 0x142b6dfc0
namespace f4m_142b6dfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6dfc0()
{
}
}   // namespace f4m_142b6dfc0

// @f4 0x142b6dfd0
namespace f4m_142b6dfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daa30;
void FUN_141b41e60(void *object);

void FUN_142b6dfd0() { FUN_141b41e60(&DAT_1459daa30); }
}   // namespace f4m_142b6dfd0

// @f4 0x142b6dfe0
namespace f4m_142b6dfe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714aa8;
void FUN_14059df10(void *object);

void FUN_142b6dfe0() { FUN_14059df10(&DAT_143714aa8); }
}   // namespace f4m_142b6dfe0

// @f4 0x142b6dff0
namespace f4m_142b6dff0 {
extern unsigned char DAT_142cb7c48[];
extern void* DAT_1459daa40;

void FUN_140434490(void* object);
void FUN_140434360(void* object);

void FUN_142b6dff0()
{
    DAT_1459daa40 = DAT_142cb7c48;
    FUN_140434490(&DAT_1459daa40);
    FUN_140434360(&DAT_1459daa40);
}
}   // namespace f4m_142b6dff0
