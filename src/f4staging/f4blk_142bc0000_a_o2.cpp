// src/f4staging/f4blk_142bc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bca020
namespace f4m_142bca020 {
struct FixedStringHandle_142bca020;
void FUN_141b41e60(FixedStringHandle_142bca020* str);

extern uint8_t DAT_145a626e8;

void FUN_142bca020()
{
    char* cursor = (char*)&DAT_145a626e8;
    int i = 0xe;
    do {
        cursor -= 8;
        FUN_141b41e60((FixedStringHandle_142bca020*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bca020

// @f4 0x142bca060
namespace f4m_142bca060 {
class BSFixedString
{
public:
    void* m_data;
    ~BSFixedString();
};

extern BSFixedString DAT_145a62b58[];

// src: PC_PDB_2019 0x142bca060
void FUN_142bca060()
{
    BSFixedString* item = DAT_145a62b58;
    int remaining = 20;
    do
    {
        --item;
        item->~BSFixedString();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142bca060

// @f4 0x142bca0a0
namespace f4m_142bca0a0 {
struct FixedStringHandle_142bc9a90;

struct FixedStringHandle_142bca0a0;
void FUN_141b41e60(FixedStringHandle_142bc9a90*);

extern uint8_t DAT_145a62b88;

void FUN_142bca0a0()
{
    char* cursor = (char*)&DAT_145a62b88;
    int i = 5;
    do {
        cursor -= 8;
        FUN_141b41e60((FixedStringHandle_142bc9a90*)((FixedStringHandle_142bca0a0*)cursor));
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bca0a0

// @f4 0x142bca0e0
namespace f4m_142bca0e0 {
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
void DestroyNiPtrArray_142bca0e0() {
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
}   // namespace f4m_142bca0e0

// @f4 0x142bca270
namespace f4m_142bca270 {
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
void DestroyNiPtrArray_142bca270() {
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
}   // namespace f4m_142bca270

// @f4 0x142bca2d0
namespace f4m_142bca2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca2d0()
{
}
}   // namespace f4m_142bca2d0

// @f4 0x142bca2e0
namespace f4m_142bca2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca2e0()
{
}
}   // namespace f4m_142bca2e0

// @f4 0x142bca2f0
namespace f4m_142bca2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca2f0()
{
}
}   // namespace f4m_142bca2f0

// @f4 0x142bca300
namespace f4m_142bca300 {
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
void DestroyNiPtrArray_142bca300() {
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
}   // namespace f4m_142bca300

// @f4 0x142bca360
namespace f4m_142bca360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca360()
{
}
}   // namespace f4m_142bca360

// @f4 0x142bca370
namespace f4m_142bca370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca370()
{
}
}   // namespace f4m_142bca370

// @f4 0x142bca780
namespace f4m_142bca780 {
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
void DestroyNiPtrArray_142bca780() {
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
}   // namespace f4m_142bca780

// @f4 0x142bca800
namespace f4m_142bca800 {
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
void DestroyNiPtrArray_142bca800() {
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
}   // namespace f4m_142bca800

// @f4 0x142bca860
namespace f4m_142bca860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca860()
{
}
}   // namespace f4m_142bca860

// @f4 0x142bca870
namespace f4m_142bca870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca870()
{
}
}   // namespace f4m_142bca870

// @f4 0x142bca880
namespace f4m_142bca880 {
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
void DestroyNiPtrArray_142bca880() {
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
}   // namespace f4m_142bca880

// @f4 0x142bca8e0
namespace f4m_142bca8e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca8e0()
{
}
}   // namespace f4m_142bca8e0

// @f4 0x142bca8f0
namespace f4m_142bca8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca8f0()
{
}
}   // namespace f4m_142bca8f0

// @f4 0x142bca900
namespace f4m_142bca900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca900()
{
}
}   // namespace f4m_142bca900

// @f4 0x142bca910
namespace f4m_142bca910 {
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
void FUN_142bca910()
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
}   // namespace f4m_142bca910

// @f4 0x142bca970
namespace f4m_142bca970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca970()
{
}
}   // namespace f4m_142bca970

// @f4 0x142bca980
namespace f4m_142bca980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca980()
{
}
}   // namespace f4m_142bca980

// @f4 0x142bca990
namespace f4m_142bca990 {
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
void DestroyNiPtrArray_142bca990() {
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
}   // namespace f4m_142bca990

// @f4 0x142bca9f0
namespace f4m_142bca9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bca9f0()
{
}
}   // namespace f4m_142bca9f0

// @f4 0x142bcaa00
namespace f4m_142bcaa00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcaa00()
{
}
}   // namespace f4m_142bcaa00

// @f4 0x142bcaa10
namespace f4m_142bcaa10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcaa10()
{
}
}   // namespace f4m_142bcaa10

// @f4 0x142bcaa20
namespace f4m_142bcaa20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65830;
void FUN_141b41e60(void *object);

void FUN_142bcaa20() { FUN_141b41e60(&DAT_145a65830); }
}   // namespace f4m_142bcaa20

// @f4 0x142bcaa30
namespace f4m_142bcaa30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65840;
void FUN_141b41e60(void *object);

void FUN_142bcaa30() { FUN_141b41e60(&DAT_145a65840); }
}   // namespace f4m_142bcaa30

// @f4 0x142bcaa40
namespace f4m_142bcaa40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65850;
void FUN_141b41e60(void *object);

void FUN_142bcaa40() { FUN_141b41e60(&DAT_145a65850); }
}   // namespace f4m_142bcaa40

// @f4 0x142bcaa90
namespace f4m_142bcaa90 {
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
void DestroyNiPtrArray_142bcaa90() {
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
}   // namespace f4m_142bcaa90

// @f4 0x142bcaaf0
namespace f4m_142bcaaf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcaaf0()
{
}
}   // namespace f4m_142bcaaf0

// @f4 0x142bcab00
namespace f4m_142bcab00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcab00()
{
}
}   // namespace f4m_142bcab00

// @f4 0x142bcab10
namespace f4m_142bcab10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcab10()
{
}
}   // namespace f4m_142bcab10

// @f4 0x142bcab20
namespace f4m_142bcab20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcab20()
{
}
}   // namespace f4m_142bcab20

// @f4 0x142bcab30
namespace f4m_142bcab30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcab30()
{
}
}   // namespace f4m_142bcab30

// @f4 0x142bcab40
namespace f4m_142bcab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcab40()
{
}
}   // namespace f4m_142bcab40

// @f4 0x142bcab50
namespace f4m_142bcab50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ad0;
void FUN_141b41e60(void *object);

void FUN_142bcab50() { FUN_141b41e60(&DAT_145a65ad0); }
}   // namespace f4m_142bcab50

// @f4 0x142bcab60
namespace f4m_142bcab60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ae0;
void FUN_141b41e60(void *object);

void FUN_142bcab60() { FUN_141b41e60(&DAT_145a65ae0); }
}   // namespace f4m_142bcab60

// @f4 0x142bcab70
namespace f4m_142bcab70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ab0;
void FUN_141b41e60(void *object);

void FUN_142bcab70() { FUN_141b41e60(&DAT_145a65ab0); }
}   // namespace f4m_142bcab70

// @f4 0x142bcab80
namespace f4m_142bcab80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65af0;
void FUN_141b41e60(void *object);

void FUN_142bcab80() { FUN_141b41e60(&DAT_145a65af0); }
}   // namespace f4m_142bcab80

// @f4 0x142bcab90
namespace f4m_142bcab90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ac0;
void FUN_141b41e60(void *object);

void FUN_142bcab90() { FUN_141b41e60(&DAT_145a65ac0); }
}   // namespace f4m_142bcab90

// @f4 0x142bcaba0
namespace f4m_142bcaba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65a80;
void FUN_141b427e0(void *object);

void FUN_142bcaba0() { FUN_141b427e0(&DAT_145a65a80); }
}   // namespace f4m_142bcaba0

// @f4 0x142bcabb0
namespace f4m_142bcabb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65a68;
void FUN_141b427e0(void *object);

void FUN_142bcabb0() { FUN_141b427e0(&DAT_145a65a68); }
}   // namespace f4m_142bcabb0

// @f4 0x142bcabc0
namespace f4m_142bcabc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65a88;
void FUN_141b427e0(void *object);

void FUN_142bcabc0() { FUN_141b427e0(&DAT_145a65a88); }
}   // namespace f4m_142bcabc0

// @f4 0x142bcabd0
namespace f4m_142bcabd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65a60;
void FUN_141b427e0(void *object);

void FUN_142bcabd0() { FUN_141b427e0(&DAT_145a65a60); }
}   // namespace f4m_142bcabd0

// @f4 0x142bcabe0
namespace f4m_142bcabe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65a70;
void FUN_141b427e0(void *object);

void FUN_142bcabe0() { FUN_141b427e0(&DAT_145a65a70); }
}   // namespace f4m_142bcabe0

// @f4 0x142bcac30
namespace f4m_142bcac30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65a78;
void FUN_141b427e0(void *object);

void FUN_142bcac30() { FUN_141b427e0(&DAT_145a65a78); }
}   // namespace f4m_142bcac30

// @f4 0x142bcac40
namespace f4m_142bcac40 {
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
void DestroyNiPtrArray_142bcac40() {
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
}   // namespace f4m_142bcac40

// @f4 0x142bcad40
namespace f4m_142bcad40 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void FUN_142bcad40()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142bcad40

// @f4 0x142bcaf80
namespace f4m_142bcaf80 {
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
void FUN_142bcaf80()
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
}   // namespace f4m_142bcaf80

// @f4 0x142bcafe0
namespace f4m_142bcafe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcafe0()
{
}
}   // namespace f4m_142bcafe0

// @f4 0x142bcaff0
namespace f4m_142bcaff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcaff0()
{
}
}   // namespace f4m_142bcaff0
