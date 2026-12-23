// src/f4staging/f4blk_142be0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142be20b0
namespace f4m_142be20b0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee25b0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8558;
extern ElementArray DAT_145ac8540;
extern ElementArray DAT_145ac8528;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee25b0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be20b0() {
    DestroyArray(&DAT_145ac8558);
    DestroyArray(&DAT_145ac8540);
    DestroyArray(&DAT_145ac8528);
}
}   // namespace f4m_142be20b0

// @f4 0x142be21a0
namespace f4m_142be21a0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee25c0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac89d8;
extern ElementArray DAT_145ac89c0;
extern ElementArray DAT_145ac89a8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee25c0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be21a0() {
    DestroyArray(&DAT_145ac89d8);
    DestroyArray(&DAT_145ac89c0);
    DestroyArray(&DAT_145ac89a8);
}
}   // namespace f4m_142be21a0

// @f4 0x142be2290
namespace f4m_142be2290 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee25d0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac85b8;
extern ElementArray DAT_145ac85a0;
extern ElementArray DAT_145ac8588;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee25d0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2290() {
    DestroyArray(&DAT_145ac85b8);
    DestroyArray(&DAT_145ac85a0);
    DestroyArray(&DAT_145ac8588);
}
}   // namespace f4m_142be2290

// @f4 0x142be2380
namespace f4m_142be2380 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee25e0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8618;
extern ElementArray DAT_145ac8600;
extern ElementArray DAT_145ac85e8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee25e0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2380() {
    DestroyArray(&DAT_145ac8618);
    DestroyArray(&DAT_145ac8600);
    DestroyArray(&DAT_145ac85e8);
}
}   // namespace f4m_142be2380

// @f4 0x142be2470
namespace f4m_142be2470 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee25f0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8678;
extern ElementArray DAT_145ac8660;
extern ElementArray DAT_145ac8648;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee25f0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2470() {
    DestroyArray(&DAT_145ac8678);
    DestroyArray(&DAT_145ac8660);
    DestroyArray(&DAT_145ac8648);
}
}   // namespace f4m_142be2470

// @f4 0x142be2560
namespace f4m_142be2560 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2600(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac86d8;
extern ElementArray DAT_145ac86c0;
extern ElementArray DAT_145ac86a8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2600(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2560() {
    DestroyArray(&DAT_145ac86d8);
    DestroyArray(&DAT_145ac86c0);
    DestroyArray(&DAT_145ac86a8);
}
}   // namespace f4m_142be2560

// @f4 0x142be2650
namespace f4m_142be2650 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2610(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8738;
extern ElementArray DAT_145ac8720;
extern ElementArray DAT_145ac8708;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2610(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2650() {
    DestroyArray(&DAT_145ac8738);
    DestroyArray(&DAT_145ac8720);
    DestroyArray(&DAT_145ac8708);
}
}   // namespace f4m_142be2650

// @f4 0x142be2740
namespace f4m_142be2740 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2620(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8798;
extern ElementArray DAT_145ac8780;
extern ElementArray DAT_145ac8768;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2620(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2740() {
    DestroyArray(&DAT_145ac8798);
    DestroyArray(&DAT_145ac8780);
    DestroyArray(&DAT_145ac8768);
}
}   // namespace f4m_142be2740

// @f4 0x142be2830
namespace f4m_142be2830 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2630(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac87f8;
extern ElementArray DAT_145ac87e0;
extern ElementArray DAT_145ac87c8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2630(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2830() {
    DestroyArray(&DAT_145ac87f8);
    DestroyArray(&DAT_145ac87e0);
    DestroyArray(&DAT_145ac87c8);
}
}   // namespace f4m_142be2830

// @f4 0x142be2920
namespace f4m_142be2920 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2640(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8858;
extern ElementArray DAT_145ac8840;
extern ElementArray DAT_145ac8828;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2640(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2920() {
    DestroyArray(&DAT_145ac8858);
    DestroyArray(&DAT_145ac8840);
    DestroyArray(&DAT_145ac8828);
}
}   // namespace f4m_142be2920

// @f4 0x142be2a10
namespace f4m_142be2a10 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2650(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac88b8;
extern ElementArray DAT_145ac88a0;
extern ElementArray DAT_145ac8888;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2650(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2a10() {
    DestroyArray(&DAT_145ac88b8);
    DestroyArray(&DAT_145ac88a0);
    DestroyArray(&DAT_145ac8888);
}
}   // namespace f4m_142be2a10

// @f4 0x142be2b00
namespace f4m_142be2b00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2660(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8978;
extern ElementArray DAT_145ac8960;
extern ElementArray DAT_145ac8948;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2660(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2b00() {
    DestroyArray(&DAT_145ac8978);
    DestroyArray(&DAT_145ac8960);
    DestroyArray(&DAT_145ac8948);
}
}   // namespace f4m_142be2b00

// @f4 0x142be2bf0
namespace f4m_142be2bf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2670(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac8918;
extern ElementArray DAT_145ac8900;
extern ElementArray DAT_145ac88e8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2670(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be2bf0() {
    DestroyArray(&DAT_145ac8918);
    DestroyArray(&DAT_145ac8900);
    DestroyArray(&DAT_145ac88e8);
}
}   // namespace f4m_142be2bf0

// @f4 0x142be2e60
namespace f4m_142be2e60 {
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

// The game setting "fFirstPersonLookAtVertOffset".
extern SettingT<GameSettingCollection> DAT_143796098;

// Exit-time destructor of the game setting "fFirstPersonLookAtVertOffset".  src: STRING "fFirstPersonLookAtVertOffset" (the setting's key)
void DestroyGameSetting_fFirstPersonLookAtVertOffset()
{
    DAT_143796098.~SettingT();
}
}   // namespace f4m_142be2e60

// @f4 0x142be2f60
namespace f4m_142be2f60 {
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

// The INI setting "fLowHealthIModInterval:Display".
extern SettingT<INISettingCollection> DAT_143796178;

// Exit-time destructor of the INI setting "fLowHealthIModInterval:Display".  src: STRING "fLowHealthIModInterval:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModInterval_Display()
{
    DAT_143796178.~SettingT();
}
}   // namespace f4m_142be2f60

// @f4 0x142be2fa0
namespace f4m_142be2fa0 {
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

// The INI setting "fLowHealthIModStrengthMax:Display".
extern SettingT<INISettingCollection> DAT_1437961a8;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMax:Display".  src: STRING "fLowHealthIModStrengthMax:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMax_Display()
{
    DAT_1437961a8.~SettingT();
}
}   // namespace f4m_142be2fa0

// @f4 0x142be2fe0
namespace f4m_142be2fe0 {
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

// The INI setting "fLowHealthIModStrengthMin:Display".
extern SettingT<INISettingCollection> DAT_143796190;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMin:Display".  src: STRING "fLowHealthIModStrengthMin:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMin_Display()
{
    DAT_143796190.~SettingT();
}
}   // namespace f4m_142be2fe0
