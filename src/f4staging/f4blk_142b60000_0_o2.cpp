// src/f4staging/f4blk_142b60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b60030
namespace f4m_142b60030 {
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

// The INI setting "fWorkshopSupportedItemBoundsMult:Workshop".
extern SettingT<INISettingCollection> DAT_1436dc288;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemBoundsMult:Workshop".  src: STRING "fWorkshopSupportedItemBoundsMult:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop()
{
    DAT_1436dc288.~SettingT();
}
}   // namespace f4m_142b60030

// @f4 0x142b60070
namespace f4m_142b60070 {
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

// The INI setting "fWorkshopSupportedItemRayCastLength:Workshop".
extern SettingT<INISettingCollection> DAT_1436dc270;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemRayCastLength:Workshop".  src: STRING "fWorkshopSupportedItemRayCastLength:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop()
{
    DAT_1436dc270.~SettingT();
}
}   // namespace f4m_142b60070

// @f4 0x142b600b0
namespace f4m_142b600b0 {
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

// The INI setting "fWorkshopSupportedItemRayCastStart:Workshop".
extern SettingT<INISettingCollection> DAT_1436dc258;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemRayCastStart:Workshop".  src: STRING "fWorkshopSupportedItemRayCastStart:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop()
{
    DAT_1436dc258.~SettingT();
}
}   // namespace f4m_142b600b0

// @f4 0x142b600f0
namespace f4m_142b600f0 {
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

// The INI setting "fWorkshopThinItemCeilingCheckHeight:Workshop".
extern SettingT<INISettingCollection> DAT_1436dc2a0;

// Exit-time destructor of the INI setting "fWorkshopThinItemCeilingCheckHeight:Workshop".  src: STRING "fWorkshopThinItemCeilingCheckHeight:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop()
{
    DAT_1436dc2a0.~SettingT();
}
}   // namespace f4m_142b600f0

// @f4 0x142b60170
namespace f4m_142b60170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0aa0;
void FUN_141b41e60(void *object);

void FUN_142b60170() { FUN_141b41e60(&DAT_1458e0aa0); }
}   // namespace f4m_142b60170

// @f4 0x142b60180
namespace f4m_142b60180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0a90;
void FUN_141b41e60(void *object);

void FUN_142b60180() { FUN_141b41e60(&DAT_1458e0a90); }
}   // namespace f4m_142b60180

// @f4 0x142b60190
namespace f4m_142b60190 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1458e08f0;
void FUN_140109a90(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b60190()
{
    if (DAT_1458e08f0.heap.data) {
        FUN_140109a90(&DAT_1458e08f0, 0, DAT_1458e08f0.base.size);
        DAT_1458e08f0.heap.Deallocate();
        DAT_1458e08f0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458e08f0.base);
    FUN_141b11250(&DAT_1458e08f0.heap);
}
}   // namespace f4m_142b60190

// @f4 0x142b601f0
namespace f4m_142b601f0 {
struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class WorkshopReferenceEventSink :
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESHarvestEvent::ItemHarvested>,
    public BSTEventSink<LocationLinked::Event>,
    public BSTEventSink<Bleedout::Event>
{
};
extern WorkshopReferenceEventSink DAT_1436dc2d8;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void FUN_142b601f0()
{
    DAT_1436dc2d8.WorkshopReferenceEventSink::~WorkshopReferenceEventSink();
}
}   // namespace f4m_142b601f0

// @f4 0x142b60240
namespace f4m_142b60240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ab0;
void FUN_141b41e60(void *object);

void FUN_142b60240() { FUN_141b41e60(&DAT_1458e0ab0); }
}   // namespace f4m_142b60240

// @f4 0x142b60250
namespace f4m_142b60250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0aa8;
void FUN_141b41e60(void *object);

void FUN_142b60250() { FUN_141b41e60(&DAT_1458e0aa8); }
}   // namespace f4m_142b60250

// @f4 0x142b60260
namespace f4m_142b60260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ab8;
void FUN_141b41e60(void *object);

void FUN_142b60260() { FUN_141b41e60(&DAT_1458e0ab8); }
}   // namespace f4m_142b60260

// @f4 0x142b60270
namespace f4m_142b60270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0a80;
void FUN_141b41e60(void *object);

void FUN_142b60270() { FUN_141b41e60(&DAT_1458e0a80); }
}   // namespace f4m_142b60270

// @f4 0x142b60280
namespace f4m_142b60280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0c10;
void FUN_141b41e60(void *object);

void FUN_142b60280() { FUN_141b41e60(&DAT_1458e0c10); }
}   // namespace f4m_142b60280

// @f4 0x142b60290
namespace f4m_142b60290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b00;
void FUN_141b41e60(void *object);

void FUN_142b60290() { FUN_141b41e60(&DAT_1458e0b00); }
}   // namespace f4m_142b60290

// @f4 0x142b602a0
namespace f4m_142b602a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b10;
void FUN_141b41e60(void *object);

void FUN_142b602a0() { FUN_141b41e60(&DAT_1458e0b10); }
}   // namespace f4m_142b602a0

// @f4 0x142b602b0
namespace f4m_142b602b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b30;
void FUN_141b41e60(void *object);

void FUN_142b602b0() { FUN_141b41e60(&DAT_1458e0b30); }
}   // namespace f4m_142b602b0

// @f4 0x142b602c0
namespace f4m_142b602c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b40;
void FUN_141b41e60(void *object);

void FUN_142b602c0() { FUN_141b41e60(&DAT_1458e0b40); }
}   // namespace f4m_142b602c0

// @f4 0x142b602d0
namespace f4m_142b602d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b20;
void FUN_141b41e60(void *object);

void FUN_142b602d0() { FUN_141b41e60(&DAT_1458e0b20); }
}   // namespace f4m_142b602d0

// @f4 0x142b602e0
namespace f4m_142b602e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0af0;
void FUN_141b41e60(void *object);

void FUN_142b602e0() { FUN_141b41e60(&DAT_1458e0af0); }
}   // namespace f4m_142b602e0

// @f4 0x142b602f0
namespace f4m_142b602f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0da0;
void FUN_141b41e60(void *object);

void FUN_142b602f0() { FUN_141b41e60(&DAT_1458e0da0); }
}   // namespace f4m_142b602f0

// @f4 0x142b60400
namespace f4m_142b60400 {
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

// src: STRING "sWorkshopCannotRepairItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc210;

void SettingDestructor_sWorkshopCannotRepairItemPrompt()
{
    DAT_1436dc210 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc210);

    FUN_141c91ef0(&DAT_1436dc210);
}
}   // namespace f4m_142b60400

// @f4 0x142b60440
namespace f4m_142b60440 {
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

// src: STRING "sWorkshopContainerContentsTransferred" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc090;

void SettingDestructor_sWorkshopContainerContentsTransferred()
{
    DAT_1436dc090 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc090);

    FUN_141c91ef0(&DAT_1436dc090);
}
}   // namespace f4m_142b60440

// @f4 0x142b60480
namespace f4m_142b60480 {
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

// src: STRING "sWorkshopItemStored" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc0a8;

void SettingDestructor_sWorkshopItemStored()
{
    DAT_1436dc0a8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc0a8);

    FUN_141c91ef0(&DAT_1436dc0a8);
}
}   // namespace f4m_142b60480

// @f4 0x142b604c0
namespace f4m_142b604c0 {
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

// src: STRING "sWorkshopItemsUsed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc0d8;

void SettingDestructor_sWorkshopItemsUsed()
{
    DAT_1436dc0d8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc0d8);

    FUN_141c91ef0(&DAT_1436dc0d8);
}
}   // namespace f4m_142b604c0

// @f4 0x142b60600
namespace f4m_142b60600 {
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

// src: STRING "sWorkshopMenuScrapText" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dbb20;

void SettingDestructor_sWorkshopMenuScrapText()
{
    DAT_1436dbb20 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dbb20);

    FUN_141c91ef0(&DAT_1436dbb20);
}
}   // namespace f4m_142b60600

// @f4 0x142b60640
namespace f4m_142b60640 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436dc078;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b60640()
{
    DAT_1436dc078.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc078);
    FUN_141c91ef0(&DAT_1436dc078);
}
}   // namespace f4m_142b60640

// @f4 0x142b60680
namespace f4m_142b60680 {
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

// src: STRING "sWorkshopRatingFood" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dbfe8;

void SettingDestructor_sWorkshopRatingFood()
{
    DAT_1436dbfe8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dbfe8);

    FUN_141c91ef0(&DAT_1436dbfe8);
}
}   // namespace f4m_142b60680

// @f4 0x142b606c0
namespace f4m_142b606c0 {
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

// src: STRING "sWorkshopRatingHappiness" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc000;

void SettingDestructor_sWorkshopRatingHappiness()
{
    DAT_1436dc000 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc000);

    FUN_141c91ef0(&DAT_1436dc000);
}
}   // namespace f4m_142b606c0

// @f4 0x142b60700
namespace f4m_142b60700 {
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

// src: STRING "sWorkshopRatingPopulation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc018;

void SettingDestructor_sWorkshopRatingPopulation()
{
    DAT_1436dc018 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc018);

    FUN_141c91ef0(&DAT_1436dc018);
}
}   // namespace f4m_142b60700

// @f4 0x142b60740
namespace f4m_142b60740 {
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

// src: STRING "sWorkshopRatingPower" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc060;

void SettingDestructor_sWorkshopRatingPower()
{
    DAT_1436dc060 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc060);

    FUN_141c91ef0(&DAT_1436dc060);
}
}   // namespace f4m_142b60740

// @f4 0x142b60780
namespace f4m_142b60780 {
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

// src: STRING "sWorkshopRatingSafety" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc030;

void SettingDestructor_sWorkshopRatingSafety()
{
    DAT_1436dc030 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc030);

    FUN_141c91ef0(&DAT_1436dc030);
}
}   // namespace f4m_142b60780

// @f4 0x142b607c0
namespace f4m_142b607c0 {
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

// src: STRING "sWorkshopRatingWater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc048;

void SettingDestructor_sWorkshopRatingWater()
{
    DAT_1436dc048 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc048);

    FUN_141c91ef0(&DAT_1436dc048);
}
}   // namespace f4m_142b607c0

// @f4 0x142b60800
namespace f4m_142b60800 {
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

// src: STRING "sWorkshopRedundantWiresRemoved" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc0f0;

void SettingDestructor_sWorkshopRedundantWiresRemoved()
{
    DAT_1436dc0f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc0f0);

    FUN_141c91ef0(&DAT_1436dc0f0);
}
}   // namespace f4m_142b60800

// @f4 0x142b60840
namespace f4m_142b60840 {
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

// src: STRING "sWorkshopRepairItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc1f8;

void SettingDestructor_sWorkshopRepairItemPrompt()
{
    DAT_1436dc1f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc1f8);

    FUN_141c91ef0(&DAT_1436dc1f8);
}
}   // namespace f4m_142b60840

// @f4 0x142b60880
namespace f4m_142b60880 {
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

// src: STRING "sWorkshopScrapItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc180;

void SettingDestructor_sWorkshopScrapItemPrompt()
{
    DAT_1436dc180 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc180);

    FUN_141c91ef0(&DAT_1436dc180);
}
}   // namespace f4m_142b60880

// @f4 0x142b608c0
namespace f4m_142b608c0 {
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

// src: STRING "sWorkshopScrapPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc198;

void SettingDestructor_sWorkshopScrapPrompt()
{
    DAT_1436dc198 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc198);

    FUN_141c91ef0(&DAT_1436dc198);
}
}   // namespace f4m_142b608c0

// @f4 0x142b60900
namespace f4m_142b60900 {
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

// src: STRING "sWorkshopStoreItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc1b0;

void SettingDestructor_sWorkshopStoreItemPrompt()
{
    DAT_1436dc1b0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc1b0);

    FUN_141c91ef0(&DAT_1436dc1b0);
}
}   // namespace f4m_142b60900

// @f4 0x142b60940
namespace f4m_142b60940 {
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

// src: STRING "sWorkshopWallItemsStored" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc0c0;

void SettingDestructor_sWorkshopWallItemsStored()
{
    DAT_1436dc0c0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc0c0);

    FUN_141c91ef0(&DAT_1436dc0c0);
}
}   // namespace f4m_142b60940

// @f4 0x142b60980
namespace f4m_142b60980 {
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

// src: STRING "sWorkshopWire" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436dc1c8;

void SettingDestructor_sWorkshopWire()
{
    DAT_1436dc1c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436dc1c8);

    FUN_141c91ef0(&DAT_1436dc1c8);
}
}   // namespace f4m_142b60980

// @f4 0x142b609c0
namespace f4m_142b609c0 {
struct Object;
struct MemoryManager;

extern Object* DAT_1458df738;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

int FUN_141b22460(Object* object);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_142b609c0()
{
    Object* object = DAT_1458df738;
    if (object == NULL)
        return;
    if (FUN_141b22460(object) != 0)
        return;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_142b609c0

// @f4 0x142b60a20
namespace f4m_142b60a20 {
class RefObject_142b60a20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142b60a20* DAT_1458e09a0;

// Releases the reference held at 0x1458e09a0 and clears it.
void FUN_142b60a20()
{
    if (DAT_1458e09a0) {
        DAT_1458e09a0->RemoveReference();
    }
    DAT_1458e09a0 = 0;
}
}   // namespace f4m_142b60a20

// @f4 0x142b60a80
namespace f4m_142b60a80 {
// src: CommonLibF4 (RE::Setting / RE::SettingCollection)
class Setting
{
public:
    virtual ~Setting();
};

// src: CommonLibF4 (RE::SettingCollection: destructor, Add, Remove)
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

// src: PDB 1.10.155 (Setting: vtable, data, name)
struct SettingStorage
{
    const void* __vftable;  // 00
    uint64_t data;          // 08
    const char* name;       // 10
};

// src: PDB 1.10.155 (Workshop::uWorkshopBudgetDrawCount, a SettingT<INISettingCollection>)
extern SettingStorage DAT_1436dc120;
// src: PDB 1.10.155 (SettingT<INISettingCollection>::`vftable')
extern const unsigned char DAT_142c4a930[];
// src: PDB 1.10.155 (SettingT<INISettingCollection>::pCollection)
extern SettingCollection* DAT_145edb528;

extern void FUN_140024120();            // SettingT<INISettingCollection>::InitCollection
extern void FUN_141c91ef0(Setting* setting);  // Setting::~Setting

// src: PDB 1.10.155
// Workshop::`dynamic atexit destructor for 'uWorkshopBudgetDrawCount''
void FUN_142b60a80()
{
    DAT_1436dc120.__vftable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1436dc120));
    FUN_141c91ef0(reinterpret_cast<Setting*>(&DAT_1436dc120));
}
}   // namespace f4m_142b60a80

// @f4 0x142b60ac0
namespace f4m_142b60ac0 {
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

// The INI setting "uWorkshopBudgetTriangleCount:Workshop".
extern SettingT<INISettingCollection> DAT_1436dc108;

// Exit-time destructor of the INI setting "uWorkshopBudgetTriangleCount:Workshop".  src: STRING "uWorkshopBudgetTriangleCount:Workshop" (the setting's key)
void DestroyINISetting_uWorkshopBudgetTriangleCount_Workshop()
{
    DAT_1436dc108.~SettingT();
}
}   // namespace f4m_142b60ac0

// @f4 0x142b60b80
namespace f4m_142b60b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60b80()
{
}
}   // namespace f4m_142b60b80

// @f4 0x142b60b90
namespace f4m_142b60b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60b90()
{
}
}   // namespace f4m_142b60b90

// @f4 0x142b60ba0
namespace f4m_142b60ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60ba0()
{
}
}   // namespace f4m_142b60ba0

// @f4 0x142b60bb0
namespace f4m_142b60bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60bb0()
{
}
}   // namespace f4m_142b60bb0

// @f4 0x142b60bc0
namespace f4m_142b60bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60bc0()
{
}
}   // namespace f4m_142b60bc0

// @f4 0x142b60bd0
namespace f4m_142b60bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60bd0()
{
}
}   // namespace f4m_142b60bd0

// @f4 0x142b60be0
namespace f4m_142b60be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60be0()
{
}
}   // namespace f4m_142b60be0

// @f4 0x142b60bf0
namespace f4m_142b60bf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142b60bf0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142b60bf0

// @f4 0x142b60c00
namespace f4m_142b60c00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1458e1118;
void FUN_140261bd0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b60c00()
{
    if (DAT_1458e1118.heap.data) {
        FUN_140261bd0(&DAT_1458e1118, 0, DAT_1458e1118.base.size);
        DAT_1458e1118.heap.Deallocate();
        DAT_1458e1118.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458e1118.base);
    FUN_141b11250(&DAT_1458e1118.heap);
}
}   // namespace f4m_142b60c00

// @f4 0x142b60c60
namespace f4m_142b60c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e10e8;
void FUN_140260ee0(void *object);

void FUN_142b60c60() { FUN_140260ee0(&DAT_1458e10e8); }
}   // namespace f4m_142b60c60

// @f4 0x142b60c70
namespace f4m_142b60c70 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1458e1100;
void FUN_140261bf0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b60c70()
{
    if (DAT_1458e1100.heap.data) {
        FUN_140261bf0(&DAT_1458e1100, 0, DAT_1458e1100.base.size);
        DAT_1458e1100.heap.Deallocate();
        DAT_1458e1100.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458e1100.base);
    FUN_141b11250(&DAT_1458e1100.heap);
}
}   // namespace f4m_142b60c70

// @f4 0x142b60cd0
namespace f4m_142b60cd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60cd0()
{
}
}   // namespace f4m_142b60cd0

// @f4 0x142b60ce0
namespace f4m_142b60ce0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60ce0()
{
}
}   // namespace f4m_142b60ce0

// @f4 0x142b60cf0
namespace f4m_142b60cf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60cf0()
{
}
}   // namespace f4m_142b60cf0

// @f4 0x142b60d00
namespace f4m_142b60d00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60d00()
{
}
}   // namespace f4m_142b60d00

// @f4 0x142b60d10
namespace f4m_142b60d10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60d10()
{
}
}   // namespace f4m_142b60d10

// @f4 0x142b60d20
namespace f4m_142b60d20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60d20()
{
}
}   // namespace f4m_142b60d20

// @f4 0x142b60db0
namespace f4m_142b60db0 {
class BSHandleRefObject142b60db0 {
public:
    virtual ~BSHandleRefObject142b60db0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b60db0 {
    BSHandleRefObject142b60db0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b60db0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b60db0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b60db0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b60db0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b60db0

// @f4 0x142b60e10
namespace f4m_142b60e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60e10()
{
}
}   // namespace f4m_142b60e10

// @f4 0x142b60e20
namespace f4m_142b60e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60e20()
{
}
}   // namespace f4m_142b60e20

// @f4 0x142b60e30
namespace f4m_142b60e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60e30()
{
}
}   // namespace f4m_142b60e30

// @f4 0x142b60e40
namespace f4m_142b60e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60e40()
{
}
}   // namespace f4m_142b60e40

// @f4 0x142b60e50
namespace f4m_142b60e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b60e50()
{
}
}   // namespace f4m_142b60e50

// @f4 0x142b60e60
namespace f4m_142b60e60 {
struct RefObject_142b60e60
{
    virtual ~RefObject_142b60e60();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142b60e60* DAT_1458e1310;

void FUN_142b60e60()
{
    RefObject_142b60e60* object = DAT_1458e1310;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142b60e60

// @f4 0x142b60ec0
namespace f4m_142b60ec0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1458e1280;
void FUN_14026a8c0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b60ec0()
{
    if (DAT_1458e1280.heap.data) {
        FUN_14026a8c0(&DAT_1458e1280, 0, DAT_1458e1280.base.size);
        DAT_1458e1280.heap.Deallocate();
        DAT_1458e1280.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458e1280.base);
    FUN_141b11250(&DAT_1458e1280.heap);
}
}   // namespace f4m_142b60ec0

// @f4 0x142b60f20
namespace f4m_142b60f20 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1458e1298;

void FUN_142b60f20()
{
    DeleteCriticalSection(&DAT_1458e1298);
}
}   // namespace f4m_142b60f20

// @f4 0x142b60f30
namespace f4m_142b60f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object* DAT_1458e1250;
extern int DAT_1458e1260;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
void FUN_141b41e60(void*);

void FUN_142b60f30()
{
    void* value5 = DAT_1458e1250;
    if (DAT_1458e1250 != 0)
    {
        void* value4 = DAT_1458e1250;
        if (DAT_1458e1260 != 0)
        {
            int value = DAT_1458e1260;
            void* cur = &DAT_1458e1250->m18;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value4 = cur;
        }
        FUN_141b111f0(&DAT_1458e1250);
        DAT_1458e1260 = 0;
        value5 = value4;
    }
    FUN_141b10fc0(&DAT_1458e1260);
    FUN_141b11250(&DAT_1458e1250);
}
}   // namespace f4m_142b60f30

// @f4 0x142b60fa0
namespace f4m_142b60fa0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1458e1268;
void FUN_14026a910(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142b60fa0()
{
    if (DAT_1458e1268.heap.data) {
        FUN_14026a910(&DAT_1458e1268, 0, DAT_1458e1268.base.size);
        DAT_1458e1268.heap.Deallocate();
        DAT_1458e1268.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458e1268.base);
    FUN_141b11250(&DAT_1458e1268.heap);
}
}   // namespace f4m_142b60fa0
