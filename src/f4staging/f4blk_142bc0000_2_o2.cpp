// src/f4staging/f4blk_142bc0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bc20c0
namespace f4m_142bc20c0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    HandleReference* reference;
    uint64_t generation;
};

const int32_t HandleCapacity = 0x200000;
extern HandleEntry DAT_1438cd038[HandleCapacity];

void FUN_142bc20c0()
{
    int32_t index = HandleCapacity - 1;
    HandleEntry* entry = DAT_1438cd038 + HandleCapacity;
    for (; index >= 0; --index)
    {
        HandleReference* reference = (--entry)->reference;
        if (reference)
            reference->Release();
    }
}
}   // namespace f4m_142bc20c0

// @f4 0x142bc2180
namespace f4m_142bc2180 {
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
void DestroyNiPtrArray_142bc2180() {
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
}   // namespace f4m_142bc2180

// @f4 0x142bc2210
namespace f4m_142bc2210 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "fStoryTellerQuestFindTime:General".
extern SettingT<INISettingCollection> DAT_14374b0e0;

// Exit-time destructor of the INI setting "fStoryTellerQuestFindTime:General".  src: STRING "fStoryTellerQuestFindTime:General" (the setting's key)
void DestroyINISetting_fStoryTellerQuestFindTime_General()
{
    DAT_14374b0e0.~SettingT();
}
}   // namespace f4m_142bc2210

// @f4 0x142bc2250
namespace f4m_142bc2250 {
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
void DestroyNiPtrArray_142bc2250() {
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
}   // namespace f4m_142bc2250

// @f4 0x142bc22b0
namespace f4m_142bc22b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc22b0()
{
}
}   // namespace f4m_142bc22b0

// @f4 0x142bc22c0
namespace f4m_142bc22c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc22c0()
{
}
}   // namespace f4m_142bc22c0

// @f4 0x142bc22d0
namespace f4m_142bc22d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc22d0()
{
}
}   // namespace f4m_142bc22d0

// @f4 0x142bc22e0
namespace f4m_142bc22e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc22e0()
{
}
}   // namespace f4m_142bc22e0

// @f4 0x142bc22f0
namespace f4m_142bc22f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc22f0()
{
}
}   // namespace f4m_142bc22f0

// @f4 0x142bc2300
namespace f4m_142bc2300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2300()
{
}
}   // namespace f4m_142bc2300

// @f4 0x142bc2310
namespace f4m_142bc2310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2310()
{
}
}   // namespace f4m_142bc2310

// @f4 0x142bc2320
namespace f4m_142bc2320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2320()
{
}
}   // namespace f4m_142bc2320

// @f4 0x142bc2330
namespace f4m_142bc2330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2330()
{
}
}   // namespace f4m_142bc2330

// @f4 0x142bc2340
namespace f4m_142bc2340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2340()
{
}
}   // namespace f4m_142bc2340

// @f4 0x142bc2350
namespace f4m_142bc2350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2350()
{
}
}   // namespace f4m_142bc2350

// @f4 0x142bc2360
namespace f4m_142bc2360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2360()
{
}
}   // namespace f4m_142bc2360

// @f4 0x142bc2370
namespace f4m_142bc2370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2370()
{
}
}   // namespace f4m_142bc2370

// @f4 0x142bc2380
namespace f4m_142bc2380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2380()
{
}
}   // namespace f4m_142bc2380

// @f4 0x142bc2390
namespace f4m_142bc2390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2390()
{
}
}   // namespace f4m_142bc2390

// @f4 0x142bc23a0
namespace f4m_142bc23a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc23a0()
{
}
}   // namespace f4m_142bc23a0

// @f4 0x142bc23b0
namespace f4m_142bc23b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc23b0()
{
}
}   // namespace f4m_142bc23b0

// @f4 0x142bc23c0
namespace f4m_142bc23c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc23c0()
{
}
}   // namespace f4m_142bc23c0

// @f4 0x142bc23d0
namespace f4m_142bc23d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc23d0()
{
}
}   // namespace f4m_142bc23d0

// @f4 0x142bc23e0
namespace f4m_142bc23e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc23e0()
{
}
}   // namespace f4m_142bc23e0

// @f4 0x142bc23f0
namespace f4m_142bc23f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc23f0()
{
}
}   // namespace f4m_142bc23f0

// @f4 0x142bc2400
namespace f4m_142bc2400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2400()
{
}
}   // namespace f4m_142bc2400

// @f4 0x142bc2410
namespace f4m_142bc2410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2410()
{
}
}   // namespace f4m_142bc2410

// @f4 0x142bc2420
namespace f4m_142bc2420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2420()
{
}
}   // namespace f4m_142bc2420

// @f4 0x142bc2430
namespace f4m_142bc2430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2430()
{
}
}   // namespace f4m_142bc2430

// @f4 0x142bc2440
namespace f4m_142bc2440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a581b0;
void FUN_1402d1cf0(void *object);

void FUN_142bc2440() { FUN_1402d1cf0(&DAT_145a581b0); }
}   // namespace f4m_142bc2440

// @f4 0x142bc2450
namespace f4m_142bc2450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a581e8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2450() { FUN_1402d1cf0(&DAT_145a581e8); }
}   // namespace f4m_142bc2450

// @f4 0x142bc2460
namespace f4m_142bc2460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58258;
void FUN_1402d1cf0(void *object);

void FUN_142bc2460() { FUN_1402d1cf0(&DAT_145a58258); }
}   // namespace f4m_142bc2460

// @f4 0x142bc2470
namespace f4m_142bc2470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58220;
void FUN_1402d1cf0(void *object);

void FUN_142bc2470() { FUN_1402d1cf0(&DAT_145a58220); }
}   // namespace f4m_142bc2470

// @f4 0x142bc2480
namespace f4m_142bc2480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a583a8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2480() { FUN_1402d1cf0(&DAT_145a583a8); }
}   // namespace f4m_142bc2480

// @f4 0x142bc2490
namespace f4m_142bc2490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58178;
void FUN_1402d1cf0(void *object);

void FUN_142bc2490() { FUN_1402d1cf0(&DAT_145a58178); }
}   // namespace f4m_142bc2490

// @f4 0x142bc24a0
namespace f4m_142bc24a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58108;
void FUN_1402d1cf0(void *object);

void FUN_142bc24a0() { FUN_1402d1cf0(&DAT_145a58108); }
}   // namespace f4m_142bc24a0

// @f4 0x142bc24b0
namespace f4m_142bc24b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58300;
void FUN_1402d1cf0(void *object);

void FUN_142bc24b0() { FUN_1402d1cf0(&DAT_145a58300); }
}   // namespace f4m_142bc24b0

// @f4 0x142bc24c0
namespace f4m_142bc24c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58140;
void FUN_1402d1cf0(void *object);

void FUN_142bc24c0() { FUN_1402d1cf0(&DAT_145a58140); }
}   // namespace f4m_142bc24c0

// @f4 0x142bc24d0
namespace f4m_142bc24d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58338;
void FUN_1402d1cf0(void *object);

void FUN_142bc24d0() { FUN_1402d1cf0(&DAT_145a58338); }
}   // namespace f4m_142bc24d0

// @f4 0x142bc24e0
namespace f4m_142bc24e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58370;
void FUN_1402d1cf0(void *object);

void FUN_142bc24e0() { FUN_1402d1cf0(&DAT_145a58370); }
}   // namespace f4m_142bc24e0

// @f4 0x142bc24f0
namespace f4m_142bc24f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a582c8;
void FUN_1402d1cf0(void *object);

void FUN_142bc24f0() { FUN_1402d1cf0(&DAT_145a582c8); }
}   // namespace f4m_142bc24f0

// @f4 0x142bc2500
namespace f4m_142bc2500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58290;
void FUN_1402d1cf0(void *object);

void FUN_142bc2500() { FUN_1402d1cf0(&DAT_145a58290); }
}   // namespace f4m_142bc2500

// @f4 0x142bc2510
namespace f4m_142bc2510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58488;
void FUN_1402d1cf0(void *object);

void FUN_142bc2510() { FUN_1402d1cf0(&DAT_145a58488); }
}   // namespace f4m_142bc2510

// @f4 0x142bc2520
namespace f4m_142bc2520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58418;
void FUN_1402d1cf0(void *object);

void FUN_142bc2520() { FUN_1402d1cf0(&DAT_145a58418); }
}   // namespace f4m_142bc2520

// @f4 0x142bc2530
namespace f4m_142bc2530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a584c0;
void FUN_1402d1cf0(void *object);

void FUN_142bc2530() { FUN_1402d1cf0(&DAT_145a584c0); }
}   // namespace f4m_142bc2530

// @f4 0x142bc2540
namespace f4m_142bc2540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58450;
void FUN_1402d1cf0(void *object);

void FUN_142bc2540() { FUN_1402d1cf0(&DAT_145a58450); }
}   // namespace f4m_142bc2540

// @f4 0x142bc2550
namespace f4m_142bc2550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58530;
void FUN_1402d1cf0(void *object);

void FUN_142bc2550() { FUN_1402d1cf0(&DAT_145a58530); }
}   // namespace f4m_142bc2550

// @f4 0x142bc2560
namespace f4m_142bc2560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a584f8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2560() { FUN_1402d1cf0(&DAT_145a584f8); }
}   // namespace f4m_142bc2560

// @f4 0x142bc2570
namespace f4m_142bc2570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a583e0;
void FUN_1402d1cf0(void *object);

void FUN_142bc2570() { FUN_1402d1cf0(&DAT_145a583e0); }
}   // namespace f4m_142bc2570

// @f4 0x142bc2580
namespace f4m_142bc2580 {
// src: RTTI
class BSFixedString
{
public:
    ~BSFixedString();
    void* unk00;                     
};

extern "C" uint32_t DAT_14374b468;
extern "C" BSFixedString* DAT_14374b470;
extern "C" uint32_t DAT_14374b490;

extern "C" void FUN_141b11be0(void* array);
extern "C" void FUN_141b10fc0(void* storage);

void FUN_142bc2580()
{
    uint32_t rawSize = DAT_14374b468;
    BSFixedString* stored = DAT_14374b470;
    uint32_t inlineFlag = rawSize >> 31;

    if (inlineFlag != 0 || stored != 0)
    {
        BSFixedString* elements = (BSFixedString*)&DAT_14374b470;
        if (inlineFlag == 0)
            elements = stored;

        uint32_t count = DAT_14374b490;
        for (uint32_t i = 0; i < count; ++i)
            elements[i].~BSFixedString();

        FUN_141b11be0(&DAT_14374b468);
        DAT_14374b490 = 0;
    }

    FUN_141b10fc0(&DAT_14374b490);
}
}   // namespace f4m_142bc2580

// @f4 0x142bc2610
namespace f4m_142bc2610 {
struct GlobalObject;
extern GlobalObject DAT_145a585f0;
void FUN_141b41e60(GlobalObject* object);
void FUN_145a585e8();
int FUN_141b41e60(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142bc2610()
{
    FUN_141b41e60(&DAT_145a585f0);
    return FUN_141b41e60(FUN_145a585e8);
}
}   // namespace f4m_142bc2610

// @f4 0x142bc2630
namespace f4m_142bc2630 {
struct GlobalObject;
extern GlobalObject DAT_145a585d0;
void FUN_141b41e60(GlobalObject* object);
void FUN_145a585c8();
int FUN_141b41e60(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142bc2630()
{
    FUN_141b41e60(&DAT_145a585d0);
    return FUN_141b41e60(FUN_145a585c8);
}
}   // namespace f4m_142bc2630

// @f4 0x142bc2650
namespace f4m_142bc2650 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "bApplyFootSyncVelocityChange:Animation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374b438;

void SettingDestructor_bApplyFootSyncVelocityChange_Animation()
{
    DAT_14374b438 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374b438);

    FUN_141c91ef0(&DAT_14374b438);
}
}   // namespace f4m_142bc2650

// @f4 0x142bc2690
namespace f4m_142bc2690 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fMaxVelocityAdjustPercent:Animation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374b450;

void SettingDestructor_fMaxVelocityAdjustPercent_Animation()
{
    DAT_14374b450 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14374b450);

    FUN_141c91ef0(&DAT_14374b450);
}
}   // namespace f4m_142bc2690

// @f4 0x142bc26d0
namespace f4m_142bc26d0 {
struct GlobalObject;
extern GlobalObject DAT_145a585b0;
void FUN_141b41e60(GlobalObject* object);
void FUN_145a585a8();
int FUN_141b41e60(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142bc26d0()
{
    FUN_141b41e60(&DAT_145a585b0);
    return FUN_141b41e60(FUN_145a585a8);
}
}   // namespace f4m_142bc26d0

// @f4 0x142bc26f0
namespace f4m_142bc26f0 {
struct Object_142bc26f0
{
    virtual ~Object_142bc26f0();
    unsigned char unknown[0x28];
    volatile long refs;
};
extern Object_142bc26f0* DAT_145a58570;

void FUN_142bc26f0()
{
    Object_142bc26f0* object = DAT_145a58570;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace f4m_142bc26f0

// @f4 0x142bc2790
namespace f4m_142bc2790 {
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
void FUN_142bc2790()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142bc2790

// @f4 0x142bc27f0
namespace f4m_142bc27f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc27f0()
{
}
}   // namespace f4m_142bc27f0

// @f4 0x142bc2800
namespace f4m_142bc2800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2800()
{
}
}   // namespace f4m_142bc2800

// @f4 0x142bc2810
namespace f4m_142bc2810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2810()
{
}
}   // namespace f4m_142bc2810

// @f4 0x142bc2820
namespace f4m_142bc2820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a587f8;
void FUN_141b41e60(void *object);

void FUN_142bc2820() { FUN_141b41e60(&DAT_145a587f8); }
}   // namespace f4m_142bc2820

// @f4 0x142bc2830
namespace f4m_142bc2830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a587f0;
void FUN_141b41e60(void *object);

void FUN_142bc2830() { FUN_141b41e60(&DAT_145a587f0); }
}   // namespace f4m_142bc2830

// @f4 0x142bc2840
namespace f4m_142bc2840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58800;
void FUN_141b41e60(void *object);

void FUN_142bc2840() { FUN_141b41e60(&DAT_145a58800); }
}   // namespace f4m_142bc2840

// @f4 0x142bc2850
namespace f4m_142bc2850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2850()
{
}
}   // namespace f4m_142bc2850

// @f4 0x142bc2860
namespace f4m_142bc2860 {
// Stand-in for a ref-counted object: the count's low 10 bits are the references, slot 1 frees it.
struct RefCountedObj
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

// One 16-byte slot of a large static table; only the object pointer is used here.
struct RefSlot
{
	RefCountedObj* obj;
	void* unk08;
};

// One past the last slot of the table (0x200000 slots).
extern RefSlot DAT_1458cd038;

// Exit-time destructor for the table: releases every slot from the last to the first.
void FUN_142bc2860()
{
	int i = 0x1fffff;
	RefSlot* slot = &DAT_1458cd038;
	do
	{
		--slot;
		RefCountedObj* obj = slot->obj;
		if (obj && (_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0)
			obj->DeleteThis();
	} while (--i >= 0);
}
}   // namespace f4m_142bc2860

// @f4 0x142bc28c0
namespace f4m_142bc28c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc28c0()
{
}
}   // namespace f4m_142bc28c0

// @f4 0x142bc28d0
namespace f4m_142bc28d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc28d0()
{
}
}   // namespace f4m_142bc28d0

// @f4 0x142bc28e0
namespace f4m_142bc28e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc28e0()
{
}
}   // namespace f4m_142bc28e0

// @f4 0x142bc28f0
namespace f4m_142bc28f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc28f0()
{
}
}   // namespace f4m_142bc28f0

// @f4 0x142bc2900
namespace f4m_142bc2900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2900()
{
}
}   // namespace f4m_142bc2900

// @f4 0x142bc2910
namespace f4m_142bc2910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2910()
{
}
}   // namespace f4m_142bc2910

// @f4 0x142bc2920
namespace f4m_142bc2920 {
extern "C" {
extern BSTArrayHeapAllocator DAT_145a588b8;
extern uint32_t DAT_145a588c8;
void FUN_141b10fc0(void* ptr);
void FUN_141b11250(void* ptr);
}

// A reference-counted element held by the global array. The virtual release
// routine is the first entry of its vtable; the count sits just after it.
struct RefCounted {
    virtual void Release(uint32_t arg) = 0;
    volatile long refCount;
};

void FUN_142bc2920() {
    if (DAT_145a588b8.data) {
        uint32_t count = DAT_145a588c8;
        if (count) {
            RefCounted** elements = static_cast<RefCounted**>(DAT_145a588b8.data);
            for (uint32_t i = 0; i < count; ++i) {
                RefCounted* element = elements[i];
                if (element) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        element->Release(1);
                    }
                }
            }
        }
        DAT_145a588b8.Deallocate();
        DAT_145a588c8 = 0;
    }
    FUN_141b10fc0(&DAT_145a588c8);
    FUN_141b11250(&DAT_145a588b8);
}
}   // namespace f4m_142bc2920

// @f4 0x142bc29a0
namespace f4m_142bc29a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374bb78;
void FUN_140817750(void *object);

void FUN_142bc29a0() { FUN_140817750(&DAT_14374bb78); }
}   // namespace f4m_142bc29a0

// @f4 0x142bc29b0
namespace f4m_142bc29b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374bba8;
void FUN_140817690(void *object);

void FUN_142bc29b0() { FUN_140817690(&DAT_14374bba8); }
}   // namespace f4m_142bc29b0

// @f4 0x142bc2a40
namespace f4m_142bc2a40 {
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
void DestroyNiPtrArray_142bc2a40() {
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
}   // namespace f4m_142bc2a40

// @f4 0x142bc2aa0
namespace f4m_142bc2aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2aa0()
{
}
}   // namespace f4m_142bc2aa0

// @f4 0x142bc2ab0
namespace f4m_142bc2ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2ab0()
{
}
}   // namespace f4m_142bc2ab0

// @f4 0x142bc2ac0
namespace f4m_142bc2ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2ac0()
{
}
}   // namespace f4m_142bc2ac0

// @f4 0x142bc2ad0
namespace f4m_142bc2ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2ad0()
{
}
}   // namespace f4m_142bc2ad0

// @f4 0x142bc2ae0
namespace f4m_142bc2ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2ae0()
{
}
}   // namespace f4m_142bc2ae0

// @f4 0x142bc2af0
namespace f4m_142bc2af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2af0()
{
}
}   // namespace f4m_142bc2af0

// @f4 0x142bc2b00
namespace f4m_142bc2b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2b00()
{
}
}   // namespace f4m_142bc2b00

// @f4 0x142bc2b10
namespace f4m_142bc2b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2b10()
{
}
}   // namespace f4m_142bc2b10

// @f4 0x142bc2b20
namespace f4m_142bc2b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2b20()
{
}
}   // namespace f4m_142bc2b20

// @f4 0x142bc2b30
namespace f4m_142bc2b30 {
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
void DestroyNiPtrArray_142bc2b30() {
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
}   // namespace f4m_142bc2b30

// @f4 0x142bc2b90
namespace f4m_142bc2b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2b90()
{
}
}   // namespace f4m_142bc2b90

// @f4 0x142bc2ba0
namespace f4m_142bc2ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2ba0()
{
}
}   // namespace f4m_142bc2ba0

// @f4 0x142bc2bb0
namespace f4m_142bc2bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58960;
void FUN_141b41e60(void *object);

void FUN_142bc2bb0() { FUN_141b41e60(&DAT_145a58960); }
}   // namespace f4m_142bc2bb0

// @f4 0x142bc2bc0
namespace f4m_142bc2bc0 {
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
void DestroyNiPtrArray_142bc2bc0() {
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
}   // namespace f4m_142bc2bc0

// @f4 0x142bc2de0
namespace f4m_142bc2de0 {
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
void DestroyNiPtrArray_142bc2de0() {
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
}   // namespace f4m_142bc2de0

// @f4 0x142bc2e40
namespace f4m_142bc2e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2e40()
{
}
}   // namespace f4m_142bc2e40

// @f4 0x142bc2e50
namespace f4m_142bc2e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2e50()
{
}
}   // namespace f4m_142bc2e50

// @f4 0x142bc2e60
namespace f4m_142bc2e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc2e60()
{
}
}   // namespace f4m_142bc2e60

// @f4 0x142bc2ec0
namespace f4m_142bc2ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58c78;
void FUN_1402d1cf0(void *object);

void FUN_142bc2ec0() { FUN_1402d1cf0(&DAT_145a58c78); }
}   // namespace f4m_142bc2ec0

// @f4 0x142bc2ed0
namespace f4m_142bc2ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58bd0;
void FUN_1402d1cf0(void *object);

void FUN_142bc2ed0() { FUN_1402d1cf0(&DAT_145a58bd0); }
}   // namespace f4m_142bc2ed0

// @f4 0x142bc2ee0
namespace f4m_142bc2ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58c08;
void FUN_1402d1cf0(void *object);

void FUN_142bc2ee0() { FUN_1402d1cf0(&DAT_145a58c08); }
}   // namespace f4m_142bc2ee0

// @f4 0x142bc2ef0
namespace f4m_142bc2ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58e38;
void FUN_1402d1cf0(void *object);

void FUN_142bc2ef0() { FUN_1402d1cf0(&DAT_145a58e38); }
}   // namespace f4m_142bc2ef0

// @f4 0x142bc2f00
namespace f4m_142bc2f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58dc8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f00() { FUN_1402d1cf0(&DAT_145a58dc8); }
}   // namespace f4m_142bc2f00

// @f4 0x142bc2f10
namespace f4m_142bc2f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58b28;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f10() { FUN_1402d1cf0(&DAT_145a58b28); }
}   // namespace f4m_142bc2f10

// @f4 0x142bc2f20
namespace f4m_142bc2f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58e00;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f20() { FUN_1402d1cf0(&DAT_145a58e00); }
}   // namespace f4m_142bc2f20

// @f4 0x142bc2f30
namespace f4m_142bc2f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ee0;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f30() { FUN_1402d1cf0(&DAT_145a58ee0); }
}   // namespace f4m_142bc2f30

// @f4 0x142bc2f40
namespace f4m_142bc2f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58e70;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f40() { FUN_1402d1cf0(&DAT_145a58e70); }
}   // namespace f4m_142bc2f40

// @f4 0x142bc2f50
namespace f4m_142bc2f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58f18;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f50() { FUN_1402d1cf0(&DAT_145a58f18); }
}   // namespace f4m_142bc2f50

// @f4 0x142bc2f60
namespace f4m_142bc2f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ea8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f60() { FUN_1402d1cf0(&DAT_145a58ea8); }
}   // namespace f4m_142bc2f60

// @f4 0x142bc2f70
namespace f4m_142bc2f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ce8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f70() { FUN_1402d1cf0(&DAT_145a58ce8); }
}   // namespace f4m_142bc2f70

// @f4 0x142bc2f80
namespace f4m_142bc2f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58f50;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f80() { FUN_1402d1cf0(&DAT_145a58f50); }
}   // namespace f4m_142bc2f80

// @f4 0x142bc2f90
namespace f4m_142bc2f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58b98;
void FUN_1402d1cf0(void *object);

void FUN_142bc2f90() { FUN_1402d1cf0(&DAT_145a58b98); }
}   // namespace f4m_142bc2f90

// @f4 0x142bc2fa0
namespace f4m_142bc2fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58d20;
void FUN_1402d1cf0(void *object);

void FUN_142bc2fa0() { FUN_1402d1cf0(&DAT_145a58d20); }
}   // namespace f4m_142bc2fa0

// @f4 0x142bc2fb0
namespace f4m_142bc2fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58d58;
void FUN_1402d1cf0(void *object);

void FUN_142bc2fb0() { FUN_1402d1cf0(&DAT_145a58d58); }
}   // namespace f4m_142bc2fb0

// @f4 0x142bc2fc0
namespace f4m_142bc2fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58cb0;
void FUN_1402d1cf0(void *object);

void FUN_142bc2fc0() { FUN_1402d1cf0(&DAT_145a58cb0); }
}   // namespace f4m_142bc2fc0

// @f4 0x142bc2fd0
namespace f4m_142bc2fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ab8;
void FUN_1402d1cf0(void *object);

void FUN_142bc2fd0() { FUN_1402d1cf0(&DAT_145a58ab8); }
}   // namespace f4m_142bc2fd0

// @f4 0x142bc2fe0
namespace f4m_142bc2fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58a80;
void FUN_1402d1cf0(void *object);

void FUN_142bc2fe0() { FUN_1402d1cf0(&DAT_145a58a80); }
}   // namespace f4m_142bc2fe0

// @f4 0x142bc2ff0
namespace f4m_142bc2ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58a48;
void FUN_1402d1cf0(void *object);

void FUN_142bc2ff0() { FUN_1402d1cf0(&DAT_145a58a48); }
}   // namespace f4m_142bc2ff0
