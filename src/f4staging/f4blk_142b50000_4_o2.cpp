// src/f4staging/f4blk_142b50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142b541e0
namespace f4m_142b541e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b541e0()
{
}
}   // namespace f4m_142b541e0

// @f4 0x142b541f0
namespace f4m_142b541f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b541f0()
{
}
}   // namespace f4m_142b541f0

// @f4 0x142b54230
namespace f4m_142b54230 {
class BSHandleRefObject142b54230 {
public:
    virtual ~BSHandleRefObject142b54230();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b54230 {
    BSHandleRefObject142b54230* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b54230 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b54230()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b54230* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b54230* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b54230

// @f4 0x142b542c0
namespace f4m_142b542c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0598;
void FUN_1402d1cf0(void *object);

void FUN_142b542c0() { FUN_1402d1cf0(&DAT_1458d0598); }
}   // namespace f4m_142b542c0

// @f4 0x142b542d0
namespace f4m_142b542d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0560;
void FUN_1402d1cf0(void *object);

void FUN_142b542d0() { FUN_1402d1cf0(&DAT_1458d0560); }
}   // namespace f4m_142b542d0

// @f4 0x142b54310
namespace f4m_142b54310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54310()
{
}
}   // namespace f4m_142b54310

// @f4 0x142b54320
namespace f4m_142b54320 {
class BSHandleRefObject142b54320 {
public:
    virtual ~BSHandleRefObject142b54320();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b54320 {
    BSHandleRefObject142b54320* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b54320 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b54320()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b54320* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b54320* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b54320

// @f4 0x142b54380
namespace f4m_142b54380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54380()
{
}
}   // namespace f4m_142b54380

// @f4 0x142b54390
namespace f4m_142b54390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54390()
{
}
}   // namespace f4m_142b54390

// @f4 0x142b543a0
namespace f4m_142b543a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b543a0()
{
}
}   // namespace f4m_142b543a0

// @f4 0x142b543b0
namespace f4m_142b543b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b543b0()
{
}
}   // namespace f4m_142b543b0

// @f4 0x142b543c0
namespace f4m_142b543c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b543c0()
{
}
}   // namespace f4m_142b543c0

// @f4 0x142b543d0
namespace f4m_142b543d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b543d0()
{
}
}   // namespace f4m_142b543d0

// @f4 0x142b543e0
namespace f4m_142b543e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0690;
void FUN_141b427e0(void *object);

void FUN_142b543e0() { FUN_141b427e0(&DAT_1458d0690); }
}   // namespace f4m_142b543e0

// @f4 0x142b543f0
namespace f4m_142b543f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0680;
void FUN_141b427e0(void *object);

void FUN_142b543f0() { FUN_141b427e0(&DAT_1458d0680); }
}   // namespace f4m_142b543f0

// @f4 0x142b54440
namespace f4m_142b54440 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_142b54440 {
    long references;  // 00
};
extern Shared_142b54440* DAT_1458d06a0;
void FUN_1401bdc10(Shared_142b54440* object);

// Drops the reference held at 0x1458d06a0; on the last one destroys the object (FUN_1401bdc10) and frees it on the engine heap.
void FUN_142b54440()
{
    Shared_142b54440* object = DAT_1458d06a0;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        FUN_1401bdc10(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142b54440

// @f4 0x142b544a0
namespace f4m_142b544a0 {
class BSHandleRefObject142b544a0 {
public:
    virtual ~BSHandleRefObject142b544a0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b544a0 {
    BSHandleRefObject142b544a0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b544a0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b544a0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b544a0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b544a0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b544a0

// @f4 0x142b54500
namespace f4m_142b54500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54500()
{
}
}   // namespace f4m_142b54500

// @f4 0x142b54510
namespace f4m_142b54510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54510()
{
}
}   // namespace f4m_142b54510

// @f4 0x142b54520
namespace f4m_142b54520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54520()
{
}
}   // namespace f4m_142b54520

// @f4 0x142b54530
namespace f4m_142b54530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54530()
{
}
}   // namespace f4m_142b54530

// @f4 0x142b54540
namespace f4m_142b54540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54540()
{
}
}   // namespace f4m_142b54540

// @f4 0x142b54550
namespace f4m_142b54550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b54550()
{
}
}   // namespace f4m_142b54550

// @f4 0x142b54560
namespace f4m_142b54560 {
// Global array storage and its element count.
extern "C" {
extern BSTArrayHeapAllocator DAT_1458d0718;
extern uint32_t DAT_1458d0728;
void FUN_1400d95b0(BSTArrayHeapAllocator* allocator, uint32_t, uint32_t count);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
}

// Tears down the global array and frees its block.
void FUN_142b54560()
{
    if (DAT_1458d0718.data)
    {
        FUN_1400d95b0(&DAT_1458d0718, 0, DAT_1458d0728);
        DAT_1458d0718.Deallocate();
        DAT_1458d0728 = 0;
    }
    FUN_141b10fc0(&DAT_1458d0728);
    FUN_141b11250(&DAT_1458d0718);
}
}   // namespace f4m_142b54560

// @f4 0x142b545c0
namespace f4m_142b545c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b545c0()
{
}
}   // namespace f4m_142b545c0

// @f4 0x142b545d0
namespace f4m_142b545d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0708;
void FUN_141b41e60(void *object);

void FUN_142b545d0() { FUN_141b41e60(&DAT_1458d0708); }
}   // namespace f4m_142b545d0

// @f4 0x142b545e0
namespace f4m_142b545e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d2ee8;
void FUN_1400d33b0(void *object);

void FUN_142b545e0() { FUN_1400d33b0(&DAT_1436d2ee8); }
}   // namespace f4m_142b545e0

// @f4 0x142b545f0
namespace f4m_142b545f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0750;
void FUN_141b41e60(void *object);

void FUN_142b545f0() { FUN_141b41e60(&DAT_1458d0750); }
}   // namespace f4m_142b545f0

// @f4 0x142b54600
namespace f4m_142b54600 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct LoggerStub
{
    virtual void v0();
    virtual void v1();
    virtual void AddSetting(void *setting);
};
extern "C" LoggerStub *DAT_1458e1030;

// src: STRING "fAttachedArrowAgeMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436d2e80;

void SettingDestructor_fAttachedArrowAgeMax()
{
    DAT_1436d2e80 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->AddSetting(&DAT_1436d2e80);

    FUN_141c91ef0(&DAT_1436d2e80);
}
}   // namespace f4m_142b54600

// @f4 0x142b54640
namespace f4m_142b54640 {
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

// The INI setting "fBreakableFXExpireTimeSec:Breakables".
extern SettingT<INISettingCollection> DAT_1436d2eb0;

// Exit-time destructor of the INI setting "fBreakableFXExpireTimeSec:Breakables".  src: STRING "fBreakableFXExpireTimeSec:Breakables" (the setting's key)
void DestroyINISetting_fBreakableFXExpireTimeSec_Breakables()
{
    DAT_1436d2eb0.~SettingT();
}
}   // namespace f4m_142b54640

// @f4 0x142b54680
namespace f4m_142b54680 {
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

// The INI setting "fBreakableFXStopTimeSec:Breakables".
extern SettingT<INISettingCollection> DAT_1436d2ec8;

// Exit-time destructor of the INI setting "fBreakableFXStopTimeSec:Breakables".  src: STRING "fBreakableFXStopTimeSec:Breakables" (the setting's key)
void DestroyINISetting_fBreakableFXStopTimeSec_Breakables()
{
    DAT_1436d2ec8.~SettingT();
}
}   // namespace f4m_142b54680
