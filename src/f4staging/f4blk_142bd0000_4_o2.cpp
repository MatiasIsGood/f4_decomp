// src/f4staging/f4blk_142bd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bd4000
namespace f4m_142bd4000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4000()
{
}
}   // namespace f4m_142bd4000

// @f4 0x142bd4090
namespace f4m_142bd4090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69b20;
void FUN_141b41e60(void *object);

void FUN_142bd4090() { FUN_141b41e60(&DAT_145a69b20); }
}   // namespace f4m_142bd4090

// @f4 0x142bd40a0
namespace f4m_142bd40a0 {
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
void FUN_142bd40a0()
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
}   // namespace f4m_142bd40a0

// @f4 0x142bd4100
namespace f4m_142bd4100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4100()
{
}
}   // namespace f4m_142bd4100

// @f4 0x142bd4110
namespace f4m_142bd4110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4110()
{
}
}   // namespace f4m_142bd4110

// @f4 0x142bd4120
namespace f4m_142bd4120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4120()
{
}
}   // namespace f4m_142bd4120

// @f4 0x142bd4130
namespace f4m_142bd4130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69b68;
void FUN_141b41e60(void *object);

void FUN_142bd4130() { FUN_141b41e60(&DAT_145a69b68); }
}   // namespace f4m_142bd4130

// @f4 0x142bd4140
namespace f4m_142bd4140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69b60;
void FUN_141b41e60(void *object);

void FUN_142bd4140() { FUN_141b41e60(&DAT_145a69b60); }
}   // namespace f4m_142bd4140

// @f4 0x142bd4150
namespace f4m_142bd4150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69b50;
void FUN_141b41e60(void *object);

void FUN_142bd4150() { FUN_141b41e60(&DAT_145a69b50); }
}   // namespace f4m_142bd4150

// @f4 0x142bd4160
namespace f4m_142bd4160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69b58;
void FUN_141b41e60(void *object);

void FUN_142bd4160() { FUN_141b41e60(&DAT_145a69b58); }
}   // namespace f4m_142bd4160

// @f4 0x142bd4170
namespace f4m_142bd4170 {
extern void* DAT_143785ff0;
extern void* DAT_142d2c508[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_142bd4170()
{
	DAT_143785ff0 = DAT_142d2c508;
	FUN_140d3e590(&DAT_143785ff0);
	DAT_143785ff0 = DAT_142c4df38;
}
}   // namespace f4m_142bd4170

// @f4 0x142bd41b0
namespace f4m_142bd41b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c80;
void FUN_141b41e60(void *object);

void FUN_142bd41b0() { FUN_141b41e60(&DAT_145a69c80); }
}   // namespace f4m_142bd41b0

// @f4 0x142bd41c0
namespace f4m_142bd41c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c88;
void FUN_141b41e60(void *object);

void FUN_142bd41c0() { FUN_141b41e60(&DAT_145a69c88); }
}   // namespace f4m_142bd41c0

// @f4 0x142bd41d0
namespace f4m_142bd41d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c78;
void FUN_141b41e60(void *object);

void FUN_142bd41d0() { FUN_141b41e60(&DAT_145a69c78); }
}   // namespace f4m_142bd41d0

// @f4 0x142bd41e0
namespace f4m_142bd41e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c68;
void FUN_141b41e60(void *object);

void FUN_142bd41e0() { FUN_141b41e60(&DAT_145a69c68); }
}   // namespace f4m_142bd41e0

// @f4 0x142bd41f0
namespace f4m_142bd41f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c90;
void FUN_141b41e60(void *object);

void FUN_142bd41f0() { FUN_141b41e60(&DAT_145a69c90); }
}   // namespace f4m_142bd41f0

// @f4 0x142bd4200
namespace f4m_142bd4200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c70;
void FUN_141b41e60(void *object);

void FUN_142bd4200() { FUN_141b41e60(&DAT_145a69c70); }
}   // namespace f4m_142bd4200

// @f4 0x142bd4210
namespace f4m_142bd4210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c50;
void FUN_141b41e60(void *object);

void FUN_142bd4210() { FUN_141b41e60(&DAT_145a69c50); }
}   // namespace f4m_142bd4210

// @f4 0x142bd4220
namespace f4m_142bd4220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c58;
void FUN_141b41e60(void *object);

void FUN_142bd4220() { FUN_141b41e60(&DAT_145a69c58); }
}   // namespace f4m_142bd4220

// @f4 0x142bd4230
namespace f4m_142bd4230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c60;
void FUN_141b41e60(void *object);

void FUN_142bd4230() { FUN_141b41e60(&DAT_145a69c60); }
}   // namespace f4m_142bd4230

// @f4 0x142bd4240
namespace f4m_142bd4240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c48;
void FUN_141b41e60(void *object);

void FUN_142bd4240() { FUN_141b41e60(&DAT_145a69c48); }
}   // namespace f4m_142bd4240

// @f4 0x142bd4250
namespace f4m_142bd4250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c20;
void FUN_141b41e60(void *object);

void FUN_142bd4250() { FUN_141b41e60(&DAT_145a69c20); }
}   // namespace f4m_142bd4250

// @f4 0x142bd4260
namespace f4m_142bd4260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c40;
void FUN_141b41e60(void *object);

void FUN_142bd4260() { FUN_141b41e60(&DAT_145a69c40); }
}   // namespace f4m_142bd4260

// @f4 0x142bd4270
namespace f4m_142bd4270 {
struct HandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    uint32_t handle;
    HandleRefObject* object;
};

const int32_t handleCapacity = 0x200000;
extern HandleEntry DAT_1438cd030[handleCapacity];

void FUN_142bd4270()
{
    HandleEntry* entry = DAT_1438cd030 + handleCapacity;
    for (int32_t index = handleCapacity - 1; index >= 0; --index)
    {
        HandleRefObject* object = (--entry)->object;
        if (object)
            object->Release();
    }
}
}   // namespace f4m_142bd4270

// @f4 0x142bd42d0
namespace f4m_142bd42d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69bf0;
void FUN_141b41e60(void *object);

void FUN_142bd42d0() { FUN_141b41e60(&DAT_145a69bf0); }
}   // namespace f4m_142bd42d0

// @f4 0x142bd42e0
namespace f4m_142bd42e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c28;
void FUN_141b41e60(void *object);

void FUN_142bd42e0() { FUN_141b41e60(&DAT_145a69c28); }
}   // namespace f4m_142bd42e0

// @f4 0x142bd42f0
namespace f4m_142bd42f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c00;
void FUN_141b41e60(void *object);

void FUN_142bd42f0() { FUN_141b41e60(&DAT_145a69c00); }
}   // namespace f4m_142bd42f0

// @f4 0x142bd4300
namespace f4m_142bd4300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c10;
void FUN_141b41e60(void *object);

void FUN_142bd4300() { FUN_141b41e60(&DAT_145a69c10); }
}   // namespace f4m_142bd4300

// @f4 0x142bd4340
namespace f4m_142bd4340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c08;
void FUN_141b41e60(void *object);

void FUN_142bd4340() { FUN_141b41e60(&DAT_145a69c08); }
}   // namespace f4m_142bd4340

// @f4 0x142bd4350
namespace f4m_142bd4350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c18;
void FUN_141b41e60(void *object);

void FUN_142bd4350() { FUN_141b41e60(&DAT_145a69c18); }
}   // namespace f4m_142bd4350

// @f4 0x142bd4360
namespace f4m_142bd4360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c38;
void FUN_141b41e60(void *object);

void FUN_142bd4360() { FUN_141b41e60(&DAT_145a69c38); }
}   // namespace f4m_142bd4360

// @f4 0x142bd4370
namespace f4m_142bd4370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69c30;
void FUN_141b41e60(void *object);

void FUN_142bd4370() { FUN_141b41e60(&DAT_145a69c30); }
}   // namespace f4m_142bd4370

// @f4 0x142bd4380
namespace f4m_142bd4380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69bf8;
void FUN_141b41e60(void *object);

void FUN_142bd4380() { FUN_141b41e60(&DAT_145a69bf8); }
}   // namespace f4m_142bd4380

// @f4 0x142bd4390
namespace f4m_142bd4390 {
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
void DestroyNiPtrArray_142bd4390() {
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
}   // namespace f4m_142bd4390

// @f4 0x142bd43f0
namespace f4m_142bd43f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69ce0;
void FUN_141b41e60(void *object);

void FUN_142bd43f0() { FUN_141b41e60(&DAT_145a69ce0); }
}   // namespace f4m_142bd43f0

// @f4 0x142bd4400
namespace f4m_142bd4400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d10;
void FUN_141b41e60(void *object);

void FUN_142bd4400() { FUN_141b41e60(&DAT_145a69d10); }
}   // namespace f4m_142bd4400

// @f4 0x142bd4410
namespace f4m_142bd4410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d28;
void FUN_141b41e60(void *object);

void FUN_142bd4410() { FUN_141b41e60(&DAT_145a69d28); }
}   // namespace f4m_142bd4410

// @f4 0x142bd4420
namespace f4m_142bd4420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d18;
void FUN_141b41e60(void *object);

void FUN_142bd4420() { FUN_141b41e60(&DAT_145a69d18); }
}   // namespace f4m_142bd4420

// @f4 0x142bd4430
namespace f4m_142bd4430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d20;
void FUN_141b41e60(void *object);

void FUN_142bd4430() { FUN_141b41e60(&DAT_145a69d20); }
}   // namespace f4m_142bd4430

// @f4 0x142bd4440
namespace f4m_142bd4440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69ce8;
void FUN_141b41e60(void *object);

void FUN_142bd4440() { FUN_141b41e60(&DAT_145a69ce8); }
}   // namespace f4m_142bd4440

// @f4 0x142bd4450
namespace f4m_142bd4450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d00;
void FUN_141b41e60(void *object);

void FUN_142bd4450() { FUN_141b41e60(&DAT_145a69d00); }
}   // namespace f4m_142bd4450

// @f4 0x142bd4460
namespace f4m_142bd4460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d08;
void FUN_141b41e60(void *object);

void FUN_142bd4460() { FUN_141b41e60(&DAT_145a69d08); }
}   // namespace f4m_142bd4460

// @f4 0x142bd4470
namespace f4m_142bd4470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69cf0;
void FUN_141b41e60(void *object);

void FUN_142bd4470() { FUN_141b41e60(&DAT_145a69cf0); }
}   // namespace f4m_142bd4470

// @f4 0x142bd4480
namespace f4m_142bd4480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69cf8;
void FUN_141b41e60(void *object);

void FUN_142bd4480() { FUN_141b41e60(&DAT_145a69cf8); }
}   // namespace f4m_142bd4480

// @f4 0x142bd4490
namespace f4m_142bd4490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d30;
void FUN_141b41e60(void *object);

void FUN_142bd4490() { FUN_141b41e60(&DAT_145a69d30); }
}   // namespace f4m_142bd4490

// @f4 0x142bd44a0
namespace f4m_142bd44a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d38;
void FUN_141b41e60(void *object);

void FUN_142bd44a0() { FUN_141b41e60(&DAT_145a69d38); }
}   // namespace f4m_142bd44a0

// @f4 0x142bd4500
namespace f4m_142bd4500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d48;
void FUN_141b41e60(void *object);

void FUN_142bd4500() { FUN_141b41e60(&DAT_145a69d48); }
}   // namespace f4m_142bd4500

// @f4 0x142bd4510
namespace f4m_142bd4510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69d40;
void FUN_141b41e60(void *object);

void FUN_142bd4510() { FUN_141b41e60(&DAT_145a69d40); }
}   // namespace f4m_142bd4510

// @f4 0x142bd4520
namespace f4m_142bd4520 {
struct ReferenceObject
{
    virtual ~ReferenceObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceEntry
{
    ReferenceObject* object;
    uint64_t entryState;
};

extern ReferenceEntry DAT_1438cd038[0x200000];

void FUN_142bd4520()
{
    int32_t index = 0x1fffff;
    ReferenceEntry* cursor = DAT_1438cd038 + 0x200000;
    do
    {
        ReferenceObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
    while (--index >= 0);
}
}   // namespace f4m_142bd4520

// @f4 0x142bd4580
namespace f4m_142bd4580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69dc0;
void FUN_141b41e60(void *object);

void FUN_142bd4580() { FUN_141b41e60(&DAT_145a69dc0); }
}   // namespace f4m_142bd4580

// @f4 0x142bd45c0
namespace f4m_142bd45c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69dd0;
void FUN_141b41e60(void *object);

void FUN_142bd45c0() { FUN_141b41e60(&DAT_145a69dd0); }
}   // namespace f4m_142bd45c0

// @f4 0x142bd45d0
namespace f4m_142bd45d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69db8;
void FUN_141b41e60(void *object);

void FUN_142bd45d0() { FUN_141b41e60(&DAT_145a69db8); }
}   // namespace f4m_142bd45d0

// @f4 0x142bd45e0
namespace f4m_142bd45e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69db0;
void FUN_141b41e60(void *object);

void FUN_142bd45e0() { FUN_141b41e60(&DAT_145a69db0); }
}   // namespace f4m_142bd45e0

// @f4 0x142bd45f0
namespace f4m_142bd45f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69da0;
void FUN_141b41e60(void *object);

void FUN_142bd45f0() { FUN_141b41e60(&DAT_145a69da0); }
}   // namespace f4m_142bd45f0

// @f4 0x142bd4600
namespace f4m_142bd4600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69da8;
void FUN_141b41e60(void *object);

void FUN_142bd4600() { FUN_141b41e60(&DAT_145a69da8); }
}   // namespace f4m_142bd4600

// @f4 0x142bd4610
namespace f4m_142bd4610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69dc8;
void FUN_141b41e60(void *object);

void FUN_142bd4610() { FUN_141b41e60(&DAT_145a69dc8); }
}   // namespace f4m_142bd4610

// @f4 0x142bd4620
namespace f4m_142bd4620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69e10;
void FUN_141b41e60(void *object);

void FUN_142bd4620() { FUN_141b41e60(&DAT_145a69e10); }
}   // namespace f4m_142bd4620

// @f4 0x142bd4630
namespace f4m_142bd4630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69e08;
void FUN_141b41e60(void *object);

void FUN_142bd4630() { FUN_141b41e60(&DAT_145a69e08); }
}   // namespace f4m_142bd4630

// @f4 0x142bd4640
namespace f4m_142bd4640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69e18;
void FUN_141b41e60(void *object);

void FUN_142bd4640() { FUN_141b41e60(&DAT_145a69e18); }
}   // namespace f4m_142bd4640

// @f4 0x142bd4650
namespace f4m_142bd4650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69e00;
void FUN_141b41e60(void *object);

void FUN_142bd4650() { FUN_141b41e60(&DAT_145a69e00); }
}   // namespace f4m_142bd4650

// @f4 0x142bd4660
namespace f4m_142bd4660 {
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
void DestroyNiPtrArray_142bd4660() {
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
}   // namespace f4m_142bd4660

// @f4 0x142bd4710
namespace f4m_142bd4710 {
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
void DestroyNiPtrArray_142bd4710() {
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
}   // namespace f4m_142bd4710

// @f4 0x142bd4770
namespace f4m_142bd4770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4770()
{
}
}   // namespace f4m_142bd4770

// @f4 0x142bd4780
namespace f4m_142bd4780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4780()
{
}
}   // namespace f4m_142bd4780

// @f4 0x142bd4790
namespace f4m_142bd4790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4790()
{
}
}   // namespace f4m_142bd4790

// @f4 0x142bd47a0
namespace f4m_142bd47a0 {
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
void DestroyNiPtrArray_142bd47a0() {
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
}   // namespace f4m_142bd47a0

// @f4 0x142bd4800
namespace f4m_142bd4800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4800()
{
}
}   // namespace f4m_142bd4800

// @f4 0x142bd4810
namespace f4m_142bd4810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4810()
{
}
}   // namespace f4m_142bd4810

// @f4 0x142bd4820
namespace f4m_142bd4820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4820()
{
}
}   // namespace f4m_142bd4820

// @f4 0x142bd4830
namespace f4m_142bd4830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4830()
{
}
}   // namespace f4m_142bd4830

// @f4 0x142bd4840
namespace f4m_142bd4840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143786350;
void FUN_140173ae0(void *object);

void FUN_142bd4840() { FUN_140173ae0(&DAT_143786350); }
}   // namespace f4m_142bd4840

// @f4 0x142bd4850
namespace f4m_142bd4850 {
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
void FUN_142bd4850()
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
}   // namespace f4m_142bd4850

// @f4 0x142bd48b0
namespace f4m_142bd48b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd48b0()
{
}
}   // namespace f4m_142bd48b0

// @f4 0x142bd48c0
namespace f4m_142bd48c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd48c0()
{
}
}   // namespace f4m_142bd48c0

// @f4 0x142bd48d0
namespace f4m_142bd48d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd48d0()
{
}
}   // namespace f4m_142bd48d0

// @f4 0x142bd48e0
namespace f4m_142bd48e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd48e0()
{
}
}   // namespace f4m_142bd48e0

// @f4 0x142bd48f0
namespace f4m_142bd48f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd48f0()
{
}
}   // namespace f4m_142bd48f0

// @f4 0x142bd4900
namespace f4m_142bd4900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4900()
{
}
}   // namespace f4m_142bd4900

// @f4 0x142bd4910
namespace f4m_142bd4910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437864c8;
void FUN_140173ae0(void *object);

void FUN_142bd4910() { FUN_140173ae0(&DAT_1437864c8); }
}   // namespace f4m_142bd4910

// @f4 0x142bd4920
namespace f4m_142bd4920 {
extern uint32_t DAT_143786528;
extern uint64_t DAT_143786530;
extern uint32_t DAT_143786538;

void FUN_140c56410(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142bd4920()
{
    if ((DAT_143786528 & 0x80000000u) != 0 || DAT_143786530 != 0)
    {
        FUN_140c56410(&DAT_143786528, 0, DAT_143786538);
        FUN_141b11be0(&DAT_143786528);
        DAT_143786538 = 0;
    }
    FUN_141b10fc0(&DAT_143786538);
}
}   // namespace f4m_142bd4920

// @f4 0x142bd4980
namespace f4m_142bd4980 {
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
void DestroyNiPtrArray_142bd4980() {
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
}   // namespace f4m_142bd4980

// @f4 0x142bd49e0
namespace f4m_142bd49e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd49e0()
{
}
}   // namespace f4m_142bd49e0

// @f4 0x142bd49f0
namespace f4m_142bd49f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd49f0()
{
}
}   // namespace f4m_142bd49f0

// @f4 0x142bd4a00
namespace f4m_142bd4a00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4a00()
{
}
}   // namespace f4m_142bd4a00

// @f4 0x142bd4a10
namespace f4m_142bd4a10 {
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
void FUN_142bd4a10()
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
}   // namespace f4m_142bd4a10

// @f4 0x142bd4a70
namespace f4m_142bd4a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4a70()
{
}
}   // namespace f4m_142bd4a70

// @f4 0x142bd4a80
namespace f4m_142bd4a80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4a80()
{
}
}   // namespace f4m_142bd4a80

// @f4 0x142bd4a90
namespace f4m_142bd4a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4a90()
{
}
}   // namespace f4m_142bd4a90

// @f4 0x142bd4ae0
namespace f4m_142bd4ae0 {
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
void DestroyNiPtrArray_142bd4ae0() {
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
}   // namespace f4m_142bd4ae0

// @f4 0x142bd4b40
namespace f4m_142bd4b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4b40()
{
}
}   // namespace f4m_142bd4b40

// @f4 0x142bd4b50
namespace f4m_142bd4b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4b50()
{
}
}   // namespace f4m_142bd4b50

// @f4 0x142bd4b60
namespace f4m_142bd4b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4b60()
{
}
}   // namespace f4m_142bd4b60

// @f4 0x142bd4b70
namespace f4m_142bd4b70 {
// Handle-counted object: reference count in the low ten bits of a flags word.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One table slot: a counted pointer and its handle data.
struct HandleSlot
{
    HandleRefObject* object;
    uint64_t handleData;  // 0x08

    ~HandleSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern HandleSlot DAT_1438cd038[0x200000];

// At-exit destructor of the handle table: releases every slot, last to first.
void FUN_142bd4b70()
{
    int i = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~HandleSlot();
    }
}
}   // namespace f4m_142bd4b70

// @f4 0x142bd4bd0
namespace f4m_142bd4bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4bd0()
{
}
}   // namespace f4m_142bd4bd0

// @f4 0x142bd4be0
namespace f4m_142bd4be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4be0()
{
}
}   // namespace f4m_142bd4be0

// @f4 0x142bd4bf0
namespace f4m_142bd4bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4bf0()
{
}
}   // namespace f4m_142bd4bf0

// @f4 0x142bd4c00
namespace f4m_142bd4c00 {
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
void DestroyNiPtrArray_142bd4c00() {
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
}   // namespace f4m_142bd4c00

// @f4 0x142bd4c60
namespace f4m_142bd4c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4c60()
{
}
}   // namespace f4m_142bd4c60

// @f4 0x142bd4c70
namespace f4m_142bd4c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4c70()
{
}
}   // namespace f4m_142bd4c70

// @f4 0x142bd4c80
namespace f4m_142bd4c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4c80()
{
}
}   // namespace f4m_142bd4c80

// @f4 0x142bd4c90
namespace f4m_142bd4c90 {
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
void DestroyNiPtrArray_142bd4c90() {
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
}   // namespace f4m_142bd4c90

// @f4 0x142bd4cf0
namespace f4m_142bd4cf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4cf0()
{
}
}   // namespace f4m_142bd4cf0

// @f4 0x142bd4d00
namespace f4m_142bd4d00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4d00()
{
}
}   // namespace f4m_142bd4d00

// @f4 0x142bd4d10
namespace f4m_142bd4d10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4d10()
{
}
}   // namespace f4m_142bd4d10

// @f4 0x142bd4d20
namespace f4m_142bd4d20 {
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
void DestroyNiPtrArray_142bd4d20() {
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
}   // namespace f4m_142bd4d20

// @f4 0x142bd4d80
namespace f4m_142bd4d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4d80()
{
}
}   // namespace f4m_142bd4d80

// @f4 0x142bd4d90
namespace f4m_142bd4d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4d90()
{
}
}   // namespace f4m_142bd4d90

// @f4 0x142bd4da0
namespace f4m_142bd4da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4da0()
{
}
}   // namespace f4m_142bd4da0

// @f4 0x142bd4db0
namespace f4m_142bd4db0 {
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
void DestroyNiPtrArray_142bd4db0() {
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
}   // namespace f4m_142bd4db0

// @f4 0x142bd4e10
namespace f4m_142bd4e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4e10()
{
}
}   // namespace f4m_142bd4e10

// @f4 0x142bd4e20
namespace f4m_142bd4e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4e20()
{
}
}   // namespace f4m_142bd4e20

// @f4 0x142bd4e30
namespace f4m_142bd4e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4e30()
{
}
}   // namespace f4m_142bd4e30

// @f4 0x142bd4e40
namespace f4m_142bd4e40 {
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
void DestroyNiPtrArray_142bd4e40() {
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
}   // namespace f4m_142bd4e40

// @f4 0x142bd4ea0
namespace f4m_142bd4ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4ea0()
{
}
}   // namespace f4m_142bd4ea0

// @f4 0x142bd4eb0
namespace f4m_142bd4eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4eb0()
{
}
}   // namespace f4m_142bd4eb0

// @f4 0x142bd4ec0
namespace f4m_142bd4ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4ec0()
{
}
}   // namespace f4m_142bd4ec0

// @f4 0x142bd4ed0
namespace f4m_142bd4ed0 {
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
void DestroyNiPtrArray_142bd4ed0() {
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
}   // namespace f4m_142bd4ed0

// @f4 0x142bd4f30
namespace f4m_142bd4f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4f30()
{
}
}   // namespace f4m_142bd4f30

// @f4 0x142bd4f40
namespace f4m_142bd4f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4f40()
{
}
}   // namespace f4m_142bd4f40

// @f4 0x142bd4f50
namespace f4m_142bd4f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4f50()
{
}
}   // namespace f4m_142bd4f50

// @f4 0x142bd4f60
namespace f4m_142bd4f60 {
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
void DestroyNiPtrArray_142bd4f60() {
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
}   // namespace f4m_142bd4f60

// @f4 0x142bd4fc0
namespace f4m_142bd4fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4fc0()
{
}
}   // namespace f4m_142bd4fc0

// @f4 0x142bd4fd0
namespace f4m_142bd4fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4fd0()
{
}
}   // namespace f4m_142bd4fd0

// @f4 0x142bd4fe0
namespace f4m_142bd4fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd4fe0()
{
}
}   // namespace f4m_142bd4fe0

// @f4 0x142bd4ff0
namespace f4m_142bd4ff0 {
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
void DestroyNiPtrArray_142bd4ff0() {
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
}   // namespace f4m_142bd4ff0
