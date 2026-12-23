// src/f4staging/f4blk_142b60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b65040
namespace f4m_142b65040 {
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
void FUN_142b65040()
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
}   // namespace f4m_142b65040

// @f4 0x142b650a0
namespace f4m_142b650a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b650a0()
{
}
}   // namespace f4m_142b650a0

// @f4 0x142b650b0
namespace f4m_142b650b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b650b0()
{
}
}   // namespace f4m_142b650b0

// @f4 0x142b650c0
namespace f4m_142b650c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b650c0()
{
}
}   // namespace f4m_142b650c0

// @f4 0x142b650d0
namespace f4m_142b650d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b650d0()
{
}
}   // namespace f4m_142b650d0

// @f4 0x142b650e0
namespace f4m_142b650e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b650e0()
{
}
}   // namespace f4m_142b650e0

// @f4 0x142b650f0
namespace f4m_142b650f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b650f0()
{
}
}   // namespace f4m_142b650f0

// @f4 0x142b65100
namespace f4m_142b65100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3a50;
void FUN_1402d1cf0(void *object);

void FUN_142b65100() { FUN_1402d1cf0(&DAT_1458e3a50); }
}   // namespace f4m_142b65100

// @f4 0x142b65110
namespace f4m_142b65110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3a18;
void FUN_1402d1cf0(void *object);

void FUN_142b65110() { FUN_1402d1cf0(&DAT_1458e3a18); }
}   // namespace f4m_142b65110

// @f4 0x142b65150
namespace f4m_142b65150 {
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
void DestroyNiPtrArray_142b65150() {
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
}   // namespace f4m_142b65150

// @f4 0x142b651b0
namespace f4m_142b651b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b651b0()
{
}
}   // namespace f4m_142b651b0

// @f4 0x142b651c0
namespace f4m_142b651c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b651c0()
{
}
}   // namespace f4m_142b651c0

// @f4 0x142b651d0
namespace f4m_142b651d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b651d0()
{
}
}   // namespace f4m_142b651d0

// @f4 0x142b651e0
namespace f4m_142b651e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b651e0()
{
}
}   // namespace f4m_142b651e0

// @f4 0x142b651f0
namespace f4m_142b651f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b651f0()
{
}
}   // namespace f4m_142b651f0

// @f4 0x142b65200
namespace f4m_142b65200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b65200()
{
}
}   // namespace f4m_142b65200

// @f4 0x142b65210
namespace f4m_142b65210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b65210()
{
}
}   // namespace f4m_142b65210

// @f4 0x142b65220
namespace f4m_142b65220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b65220()
{
}
}   // namespace f4m_142b65220

// @f4 0x142b65230
namespace f4m_142b65230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3b98;
void FUN_1402d1cf0(void *object);

void FUN_142b65230() { FUN_1402d1cf0(&DAT_1458e3b98); }
}   // namespace f4m_142b65230

// @f4 0x142b65240
namespace f4m_142b65240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3af0;
void FUN_1402d1cf0(void *object);

void FUN_142b65240() { FUN_1402d1cf0(&DAT_1458e3af0); }
}   // namespace f4m_142b65240

// @f4 0x142b65250
namespace f4m_142b65250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3b28;
void FUN_1402d1cf0(void *object);

void FUN_142b65250() { FUN_1402d1cf0(&DAT_1458e3b28); }
}   // namespace f4m_142b65250

// @f4 0x142b65260
namespace f4m_142b65260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3b60;
void FUN_1402d1cf0(void *object);

void FUN_142b65260() { FUN_1402d1cf0(&DAT_1458e3b60); }
}   // namespace f4m_142b65260

// @f4 0x142b65270
namespace f4m_142b65270 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140342cf0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458e3c28;
extern ElementArray DAT_1458e3c10;
extern ElementArray DAT_1458e3bf8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140342cf0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b65270() {
    DestroyArray(&DAT_1458e3c28);
    DestroyArray(&DAT_1458e3c10);
    DestroyArray(&DAT_1458e3bf8);
}
}   // namespace f4m_142b65270

// @f4 0x142b65460
namespace f4m_142b65460 {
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

// The INI setting "fNormalDoorFadeWait:General".
extern SettingT<INISettingCollection> DAT_1436e4a38;

// Exit-time destructor of the INI setting "fNormalDoorFadeWait:General".  src: STRING "fNormalDoorFadeWait:General" (the setting's key)
void DestroyINISetting_fNormalDoorFadeWait_General()
{
    DAT_1436e4a38.~SettingT();
}
}   // namespace f4m_142b65460

// @f4 0x142b65550
namespace f4m_142b65550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b65550()
{
}
}   // namespace f4m_142b65550

// @f4 0x142b65560
namespace f4m_142b65560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b65560()
{
}
}   // namespace f4m_142b65560

// @f4 0x142b65570
namespace f4m_142b65570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e5290;
void FUN_1403457a0(void *object);

void FUN_142b65570() { FUN_1403457a0(&DAT_1436e5290); }
}   // namespace f4m_142b65570

// @f4 0x142b65650
namespace f4m_142b65650 {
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
void DestroyNiPtrArray_142b65650() {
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
}   // namespace f4m_142b65650

// @f4 0x142b656f0
namespace f4m_142b656f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e5798;
void FUN_140358590(void *object);

void FUN_142b656f0() { FUN_140358590(&DAT_1436e5798); }
}   // namespace f4m_142b656f0

// @f4 0x142b65700
namespace f4m_142b65700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3e08;
void FUN_141b41e60(void *object);

void FUN_142b65700() { FUN_141b41e60(&DAT_1458e3e08); }
}   // namespace f4m_142b65700

// @f4 0x142b65710
namespace f4m_142b65710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3e10;
void FUN_141b41e60(void *object);

void FUN_142b65710() { FUN_141b41e60(&DAT_1458e3e10); }
}   // namespace f4m_142b65710

// @f4 0x142b65720
namespace f4m_142b65720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3d98;
void FUN_1402d1cf0(void *object);

void FUN_142b65720() { FUN_1402d1cf0(&DAT_1458e3d98); }
}   // namespace f4m_142b65720

// @f4 0x142b65730
namespace f4m_142b65730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3e90;
void FUN_1403584c0(void *object);

void FUN_142b65730() { FUN_1403584c0(&DAT_1458e3e90); }
}   // namespace f4m_142b65730

// @f4 0x142b65740
namespace f4m_142b65740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3dd0;
void FUN_1402d1cf0(void *object);

void FUN_142b65740() { FUN_1402d1cf0(&DAT_1458e3dd0); }
}   // namespace f4m_142b65740

// @f4 0x142b65850
namespace f4m_142b65850 {
// vftable of SettingT<INISettingCollection>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[];
// the f3PArrowTiltUpAngle INI setting object  // src: PDB 1.10.155
extern unsigned __int64 DAT_1436e5778;
// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern unsigned __int64 DAT_145edb528;

extern void FUN_140024120();         // SettingT<INISettingCollection>::InitCollection
extern void FUN_141c91ef0(void *);   // Setting::~Setting

// A settings entry; only the slots the destructor calls are named.
struct Setting
{
	virtual void Unk_00();                  // 0x00
	virtual void Unk_01();                  // 0x08
	virtual void Remove(Setting *setting);  // 0x10
};

// atexit destructor for f3PArrowTiltUpAngle: restores the base vftable, drops the
// setting from the INI collection and runs the base destructor.
void FUN_142b65850()
{
	*(const void **)&DAT_1436e5778 = DAT_142c4a930;
	FUN_140024120();
	((Setting *)DAT_145edb528)->Remove((Setting *)&DAT_1436e5778);
	FUN_141c91ef0(&DAT_1436e5778);
}
}   // namespace f4m_142b65850

// @f4 0x142b65b50
namespace f4m_142b65b50 {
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

// src: STRING "fCombatSneakStaffMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e63f8;

void SettingDestructor_fCombatSneakStaffMult()
{
    DAT_1436e63f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e63f8);

    FUN_141c91ef0(&DAT_1436e63f8);
}
}   // namespace f4m_142b65b50

// @f4 0x142b65b90
namespace f4m_142b65b90 {
struct GameSetting
{
    const void* vtable;
};

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting DAT_1436e61e0;
extern GameSettings* DAT_1458e1030;
extern const void* DAT_142c4a918;

void FUN_1400240b0();
void FUN_141c91ef0(GameSetting* setting);

void FUN_142b65b90()
{
    DAT_1436e61e0.vtable = &DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e61e0);
    return FUN_141c91ef0(&DAT_1436e61e0);
}
}   // namespace f4m_142b65b90

// @f4 0x142b65bd0
namespace f4m_142b65bd0 {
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

// src: STRING "fPropModScaleWeapcNumProjectiles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5ec8;

void SettingDestructor_fPropModScaleWeapcNumProjectiles()
{
    DAT_1436e5ec8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5ec8);

    FUN_141c91ef0(&DAT_1436e5ec8);
}
}   // namespace f4m_142b65bd0

// @f4 0x142b65c10
namespace f4m_142b65c10 {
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

// src: STRING "fPropModScaleWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e59b8;

void SettingDestructor_fPropModScaleWeapeHitBehavior()
{
    DAT_1436e59b8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e59b8);

    FUN_141c91ef0(&DAT_1436e59b8);
}
}   // namespace f4m_142b65c10

// @f4 0x142b65c50
namespace f4m_142b65c50 {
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

// src: STRING "fPropModScaleWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e6168;

void SettingDestructor_fPropModScaleWeapeSoundLevel()
{
    DAT_1436e6168 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e6168);

    FUN_141c91ef0(&DAT_1436e6168);
}
}   // namespace f4m_142b65c50

// @f4 0x142b65c90
namespace f4m_142b65c90 {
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

extern SettingT<GameSettingCollection> DAT_1436e62d0;

// At-exit destructor of a game setting.
void FUN_142b65c90()
{
    DAT_1436e62d0.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b65c90

// @f4 0x142b65cd0
namespace f4m_142b65cd0 {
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

// src: STRING "fPropModScaleWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5a78;

void SettingDestructor_fPropModScaleWeapeType()
{
    DAT_1436e5a78 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5a78);

    FUN_141c91ef0(&DAT_1436e5a78);
}
}   // namespace f4m_142b65cd0

// @f4 0x142b65d10
namespace f4m_142b65d10 {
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

// src: STRING "fPropModScaleWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5e08;

void SettingDestructor_fPropModScaleWeapfAimModelBaseStability()
{
    DAT_1436e5e08 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5e08);

    FUN_141c91ef0(&DAT_1436e5e08);
}
}   // namespace f4m_142b65d10

// @f4 0x142b65d50
namespace f4m_142b65d50 {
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

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5bc8;

void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    DAT_1436e5bc8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5bc8);

    FUN_141c91ef0(&DAT_1436e5bc8);
}
}   // namespace f4m_142b65d50

// @f4 0x142b65d90
namespace f4m_142b65d90 {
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

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5b98;

void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    DAT_1436e5b98 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b98);

    FUN_141c91ef0(&DAT_1436e5b98);
}
}   // namespace f4m_142b65d90

// @f4 0x142b65dd0
namespace f4m_142b65dd0 {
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

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5dd8;

void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    DAT_1436e5dd8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5dd8);

    FUN_141c91ef0(&DAT_1436e5dd8);
}
}   // namespace f4m_142b65dd0

// @f4 0x142b65e10
namespace f4m_142b65e10 {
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

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5c28;

void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    DAT_1436e5c28 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5c28);

    FUN_141c91ef0(&DAT_1436e5c28);
}
}   // namespace f4m_142b65e10

// @f4 0x142b65e50
namespace f4m_142b65e50 {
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

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5b68;

void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    DAT_1436e5b68 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b68);

    FUN_141c91ef0(&DAT_1436e5b68);
}
}   // namespace f4m_142b65e50

// @f4 0x142b65e90
namespace f4m_142b65e90 {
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
extern Setting DAT_1436e5b38;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b65e90()
{
    DAT_1436e5b38.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5b38);
    FUN_141c91ef0(&DAT_1436e5b38);
}
}   // namespace f4m_142b65e90

// @f4 0x142b65ed0
namespace f4m_142b65ed0 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d78;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    DAT_1436e5d78 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d78);

    FUN_141c91ef0(&DAT_1436e5d78);
}
}   // namespace f4m_142b65ed0

// @f4 0x142b65f10
namespace f4m_142b65f10 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5da8;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    DAT_1436e5da8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5da8);

    FUN_141c91ef0(&DAT_1436e5da8);
}
}   // namespace f4m_142b65f10

// @f4 0x142b65f50
namespace f4m_142b65f50 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5c88;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    DAT_1436e5c88 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5c88);

    FUN_141c91ef0(&DAT_1436e5c88);
}
}   // namespace f4m_142b65f50

// @f4 0x142b65f90
namespace f4m_142b65f90 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5c58;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    DAT_1436e5c58 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5c58);

    FUN_141c91ef0(&DAT_1436e5c58);
}
}   // namespace f4m_142b65f90

// @f4 0x142b65fd0
namespace f4m_142b65fd0 {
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

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e5d18;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult()
{
    DAT_1436e5d18 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e5d18);

    FUN_141c91ef0(&DAT_1436e5d18);
}
}   // namespace f4m_142b65fd0
