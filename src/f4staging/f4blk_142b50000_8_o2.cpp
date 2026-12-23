// src/f4staging/f4blk_142b50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142b58140
namespace f4m_142b58140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58140()
{
}
}   // namespace f4m_142b58140

// @f4 0x142b58150
namespace f4m_142b58150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58150()
{
}
}   // namespace f4m_142b58150

// @f4 0x142b58160
namespace f4m_142b58160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58160()
{
}
}   // namespace f4m_142b58160

// @f4 0x142b581f0
namespace f4m_142b581f0 {
class BSHandleRefObject142b581f0 {
public:
    virtual ~BSHandleRefObject142b581f0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b581f0 {
    BSHandleRefObject142b581f0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b581f0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b581f0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b581f0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b581f0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b581f0

// @f4 0x142b58280
namespace f4m_142b58280 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140163e50(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458d4298;
extern ElementArray DAT_1458d4280;
extern ElementArray DAT_1458d4268;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140163e50(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b58280() {
    DestroyArray(&DAT_1458d4298);
    DestroyArray(&DAT_1458d4280);
    DestroyArray(&DAT_1458d4268);
}
}   // namespace f4m_142b58280

// @f4 0x142b58370
namespace f4m_142b58370 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "iFloraEmptyAlpha".
extern SettingT<GameSettingCollection> DAT_1436d7ad0;

// Exit-time destructor of the game setting "iFloraEmptyAlpha".  src: STRING "iFloraEmptyAlpha" (the setting's key)
void DestroyGameSetting_iFloraEmptyAlpha()
{
    DAT_1436d7ad0.~SettingT();
}
}   // namespace f4m_142b58370

// @f4 0x142b583b0
namespace f4m_142b583b0 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "iFloraFullAlpha".
extern SettingT<GameSettingCollection> DAT_1436d7ae8;

// Exit-time destructor of the game setting "iFloraFullAlpha".  src: STRING "iFloraFullAlpha" (the setting's key)
void DestroyGameSetting_iFloraFullAlpha()
{
    DAT_1436d7ae8.~SettingT();
}
}   // namespace f4m_142b583b0

// @f4 0x142b583f0
namespace f4m_142b583f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b583f0()
{
}
}   // namespace f4m_142b583f0

// @f4 0x142b58400
namespace f4m_142b58400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58400()
{
}
}   // namespace f4m_142b58400

// @f4 0x142b58410
namespace f4m_142b58410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58410()
{
}
}   // namespace f4m_142b58410

// @f4 0x142b58420
namespace f4m_142b58420 {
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

void FUN_142b58420()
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
}   // namespace f4m_142b58420

// @f4 0x142b58480
namespace f4m_142b58480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58480()
{
}
}   // namespace f4m_142b58480

// @f4 0x142b58490
namespace f4m_142b58490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58490()
{
}
}   // namespace f4m_142b58490

// @f4 0x142b584a0
namespace f4m_142b584a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b584a0()
{
}
}   // namespace f4m_142b584a0

// @f4 0x142b584b0
namespace f4m_142b584b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b584b0()
{
}
}   // namespace f4m_142b584b0

// @f4 0x142b584c0
namespace f4m_142b584c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b584c0()
{
}
}   // namespace f4m_142b584c0

// @f4 0x142b584d0
namespace f4m_142b584d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b584d0()
{
}
}   // namespace f4m_142b584d0

// @f4 0x142b584e0
namespace f4m_142b584e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b584e0()
{
}
}   // namespace f4m_142b584e0

// @f4 0x142b584f0
namespace f4m_142b584f0 {
class BSHandleRefObject142b584f0 {
public:
    virtual ~BSHandleRefObject142b584f0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b584f0 {
    BSHandleRefObject142b584f0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b584f0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b584f0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b584f0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b584f0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b584f0

// @f4 0x142b58550
namespace f4m_142b58550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58550()
{
}
}   // namespace f4m_142b58550

// @f4 0x142b58560
namespace f4m_142b58560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58560()
{
}
}   // namespace f4m_142b58560

// @f4 0x142b58570
namespace f4m_142b58570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58570()
{
}
}   // namespace f4m_142b58570

// @f4 0x142b58580
namespace f4m_142b58580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58580()
{
}
}   // namespace f4m_142b58580

// @f4 0x142b58590
namespace f4m_142b58590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58590()
{
}
}   // namespace f4m_142b58590

// @f4 0x142b585a0
namespace f4m_142b585a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b585a0()
{
}
}   // namespace f4m_142b585a0

// @f4 0x142b585b0
namespace f4m_142b585b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b585b0()
{
}
}   // namespace f4m_142b585b0

// @f4 0x142b585c0
namespace f4m_142b585c0 {
class BSHandleRefObject142b585c0 {
public:
    virtual ~BSHandleRefObject142b585c0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b585c0 {
    BSHandleRefObject142b585c0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b585c0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b585c0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b585c0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b585c0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b585c0

// @f4 0x142b58620
namespace f4m_142b58620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58620()
{
}
}   // namespace f4m_142b58620

// @f4 0x142b58630
namespace f4m_142b58630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58630()
{
}
}   // namespace f4m_142b58630

// @f4 0x142b58640
namespace f4m_142b58640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58640()
{
}
}   // namespace f4m_142b58640

// @f4 0x142b58650
namespace f4m_142b58650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58650()
{
}
}   // namespace f4m_142b58650

// @f4 0x142b58660
namespace f4m_142b58660 {
extern unsigned char DAT_1436d7f98[];
void FUN_14016e430(void*, void (*)(), unsigned char);
void FUN_14016f660(void*);
void FUN_140170480();

void FUN_142b58660()
{
    FUN_14016e430(DAT_1436d7f98, FUN_140170480, 1);
    FUN_14016f660(DAT_1436d7f98);
}
}   // namespace f4m_142b58660

// @f4 0x142b58690
namespace f4m_142b58690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4438;
void FUN_141b41e60(void *object);

void FUN_142b58690() { FUN_141b41e60(&DAT_1458d4438); }
}   // namespace f4m_142b58690

// @f4 0x142b586a0
namespace f4m_142b586a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4430;
void FUN_141b41e60(void *object);

void FUN_142b586a0() { FUN_141b41e60(&DAT_1458d4430); }
}   // namespace f4m_142b586a0

// @f4 0x142b586b0
namespace f4m_142b586b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4450;
void FUN_141b41e60(void *object);

void FUN_142b586b0() { FUN_141b41e60(&DAT_1458d4450); }
}   // namespace f4m_142b586b0

// @f4 0x142b586c0
namespace f4m_142b586c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4448;
void FUN_141b41e60(void *object);

void FUN_142b586c0() { FUN_141b41e60(&DAT_1458d4448); }
}   // namespace f4m_142b586c0

// @f4 0x142b586d0
namespace f4m_142b586d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4440;
void FUN_141b41e60(void *object);

void FUN_142b586d0() { FUN_141b41e60(&DAT_1458d4440); }
}   // namespace f4m_142b586d0

// @f4 0x142b586e0
namespace f4m_142b586e0 {
extern BSTArrayHeapAllocator DAT_1458d44b0;
extern BSTArrayBase DAT_1458d44c0;
void FUN_141b41e60(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d44b0: its items (FUN_141b41e60), its block, then the base and allocator.
void FUN_142b586e0()
{
    char* item = static_cast<char*>(DAT_1458d44b0.data);
    if (item) {
        uint32_t count = DAT_1458d44c0.size;
        if (count) {
            size_t n = count;
            do {
                FUN_141b41e60(item);
                item += 8;
            } while (--n);
        }
        DAT_1458d44b0.Deallocate();
        DAT_1458d44c0.size = 0;
    }
    FUN_141b10fc0(&DAT_1458d44c0);
    FUN_141b11250(&DAT_1458d44b0);
}
}   // namespace f4m_142b586e0

// @f4 0x142b58780
namespace f4m_142b58780 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "sParticleArrayAttachExcludeList".
extern SettingT<GameSettingCollection> DAT_1436d8038;

// Exit-time destructor of the game setting "sParticleArrayAttachExcludeList".  src: STRING "sParticleArrayAttachExcludeList" (the setting's key)
void DestroyGameSetting_sParticleArrayAttachExcludeList()
{
    DAT_1436d8038.~SettingT();
}
}   // namespace f4m_142b58780

// @f4 0x142b587c0
namespace f4m_142b587c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d44a8;
void FUN_141b41e60(void *object);

void FUN_142b587c0() { FUN_141b41e60(&DAT_1458d44a8); }
}   // namespace f4m_142b587c0

// @f4 0x142b587d0
namespace f4m_142b587d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7fd8;
void FUN_140173ae0(void *object);

void FUN_142b587d0() { FUN_140173ae0(&DAT_1436d7fd8); }
}   // namespace f4m_142b587d0

// @f4 0x142b587e0
namespace f4m_142b587e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d44a0;
void FUN_141b41e60(void *object);

void FUN_142b587e0() { FUN_141b41e60(&DAT_1458d44a0); }
}   // namespace f4m_142b587e0

// @f4 0x142b587f0
namespace f4m_142b587f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d44c8;
void FUN_141b41e60(void *object);

void FUN_142b587f0() { FUN_141b41e60(&DAT_1458d44c8); }
}   // namespace f4m_142b587f0

// @f4 0x142b58800
namespace f4m_142b58800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4518;
void FUN_141b41e60(void *object);

void FUN_142b58800() { FUN_141b41e60(&DAT_1458d4518); }
}   // namespace f4m_142b58800

// @f4 0x142b58810
namespace f4m_142b58810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4530;
void FUN_141b41e60(void *object);

void FUN_142b58810() { FUN_141b41e60(&DAT_1458d4530); }
}   // namespace f4m_142b58810

// @f4 0x142b58820
namespace f4m_142b58820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4500;
void FUN_141b41e60(void *object);

void FUN_142b58820() { FUN_141b41e60(&DAT_1458d4500); }
}   // namespace f4m_142b58820

// @f4 0x142b58830
namespace f4m_142b58830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4508;
void FUN_141cc0af0(void *object);

void FUN_142b58830() { FUN_141cc0af0(&DAT_1458d4508); }
}   // namespace f4m_142b58830

// @f4 0x142b58840
namespace f4m_142b58840 {
struct GlobalObject;
extern GlobalObject DAT_1458d4548;
void FUN_140173a10(GlobalObject* object);
void FUN_1458d4538();
int FUN_141cc0af0(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b58840()
{
    FUN_140173a10(&DAT_1458d4548);
    return FUN_141cc0af0(FUN_1458d4538);
}
}   // namespace f4m_142b58840

// @f4 0x142b58860
namespace f4m_142b58860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4520;
void FUN_141cc0af0(void *object);

void FUN_142b58860() { FUN_141cc0af0(&DAT_1458d4520); }
}   // namespace f4m_142b58860

// @f4 0x142b58870
namespace f4m_142b58870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d44f0;
void FUN_141cc0af0(void *object);

void FUN_142b58870() { FUN_141cc0af0(&DAT_1458d44f0); }
}   // namespace f4m_142b58870

// @f4 0x142b58880
namespace f4m_142b58880 {
class BSHandleRefObject142b58880 {
public:
    virtual ~BSHandleRefObject142b58880();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58880 {
    BSHandleRefObject142b58880* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58880 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58880()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58880* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58880* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58880

// @f4 0x142b588e0
namespace f4m_142b588e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b588e0()
{
}
}   // namespace f4m_142b588e0

// @f4 0x142b588f0
namespace f4m_142b588f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b588f0()
{
}
}   // namespace f4m_142b588f0

// @f4 0x142b58900
namespace f4m_142b58900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58900()
{
}
}   // namespace f4m_142b58900

// @f4 0x142b58910
namespace f4m_142b58910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58910()
{
}
}   // namespace f4m_142b58910

// @f4 0x142b58920
namespace f4m_142b58920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58920()
{
}
}   // namespace f4m_142b58920

// @f4 0x142b58930
namespace f4m_142b58930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58930()
{
}
}   // namespace f4m_142b58930

// @f4 0x142b58940
namespace f4m_142b58940 {
class BSHandleRefObject142b58940 {
public:
    virtual ~BSHandleRefObject142b58940();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58940 {
    BSHandleRefObject142b58940* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58940 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58940()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58940* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58940* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58940

// @f4 0x142b589a0
namespace f4m_142b589a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b589a0()
{
}
}   // namespace f4m_142b589a0

// @f4 0x142b589b0
namespace f4m_142b589b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b589b0()
{
}
}   // namespace f4m_142b589b0

// @f4 0x142b589c0
namespace f4m_142b589c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b589c0()
{
}
}   // namespace f4m_142b589c0

// @f4 0x142b589d0
namespace f4m_142b589d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b589d0()
{
}
}   // namespace f4m_142b589d0

// @f4 0x142b589e0
namespace f4m_142b589e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b589e0()
{
}
}   // namespace f4m_142b589e0

// @f4 0x142b589f0
namespace f4m_142b589f0 {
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

// The INI setting "bAllowDecalsOnAlpha:Decals".
extern SettingT<INISettingCollection> DAT_1436d86b0;

// Exit-time destructor of the INI setting "bAllowDecalsOnAlpha:Decals".  src: STRING "bAllowDecalsOnAlpha:Decals" (the setting's key)
void DestroyINISetting_bAllowDecalsOnAlpha_Decals()
{
    DAT_1436d86b0.~SettingT();
}
}   // namespace f4m_142b589f0

// @f4 0x142b58a30
namespace f4m_142b58a30 {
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

// The INI setting "bDecalMultithreaded:Decals".
extern SettingT<INISettingCollection> DAT_1436d8650;

// Exit-time destructor of the INI setting "bDecalMultithreaded:Decals".  src: STRING "bDecalMultithreaded:Decals" (the setting's key)
void DestroyINISetting_bDecalMultithreaded_Decals()
{
    DAT_1436d8650.~SettingT();
}
}   // namespace f4m_142b58a30

// @f4 0x142b58a70
namespace f4m_142b58a70 {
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

// The INI setting "bDecals:Decals".
extern SettingT<INISettingCollection> DAT_1436d8668;

// Exit-time destructor of the INI setting "bDecals:Decals".  src: STRING "bDecals:Decals" (the setting's key)
void DestroyINISetting_bDecals_Decals()
{
    DAT_1436d8668.~SettingT();
}
}   // namespace f4m_142b58a70

// @f4 0x142b58ab0
namespace f4m_142b58ab0 {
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

// The INI setting "bForceAllDecals:Decals".
extern SettingT<INISettingCollection> DAT_1436d8698;

// Exit-time destructor of the INI setting "bForceAllDecals:Decals".  src: STRING "bForceAllDecals:Decals" (the setting's key)
void DestroyINISetting_bForceAllDecals_Decals()
{
    DAT_1436d8698.~SettingT();
}
}   // namespace f4m_142b58ab0

// @f4 0x142b58af0
namespace f4m_142b58af0 {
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

// The INI setting "bSkinnedDecals:Decals".
extern SettingT<INISettingCollection> DAT_1436d8680;

// Exit-time destructor of the INI setting "bSkinnedDecals:Decals".  src: STRING "bSkinnedDecals:Decals" (the setting's key)
void DestroyINISetting_bSkinnedDecals_Decals()
{
    DAT_1436d8680.~SettingT();
}
}   // namespace f4m_142b58af0

// @f4 0x142b58b30
namespace f4m_142b58b30 {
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

// The INI setting "fDecalLifetime:Display".
extern SettingT<INISettingCollection> DAT_1436d8638;

// Exit-time destructor of the INI setting "fDecalLifetime:Display".  src: STRING "fDecalLifetime:Display" (the setting's key)
void DestroyINISetting_fDecalLifetime_Display()
{
    DAT_1436d8638.~SettingT();
}
}   // namespace f4m_142b58b30

// @f4 0x142b58b70
namespace f4m_142b58b70 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "uMaxDecals:Decals" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436d85f0;

void SettingDestructor_uMaxDecals_Decals()
{
    DAT_1436d85f0 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436d85f0);

    FUN_141c91ef0(&DAT_1436d85f0);
}
}   // namespace f4m_142b58b70

// @f4 0x142b58bb0
namespace f4m_142b58bb0 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436d85c0;

void SettingDestructor_iMaxDecalsPerFrame_Display()
{
    DAT_1436d85c0 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436d85c0);

    FUN_141c91ef0(&DAT_1436d85c0);
}
}   // namespace f4m_142b58bb0

// @f4 0x142b58bf0
namespace f4m_142b58bf0 {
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

// The INI setting "uMaxSkinDecalPerActor:Decals".
extern SettingT<INISettingCollection> DAT_1436d8608;

// Exit-time destructor of the INI setting "uMaxSkinDecalPerActor:Decals".  src: STRING "uMaxSkinDecalPerActor:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecalPerActor_Decals()
{
    DAT_1436d8608.~SettingT();
}
}   // namespace f4m_142b58bf0

// @f4 0x142b58c30
namespace f4m_142b58c30 {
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

// The INI setting "uMaxSkinDecals:Decals".
extern SettingT<INISettingCollection> DAT_1436d8620;

// Exit-time destructor of the INI setting "uMaxSkinDecals:Decals".  src: STRING "uMaxSkinDecals:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecals_Decals()
{
    DAT_1436d8620.~SettingT();
}
}   // namespace f4m_142b58c30

// @f4 0x142b58c70
namespace f4m_142b58c70 {
extern "C" void FUN_14010a0a0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145b5be58;

// src: STRING "iMaxSkinDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436d85d8;

void SettingDestructor_iMaxSkinDecalsPerFrame_Display()
{
    DAT_1436d85d8 = &DAT_142c556f0;

    FUN_14010a0a0();
    DAT_145b5be58->Remove(&DAT_1436d85d8);

    FUN_141c91ef0(&DAT_1436d85d8);
}
}   // namespace f4m_142b58c70

// @f4 0x142b58cb0
namespace f4m_142b58cb0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1458d4600;

void FUN_142b58cb0()
{
    DeleteCriticalSection(&DAT_1458d4600);
}
}   // namespace f4m_142b58cb0

// @f4 0x142b58cc0
namespace f4m_142b58cc0 {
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

// The INI setting "fDecalLOD0:Display".
extern SettingT<INISettingCollection> DAT_1436d8708;

// Exit-time destructor of the INI setting "fDecalLOD0:Display".  src: STRING "fDecalLOD0:Display" (the setting's key)
void DestroyINISetting_fDecalLOD0_Display()
{
    DAT_1436d8708.~SettingT();
}
}   // namespace f4m_142b58cc0

// @f4 0x142b58dc0
namespace f4m_142b58dc0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142c5b700[];
extern void* DAT_1436d8768;
void FUN_14072e4d0(unsigned char);

void* FUN_142b58dc0()
{
    DAT_1436d8768 = DAT_142c5b700;
    FUN_14072e4d0(2);
    DAT_1436d8768 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142b58dc0

// @f4 0x142b58df0
namespace f4m_142b58df0 {
class BSHandleRefObject142b58df0 {
public:
    virtual ~BSHandleRefObject142b58df0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58df0 {
    BSHandleRefObject142b58df0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58df0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58df0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58df0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58df0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58df0

// @f4 0x142b58e50
namespace f4m_142b58e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58e50()
{
}
}   // namespace f4m_142b58e50

// @f4 0x142b58e60
namespace f4m_142b58e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58e60()
{
}
}   // namespace f4m_142b58e60

// @f4 0x142b58e70
namespace f4m_142b58e70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58e70()
{
}
}   // namespace f4m_142b58e70

// @f4 0x142b58e80
namespace f4m_142b58e80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58e80()
{
}
}   // namespace f4m_142b58e80

// @f4 0x142b58e90
namespace f4m_142b58e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58e90()
{
}
}   // namespace f4m_142b58e90

// @f4 0x142b58ea0
namespace f4m_142b58ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58ea0()
{
}
}   // namespace f4m_142b58ea0

// @f4 0x142b58eb0
namespace f4m_142b58eb0 {
extern int DAT_1458d46e8;
extern void* DAT_1458d46d8;
void FUN_14018edd0(void*, int, int);
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142b58eb0()
{
    if (DAT_1458d46d8 != 0)
    {
        FUN_14018edd0(&DAT_1458d46d8, 0, DAT_1458d46e8);
        FUN_141b111f0(&DAT_1458d46d8);
        DAT_1458d46e8 = 0;
    }
    FUN_141b10fc0(&DAT_1458d46e8);
    FUN_141b11250(&DAT_1458d46d8);
}
}   // namespace f4m_142b58eb0

// @f4 0x142b58f10
namespace f4m_142b58f10 {
class BSHandleRefObject142b58f10 {
public:
    virtual ~BSHandleRefObject142b58f10();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b58f10 {
    BSHandleRefObject142b58f10* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b58f10 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b58f10()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b58f10* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b58f10* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58f10

// @f4 0x142b58f70
namespace f4m_142b58f70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58f70()
{
}
}   // namespace f4m_142b58f70

// @f4 0x142b58f80
namespace f4m_142b58f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58f80()
{
}
}   // namespace f4m_142b58f80

// @f4 0x142b58f90
namespace f4m_142b58f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58f90()
{
}
}   // namespace f4m_142b58f90

// @f4 0x142b58fa0
namespace f4m_142b58fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58fa0()
{
}
}   // namespace f4m_142b58fa0

// @f4 0x142b58fb0
namespace f4m_142b58fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58fb0()
{
}
}   // namespace f4m_142b58fb0

// @f4 0x142b58fc0
namespace f4m_142b58fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b58fc0()
{
}
}   // namespace f4m_142b58fc0
