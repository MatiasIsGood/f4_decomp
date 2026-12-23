// src/f4staging/f4blk_142b50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b53080
namespace f4m_142b53080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53080()
{
}
}   // namespace f4m_142b53080

// @f4 0x142b53090
namespace f4m_142b53090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53090()
{
}
}   // namespace f4m_142b53090

// @f4 0x142b530d0
namespace f4m_142b530d0 {
struct GlobalObject;
extern GlobalObject DAT_1458d04b8;
void FUN_140072880(GlobalObject* object);
void FUN_1458d04b8();
int FUN_1400713e0(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b530d0()
{
    FUN_140072880(&DAT_1458d04b8);
    return FUN_1400713e0(FUN_1458d04b8);
}
}   // namespace f4m_142b530d0

// @f4 0x142b530f0
namespace f4m_142b530f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b530f0()
{
}
}   // namespace f4m_142b530f0

// @f4 0x142b53100
namespace f4m_142b53100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53100()
{
}
}   // namespace f4m_142b53100

// @f4 0x142b53110
namespace f4m_142b53110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53110()
{
}
}   // namespace f4m_142b53110

// @f4 0x142b53120
namespace f4m_142b53120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53120()
{
}
}   // namespace f4m_142b53120

// @f4 0x142b53180
namespace f4m_142b53180 {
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

// The game setting "iIngredientAlchemyUses".
extern SettingT<GameSettingCollection> DAT_1436cfdf0;

// Exit-time destructor of the game setting "iIngredientAlchemyUses".  src: STRING "iIngredientAlchemyUses" (the setting's key)
void DestroyGameSetting_iIngredientAlchemyUses()
{
    DAT_1436cfdf0.~SettingT();
}
}   // namespace f4m_142b53180

// @f4 0x142b531c0
namespace f4m_142b531c0 {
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

// The game setting "iIngredientUseEffectThreshold".
extern SettingT<GameSettingCollection> DAT_1436cfdd8;

// Exit-time destructor of the game setting "iIngredientUseEffectThreshold".  src: STRING "iIngredientUseEffectThreshold" (the setting's key)
void DestroyGameSetting_iIngredientUseEffectThreshold()
{
    DAT_1436cfdd8.~SettingT();
}
}   // namespace f4m_142b531c0

// @f4 0x142b53200
namespace f4m_142b53200 {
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

// The game setting "iIngredientWortcraftUses".
extern SettingT<GameSettingCollection> DAT_1436cfe08;

// Exit-time destructor of the game setting "iIngredientWortcraftUses".  src: STRING "iIngredientWortcraftUses" (the setting's key)
void DestroyGameSetting_iIngredientWortcraftUses()
{
    DAT_1436cfe08.~SettingT();
}
}   // namespace f4m_142b53200

// @f4 0x142b53240
namespace f4m_142b53240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436cfe30;
void FUN_1400767c0(void *object);

void FUN_142b53240() { FUN_1400767c0(&DAT_1436cfe30); }
}   // namespace f4m_142b53240

// @f4 0x142b53290
namespace f4m_142b53290 {
class IngredientItem;

void FUN_140151c30(uint8_t formType);

// src: RTTI
struct IFormFactory
{
    virtual void unk00();
};

void FUN_140151af0(IFormFactory* factory);

// src: RTTI
template <class T, uint32_t FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    ConcreteFormFactory()
    {
        FUN_140151c30(static_cast<uint8_t>(FormType));
        FUN_140151af0(this);
    }
    virtual void unk00();
};

typedef ConcreteFormFactory<IngredientItem, 33> IngredientFactory;

extern IngredientFactory DAT_1436cfe70;

// Start-up initialiser: constructs the factory for ingredient forms (form type 0x21) in its static storage.
void FUN_142b53290()
{
    DAT_1436cfe70.ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory();
}
}   // namespace f4m_142b53290

// @f4 0x142b532f0
namespace f4m_142b532f0 {
class BSHandleRefObject142b532f0 {
public:
    virtual ~BSHandleRefObject142b532f0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b532f0 {
    BSHandleRefObject142b532f0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b532f0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b532f0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b532f0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b532f0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b532f0

// @f4 0x142b53350
namespace f4m_142b53350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53350()
{
}
}   // namespace f4m_142b53350

// @f4 0x142b53360
namespace f4m_142b53360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53360()
{
}
}   // namespace f4m_142b53360

// @f4 0x142b53370
namespace f4m_142b53370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b53370()
{
}
}   // namespace f4m_142b53370

// @f4 0x142b53380
namespace f4m_142b53380 {
struct Entry;

struct ArrayAllocator
{
    Entry* entries;
    uint32_t capacity;
};

struct EntryArray
{
    ArrayAllocator allocator;
    uint32_t count;
};

extern EntryArray DAT_1458d0508;

void FUN_14007c6b0(EntryArray* array, uint32_t first, uint32_t count);
void FUN_141b111f0(ArrayAllocator* allocator);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayAllocator* allocator);

void FUN_142b53380()
{
    EntryArray& array = DAT_1458d0508;
    if (array.allocator.entries)
    {
        FUN_14007c6b0(&array, 0, array.count);
        FUN_141b111f0(&array.allocator);
        array.count = 0;
    }
    FUN_141b10fc0(&array.count);
    FUN_141b11250(&array.allocator);
}
}   // namespace f4m_142b53380
