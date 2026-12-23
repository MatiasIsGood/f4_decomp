// src/f4staging/f4blk_142b50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142b55180
namespace f4m_142b55180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0760;
void FUN_141b41e60(void *object);

void FUN_142b55180() { FUN_141b41e60(&DAT_1458d0760); }
}   // namespace f4m_142b55180

// @f4 0x142b55190
namespace f4m_142b55190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55190()
{
}
}   // namespace f4m_142b55190

// @f4 0x142b551a0
namespace f4m_142b551a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b551a0()
{
}
}   // namespace f4m_142b551a0

// @f4 0x142b551b0
namespace f4m_142b551b0 {
class BSHandleRefObject142b551b0 {
public:
    virtual ~BSHandleRefObject142b551b0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b551b0 {
    BSHandleRefObject142b551b0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b551b0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b551b0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b551b0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b551b0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b551b0

// @f4 0x142b55210
namespace f4m_142b55210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55210()
{
}
}   // namespace f4m_142b55210

// @f4 0x142b55220
namespace f4m_142b55220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55220()
{
}
}   // namespace f4m_142b55220

// @f4 0x142b55230
namespace f4m_142b55230 {
class BSHandleRefObject142b55230 {
public:
    virtual ~BSHandleRefObject142b55230();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b55230 {
    BSHandleRefObject142b55230* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b55230 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b55230()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b55230* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b55230* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b55230

// @f4 0x142b55290
namespace f4m_142b55290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55290()
{
}
}   // namespace f4m_142b55290

// @f4 0x142b552a0
namespace f4m_142b552a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b552a0()
{
}
}   // namespace f4m_142b552a0

// @f4 0x142b552b0
namespace f4m_142b552b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b552b0()
{
}
}   // namespace f4m_142b552b0

// @f4 0x142b552c0
namespace f4m_142b552c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b552c0()
{
}
}   // namespace f4m_142b552c0

// @f4 0x142b552d0
namespace f4m_142b552d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b552d0()
{
}
}   // namespace f4m_142b552d0

// @f4 0x142b55320
namespace f4m_142b55320 {
class BSHandleRefObject142b55320 {
public:
    virtual ~BSHandleRefObject142b55320();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b55320 {
    BSHandleRefObject142b55320* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b55320 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b55320()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b55320* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b55320* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b55320

// @f4 0x142b55380
namespace f4m_142b55380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55380()
{
}
}   // namespace f4m_142b55380

// @f4 0x142b55390
namespace f4m_142b55390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55390()
{
}
}   // namespace f4m_142b55390

// @f4 0x142b553a0
namespace f4m_142b553a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b553a0()
{
}
}   // namespace f4m_142b553a0

// @f4 0x142b553b0
namespace f4m_142b553b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b553b0()
{
}
}   // namespace f4m_142b553b0

// @f4 0x142b553c0
namespace f4m_142b553c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b553c0()
{
}
}   // namespace f4m_142b553c0

// @f4 0x142b553d0
namespace f4m_142b553d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b553d0()
{
}
}   // namespace f4m_142b553d0

// @f4 0x142b553e0
namespace f4m_142b553e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b553e0()
{
}
}   // namespace f4m_142b553e0

// @f4 0x142b553f0
namespace f4m_142b553f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b553f0()
{
}
}   // namespace f4m_142b553f0

// @f4 0x142b55400
namespace f4m_142b55400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55400()
{
}
}   // namespace f4m_142b55400

// @f4 0x142b55410
namespace f4m_142b55410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55410()
{
}
}   // namespace f4m_142b55410

// @f4 0x142b55420
namespace f4m_142b55420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55420()
{
}
}   // namespace f4m_142b55420

// @f4 0x142b554b0
namespace f4m_142b554b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0848;
void FUN_1400eac10(void *object);

void FUN_142b554b0() { FUN_1400eac10(&DAT_1458d0848); }
}   // namespace f4m_142b554b0

// @f4 0x142b554c0
namespace f4m_142b554c0 {
// Reference-counted object: the low ten bits of refCount hold the count.
class HandleRefObject
{
public:
    virtual ~HandleRefObject() {}
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// One slot of the handle table: the referenced object and its handle bits.
struct HandleSlot
{
    HandleRefObject* object;
    uint64_t handleBits;  // 0x08
};

// One past the last slot of the 0x200000-entry handle table.
extern HandleSlot DAT_1458cd038[];

// Exit-time teardown of the handle table: releases every slot from the last to the first.
void FUN_142b554c0()
{
    int remaining = 0x1fffff;
    HandleSlot* slot = DAT_1458cd038;
    for (; remaining >= 0; --remaining)
    {
        --slot;
        HandleRefObject* object = slot->object;
        if (object && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142b554c0

// @f4 0x142b55520
namespace f4m_142b55520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55520()
{
}
}   // namespace f4m_142b55520

// @f4 0x142b55530
namespace f4m_142b55530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55530()
{
}
}   // namespace f4m_142b55530

// @f4 0x142b55540
namespace f4m_142b55540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55540()
{
}
}   // namespace f4m_142b55540

// @f4 0x142b55550
namespace f4m_142b55550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55550()
{
}
}   // namespace f4m_142b55550

// @f4 0x142b55560
namespace f4m_142b55560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55560()
{
}
}   // namespace f4m_142b55560

// @f4 0x142b55570
namespace f4m_142b55570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55570()
{
}
}   // namespace f4m_142b55570

// @f4 0x142b55580
namespace f4m_142b55580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55580()
{
}
}   // namespace f4m_142b55580

// @f4 0x142b55590
namespace f4m_142b55590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55590()
{
}
}   // namespace f4m_142b55590

// @f4 0x142b555a0
namespace f4m_142b555a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b555a0()
{
}
}   // namespace f4m_142b555a0

// @f4 0x142b555b0
namespace f4m_142b555b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b555b0()
{
}
}   // namespace f4m_142b555b0

// @f4 0x142b555c0
namespace f4m_142b555c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b555c0()
{
}
}   // namespace f4m_142b555c0

// @f4 0x142b555d0
namespace f4m_142b555d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b555d0()
{
}
}   // namespace f4m_142b555d0

// @f4 0x142b555e0
namespace f4m_142b555e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b555e0()
{
}
}   // namespace f4m_142b555e0

// @f4 0x142b555f0
namespace f4m_142b555f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b555f0()
{
}
}   // namespace f4m_142b555f0

// @f4 0x142b55600
namespace f4m_142b55600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b55600()
{
}
}   // namespace f4m_142b55600

// @f4 0x142b55610
namespace f4m_142b55610 {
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

// The INI setting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad".
extern SettingT<INISettingCollection> DAT_1436d47f0;

// Exit-time destructor of the INI setting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad".  src: STRING "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad" (the setting's key)
void DestroyINISetting_bSelectivePurgeUnusedOnFastTravel_BackgroundLoad()
{
    DAT_1436d47f0.~SettingT();
}
}   // namespace f4m_142b55610

// @f4 0x142b55650
namespace f4m_142b55650 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b55650 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b55650 DAT_1458d0930;
void FUN_140029990(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d0930 at exit: its elements, its block, then the base and the allocator.
void FUN_142b55650()
{
    if (DAT_1458d0930.allocator.data) {
        FUN_140029990(&DAT_1458d0930.allocator, 0, DAT_1458d0930.base.size);
        DAT_1458d0930.allocator.Deallocate();
        DAT_1458d0930.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458d0930.base);
    FUN_141b11250(&DAT_1458d0930.allocator);
}
}   // namespace f4m_142b55650

// @f4 0x142b556b0
namespace f4m_142b556b0 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b556b0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b556b0 DAT_1458d0908;
void FUN_140109a80(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d0908 at exit: its elements, its block, then the base and the allocator.
void FUN_142b556b0()
{
    if (DAT_1458d0908.allocator.data) {
        FUN_140109a80(&DAT_1458d0908.allocator, 0, DAT_1458d0908.base.size);
        DAT_1458d0908.allocator.Deallocate();
        DAT_1458d0908.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458d0908.base);
    FUN_141b11250(&DAT_1458d0908.allocator);
}
}   // namespace f4m_142b556b0

// @f4 0x142b55710
namespace f4m_142b55710 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b55710 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b55710 DAT_1458d08f0;
void FUN_140109a80(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d08f0 at exit: its elements, its block, then the base and the allocator.
void FUN_142b55710()
{
    if (DAT_1458d08f0.allocator.data) {
        FUN_140109a80(&DAT_1458d08f0.allocator, 0, DAT_1458d08f0.base.size);
        DAT_1458d08f0.allocator.Deallocate();
        DAT_1458d08f0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458d08f0.base);
    FUN_141b11250(&DAT_1458d08f0.allocator);
}
}   // namespace f4m_142b55710

// @f4 0x142b55af0
namespace f4m_142b55af0 {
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

// The INI setting "fAlphaReduce:Weather".
extern SettingT<INISettingCollection> DAT_1436d4928;

// Exit-time destructor of the INI setting "fAlphaReduce:Weather".  src: STRING "fAlphaReduce:Weather" (the setting's key)
void DestroyINISetting_fAlphaReduce_Weather()
{
    DAT_1436d4928.~SettingT();
}
}   // namespace f4m_142b55af0

// @f4 0x142b55d70
namespace f4m_142b55d70 {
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

// src: STRING "fGetMaterialPickHeightOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436d4b20;

void SettingDestructor_fGetMaterialPickHeightOffset()
{
    DAT_1436d4b20 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->AddSetting(&DAT_1436d4b20);

    FUN_141c91ef0(&DAT_1436d4b20);
}
}   // namespace f4m_142b55d70
