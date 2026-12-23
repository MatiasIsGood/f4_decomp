// src/f4staging/f4blk_142bf0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bf81f0
namespace f4m_142bf81f0 {
extern "C" void* DAT_142d92988;
extern "C" void* DAT_142d92248;
extern "C" void* DAT_145add370;
extern "C" void* DAT_145add388;
extern "C" void FUN_14054a210(void* self);

extern "C" void FUN_142bf81f0()
{
    DAT_145add370 = &DAT_142d92988;
    FUN_14054a210(&DAT_145add388);
    DAT_145add370 = &DAT_142d92248;
}
}   // namespace f4m_142bf81f0

// @f4 0x142bf8230
namespace f4m_142bf8230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add310;
void FUN_141b41e60(void *object);

void FUN_142bf8230() { FUN_141b41e60(&DAT_145add310); }
}   // namespace f4m_142bf8230

// @f4 0x142bf8240
namespace f4m_142bf8240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add2f0;
void FUN_141b41e60(void *object);

void FUN_142bf8240() { FUN_141b41e60(&DAT_145add2f0); }
}   // namespace f4m_142bf8240

// @f4 0x142bf8250
namespace f4m_142bf8250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add320;
void FUN_141b41e60(void *object);

void FUN_142bf8250() { FUN_141b41e60(&DAT_145add320); }
}   // namespace f4m_142bf8250

// @f4 0x142bf8260
namespace f4m_142bf8260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add308;
void FUN_141b41e60(void *object);

void FUN_142bf8260() { FUN_141b41e60(&DAT_145add308); }
}   // namespace f4m_142bf8260

// @f4 0x142bf8270
namespace f4m_142bf8270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add328;
void FUN_141b41e60(void *object);

void FUN_142bf8270() { FUN_141b41e60(&DAT_145add328); }
}   // namespace f4m_142bf8270

// @f4 0x142bf8280
namespace f4m_142bf8280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add300;
void FUN_141b41e60(void *object);

void FUN_142bf8280() { FUN_141b41e60(&DAT_145add300); }
}   // namespace f4m_142bf8280

// @f4 0x142bf8290
namespace f4m_142bf8290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add2f8;
void FUN_141b41e60(void *object);

void FUN_142bf8290() { FUN_141b41e60(&DAT_145add2f8); }
}   // namespace f4m_142bf8290

// @f4 0x142bf82a0
namespace f4m_142bf82a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add318;
void FUN_141b41e60(void *object);

void FUN_142bf82a0() { FUN_141b41e60(&DAT_145add318); }
}   // namespace f4m_142bf82a0

// @f4 0x142bf82b0
namespace f4m_142bf82b0 {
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
void FUN_142bf82b0()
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
}   // namespace f4m_142bf82b0

// @f4 0x142bf8310
namespace f4m_142bf8310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8310()
{
}
}   // namespace f4m_142bf8310

// @f4 0x142bf8320
namespace f4m_142bf8320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8320()
{
}
}   // namespace f4m_142bf8320

// @f4 0x142bf8330
namespace f4m_142bf8330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8330()
{
}
}   // namespace f4m_142bf8330

// @f4 0x142bf8340
namespace f4m_142bf8340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addb80;
void FUN_141b41e60(void *object);

void FUN_142bf8340() { FUN_141b41e60(&DAT_145addb80); }
}   // namespace f4m_142bf8340

// @f4 0x142bf8350
namespace f4m_142bf8350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addb60;
void FUN_141b41e60(void *object);

void FUN_142bf8350() { FUN_141b41e60(&DAT_145addb60); }
}   // namespace f4m_142bf8350

// @f4 0x142bf8360
namespace f4m_142bf8360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addb78;
void FUN_141b41e60(void *object);

void FUN_142bf8360() { FUN_141b41e60(&DAT_145addb78); }
}   // namespace f4m_142bf8360

// @f4 0x142bf8370
namespace f4m_142bf8370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addb70;
void FUN_141b41e60(void *object);

void FUN_142bf8370() { FUN_141b41e60(&DAT_145addb70); }
}   // namespace f4m_142bf8370

// @f4 0x142bf8380
namespace f4m_142bf8380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addb68;
void FUN_141b41e60(void *object);

void FUN_142bf8380() { FUN_141b41e60(&DAT_145addb68); }
}   // namespace f4m_142bf8380

// @f4 0x142bf8390
namespace f4m_142bf8390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addba8;
void FUN_141b41e60(void *object);

void FUN_142bf8390() { FUN_141b41e60(&DAT_145addba8); }
}   // namespace f4m_142bf8390

// @f4 0x142bf83a0
namespace f4m_142bf83a0 {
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
void DestroyNiPtrArray_142bf83a0() {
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
}   // namespace f4m_142bf83a0

// @f4 0x142bf8400
namespace f4m_142bf8400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8400()
{
}
}   // namespace f4m_142bf8400

// @f4 0x142bf8410
namespace f4m_142bf8410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8410()
{
}
}   // namespace f4m_142bf8410

// @f4 0x142bf8420
namespace f4m_142bf8420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8420()
{
}
}   // namespace f4m_142bf8420

// @f4 0x142bf8430
namespace f4m_142bf8430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8430()
{
}
}   // namespace f4m_142bf8430

// @f4 0x142bf8440
namespace f4m_142bf8440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8440()
{
}
}   // namespace f4m_142bf8440

// @f4 0x142bf8450
namespace f4m_142bf8450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8450()
{
}
}   // namespace f4m_142bf8450

// @f4 0x142bf8460
namespace f4m_142bf8460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8460()
{
}
}   // namespace f4m_142bf8460

// @f4 0x142bf8470
namespace f4m_142bf8470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8470()
{
}
}   // namespace f4m_142bf8470

// @f4 0x142bf8480
namespace f4m_142bf8480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addd90;
void FUN_14007d490(void *object);

void FUN_142bf8480() { FUN_14007d490(&DAT_145addd90); }
}   // namespace f4m_142bf8480

// @f4 0x142bf8490
namespace f4m_142bf8490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addc50;
void FUN_14007d490(void *object);

void FUN_142bf8490() { FUN_14007d490(&DAT_145addc50); }
}   // namespace f4m_142bf8490

// @f4 0x142bf84a0
namespace f4m_142bf84a0 {
// Dynamic atexit destructor for sAttachAshPileFunctorFactory // src: PDB 1.10.155
void FUN_142bf84a0();

extern const unsigned char DAT_142d93bc8[];
extern unsigned __int64 DAT_1438163d8;

extern void FUN_1412d4980(uint32_t functorID);
extern void FUN_1412d48a0(void* thisPtr);

void FUN_142bf84a0()
{
    DAT_1438163d8 = (unsigned __int64)&DAT_142d93bc8;
    FUN_1412d4980(0xd);
    FUN_1412d48a0(&DAT_1438163d8);
}
}   // namespace f4m_142bf84a0

// @f4 0x142bf84d0
namespace f4m_142bf84d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addc00;
void FUN_141b41e60(void *object);

void FUN_142bf84d0() { FUN_141b41e60(&DAT_145addc00); }
}   // namespace f4m_142bf84d0

// @f4 0x142bf84e0
namespace f4m_142bf84e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addbe0;
void FUN_141b41e60(void *object);

void FUN_142bf84e0() { FUN_141b41e60(&DAT_145addbe0); }
}   // namespace f4m_142bf84e0

// @f4 0x142bf84f0
namespace f4m_142bf84f0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d94508[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable
extern MoveToPackLocFunctorFactory DAT_1438163e8;

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (exit-time destructor of the global factory instance)
void MoveToPackLocFunctorFactory_DestroyGlobal()
{
    DAT_1438163e8.vtable = DAT_142d94508;
    FUN_1412d4980(0xa);
    FUN_1412d48a0(&DAT_1438163e8);
}
}   // namespace f4m_142bf84f0

// @f4 0x142bf8520
namespace f4m_142bf8520 {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93c88[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable
extern ResurrectFunctorFactory DAT_1438163e0;

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (exit-time destructor of the global factory instance)
void ResurrectFunctorFactory_DestroyGlobal()
{
    DAT_1438163e0.vtable = DAT_142d93c88;
    FUN_1412d4980(0x14);
    FUN_1412d48a0(&DAT_1438163e0);
}
}   // namespace f4m_142bf8520

// @f4 0x142bf8550
namespace f4m_142bf8550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addbf8;
void FUN_141b41e60(void *object);

void FUN_142bf8550() { FUN_141b41e60(&DAT_145addbf8); }
}   // namespace f4m_142bf8550

// @f4 0x142bf8560
namespace f4m_142bf8560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addbf0;
void FUN_141b41e60(void *object);

void FUN_142bf8560() { FUN_141b41e60(&DAT_145addbf0); }
}   // namespace f4m_142bf8560

// @f4 0x142bf8570
namespace f4m_142bf8570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addbe8;
void FUN_141b41e60(void *object);

void FUN_142bf8570() { FUN_141b41e60(&DAT_145addbe8); }
}   // namespace f4m_142bf8570

// @f4 0x142bf8580
namespace f4m_142bf8580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addc20;
void FUN_141b41e60(void *object);

void FUN_142bf8580() { FUN_141b41e60(&DAT_145addc20); }
}   // namespace f4m_142bf8580

// @f4 0x142bf8590
namespace f4m_142bf8590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf8590()
{
}
}   // namespace f4m_142bf8590

// @f4 0x142bf85a0
namespace f4m_142bf85a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addee8;
void FUN_141b41e60(void *object);

void FUN_142bf85a0() { FUN_141b41e60(&DAT_145addee8); }
}   // namespace f4m_142bf85a0

// @f4 0x142bf85b0
namespace f4m_142bf85b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addec8;
void FUN_141b41e60(void *object);

void FUN_142bf85b0() { FUN_141b41e60(&DAT_145addec8); }
}   // namespace f4m_142bf85b0

// @f4 0x142bf85c0
namespace f4m_142bf85c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addee0;
void FUN_141b41e60(void *object);

void FUN_142bf85c0() { FUN_141b41e60(&DAT_145addee0); }
}   // namespace f4m_142bf85c0

// @f4 0x142bf85d0
namespace f4m_142bf85d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145added8;
void FUN_141b41e60(void *object);

void FUN_142bf85d0() { FUN_141b41e60(&DAT_145added8); }
}   // namespace f4m_142bf85d0

// @f4 0x142bf85e0
namespace f4m_142bf85e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145added0;
void FUN_141b41e60(void *object);

void FUN_142bf85e0() { FUN_141b41e60(&DAT_145added0); }
}   // namespace f4m_142bf85e0

// @f4 0x142bf8610
namespace f4m_142bf8610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf10;
void FUN_141b41e60(void *object);

void FUN_142bf8610() { FUN_141b41e60(&DAT_145addf10); }
}   // namespace f4m_142bf8610

// @f4 0x142bf8620
namespace f4m_142bf8620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addef0;
void FUN_141b41e60(void *object);

void FUN_142bf8620() { FUN_141b41e60(&DAT_145addef0); }
}   // namespace f4m_142bf8620

// @f4 0x142bf8630
namespace f4m_142bf8630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf08;
void FUN_141b41e60(void *object);

void FUN_142bf8630() { FUN_141b41e60(&DAT_145addf08); }
}   // namespace f4m_142bf8630

// @f4 0x142bf8640
namespace f4m_142bf8640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf00;
void FUN_141b41e60(void *object);

void FUN_142bf8640() { FUN_141b41e60(&DAT_145addf00); }
}   // namespace f4m_142bf8640

// @f4 0x142bf8650
namespace f4m_142bf8650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addef8;
void FUN_141b41e60(void *object);

void FUN_142bf8650() { FUN_141b41e60(&DAT_145addef8); }
}   // namespace f4m_142bf8650

// @f4 0x142bf8660
namespace f4m_142bf8660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf38;
void FUN_141b41e60(void *object);

void FUN_142bf8660() { FUN_141b41e60(&DAT_145addf38); }
}   // namespace f4m_142bf8660

// @f4 0x142bf8670
namespace f4m_142bf8670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf18;
void FUN_141b41e60(void *object);

void FUN_142bf8670() { FUN_141b41e60(&DAT_145addf18); }
}   // namespace f4m_142bf8670

// @f4 0x142bf8680
namespace f4m_142bf8680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf30;
void FUN_141b41e60(void *object);

void FUN_142bf8680() { FUN_141b41e60(&DAT_145addf30); }
}   // namespace f4m_142bf8680

// @f4 0x142bf8690
namespace f4m_142bf8690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf28;
void FUN_141b41e60(void *object);

void FUN_142bf8690() { FUN_141b41e60(&DAT_145addf28); }
}   // namespace f4m_142bf8690

// @f4 0x142bf86a0
namespace f4m_142bf86a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf20;
void FUN_141b41e60(void *object);

void FUN_142bf86a0() { FUN_141b41e60(&DAT_145addf20); }
}   // namespace f4m_142bf86a0

// @f4 0x142bf86b0
namespace f4m_142bf86b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf60;
void FUN_141b41e60(void *object);

void FUN_142bf86b0() { FUN_141b41e60(&DAT_145addf60); }
}   // namespace f4m_142bf86b0

// @f4 0x142bf86c0
namespace f4m_142bf86c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf40;
void FUN_141b41e60(void *object);

void FUN_142bf86c0() { FUN_141b41e60(&DAT_145addf40); }
}   // namespace f4m_142bf86c0

// @f4 0x142bf86d0
namespace f4m_142bf86d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf58;
void FUN_141b41e60(void *object);

void FUN_142bf86d0() { FUN_141b41e60(&DAT_145addf58); }
}   // namespace f4m_142bf86d0

// @f4 0x142bf86e0
namespace f4m_142bf86e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf50;
void FUN_141b41e60(void *object);

void FUN_142bf86e0() { FUN_141b41e60(&DAT_145addf50); }
}   // namespace f4m_142bf86e0

// @f4 0x142bf86f0
namespace f4m_142bf86f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf48;
void FUN_141b41e60(void *object);

void FUN_142bf86f0() { FUN_141b41e60(&DAT_145addf48); }
}   // namespace f4m_142bf86f0

// @f4 0x142bf8700
namespace f4m_142bf8700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf88;
void FUN_141b41e60(void *object);

void FUN_142bf8700() { FUN_141b41e60(&DAT_145addf88); }
}   // namespace f4m_142bf8700

// @f4 0x142bf8710
namespace f4m_142bf8710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf68;
void FUN_141b41e60(void *object);

void FUN_142bf8710() { FUN_141b41e60(&DAT_145addf68); }
}   // namespace f4m_142bf8710

// @f4 0x142bf8720
namespace f4m_142bf8720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf80;
void FUN_141b41e60(void *object);

void FUN_142bf8720() { FUN_141b41e60(&DAT_145addf80); }
}   // namespace f4m_142bf8720

// @f4 0x142bf8730
namespace f4m_142bf8730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf78;
void FUN_141b41e60(void *object);

void FUN_142bf8730() { FUN_141b41e60(&DAT_145addf78); }
}   // namespace f4m_142bf8730

// @f4 0x142bf8740
namespace f4m_142bf8740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf70;
void FUN_141b41e60(void *object);

void FUN_142bf8740() { FUN_141b41e60(&DAT_145addf70); }
}   // namespace f4m_142bf8740

// @f4 0x142bf8750
namespace f4m_142bf8750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfb0;
void FUN_141b41e60(void *object);

void FUN_142bf8750() { FUN_141b41e60(&DAT_145addfb0); }
}   // namespace f4m_142bf8750

// @f4 0x142bf8760
namespace f4m_142bf8760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf90;
void FUN_141b41e60(void *object);

void FUN_142bf8760() { FUN_141b41e60(&DAT_145addf90); }
}   // namespace f4m_142bf8760

// @f4 0x142bf8770
namespace f4m_142bf8770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfa8;
void FUN_141b41e60(void *object);

void FUN_142bf8770() { FUN_141b41e60(&DAT_145addfa8); }
}   // namespace f4m_142bf8770

// @f4 0x142bf8780
namespace f4m_142bf8780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfa0;
void FUN_141b41e60(void *object);

void FUN_142bf8780() { FUN_141b41e60(&DAT_145addfa0); }
}   // namespace f4m_142bf8780

// @f4 0x142bf8790
namespace f4m_142bf8790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addf98;
void FUN_141b41e60(void *object);

void FUN_142bf8790() { FUN_141b41e60(&DAT_145addf98); }
}   // namespace f4m_142bf8790

// @f4 0x142bf87a0
namespace f4m_142bf87a0 {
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
void DestroyNiPtrArray_142bf87a0() {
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
}   // namespace f4m_142bf87a0

// @f4 0x142bf8830
namespace f4m_142bf8830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfe0;
void FUN_141b41e60(void *object);

void FUN_142bf8830() { FUN_141b41e60(&DAT_145addfe0); }
}   // namespace f4m_142bf8830

// @f4 0x142bf8840
namespace f4m_142bf8840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfc0;
void FUN_141b41e60(void *object);

void FUN_142bf8840() { FUN_141b41e60(&DAT_145addfc0); }
}   // namespace f4m_142bf8840

// @f4 0x142bf8850
namespace f4m_142bf8850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfd8;
void FUN_141b41e60(void *object);

void FUN_142bf8850() { FUN_141b41e60(&DAT_145addfd8); }
}   // namespace f4m_142bf8850

// @f4 0x142bf8860
namespace f4m_142bf8860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfd0;
void FUN_141b41e60(void *object);

void FUN_142bf8860() { FUN_141b41e60(&DAT_145addfd0); }
}   // namespace f4m_142bf8860

// @f4 0x142bf8870
namespace f4m_142bf8870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145addfc8;
void FUN_141b41e60(void *object);

void FUN_142bf8870() { FUN_141b41e60(&DAT_145addfc8); }
}   // namespace f4m_142bf8870

// @f4 0x142bf8880
namespace f4m_142bf8880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade050;
void FUN_141b41e60(void *object);

void FUN_142bf8880() { FUN_141b41e60(&DAT_145ade050); }
}   // namespace f4m_142bf8880

// @f4 0x142bf8890
namespace f4m_142bf8890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade030;
void FUN_141b41e60(void *object);

void FUN_142bf8890() { FUN_141b41e60(&DAT_145ade030); }
}   // namespace f4m_142bf8890

// @f4 0x142bf88a0
namespace f4m_142bf88a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade048;
void FUN_141b41e60(void *object);

void FUN_142bf88a0() { FUN_141b41e60(&DAT_145ade048); }
}   // namespace f4m_142bf88a0

// @f4 0x142bf88b0
namespace f4m_142bf88b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade040;
void FUN_141b41e60(void *object);

void FUN_142bf88b0() { FUN_141b41e60(&DAT_145ade040); }
}   // namespace f4m_142bf88b0

// @f4 0x142bf88c0
namespace f4m_142bf88c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade038;
void FUN_141b41e60(void *object);

void FUN_142bf88c0() { FUN_141b41e60(&DAT_145ade038); }
}   // namespace f4m_142bf88c0

// @f4 0x142bf88d0
namespace f4m_142bf88d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade078;
void FUN_141b41e60(void *object);

void FUN_142bf88d0() { FUN_141b41e60(&DAT_145ade078); }
}   // namespace f4m_142bf88d0

// @f4 0x142bf88e0
namespace f4m_142bf88e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade058;
void FUN_141b41e60(void *object);

void FUN_142bf88e0() { FUN_141b41e60(&DAT_145ade058); }
}   // namespace f4m_142bf88e0

// @f4 0x142bf88f0
namespace f4m_142bf88f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade070;
void FUN_141b41e60(void *object);

void FUN_142bf88f0() { FUN_141b41e60(&DAT_145ade070); }
}   // namespace f4m_142bf88f0

// @f4 0x142bf8900
namespace f4m_142bf8900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade068;
void FUN_141b41e60(void *object);

void FUN_142bf8900() { FUN_141b41e60(&DAT_145ade068); }
}   // namespace f4m_142bf8900

// @f4 0x142bf8910
namespace f4m_142bf8910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade060;
void FUN_141b41e60(void *object);

void FUN_142bf8910() { FUN_141b41e60(&DAT_145ade060); }
}   // namespace f4m_142bf8910

// @f4 0x142bf8920
namespace f4m_142bf8920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0a0;
void FUN_141b41e60(void *object);

void FUN_142bf8920() { FUN_141b41e60(&DAT_145ade0a0); }
}   // namespace f4m_142bf8920

// @f4 0x142bf8930
namespace f4m_142bf8930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade080;
void FUN_141b41e60(void *object);

void FUN_142bf8930() { FUN_141b41e60(&DAT_145ade080); }
}   // namespace f4m_142bf8930

// @f4 0x142bf8940
namespace f4m_142bf8940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade098;
void FUN_141b41e60(void *object);

void FUN_142bf8940() { FUN_141b41e60(&DAT_145ade098); }
}   // namespace f4m_142bf8940

// @f4 0x142bf8950
namespace f4m_142bf8950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade090;
void FUN_141b41e60(void *object);

void FUN_142bf8950() { FUN_141b41e60(&DAT_145ade090); }
}   // namespace f4m_142bf8950

// @f4 0x142bf8960
namespace f4m_142bf8960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade088;
void FUN_141b41e60(void *object);

void FUN_142bf8960() { FUN_141b41e60(&DAT_145ade088); }
}   // namespace f4m_142bf8960

// @f4 0x142bf8990
namespace f4m_142bf8990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0c8;
void FUN_141b41e60(void *object);

void FUN_142bf8990() { FUN_141b41e60(&DAT_145ade0c8); }
}   // namespace f4m_142bf8990

// @f4 0x142bf89a0
namespace f4m_142bf89a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0a8;
void FUN_141b41e60(void *object);

void FUN_142bf89a0() { FUN_141b41e60(&DAT_145ade0a8); }
}   // namespace f4m_142bf89a0

// @f4 0x142bf89b0
namespace f4m_142bf89b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0c0;
void FUN_141b41e60(void *object);

void FUN_142bf89b0() { FUN_141b41e60(&DAT_145ade0c0); }
}   // namespace f4m_142bf89b0

// @f4 0x142bf89c0
namespace f4m_142bf89c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0b8;
void FUN_141b41e60(void *object);

void FUN_142bf89c0() { FUN_141b41e60(&DAT_145ade0b8); }
}   // namespace f4m_142bf89c0

// @f4 0x142bf89d0
namespace f4m_142bf89d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0b0;
void FUN_141b41e60(void *object);

void FUN_142bf89d0() { FUN_141b41e60(&DAT_145ade0b0); }
}   // namespace f4m_142bf89d0

// @f4 0x142bf89e0
namespace f4m_142bf89e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0f8;
void FUN_141b41e60(void *object);

void FUN_142bf89e0() { FUN_141b41e60(&DAT_145ade0f8); }
}   // namespace f4m_142bf89e0

// @f4 0x142bf89f0
namespace f4m_142bf89f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0d8;
void FUN_141b41e60(void *object);

void FUN_142bf89f0() { FUN_141b41e60(&DAT_145ade0d8); }
}   // namespace f4m_142bf89f0

// @f4 0x142bf8a00
namespace f4m_142bf8a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0f0;
void FUN_141b41e60(void *object);

void FUN_142bf8a00() { FUN_141b41e60(&DAT_145ade0f0); }
}   // namespace f4m_142bf8a00

// @f4 0x142bf8a10
namespace f4m_142bf8a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0e8;
void FUN_141b41e60(void *object);

void FUN_142bf8a10() { FUN_141b41e60(&DAT_145ade0e8); }
}   // namespace f4m_142bf8a10

// @f4 0x142bf8a20
namespace f4m_142bf8a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade0e0;
void FUN_141b41e60(void *object);

void FUN_142bf8a20() { FUN_141b41e60(&DAT_145ade0e0); }
}   // namespace f4m_142bf8a20

// @f4 0x142bf8a30
namespace f4m_142bf8a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade100;
void FUN_141b41e60(void *object);

void FUN_142bf8a30() { FUN_141b41e60(&DAT_145ade100); }
}   // namespace f4m_142bf8a30

// @f4 0x142bf8a40
namespace f4m_142bf8a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade128;
void FUN_141b41e60(void *object);

void FUN_142bf8a40() { FUN_141b41e60(&DAT_145ade128); }
}   // namespace f4m_142bf8a40

// @f4 0x142bf8a50
namespace f4m_142bf8a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade108;
void FUN_141b41e60(void *object);

void FUN_142bf8a50() { FUN_141b41e60(&DAT_145ade108); }
}   // namespace f4m_142bf8a50

// @f4 0x142bf8a60
namespace f4m_142bf8a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade120;
void FUN_141b41e60(void *object);

void FUN_142bf8a60() { FUN_141b41e60(&DAT_145ade120); }
}   // namespace f4m_142bf8a60

// @f4 0x142bf8a70
namespace f4m_142bf8a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade118;
void FUN_141b41e60(void *object);

void FUN_142bf8a70() { FUN_141b41e60(&DAT_145ade118); }
}   // namespace f4m_142bf8a70

// @f4 0x142bf8a80
namespace f4m_142bf8a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade110;
void FUN_141b41e60(void *object);

void FUN_142bf8a80() { FUN_141b41e60(&DAT_145ade110); }
}   // namespace f4m_142bf8a80

// @f4 0x142bf8a90
namespace f4m_142bf8a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade150;
void FUN_141b41e60(void *object);

void FUN_142bf8a90() { FUN_141b41e60(&DAT_145ade150); }
}   // namespace f4m_142bf8a90

// @f4 0x142bf8aa0
namespace f4m_142bf8aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade130;
void FUN_141b41e60(void *object);

void FUN_142bf8aa0() { FUN_141b41e60(&DAT_145ade130); }
}   // namespace f4m_142bf8aa0

// @f4 0x142bf8ab0
namespace f4m_142bf8ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade148;
void FUN_141b41e60(void *object);

void FUN_142bf8ab0() { FUN_141b41e60(&DAT_145ade148); }
}   // namespace f4m_142bf8ab0

// @f4 0x142bf8ac0
namespace f4m_142bf8ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade140;
void FUN_141b41e60(void *object);

void FUN_142bf8ac0() { FUN_141b41e60(&DAT_145ade140); }
}   // namespace f4m_142bf8ac0

// @f4 0x142bf8ad0
namespace f4m_142bf8ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade138;
void FUN_141b41e60(void *object);

void FUN_142bf8ad0() { FUN_141b41e60(&DAT_145ade138); }
}   // namespace f4m_142bf8ad0

// @f4 0x142bf8ae0
namespace f4m_142bf8ae0 {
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
void DestroyNiPtrArray_142bf8ae0() {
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
}   // namespace f4m_142bf8ae0

// @f4 0x142bf8b70
namespace f4m_142bf8b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade180;
void FUN_141b41e60(void *object);

void FUN_142bf8b70() { FUN_141b41e60(&DAT_145ade180); }
}   // namespace f4m_142bf8b70

// @f4 0x142bf8b80
namespace f4m_142bf8b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade160;
void FUN_141b41e60(void *object);

void FUN_142bf8b80() { FUN_141b41e60(&DAT_145ade160); }
}   // namespace f4m_142bf8b80

// @f4 0x142bf8b90
namespace f4m_142bf8b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade178;
void FUN_141b41e60(void *object);

void FUN_142bf8b90() { FUN_141b41e60(&DAT_145ade178); }
}   // namespace f4m_142bf8b90

// @f4 0x142bf8ba0
namespace f4m_142bf8ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade170;
void FUN_141b41e60(void *object);

void FUN_142bf8ba0() { FUN_141b41e60(&DAT_145ade170); }
}   // namespace f4m_142bf8ba0

// @f4 0x142bf8bb0
namespace f4m_142bf8bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade168;
void FUN_141b41e60(void *object);

void FUN_142bf8bb0() { FUN_141b41e60(&DAT_145ade168); }
}   // namespace f4m_142bf8bb0

// @f4 0x142bf8bc0
namespace f4m_142bf8bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1a8;
void FUN_141b41e60(void *object);

void FUN_142bf8bc0() { FUN_141b41e60(&DAT_145ade1a8); }
}   // namespace f4m_142bf8bc0

// @f4 0x142bf8bd0
namespace f4m_142bf8bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1f0;
void FUN_141b41e60(void *object);

void FUN_142bf8bd0() { FUN_141b41e60(&DAT_145ade1f0); }
}   // namespace f4m_142bf8bd0

// @f4 0x142bf8be0
namespace f4m_142bf8be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1d0;
void FUN_141b41e60(void *object);

void FUN_142bf8be0() { FUN_141b41e60(&DAT_145ade1d0); }
}   // namespace f4m_142bf8be0

// @f4 0x142bf8bf0
namespace f4m_142bf8bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1e8;
void FUN_141b41e60(void *object);

void FUN_142bf8bf0() { FUN_141b41e60(&DAT_145ade1e8); }
}   // namespace f4m_142bf8bf0

// @f4 0x142bf8c00
namespace f4m_142bf8c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1e0;
void FUN_141b41e60(void *object);

void FUN_142bf8c00() { FUN_141b41e60(&DAT_145ade1e0); }
}   // namespace f4m_142bf8c00

// @f4 0x142bf8c10
namespace f4m_142bf8c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1d8;
void FUN_141b41e60(void *object);

void FUN_142bf8c10() { FUN_141b41e60(&DAT_145ade1d8); }
}   // namespace f4m_142bf8c10

// @f4 0x142bf8c20
namespace f4m_142bf8c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade218;
void FUN_141b41e60(void *object);

void FUN_142bf8c20() { FUN_141b41e60(&DAT_145ade218); }
}   // namespace f4m_142bf8c20

// @f4 0x142bf8c30
namespace f4m_142bf8c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade1f8;
void FUN_141b41e60(void *object);

void FUN_142bf8c30() { FUN_141b41e60(&DAT_145ade1f8); }
}   // namespace f4m_142bf8c30

// @f4 0x142bf8c40
namespace f4m_142bf8c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade210;
void FUN_141b41e60(void *object);

void FUN_142bf8c40() { FUN_141b41e60(&DAT_145ade210); }
}   // namespace f4m_142bf8c40

// @f4 0x142bf8c50
namespace f4m_142bf8c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade208;
void FUN_141b41e60(void *object);

void FUN_142bf8c50() { FUN_141b41e60(&DAT_145ade208); }
}   // namespace f4m_142bf8c50

// @f4 0x142bf8c60
namespace f4m_142bf8c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade200;
void FUN_141b41e60(void *object);

void FUN_142bf8c60() { FUN_141b41e60(&DAT_145ade200); }
}   // namespace f4m_142bf8c60

// @f4 0x142bf8c80
namespace f4m_142bf8c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade240;
void FUN_141b41e60(void *object);

void FUN_142bf8c80() { FUN_141b41e60(&DAT_145ade240); }
}   // namespace f4m_142bf8c80

// @f4 0x142bf8c90
namespace f4m_142bf8c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade220;
void FUN_141b41e60(void *object);

void FUN_142bf8c90() { FUN_141b41e60(&DAT_145ade220); }
}   // namespace f4m_142bf8c90

// @f4 0x142bf8ca0
namespace f4m_142bf8ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade238;
void FUN_141b41e60(void *object);

void FUN_142bf8ca0() { FUN_141b41e60(&DAT_145ade238); }
}   // namespace f4m_142bf8ca0

// @f4 0x142bf8cb0
namespace f4m_142bf8cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade230;
void FUN_141b41e60(void *object);

void FUN_142bf8cb0() { FUN_141b41e60(&DAT_145ade230); }
}   // namespace f4m_142bf8cb0

// @f4 0x142bf8cc0
namespace f4m_142bf8cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade228;
void FUN_141b41e60(void *object);

void FUN_142bf8cc0() { FUN_141b41e60(&DAT_145ade228); }
}   // namespace f4m_142bf8cc0

// @f4 0x142bf8cd0
namespace f4m_142bf8cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade268;
void FUN_141b41e60(void *object);

void FUN_142bf8cd0() { FUN_141b41e60(&DAT_145ade268); }
}   // namespace f4m_142bf8cd0

// @f4 0x142bf8ce0
namespace f4m_142bf8ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade248;
void FUN_141b41e60(void *object);

void FUN_142bf8ce0() { FUN_141b41e60(&DAT_145ade248); }
}   // namespace f4m_142bf8ce0

// @f4 0x142bf8cf0
namespace f4m_142bf8cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade260;
void FUN_141b41e60(void *object);

void FUN_142bf8cf0() { FUN_141b41e60(&DAT_145ade260); }
}   // namespace f4m_142bf8cf0

// @f4 0x142bf8d00
namespace f4m_142bf8d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade258;
void FUN_141b41e60(void *object);

void FUN_142bf8d00() { FUN_141b41e60(&DAT_145ade258); }
}   // namespace f4m_142bf8d00

// @f4 0x142bf8d10
namespace f4m_142bf8d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade250;
void FUN_141b41e60(void *object);

void FUN_142bf8d10() { FUN_141b41e60(&DAT_145ade250); }
}   // namespace f4m_142bf8d10

// @f4 0x142bf8d20
namespace f4m_142bf8d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade290;
void FUN_141b41e60(void *object);

void FUN_142bf8d20() { FUN_141b41e60(&DAT_145ade290); }
}   // namespace f4m_142bf8d20

// @f4 0x142bf8d30
namespace f4m_142bf8d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade270;
void FUN_141b41e60(void *object);

void FUN_142bf8d30() { FUN_141b41e60(&DAT_145ade270); }
}   // namespace f4m_142bf8d30

// @f4 0x142bf8d40
namespace f4m_142bf8d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade288;
void FUN_141b41e60(void *object);

void FUN_142bf8d40() { FUN_141b41e60(&DAT_145ade288); }
}   // namespace f4m_142bf8d40

// @f4 0x142bf8d50
namespace f4m_142bf8d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade280;
void FUN_141b41e60(void *object);

void FUN_142bf8d50() { FUN_141b41e60(&DAT_145ade280); }
}   // namespace f4m_142bf8d50

// @f4 0x142bf8d60
namespace f4m_142bf8d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade278;
void FUN_141b41e60(void *object);

void FUN_142bf8d60() { FUN_141b41e60(&DAT_145ade278); }
}   // namespace f4m_142bf8d60

// @f4 0x142bf8d70
namespace f4m_142bf8d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2b8;
void FUN_141b41e60(void *object);

void FUN_142bf8d70() { FUN_141b41e60(&DAT_145ade2b8); }
}   // namespace f4m_142bf8d70

// @f4 0x142bf8d80
namespace f4m_142bf8d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade298;
void FUN_141b41e60(void *object);

void FUN_142bf8d80() { FUN_141b41e60(&DAT_145ade298); }
}   // namespace f4m_142bf8d80

// @f4 0x142bf8d90
namespace f4m_142bf8d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2b0;
void FUN_141b41e60(void *object);

void FUN_142bf8d90() { FUN_141b41e60(&DAT_145ade2b0); }
}   // namespace f4m_142bf8d90

// @f4 0x142bf8da0
namespace f4m_142bf8da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2a8;
void FUN_141b41e60(void *object);

void FUN_142bf8da0() { FUN_141b41e60(&DAT_145ade2a8); }
}   // namespace f4m_142bf8da0

// @f4 0x142bf8db0
namespace f4m_142bf8db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2a0;
void FUN_141b41e60(void *object);

void FUN_142bf8db0() { FUN_141b41e60(&DAT_145ade2a0); }
}   // namespace f4m_142bf8db0

// @f4 0x142bf8dc0
namespace f4m_142bf8dc0 {
struct HandleRecord {
    virtual void onUnused() = 0;
    virtual void onBatchBoundary() = 0;
    volatile long useCount;
};

struct RecordSlot {
    HandleRecord* record;
    uint64_t reserved;
};

// src: global handle table at 0x1438cd038 (2^21 slots of 16 bytes).
extern "C" RecordSlot DAT_1438cd038[];

// src: reasoned name - sweeps the global handle table, dropping one use per live record and notifying on 1024-use boundaries.
void ReleaseAllHandleRecords()
{
    int i = 0x1fffff;
    RecordSlot* slot = &DAT_1438cd038[i + 1];
    for (; i >= 0; --i) {
        --slot;
        HandleRecord* record = slot->record;
        if (record) {
            long remaining = _InterlockedDecrement(&record->useCount);
            if ((remaining & 0x3ff) == 0)
                record->onBatchBoundary();
        }
    }
}
}   // namespace f4m_142bf8dc0

// @f4 0x142bf8e40
namespace f4m_142bf8e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2e0;
void FUN_141b41e60(void *object);

void FUN_142bf8e40() { FUN_141b41e60(&DAT_145ade2e0); }
}   // namespace f4m_142bf8e40

// @f4 0x142bf8e50
namespace f4m_142bf8e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2c0;
void FUN_141b41e60(void *object);

void FUN_142bf8e50() { FUN_141b41e60(&DAT_145ade2c0); }
}   // namespace f4m_142bf8e50

// @f4 0x142bf8e60
namespace f4m_142bf8e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2d8;
void FUN_141b41e60(void *object);

void FUN_142bf8e60() { FUN_141b41e60(&DAT_145ade2d8); }
}   // namespace f4m_142bf8e60

// @f4 0x142bf8e70
namespace f4m_142bf8e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2d0;
void FUN_141b41e60(void *object);

void FUN_142bf8e70() { FUN_141b41e60(&DAT_145ade2d0); }
}   // namespace f4m_142bf8e70

// @f4 0x142bf8e80
namespace f4m_142bf8e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2c8;
void FUN_141b41e60(void *object);

void FUN_142bf8e80() { FUN_141b41e60(&DAT_145ade2c8); }
}   // namespace f4m_142bf8e80

// @f4 0x142bf8e90
namespace f4m_142bf8e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2f0;
void FUN_141b41e60(void *object);

void FUN_142bf8e90() { FUN_141b41e60(&DAT_145ade2f0); }
}   // namespace f4m_142bf8e90

// @f4 0x142bf8ec0
namespace f4m_142bf8ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade318;
void FUN_141b41e60(void *object);

void FUN_142bf8ec0() { FUN_141b41e60(&DAT_145ade318); }
}   // namespace f4m_142bf8ec0

// @f4 0x142bf8ed0
namespace f4m_142bf8ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade2f8;
void FUN_141b41e60(void *object);

void FUN_142bf8ed0() { FUN_141b41e60(&DAT_145ade2f8); }
}   // namespace f4m_142bf8ed0

// @f4 0x142bf8ee0
namespace f4m_142bf8ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade310;
void FUN_141b41e60(void *object);

void FUN_142bf8ee0() { FUN_141b41e60(&DAT_145ade310); }
}   // namespace f4m_142bf8ee0

// @f4 0x142bf8ef0
namespace f4m_142bf8ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade308;
void FUN_141b41e60(void *object);

void FUN_142bf8ef0() { FUN_141b41e60(&DAT_145ade308); }
}   // namespace f4m_142bf8ef0

// @f4 0x142bf8f00
namespace f4m_142bf8f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade300;
void FUN_141b41e60(void *object);

void FUN_142bf8f00() { FUN_141b41e60(&DAT_145ade300); }
}   // namespace f4m_142bf8f00

// @f4 0x142bf8f10
namespace f4m_142bf8f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade328;
void FUN_141b41e60(void *object);

void FUN_142bf8f10() { FUN_141b41e60(&DAT_145ade328); }
}   // namespace f4m_142bf8f10

// @f4 0x142bf8f20
namespace f4m_142bf8f20 {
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
void DestroyNiPtrArray_142bf8f20() {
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
}   // namespace f4m_142bf8f20

// @f4 0x142bf8fa0
namespace f4m_142bf8fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438189b8;
void FUN_140173ae0(void *object);

void FUN_142bf8fa0() { FUN_140173ae0(&DAT_1438189b8); }
}   // namespace f4m_142bf8fa0

// @f4 0x142bf8fb0
namespace f4m_142bf8fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade350;
void FUN_141b41e60(void *object);

void FUN_142bf8fb0() { FUN_141b41e60(&DAT_145ade350); }
}   // namespace f4m_142bf8fb0

// @f4 0x142bf8fc0
namespace f4m_142bf8fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade330;
void FUN_141b41e60(void *object);

void FUN_142bf8fc0() { FUN_141b41e60(&DAT_145ade330); }
}   // namespace f4m_142bf8fc0

// @f4 0x142bf8fd0
namespace f4m_142bf8fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade348;
void FUN_141b41e60(void *object);

void FUN_142bf8fd0() { FUN_141b41e60(&DAT_145ade348); }
}   // namespace f4m_142bf8fd0

// @f4 0x142bf8fe0
namespace f4m_142bf8fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade340;
void FUN_141b41e60(void *object);

void FUN_142bf8fe0() { FUN_141b41e60(&DAT_145ade340); }
}   // namespace f4m_142bf8fe0

// @f4 0x142bf8ff0
namespace f4m_142bf8ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ade338;
void FUN_141b41e60(void *object);

void FUN_142bf8ff0() { FUN_141b41e60(&DAT_145ade338); }
}   // namespace f4m_142bf8ff0
