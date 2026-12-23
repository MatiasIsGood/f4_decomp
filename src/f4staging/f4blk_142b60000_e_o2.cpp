// src/f4staging/f4blk_142b60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x142b6e020
namespace f4m_142b6e020 {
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
void DestroyNiPtrArray_142b6e020() {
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
}   // namespace f4m_142b6e020

// @f4 0x142b6e080
namespace f4m_142b6e080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e080()
{
}
}   // namespace f4m_142b6e080

// @f4 0x142b6e090
namespace f4m_142b6e090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e090()
{
}
}   // namespace f4m_142b6e090

// @f4 0x142b6e0a0
namespace f4m_142b6e0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e0a0()
{
}
}   // namespace f4m_142b6e0a0

// @f4 0x142b6e0b0
namespace f4m_142b6e0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daae0;
void FUN_141b41e60(void *object);

void FUN_142b6e0b0() { FUN_141b41e60(&DAT_1459daae0); }
}   // namespace f4m_142b6e0b0

// @f4 0x142b6e0c0
namespace f4m_142b6e0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714c10;
void FUN_1405a0180(void *object);

void FUN_142b6e0c0() { FUN_1405a0180(&DAT_143714c10); }
}   // namespace f4m_142b6e0c0

// @f4 0x142b6e0d0
namespace f4m_142b6e0d0 {
extern unsigned char DAT_142cb7de0[];
extern void* DAT_1459daaf0;

void FUN_140434490(void* object);
void FUN_140434360(void* object);

void FUN_142b6e0d0()
{
    DAT_1459daaf0 = DAT_142cb7de0;
    FUN_140434490(&DAT_1459daaf0);
    FUN_140434360(&DAT_1459daaf0);
}
}   // namespace f4m_142b6e0d0

// @f4 0x142b6e100
namespace f4m_142b6e100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dab70;
void FUN_1402d1cf0(void *object);

void FUN_142b6e100() { FUN_1402d1cf0(&DAT_1459dab70); }
}   // namespace f4m_142b6e100

// @f4 0x142b6e110
namespace f4m_142b6e110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daba8;
void FUN_1402d1cf0(void *object);

void FUN_142b6e110() { FUN_1402d1cf0(&DAT_1459daba8); }
}   // namespace f4m_142b6e110

// @f4 0x142b6e160
namespace f4m_142b6e160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dabe0;
void FUN_141b41e60(void *object);

void FUN_142b6e160() { FUN_141b41e60(&DAT_1459dabe0); }
}   // namespace f4m_142b6e160

// @f4 0x142b6e170
namespace f4m_142b6e170 {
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
void DestroyNiPtrArray_142b6e170() {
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
}   // namespace f4m_142b6e170

// @f4 0x142b6e210
namespace f4m_142b6e210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e210()
{
}
}   // namespace f4m_142b6e210

// @f4 0x142b6e280
namespace f4m_142b6e280 {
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
void DestroyNiPtrArray_142b6e280() {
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
}   // namespace f4m_142b6e280

// @f4 0x142b6e380
namespace f4m_142b6e380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e380()
{
}
}   // namespace f4m_142b6e380

// @f4 0x142b6e3c0
namespace f4m_142b6e3c0 {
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
void FUN_142b6e3c0()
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
}   // namespace f4m_142b6e3c0

// @f4 0x142b6e450
namespace f4m_142b6e450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715308;
void FUN_1405cc270(void *object);

void FUN_142b6e450() { FUN_1405cc270(&DAT_143715308); }
}   // namespace f4m_142b6e450

// @f4 0x142b6e460
namespace f4m_142b6e460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daed0;
void FUN_1405cbab0(void *object);

void FUN_142b6e460() { FUN_1405cbab0(&DAT_1459daed0); }
}   // namespace f4m_142b6e460

// @f4 0x142b6e470
namespace f4m_142b6e470 {
struct RefStub
{
    virtual void v0();
    virtual void Release();
    long count;
};

struct EntryStub
{
    RefStub *ref;
    void *unk8;
};

extern "C" EntryStub DAT_1458cd038[1];

// src: reasoned name - walks the global entry table backwards and releases every reference-counted pointer.
void ReleaseGlobalEntries()
{
    int i = 0x1fffff;
    EntryStub *e = DAT_1458cd038;
    for (; i >= 0; --i) {
        EntryStub *cur = e - 1;
        RefStub *p = cur->ref;
        e = cur;
        if (p != 0) {
            long prev = _InterlockedExchangeAdd(&p->count, -1);
            if (((prev - 1) & 0x3ff) == 0)
                p->Release();
        }
    }
}
}   // namespace f4m_142b6e470

// @f4 0x142b6e4d0
namespace f4m_142b6e4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e4d0()
{
}
}   // namespace f4m_142b6e4d0

// @f4 0x142b6e4e0
namespace f4m_142b6e4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e4e0()
{
}
}   // namespace f4m_142b6e4e0

// @f4 0x142b6e4f0
namespace f4m_142b6e4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e4f0()
{
}
}   // namespace f4m_142b6e4f0

// @f4 0x142b6e500
namespace f4m_142b6e500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e500()
{
}
}   // namespace f4m_142b6e500

// @f4 0x142b6e510
namespace f4m_142b6e510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e510()
{
}
}   // namespace f4m_142b6e510

// @f4 0x142b6e520
namespace f4m_142b6e520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e520()
{
}
}   // namespace f4m_142b6e520

// @f4 0x142b6e530
namespace f4m_142b6e530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e530()
{
}
}   // namespace f4m_142b6e530

// @f4 0x142b6e540
namespace f4m_142b6e540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e540()
{
}
}   // namespace f4m_142b6e540

// @f4 0x142b6e550
namespace f4m_142b6e550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e550()
{
}
}   // namespace f4m_142b6e550

// @f4 0x142b6e560
namespace f4m_142b6e560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6e560()
{
}
}   // namespace f4m_142b6e560

// @f4 0x142b6e570
namespace f4m_142b6e570 {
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

// src: STRING "fNPCGeneticVariation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437152e8;

void SettingDestructor_fNPCGeneticVariation()
{
    DAT_1437152e8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437152e8);

    FUN_141c91ef0(&DAT_1437152e8);
}
}   // namespace f4m_142b6e570

// @f4 0x142b6e5b0
namespace f4m_142b6e5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437153a0;
void FUN_14032b6b0(void *object);

void FUN_142b6e5b0() { FUN_14032b6b0(&DAT_1437153a0); }
}   // namespace f4m_142b6e5b0

// @f4 0x142b6e5c0
namespace f4m_142b6e5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dae98;
void FUN_1402d1cf0(void *object);

void FUN_142b6e5c0() { FUN_1402d1cf0(&DAT_1459dae98); }
}   // namespace f4m_142b6e5c0

// @f4 0x142b6e5d0
namespace f4m_142b6e5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715370;
void FUN_1405cc1b0(void *object);

void FUN_142b6e5d0() { FUN_1405cc1b0(&DAT_143715370); }
}   // namespace f4m_142b6e5d0

// @f4 0x142b6e5e0
namespace f4m_142b6e5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dad08;
void FUN_1402d1cf0(void *object);

void FUN_142b6e5e0() { FUN_1402d1cf0(&DAT_1459dad08); }
}   // namespace f4m_142b6e5e0

// @f4 0x142b6e5f0
namespace f4m_142b6e5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf10;
void FUN_141b41e60(void *object);

void FUN_142b6e5f0() { FUN_141b41e60(&DAT_1459daf10); }
}   // namespace f4m_142b6e5f0

// @f4 0x142b6e600
namespace f4m_142b6e600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437156d0;
void FUN_1405cc3f0(void *object);

void FUN_142b6e600() { FUN_1405cc3f0(&DAT_1437156d0); }
}   // namespace f4m_142b6e600

// @f4 0x142b6e610
namespace f4m_142b6e610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dae20;
void FUN_1402d1cf0(void *object);

void FUN_142b6e610() { FUN_1402d1cf0(&DAT_1459dae20); }
}   // namespace f4m_142b6e610

// @f4 0x142b6e620
namespace f4m_142b6e620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dadb0;
void FUN_1402d1cf0(void *object);

void FUN_142b6e620() { FUN_1402d1cf0(&DAT_1459dadb0); }
}   // namespace f4m_142b6e620

// @f4 0x142b6e630
namespace f4m_142b6e630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dad78;
void FUN_1402d1cf0(void *object);

void FUN_142b6e630() { FUN_1402d1cf0(&DAT_1459dad78); }
}   // namespace f4m_142b6e630

// @f4 0x142b6e640
namespace f4m_142b6e640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dad40;
void FUN_1402d1cf0(void *object);

void FUN_142b6e640() { FUN_1402d1cf0(&DAT_1459dad40); }
}   // namespace f4m_142b6e640

// @f4 0x142b6e650
namespace f4m_142b6e650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf08;
void FUN_141b41e60(void *object);

void FUN_142b6e650() { FUN_141b41e60(&DAT_1459daf08); }
}   // namespace f4m_142b6e650

// @f4 0x142b6e660
namespace f4m_142b6e660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daee8;
void FUN_141b41e60(void *object);

void FUN_142b6e660() { FUN_141b41e60(&DAT_1459daee8); }
}   // namespace f4m_142b6e660

// @f4 0x142b6e670
namespace f4m_142b6e670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daef8;
void FUN_141b41e60(void *object);

void FUN_142b6e670() { FUN_141b41e60(&DAT_1459daef8); }
}   // namespace f4m_142b6e670

// @f4 0x142b6e680
namespace f4m_142b6e680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daef0;
void FUN_141b41e60(void *object);

void FUN_142b6e680() { FUN_141b41e60(&DAT_1459daef0); }
}   // namespace f4m_142b6e680

// @f4 0x142b6e690
namespace f4m_142b6e690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf00;
void FUN_141b41e60(void *object);

void FUN_142b6e690() { FUN_141b41e60(&DAT_1459daf00); }
}   // namespace f4m_142b6e690

// @f4 0x142b6e6a0
namespace f4m_142b6e6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daee0;
void FUN_141b41e60(void *object);

void FUN_142b6e6a0() { FUN_141b41e60(&DAT_1459daee0); }
}   // namespace f4m_142b6e6a0

// @f4 0x142b6e6b0
namespace f4m_142b6e6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf18;
void FUN_141b41e60(void *object);

void FUN_142b6e6b0() { FUN_141b41e60(&DAT_1459daf18); }
}   // namespace f4m_142b6e6b0

// @f4 0x142b6e6c0
namespace f4m_142b6e6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dade8;
void FUN_1402d1cf0(void *object);

void FUN_142b6e6c0() { FUN_1402d1cf0(&DAT_1459dade8); }
}   // namespace f4m_142b6e6c0

// @f4 0x142b6e6d0
namespace f4m_142b6e6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dae58;
void FUN_1402d1cf0(void *object);

void FUN_142b6e6d0() { FUN_1402d1cf0(&DAT_1459dae58); }
}   // namespace f4m_142b6e6d0

// @f4 0x142b6e6e0
namespace f4m_142b6e6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf20;
void FUN_141b41e60(void *object);

void FUN_142b6e6e0() { FUN_141b41e60(&DAT_1459daf20); }
}   // namespace f4m_142b6e6e0

// @f4 0x142b6e6f0
namespace f4m_142b6e6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437154a8;
void FUN_1405cc330(void *object);

void FUN_142b6e6f0() { FUN_1405cc330(&DAT_1437154a8); }
}   // namespace f4m_142b6e6f0

// @f4 0x142b6e780
namespace f4m_142b6e780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf28;
void FUN_141b41e60(void *object);

void FUN_142b6e780() { FUN_141b41e60(&DAT_1459daf28); }
}   // namespace f4m_142b6e780

// @f4 0x142b6eac0
namespace f4m_142b6eac0 {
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

// src: STRING "sGenderFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437156b0;

void SettingDestructor_sGenderFemale()
{
    DAT_1437156b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437156b0);

    FUN_141c91ef0(&DAT_1437156b0);
}
}   // namespace f4m_142b6eac0

// @f4 0x142b6eb00
namespace f4m_142b6eb00 {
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

// src: STRING "sGenderMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715698;

void SettingDestructor_sGenderMale()
{
    DAT_143715698 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715698);

    FUN_141c91ef0(&DAT_143715698);
}
}   // namespace f4m_142b6eb00

// @f4 0x142b6eb40
namespace f4m_142b6eb40 {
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

// src: STRING "sPronounFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715590;

void SettingDestructor_sPronounFemale()
{
    DAT_143715590 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715590);

    FUN_141c91ef0(&DAT_143715590);
}
}   // namespace f4m_142b6eb40

// @f4 0x142b6eb80
namespace f4m_142b6eb80 {
struct GameSetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct SettingRegistry
{
    virtual void Reset();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting DAT_143715680;
extern SettingRegistry* DAT_1458e1030;
extern const void* DAT_142c4a918[];

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142b6eb80()
{
    DAT_143715680.dispatch = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715680);
    return FUN_141c91ef0(&DAT_143715680);
}
}   // namespace f4m_142b6eb80

// @f4 0x142b6ebc0
namespace f4m_142b6ebc0 {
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

// src: STRING "sPronounIntMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715668;

void SettingDestructor_sPronounIntMale()
{
    DAT_143715668 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715668);

    FUN_141c91ef0(&DAT_143715668);
}
}   // namespace f4m_142b6ebc0

// @f4 0x142b6ec00
namespace f4m_142b6ec00 {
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

// src: STRING "sPronounMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715578;

void SettingDestructor_sPronounMale()
{
    DAT_143715578 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715578);

    FUN_141c91ef0(&DAT_143715578);
}
}   // namespace f4m_142b6ec00

// @f4 0x142b6ec40
namespace f4m_142b6ec40 {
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

// src: STRING "sPronounObjFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155c0;

void SettingDestructor_sPronounObjFemale()
{
    DAT_1437155c0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437155c0);

    FUN_141c91ef0(&DAT_1437155c0);
}
}   // namespace f4m_142b6ec40

// @f4 0x142b6ec80
namespace f4m_142b6ec80 {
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

// src: STRING "sPronounObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155a8;

void SettingDestructor_sPronounObjMale()
{
    DAT_1437155a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437155a8);

    FUN_141c91ef0(&DAT_1437155a8);
}
}   // namespace f4m_142b6ec80

// @f4 0x142b6ecc0
namespace f4m_142b6ecc0 {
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

// src: STRING "sPronounPosFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155f0;

void SettingDestructor_sPronounPosFemale()
{
    DAT_1437155f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437155f0);

    FUN_141c91ef0(&DAT_1437155f0);
}
}   // namespace f4m_142b6ecc0

// @f4 0x142b6ed00
namespace f4m_142b6ed00 {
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

// src: STRING "sPronounPosMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155d8;

void SettingDestructor_sPronounPosMale()
{
    DAT_1437155d8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1437155d8);

    FUN_141c91ef0(&DAT_1437155d8);
}
}   // namespace f4m_142b6ed00

// @f4 0x142b6ed40
namespace f4m_142b6ed40 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void FUN_141c91ef0(Setting* setting);
void FUN_1400240b0();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* DAT_1458e1030;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

extern SettingT<GameSettingCollection> DAT_143715620;

// At-exit destructor of a game setting.
void FUN_142b6ed40()
{
    DAT_143715620.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b6ed40

// @f4 0x142b6ed80
namespace f4m_142b6ed80 {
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

// src: STRING "sPronounPosObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715608;

void SettingDestructor_sPronounPosObjMale()
{
    DAT_143715608 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715608);

    FUN_141c91ef0(&DAT_143715608);
}
}   // namespace f4m_142b6ed80

// @f4 0x142b6edc0
namespace f4m_142b6edc0 {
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

// src: STRING "sPronounRefFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715650;

void SettingDestructor_sPronounRefFemale()
{
    DAT_143715650 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715650);

    FUN_141c91ef0(&DAT_143715650);
}
}   // namespace f4m_142b6edc0

// @f4 0x142b6ee00
namespace f4m_142b6ee00 {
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

// src: STRING "sPronounRefMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715638;

void SettingDestructor_sPronounRefMale()
{
    DAT_143715638 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_143715638);

    FUN_141c91ef0(&DAT_143715638);
}
}   // namespace f4m_142b6ee00

// @f4 0x142b6ee40
namespace f4m_142b6ee40 {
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
void DestroyNiPtrArray_142b6ee40() {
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
}   // namespace f4m_142b6ee40

// @f4 0x142b6eea0
namespace f4m_142b6eea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6eea0()
{
}
}   // namespace f4m_142b6eea0

// @f4 0x142b6eeb0
namespace f4m_142b6eeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6eeb0()
{
}
}   // namespace f4m_142b6eeb0

// @f4 0x142b6eec0
namespace f4m_142b6eec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6eec0()
{
}
}   // namespace f4m_142b6eec0

// @f4 0x142b6eed0
namespace f4m_142b6eed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6eed0()
{
}
}   // namespace f4m_142b6eed0

// @f4 0x142b6eee0
namespace f4m_142b6eee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6eee0()
{
}
}   // namespace f4m_142b6eee0

// @f4 0x142b6eef0
namespace f4m_142b6eef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6eef0()
{
}
}   // namespace f4m_142b6eef0

// @f4 0x142b6ef00
namespace f4m_142b6ef00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715a28;
void FUN_140034fd0(void *object);

void FUN_142b6ef00() { FUN_140034fd0(&DAT_143715a28); }
}   // namespace f4m_142b6ef00

// @f4 0x142b6ef10
namespace f4m_142b6ef10 {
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
extern NiPointer<ReferenceObject> DAT_1459dafe8;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142b6ef10()
{
    DAT_1459dafe8.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142b6ef10

// @f4 0x142b6ef40
namespace f4m_142b6ef40 {
struct StaticArray_142b6ef40 : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern StaticArray_142b6ef40 DAT_1459db068;

void FUN_1405f3670(StaticArray_142b6ef40* array, uint32_t first, uint32_t count); // destroys a range of items
void FUN_141b10fc0(BSTArrayBase* base);                                           // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);                             // destructor

// Runs at exit: destroys the static array.
void FUN_142b6ef40()
{
    if (DAT_1459db068.data)
    {
        FUN_1405f3670(&DAT_1459db068, 0, DAT_1459db068.size);
        DAT_1459db068.Deallocate();
        DAT_1459db068.size = 0;
    }
    FUN_141b10fc0(&DAT_1459db068);
    FUN_141b11250(&DAT_1459db068);
}
}   // namespace f4m_142b6ef40

// @f4 0x142b6efa0
namespace f4m_142b6efa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daff0;
void FUN_1402d1cf0(void *object);

void FUN_142b6efa0() { FUN_1402d1cf0(&DAT_1459daff0); }
}   // namespace f4m_142b6efa0

// @f4 0x142b6efb0
namespace f4m_142b6efb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db028;
void FUN_1402d1cf0(void *object);

void FUN_142b6efb0() { FUN_1402d1cf0(&DAT_1459db028); }
}   // namespace f4m_142b6efb0

// @f4 0x142b6efc0
namespace f4m_142b6efc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715bc0;
void FUN_1405ef4a0(void *object);

void FUN_142b6efc0() { FUN_1405ef4a0(&DAT_143715bc0); }
}   // namespace f4m_142b6efc0

// @f4 0x142b6efd0
namespace f4m_142b6efd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715ab8;
void FUN_1405ef1c0(void *object);

void FUN_142b6efd0() { FUN_1405ef1c0(&DAT_143715ab8); }
}   // namespace f4m_142b6efd0

// @f4 0x142b6efe0
namespace f4m_142b6efe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715ae0;
void FUN_1405ef4a0(void *object);

void FUN_142b6efe0() { FUN_1405ef4a0(&DAT_143715ae0); }
}   // namespace f4m_142b6efe0

// @f4 0x142b6eff0
namespace f4m_142b6eff0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1405f3680(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459db0d8;
extern ElementArray DAT_1459db0c0;
extern ElementArray DAT_1459db0a8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_1405f3680(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b6eff0() {
    DestroyArray(&DAT_1459db0d8);
    DestroyArray(&DAT_1459db0c0);
    DestroyArray(&DAT_1459db0a8);
}
}   // namespace f4m_142b6eff0
