// src/f4staging/f4blk_142be0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bea030
namespace f4m_142bea030 {
class HandleObject
{
public:
    virtual void ReleaseResources();
    virtual void DeleteThis();

    volatile long referenceFlags;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t slotState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void FUN_142bea030()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* entry = DAT_1438cd038 + handleCount;
    do
    {
        HandleObject* object = (--entry)->object;
        if (object && !(_InterlockedDecrement(&object->referenceFlags) & 0x3ff))
        {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bea030

// @f4 0x142bea090
namespace f4m_142bea090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea090()
{
}
}   // namespace f4m_142bea090

// @f4 0x142bea0a0
namespace f4m_142bea0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea0a0()
{
}
}   // namespace f4m_142bea0a0

// @f4 0x142bea0b0
namespace f4m_142bea0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea0b0()
{
}
}   // namespace f4m_142bea0b0

// @f4 0x142bea0c0
namespace f4m_142bea0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea0c0()
{
}
}   // namespace f4m_142bea0c0

// @f4 0x142bea0d0
namespace f4m_142bea0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7480;
void FUN_141001390(void *object);

void FUN_142bea0d0() { FUN_141001390(&DAT_145ad7480); }
}   // namespace f4m_142bea0d0

// @f4 0x142bea0e0
namespace f4m_142bea0e0 {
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
extern CreatorRegistrations DAT_145ad7450;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bea0e0()
{
    DAT_145ad7450.~CreatorRegistrations();
}
}   // namespace f4m_142bea0e0

// @f4 0x142bea120
namespace f4m_142bea120 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations DAT_145ad7430;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bea120()
{
    DAT_145ad7430.~CreatorRegistrations();
}
}   // namespace f4m_142bea120

// @f4 0x142bea130
namespace f4m_142bea130 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7420;

void FUN_142bea130()
{
    DAT_145ad7420 = &DAT_142d096b8;
}
}   // namespace f4m_142bea130

// @f4 0x142bea140
namespace f4m_142bea140 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7438;

void FUN_142bea140()
{
    DAT_145ad7438 = &DAT_142d096b8;
}
}   // namespace f4m_142bea140

// @f4 0x142bea150
namespace f4m_142bea150 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7428;

void FUN_142bea150()
{
    DAT_145ad7428 = &DAT_142d096b8;
}
}   // namespace f4m_142bea150

// @f4 0x142bea160
namespace f4m_142bea160 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7440;

void FUN_142bea160()
{
    DAT_145ad7440 = &DAT_142d096b8;
}
}   // namespace f4m_142bea160

// @f4 0x142bea170
namespace f4m_142bea170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7448;

void FUN_142bea170()
{
    DAT_145ad7448 = &DAT_142d096b8;
}
}   // namespace f4m_142bea170

// @f4 0x142bea180
namespace f4m_142bea180 {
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
void FUN_142bea180()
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
}   // namespace f4m_142bea180

// @f4 0x142bea1e0
namespace f4m_142bea1e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea1e0()
{
}
}   // namespace f4m_142bea1e0

// @f4 0x142bea1f0
namespace f4m_142bea1f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea1f0()
{
}
}   // namespace f4m_142bea1f0

// @f4 0x142bea200
namespace f4m_142bea200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea200()
{
}
}   // namespace f4m_142bea200

// @f4 0x142bea210
namespace f4m_142bea210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea210()
{
}
}   // namespace f4m_142bea210

// @f4 0x142bea220
namespace f4m_142bea220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea220()
{
}
}   // namespace f4m_142bea220

// @f4 0x142bea230
namespace f4m_142bea230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea230()
{
}
}   // namespace f4m_142bea230

// @f4 0x142bea240
namespace f4m_142bea240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cd008;
void FUN_141b41e60(void *object);

void FUN_142bea240() { FUN_141b41e60(&DAT_1438cd008); }
}   // namespace f4m_142bea240

// @f4 0x142bea250
namespace f4m_142bea250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bea250() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bea250

// @f4 0x142bea260
namespace f4m_142bea260 {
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
void FUN_142bea260()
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
}   // namespace f4m_142bea260

// @f4 0x142bea2c0
namespace f4m_142bea2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea2c0()
{
}
}   // namespace f4m_142bea2c0

// @f4 0x142bea2d0
namespace f4m_142bea2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea2d0()
{
}
}   // namespace f4m_142bea2d0

// @f4 0x142bea2e0
namespace f4m_142bea2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea2e0()
{
}
}   // namespace f4m_142bea2e0

// @f4 0x142bea2f0
namespace f4m_142bea2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea2f0()
{
}
}   // namespace f4m_142bea2f0

// @f4 0x142bea300
namespace f4m_142bea300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7610;
void FUN_141001390(void *object);

void FUN_142bea300() { FUN_141001390(&DAT_145ad7610); }
}   // namespace f4m_142bea300

// @f4 0x142bea310
namespace f4m_142bea310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75c0;
void FUN_141001390(void *object);

void FUN_142bea310() { FUN_141001390(&DAT_145ad75c0); }
}   // namespace f4m_142bea310

// @f4 0x142bea320
namespace f4m_142bea320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75f0;
void FUN_141001390(void *object);

void FUN_142bea320() { FUN_141001390(&DAT_145ad75f0); }
}   // namespace f4m_142bea320

// @f4 0x142bea330
namespace f4m_142bea330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75e0;
void FUN_141001390(void *object);

void FUN_142bea330() { FUN_141001390(&DAT_145ad75e0); }
}   // namespace f4m_142bea330

// @f4 0x142bea340
namespace f4m_142bea340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75d0;
void FUN_141001390(void *object);

void FUN_142bea340() { FUN_141001390(&DAT_145ad75d0); }
}   // namespace f4m_142bea340

// @f4 0x142bea350
namespace f4m_142bea350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7620;
void FUN_141001390(void *object);

void FUN_142bea350() { FUN_141001390(&DAT_145ad7620); }
}   // namespace f4m_142bea350

// @f4 0x142bea360
namespace f4m_142bea360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7640;
void FUN_141001390(void *object);

void FUN_142bea360() { FUN_141001390(&DAT_145ad7640); }
}   // namespace f4m_142bea360

// @f4 0x142bea370
namespace f4m_142bea370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7630;
void FUN_141001390(void *object);

void FUN_142bea370() { FUN_141001390(&DAT_145ad7630); }
}   // namespace f4m_142bea370

// @f4 0x142bea380
namespace f4m_142bea380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7600;
void FUN_141001390(void *object);

void FUN_142bea380() { FUN_141001390(&DAT_145ad7600); }
}   // namespace f4m_142bea380

// @f4 0x142bea390
namespace f4m_142bea390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7680;
void FUN_141001390(void *object);

void FUN_142bea390() { FUN_141001390(&DAT_145ad7680); }
}   // namespace f4m_142bea390

// @f4 0x142bea3a0
namespace f4m_142bea3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7650;
void FUN_141001390(void *object);

void FUN_142bea3a0() { FUN_141001390(&DAT_145ad7650); }
}   // namespace f4m_142bea3a0

// @f4 0x142bea3b0
namespace f4m_142bea3b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7660;
void FUN_141001390(void *object);

void FUN_142bea3b0() { FUN_141001390(&DAT_145ad7660); }
}   // namespace f4m_142bea3b0

// @f4 0x142bea3c0
namespace f4m_142bea3c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7670;
void FUN_141001390(void *object);

void FUN_142bea3c0() { FUN_141001390(&DAT_145ad7670); }
}   // namespace f4m_142bea3c0

// @f4 0x142bea450
namespace f4m_142bea450 {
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
void DestroyNiPtrArray_142bea450() {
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
}   // namespace f4m_142bea450

// @f4 0x142bea4b0
namespace f4m_142bea4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea4b0()
{
}
}   // namespace f4m_142bea4b0

// @f4 0x142bea4c0
namespace f4m_142bea4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea4c0()
{
}
}   // namespace f4m_142bea4c0

// @f4 0x142bea4d0
namespace f4m_142bea4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea4d0()
{
}
}   // namespace f4m_142bea4d0

// @f4 0x142bea4e0
namespace f4m_142bea4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea4e0()
{
}
}   // namespace f4m_142bea4e0

// @f4 0x142bea4f0
namespace f4m_142bea4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad76d8;
void FUN_141001390(void *object);

void FUN_142bea4f0() { FUN_141001390(&DAT_145ad76d8); }
}   // namespace f4m_142bea4f0

// @f4 0x142bea500
namespace f4m_142bea500 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad76e8;

void FUN_142bea500()
{
    DAT_145ad76e8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea500

// @f4 0x142bea510
namespace f4m_142bea510 {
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
void FUN_142bea510()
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
}   // namespace f4m_142bea510

// @f4 0x142bea570
namespace f4m_142bea570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea570()
{
}
}   // namespace f4m_142bea570

// @f4 0x142bea580
namespace f4m_142bea580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea580()
{
}
}   // namespace f4m_142bea580

// @f4 0x142bea590
namespace f4m_142bea590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea590()
{
}
}   // namespace f4m_142bea590

// @f4 0x142bea5a0
namespace f4m_142bea5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea5a0()
{
}
}   // namespace f4m_142bea5a0

// @f4 0x142bea5b0
namespace f4m_142bea5b0 {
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
void DestroyNiPtrArray_142bea5b0() {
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
}   // namespace f4m_142bea5b0

// @f4 0x142bea610
namespace f4m_142bea610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea610()
{
}
}   // namespace f4m_142bea610

// @f4 0x142bea620
namespace f4m_142bea620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea620()
{
}
}   // namespace f4m_142bea620

// @f4 0x142bea630
namespace f4m_142bea630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea630()
{
}
}   // namespace f4m_142bea630

// @f4 0x142bea640
namespace f4m_142bea640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea640()
{
}
}   // namespace f4m_142bea640

// @f4 0x142bea650
namespace f4m_142bea650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437b8a68;
void FUN_140173ae0(void *object);

void FUN_142bea650() { FUN_140173ae0(&DAT_1437b8a68); }
}   // namespace f4m_142bea650

// @f4 0x142bea660
namespace f4m_142bea660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77b8;

void FUN_142bea660()
{
    DAT_145ad77b8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea660

// @f4 0x142bea670
namespace f4m_142bea670 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77a8;

void FUN_142bea670()
{
    DAT_145ad77a8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea670

// @f4 0x142bea680
namespace f4m_142bea680 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77d0;

void FUN_142bea680()
{
    DAT_145ad77d0 = &DAT_142d096b8;
}
}   // namespace f4m_142bea680

// @f4 0x142bea690
namespace f4m_142bea690 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77b0;

void FUN_142bea690()
{
    DAT_145ad77b0 = &DAT_142d096b8;
}
}   // namespace f4m_142bea690

// @f4 0x142bea6a0
namespace f4m_142bea6a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77c8;

void FUN_142bea6a0()
{
    DAT_145ad77c8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea6a0

// @f4 0x142bea6b0
namespace f4m_142bea6b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77c0;

void FUN_142bea6b0()
{
    DAT_145ad77c0 = &DAT_142d096b8;
}
}   // namespace f4m_142bea6b0

// @f4 0x142bea6c0
namespace f4m_142bea6c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77d8;

void FUN_142bea6c0()
{
    DAT_145ad77d8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea6c0

// @f4 0x142bea6d0
namespace f4m_142bea6d0 {
// A reference-counted object whose low 10 count bits hold the references.
struct HandleRefObject142be {
    virtual void Unused0();
    virtual void DeleteThis();
    long refCount;
};

struct HandleEntry142be {
    HandleRefObject142be* object;
    uint64_t handleBits;
};

extern HandleEntry142be DAT_1438cd038[0x200000];

// src: reasoned name (exit-time destructor releasing every object of a 0x200000-entry handle array)
void FUN_142bea6d0()
{
    int i = 0x1fffff;
    HandleEntry142be* entry = &DAT_1438cd038[0x200000];
    for (; i >= 0; --i) {
        --entry;
        HandleRefObject142be* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142bea6d0

// @f4 0x142bea730
namespace f4m_142bea730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea730()
{
}
}   // namespace f4m_142bea730

// @f4 0x142bea740
namespace f4m_142bea740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea740()
{
}
}   // namespace f4m_142bea740

// @f4 0x142bea750
namespace f4m_142bea750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea750()
{
}
}   // namespace f4m_142bea750

// @f4 0x142bea760
namespace f4m_142bea760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bea760()
{
}
}   // namespace f4m_142bea760

// @f4 0x142bea770
namespace f4m_142bea770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437b9b48;
void FUN_140173ae0(void *object);

void FUN_142bea770() { FUN_140173ae0(&DAT_1437b9b48); }
}   // namespace f4m_142bea770

// @f4 0x142bea780
namespace f4m_142bea780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7b20;
void FUN_141001390(void *object);

void FUN_142bea780() { FUN_141001390(&DAT_145ad7b20); }
}   // namespace f4m_142bea780

// @f4 0x142bea790
namespace f4m_142bea790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7b40;
void FUN_141001390(void *object);

void FUN_142bea790() { FUN_141001390(&DAT_145ad7b40); }
}   // namespace f4m_142bea790

// @f4 0x142bea7a0
namespace f4m_142bea7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7b30;
void FUN_141001390(void *object);

void FUN_142bea7a0() { FUN_141001390(&DAT_145ad7b30); }
}   // namespace f4m_142bea7a0

// @f4 0x142bea7b0
namespace f4m_142bea7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7af0;
void FUN_141001390(void *object);

void FUN_142bea7b0() { FUN_141001390(&DAT_145ad7af0); }
}   // namespace f4m_142bea7b0

// @f4 0x142bea7c0
namespace f4m_142bea7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7b50;
void FUN_141001390(void *object);

void FUN_142bea7c0() { FUN_141001390(&DAT_145ad7b50); }
}   // namespace f4m_142bea7c0

// @f4 0x142bea7d0
namespace f4m_142bea7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7b10;
void FUN_141001390(void *object);

void FUN_142bea7d0() { FUN_141001390(&DAT_145ad7b10); }
}   // namespace f4m_142bea7d0

// @f4 0x142bea7e0
namespace f4m_142bea7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7b00;
void FUN_141001390(void *object);

void FUN_142bea7e0() { FUN_141001390(&DAT_145ad7b00); }
}   // namespace f4m_142bea7e0

// @f4 0x142bea7f0
namespace f4m_142bea7f0 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
};
extern CreatorRegistrations DAT_145ad7a20;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bea7f0()
{
    DAT_145ad7a20.~CreatorRegistrations();
}
}   // namespace f4m_142bea7f0

// @f4 0x142bea820
namespace f4m_142bea820 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad79f8;
extern void* DAT_145ad7a00;
extern void* DAT_145ad7a08;
extern void* DAT_145ad7a10;
extern void* DAT_145ad7a18;

void* FUN_142bea820()
{
    DAT_145ad7a18 = DAT_142d096b8;
    DAT_145ad7a10 = DAT_142d096b8;
    DAT_145ad7a08 = DAT_142d096b8;
    DAT_145ad7a00 = DAT_142d096b8;
    DAT_145ad79f8 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea820

// @f4 0x142bea850
namespace f4m_142bea850 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad79d0;
extern void* DAT_145ad79d8;
extern void* DAT_145ad79e0;
extern void* DAT_145ad79e8;
extern void* DAT_145ad79f0;

void* FUN_142bea850()
{
    DAT_145ad79f0 = DAT_142d096b8;
    DAT_145ad79e8 = DAT_142d096b8;
    DAT_145ad79e0 = DAT_142d096b8;
    DAT_145ad79d8 = DAT_142d096b8;
    DAT_145ad79d0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea850

// @f4 0x142bea880
namespace f4m_142bea880 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7958;
extern void* DAT_145ad7960;
extern void* DAT_145ad7968;
extern void* DAT_145ad7970;
extern void* DAT_145ad7978;

void* FUN_142bea880()
{
    DAT_145ad7978 = DAT_142d096b8;
    DAT_145ad7970 = DAT_142d096b8;
    DAT_145ad7968 = DAT_142d096b8;
    DAT_145ad7960 = DAT_142d096b8;
    DAT_145ad7958 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea880

// @f4 0x142bea8b0
namespace f4m_142bea8b0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7930;
extern void* DAT_145ad7938;
extern void* DAT_145ad7940;
extern void* DAT_145ad7948;
extern void* DAT_145ad7950;

void* FUN_142bea8b0()
{
    DAT_145ad7950 = DAT_142d096b8;
    DAT_145ad7948 = DAT_142d096b8;
    DAT_145ad7940 = DAT_142d096b8;
    DAT_145ad7938 = DAT_142d096b8;
    DAT_145ad7930 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea8b0

// @f4 0x142bea8e0
namespace f4m_142bea8e0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad79a8;
extern void* DAT_145ad79b0;
extern void* DAT_145ad79b8;
extern void* DAT_145ad79c0;
extern void* DAT_145ad79c8;

void* FUN_142bea8e0()
{
    DAT_145ad79c8 = DAT_142d096b8;
    DAT_145ad79c0 = DAT_142d096b8;
    DAT_145ad79b8 = DAT_142d096b8;
    DAT_145ad79b0 = DAT_142d096b8;
    DAT_145ad79a8 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea8e0

// @f4 0x142bea910
namespace f4m_142bea910 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7980;
extern void* DAT_145ad7988;
extern void* DAT_145ad7990;
extern void* DAT_145ad7998;
extern void* DAT_145ad79a0;

void* FUN_142bea910()
{
    DAT_145ad79a0 = DAT_142d096b8;
    DAT_145ad7998 = DAT_142d096b8;
    DAT_145ad7990 = DAT_142d096b8;
    DAT_145ad7988 = DAT_142d096b8;
    DAT_145ad7980 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea910

// @f4 0x142bea940
namespace f4m_142bea940 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7868;
extern void* DAT_145ad7870;
extern void* DAT_145ad7878;
extern void* DAT_145ad7880;
extern void* DAT_145ad7888;

void* FUN_142bea940()
{
    DAT_145ad7888 = DAT_142d096b8;
    DAT_145ad7880 = DAT_142d096b8;
    DAT_145ad7878 = DAT_142d096b8;
    DAT_145ad7870 = DAT_142d096b8;
    DAT_145ad7868 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea940

// @f4 0x142bea970
namespace f4m_142bea970 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7a98;
extern void* DAT_145ad7aa0;
extern void* DAT_145ad7aa8;
extern void* DAT_145ad7ab0;
extern void* DAT_145ad7ab8;

void* FUN_142bea970()
{
    DAT_145ad7ab8 = DAT_142d096b8;
    DAT_145ad7ab0 = DAT_142d096b8;
    DAT_145ad7aa8 = DAT_142d096b8;
    DAT_145ad7aa0 = DAT_142d096b8;
    DAT_145ad7a98 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea970

// @f4 0x142bea9a0
namespace f4m_142bea9a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7a70;
extern void* DAT_145ad7a78;
extern void* DAT_145ad7a80;
extern void* DAT_145ad7a88;
extern void* DAT_145ad7a90;

void* FUN_142bea9a0()
{
    DAT_145ad7a90 = DAT_142d096b8;
    DAT_145ad7a88 = DAT_142d096b8;
    DAT_145ad7a80 = DAT_142d096b8;
    DAT_145ad7a78 = DAT_142d096b8;
    DAT_145ad7a70 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea9a0

// @f4 0x142bea9d0
namespace f4m_142bea9d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad78b8;
extern void* DAT_145ad78c0;
extern void* DAT_145ad78c8;
extern void* DAT_145ad78d0;
extern void* DAT_145ad78d8;

void* FUN_142bea9d0()
{
    DAT_145ad78d8 = DAT_142d096b8;
    DAT_145ad78d0 = DAT_142d096b8;
    DAT_145ad78c8 = DAT_142d096b8;
    DAT_145ad78c0 = DAT_142d096b8;
    DAT_145ad78b8 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea9d0

// @f4 0x142beaa00
namespace f4m_142beaa00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7ac0;
extern void* DAT_145ad7ac8;
extern void* DAT_145ad7ad0;
extern void* DAT_145ad7ad8;
extern void* DAT_145ad7ae0;

void* FUN_142beaa00()
{
    DAT_145ad7ae0 = DAT_142d096b8;
    DAT_145ad7ad8 = DAT_142d096b8;
    DAT_145ad7ad0 = DAT_142d096b8;
    DAT_145ad7ac8 = DAT_142d096b8;
    DAT_145ad7ac0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa00

// @f4 0x142beaa30
namespace f4m_142beaa30 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7908;
extern void* DAT_145ad7910;
extern void* DAT_145ad7918;
extern void* DAT_145ad7920;
extern void* DAT_145ad7928;

void* FUN_142beaa30()
{
    DAT_145ad7928 = DAT_142d096b8;
    DAT_145ad7920 = DAT_142d096b8;
    DAT_145ad7918 = DAT_142d096b8;
    DAT_145ad7910 = DAT_142d096b8;
    DAT_145ad7908 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa30

// @f4 0x142beaa60
namespace f4m_142beaa60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad78e0;
extern void* DAT_145ad78e8;
extern void* DAT_145ad78f0;
extern void* DAT_145ad78f8;
extern void* DAT_145ad7900;

void* FUN_142beaa60()
{
    DAT_145ad7900 = DAT_142d096b8;
    DAT_145ad78f8 = DAT_142d096b8;
    DAT_145ad78f0 = DAT_142d096b8;
    DAT_145ad78e8 = DAT_142d096b8;
    DAT_145ad78e0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa60

// @f4 0x142beaa90
namespace f4m_142beaa90 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7a48;
extern void* DAT_145ad7a50;
extern void* DAT_145ad7a58;
extern void* DAT_145ad7a60;
extern void* DAT_145ad7a68;

void* FUN_142beaa90()
{
    DAT_145ad7a68 = DAT_142d096b8;
    DAT_145ad7a60 = DAT_142d096b8;
    DAT_145ad7a58 = DAT_142d096b8;
    DAT_145ad7a50 = DAT_142d096b8;
    DAT_145ad7a48 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa90

// @f4 0x142beaac0
namespace f4m_142beaac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7890;
extern void* DAT_145ad7898;
extern void* DAT_145ad78a0;
extern void* DAT_145ad78a8;
extern void* DAT_145ad78b0;

void* FUN_142beaac0()
{
    DAT_145ad78b0 = DAT_142d096b8;
    DAT_145ad78a8 = DAT_142d096b8;
    DAT_145ad78a0 = DAT_142d096b8;
    DAT_145ad7898 = DAT_142d096b8;
    DAT_145ad7890 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaac0

// @f4 0x142beaaf0
namespace f4m_142beaaf0 {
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
void FUN_142beaaf0()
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
}   // namespace f4m_142beaaf0

// @f4 0x142beab50
namespace f4m_142beab50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beab50()
{
}
}   // namespace f4m_142beab50

// @f4 0x142beab60
namespace f4m_142beab60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beab60()
{
}
}   // namespace f4m_142beab60

// @f4 0x142beab70
namespace f4m_142beab70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beab70()
{
}
}   // namespace f4m_142beab70

// @f4 0x142beab80
namespace f4m_142beab80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beab80()
{
}
}   // namespace f4m_142beab80

// @f4 0x142beac10
namespace f4m_142beac10 {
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
void DestroyNiPtrArray_142beac10() {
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
}   // namespace f4m_142beac10

// @f4 0x142beac70
namespace f4m_142beac70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beac70()
{
}
}   // namespace f4m_142beac70

// @f4 0x142beac80
namespace f4m_142beac80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beac80()
{
}
}   // namespace f4m_142beac80

// @f4 0x142beac90
namespace f4m_142beac90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beac90()
{
}
}   // namespace f4m_142beac90

// @f4 0x142beaca0
namespace f4m_142beaca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8560;
void FUN_141001390(void *object);

void FUN_142beaca0() { FUN_141001390(&DAT_145ad8560); }
}   // namespace f4m_142beaca0

// @f4 0x142beacb0
namespace f4m_142beacb0 {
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
void DestroyNiPtrArray_142beacb0() {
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
}   // namespace f4m_142beacb0

// @f4 0x142bead10
namespace f4m_142bead10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bead10()
{
}
}   // namespace f4m_142bead10

// @f4 0x142bead20
namespace f4m_142bead20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bead20()
{
}
}   // namespace f4m_142bead20

// @f4 0x142bead30
namespace f4m_142bead30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bead30()
{
}
}   // namespace f4m_142bead30

// @f4 0x142bead40
namespace f4m_142bead40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c69d00[];
extern unsigned char DAT_142c69d18[];
extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad85f8;
extern void* DAT_145ad8600;
extern void* DAT_145ad8608;
extern void* DAT_145ad8610;
extern void* DAT_145ad8618;
extern void* DAT_145ad8620;

void* FUN_142bead40()
{
    DAT_145ad8620 = DAT_142d096b8;
    DAT_145ad8618 = DAT_142d096b8;
    DAT_145ad8610 = DAT_142d096b8;
    DAT_145ad8608 = DAT_142d096b8;
    DAT_145ad8600 = DAT_142c69d00;
    DAT_145ad85f8 = DAT_142c69d18;
    return DAT_142c69d18;
}
}   // namespace f4m_142bead40

// @f4 0x142beadc0
namespace f4m_142beadc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad85d8;

void FUN_142beadc0()
{
    DAT_145ad85d8 = &DAT_142d096b8;
}
}   // namespace f4m_142beadc0

// @f4 0x142beadd0
namespace f4m_142beadd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad85e0;

void FUN_142beadd0()
{
    DAT_145ad85e0 = &DAT_142d096b8;
}
}   // namespace f4m_142beadd0

// @f4 0x142beade0
namespace f4m_142beade0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad85e8;

void FUN_142beade0()
{
    DAT_145ad85e8 = &DAT_142d096b8;
}
}   // namespace f4m_142beade0

// @f4 0x142beadf0
namespace f4m_142beadf0 {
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
void DestroyNiPtrArray_142beadf0() {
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
}   // namespace f4m_142beadf0

// @f4 0x142beae50
namespace f4m_142beae50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beae50()
{
}
}   // namespace f4m_142beae50

// @f4 0x142beae60
namespace f4m_142beae60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beae60()
{
}
}   // namespace f4m_142beae60

// @f4 0x142beae70
namespace f4m_142beae70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beae70()
{
}
}   // namespace f4m_142beae70

// @f4 0x142beaec0
namespace f4m_142beaec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86d0;

void FUN_142beaec0()
{
    DAT_145ad86d0 = &DAT_142d096b8;
}
}   // namespace f4m_142beaec0

// @f4 0x142beaed0
namespace f4m_142beaed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86c8;

void FUN_142beaed0()
{
    DAT_145ad86c8 = &DAT_142d096b8;
}
}   // namespace f4m_142beaed0

// @f4 0x142beaee0
namespace f4m_142beaee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86d8;

void FUN_142beaee0()
{
    DAT_145ad86d8 = &DAT_142d096b8;
}
}   // namespace f4m_142beaee0

// @f4 0x142beaef0
namespace f4m_142beaef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86c0;

void FUN_142beaef0()
{
    DAT_145ad86c0 = &DAT_142d096b8;
}
}   // namespace f4m_142beaef0

// @f4 0x142beaf00
namespace f4m_142beaf00 {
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
void FUN_142beaf00()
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
}   // namespace f4m_142beaf00

// @f4 0x142beaf60
namespace f4m_142beaf60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beaf60()
{
}
}   // namespace f4m_142beaf60

// @f4 0x142beaf70
namespace f4m_142beaf70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beaf70()
{
}
}   // namespace f4m_142beaf70

// @f4 0x142beaf80
namespace f4m_142beaf80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beaf80()
{
}
}   // namespace f4m_142beaf80

// @f4 0x142beaf90
namespace f4m_142beaf90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beaf90()
{
}
}   // namespace f4m_142beaf90

// @f4 0x142beafa0
namespace f4m_142beafa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beafa0()
{
}
}   // namespace f4m_142beafa0

// @f4 0x142beaff0
namespace f4m_142beaff0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad8760;

void FUN_142beaff0()
{
    DAT_145ad8760 = &DAT_142d096b8;
}
}   // namespace f4m_142beaff0
