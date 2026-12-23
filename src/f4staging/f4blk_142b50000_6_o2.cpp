// src/f4staging/f4blk_142b50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x142b56070
namespace f4m_142b56070 {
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

// The INI setting "uExterior Cell Buffer:General".
extern SettingT<INISettingCollection> DAT_1436d4880;

// Exit-time destructor of the INI setting "uExterior Cell Buffer:General".  src: STRING "uExterior Cell Buffer:General" (the setting's key)
void DestroyINISetting_uExterior_Cell_Buffer_General()
{
    DAT_1436d4880.~SettingT();
}
}   // namespace f4m_142b56070

// @f4 0x142b56170
namespace f4m_142b56170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0a30;
void FUN_140106520(void *object);

void FUN_142b56170() { FUN_140106520(&DAT_1458d0a30); }
}   // namespace f4m_142b56170

// @f4 0x142b566c0
namespace f4m_142b566c0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140109a50(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458d09a8;
extern ElementArray DAT_1458d0990;
extern ElementArray DAT_1458d0978;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140109a50(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void FUN_142b566c0() {
    DestroyArray(&DAT_1458d09a8);
    DestroyArray(&DAT_1458d0990);
    DestroyArray(&DAT_1458d0978);
}
}   // namespace f4m_142b566c0

// @f4 0x142b56830
namespace f4m_142b56830 {
class BSHandleRefObject142b56830 {
public:
    virtual ~BSHandleRefObject142b56830();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b56830 {
    BSHandleRefObject142b56830* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b56830 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b56830()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b56830* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b56830* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b56830

// @f4 0x142b56890
namespace f4m_142b56890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b56890()
{
}
}   // namespace f4m_142b56890

// @f4 0x142b568a0
namespace f4m_142b568a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b568a0()
{
}
}   // namespace f4m_142b568a0

// @f4 0x142b568b0
namespace f4m_142b568b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b568b0()
{
}
}   // namespace f4m_142b568b0

// @f4 0x142b568c0
namespace f4m_142b568c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b568c0()
{
}
}   // namespace f4m_142b568c0

// @f4 0x142b568d0
namespace f4m_142b568d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b568d0()
{
}
}   // namespace f4m_142b568d0

// @f4 0x142b568e0
namespace f4m_142b568e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b568e0()
{
}
}   // namespace f4m_142b568e0

// @f4 0x142b568f0
namespace f4m_142b568f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b568f0()
{
}
}   // namespace f4m_142b568f0

// @f4 0x142b56900
namespace f4m_142b56900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b56900()
{
}
}   // namespace f4m_142b56900

// @f4 0x142b56910
namespace f4m_142b56910 {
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
extern NiPointer<ReferenceObject> DAT_1458d31b8;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142b56910()
{
    DAT_1458d31b8.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142b56910

// @f4 0x142b56940
namespace f4m_142b56940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458d31b0;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b50370(void*);

void FUN_142b56940()
{
    void* value = DAT_1458d31b0;
    if (value != 0) {
        FUN_141b50370(value);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
}
}   // namespace f4m_142b56940

// @f4 0x142b569a0
namespace f4m_142b569a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3108;
void FUN_1402d1cf0(void *object);

void FUN_142b569a0() { FUN_1402d1cf0(&DAT_1458d3108); }
}   // namespace f4m_142b569a0

// @f4 0x142b569b0
namespace f4m_142b569b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d30d0;
void FUN_1402d1cf0(void *object);

void FUN_142b569b0() { FUN_1402d1cf0(&DAT_1458d30d0); }
}   // namespace f4m_142b569b0

// @f4 0x142b569c0
namespace f4m_142b569c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3140;
void FUN_1402d1cf0(void *object);

void FUN_142b569c0() { FUN_1402d1cf0(&DAT_1458d3140); }
}   // namespace f4m_142b569c0

// @f4 0x142b569d0
namespace f4m_142b569d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b569d0()
{
}
}   // namespace f4m_142b569d0

// @f4 0x142b569e0
namespace f4m_142b569e0 {
extern unsigned char DAT_1436d5358[];
void FUN_140122130(void*, void (*)(), unsigned char);
void FUN_140124c70(void*);
void FUN_140129c10();

void FUN_142b569e0()
{
    FUN_140122130(DAT_1436d5358, FUN_140129c10, 1);
    FUN_140124c70(DAT_1436d5358);
}
}   // namespace f4m_142b569e0

// @f4 0x142b56a10
namespace f4m_142b56a10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c57290;
extern void* DAT_1436d5380;

void FUN_142b56a10()
{
    DAT_1436d5380 = &DAT_142c57290;
}
}   // namespace f4m_142b56a10

// @f4 0x142b56a20
namespace f4m_142b56a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d5390;
void FUN_1401249a0(void *object);

void FUN_142b56a20() { FUN_1401249a0(&DAT_1436d5390); }
}   // namespace f4m_142b56a20

// @f4 0x142b56a30
namespace f4m_142b56a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3178;
void FUN_1402d1cf0(void *object);

void FUN_142b56a30() { FUN_1402d1cf0(&DAT_1458d3178); }
}   // namespace f4m_142b56a30

// @f4 0x142b56d40
namespace f4m_142b56d40 {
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

// The INI setting "bSkipAnimationTextExport:Animation".
extern SettingT<INISettingCollection> DAT_1436d5338;

// Exit-time destructor of the INI setting "bSkipAnimationTextExport:Animation".  src: STRING "bSkipAnimationTextExport:Animation" (the setting's key)
void DestroyINISetting_bSkipAnimationTextExport_Animation()
{
    DAT_1436d5338.~SettingT();
}
}   // namespace f4m_142b56d40

// @f4 0x142b56dc0
namespace f4m_142b56dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3200;
void FUN_1401b88c0(void *object);

void FUN_142b56dc0() { FUN_1401b88c0(&DAT_1458d3200); }
}   // namespace f4m_142b56dc0

// @f4 0x142b56dd0
namespace f4m_142b56dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3290;
void FUN_140286940(void *object);

void FUN_142b56dd0() { FUN_140286940(&DAT_1458d3290); }
}   // namespace f4m_142b56dd0

// @f4 0x142b56de0
namespace f4m_142b56de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d30c8;
void FUN_141b41e60(void *object);

void FUN_142b56de0() { FUN_141b41e60(&DAT_1458d30c8); }
}   // namespace f4m_142b56de0

// @f4 0x142b56e30
namespace f4m_142b56e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d30a8;
void FUN_141b41e60(void *object);

void FUN_142b56e30() { FUN_141b41e60(&DAT_1458d30a8); }
}   // namespace f4m_142b56e30

// @f4 0x142b56f80
namespace f4m_142b56f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d30c0;
void FUN_141b41e60(void *object);

void FUN_142b56f80() { FUN_141b41e60(&DAT_1458d30c0); }
}   // namespace f4m_142b56f80

// @f4 0x142b56f90
namespace f4m_142b56f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d30b8;
void FUN_141b41e60(void *object);

void FUN_142b56f90() { FUN_141b41e60(&DAT_1458d30b8); }
}   // namespace f4m_142b56f90

// @f4 0x142b56fa0
namespace f4m_142b56fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d30b0;
void FUN_141b41e60(void *object);

void FUN_142b56fa0() { FUN_141b41e60(&DAT_1458d30b0); }
}   // namespace f4m_142b56fa0

// @f4 0x142b56fb0
namespace f4m_142b56fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b56fb0()
{
}
}   // namespace f4m_142b56fb0

// @f4 0x142b56fc0
namespace f4m_142b56fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b56fc0()
{
}
}   // namespace f4m_142b56fc0

// @f4 0x142b56fd0
namespace f4m_142b56fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b56fd0()
{
}
}   // namespace f4m_142b56fd0

// @f4 0x142b56fe0
namespace f4m_142b56fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d5960;
void FUN_1401349a0(void *object);

void FUN_142b56fe0() { FUN_1401349a0(&DAT_1436d5960); }
}   // namespace f4m_142b56fe0
