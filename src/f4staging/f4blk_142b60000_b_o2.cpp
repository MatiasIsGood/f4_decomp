// src/f4staging/f4blk_142b60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b6b030
namespace f4m_142b6b030 {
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

// src: STRING "uDefaultLevelZone01max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb2c8;

void SettingDestructor_uDefaultLevelZone01max()
{
    DAT_1436eb2c8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb2c8);

    FUN_141c91ef0(&DAT_1436eb2c8);
}
}   // namespace f4m_142b6b030

// @f4 0x142b6b070
namespace f4m_142b6b070 {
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
extern Setting DAT_1436eb2b0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b6b070()
{
    DAT_1436eb2b0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb2b0);
    FUN_141c91ef0(&DAT_1436eb2b0);
}
}   // namespace f4m_142b6b070

// @f4 0x142b6b0b0
namespace f4m_142b6b0b0 {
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

// src: STRING "uDefaultLevelZone02max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb2f8;

void SettingDestructor_uDefaultLevelZone02max()
{
    DAT_1436eb2f8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb2f8);

    FUN_141c91ef0(&DAT_1436eb2f8);
}
}   // namespace f4m_142b6b0b0

// @f4 0x142b6b0f0
namespace f4m_142b6b0f0 {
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

// src: STRING "uDefaultLevelZone02min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb2e0;

void SettingDestructor_uDefaultLevelZone02min()
{
    DAT_1436eb2e0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb2e0);

    FUN_141c91ef0(&DAT_1436eb2e0);
}
}   // namespace f4m_142b6b0f0

// @f4 0x142b6b130
namespace f4m_142b6b130 {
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

// src: STRING "uDefaultLevelZone03max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb328;

void SettingDestructor_uDefaultLevelZone03max()
{
    DAT_1436eb328 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb328);

    FUN_141c91ef0(&DAT_1436eb328);
}
}   // namespace f4m_142b6b130

// @f4 0x142b6b170
namespace f4m_142b6b170 {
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

// src: STRING "uDefaultLevelZone03min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb310;

void SettingDestructor_uDefaultLevelZone03min()
{
    DAT_1436eb310 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb310);

    FUN_141c91ef0(&DAT_1436eb310);
}
}   // namespace f4m_142b6b170

// @f4 0x142b6b1b0
namespace f4m_142b6b1b0 {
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

// src: STRING "uDefaultLevelZone04max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb358;

void SettingDestructor_uDefaultLevelZone04max()
{
    DAT_1436eb358 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb358);

    FUN_141c91ef0(&DAT_1436eb358);
}
}   // namespace f4m_142b6b1b0

// @f4 0x142b6b1f0
namespace f4m_142b6b1f0 {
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

// src: STRING "uDefaultLevelZone04min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb340;

void SettingDestructor_uDefaultLevelZone04min()
{
    DAT_1436eb340 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb340);

    FUN_141c91ef0(&DAT_1436eb340);
}
}   // namespace f4m_142b6b1f0

// @f4 0x142b6b230
namespace f4m_142b6b230 {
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

// src: STRING "uDefaultLevelZone05max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb388;

void SettingDestructor_uDefaultLevelZone05max()
{
    DAT_1436eb388 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb388);

    FUN_141c91ef0(&DAT_1436eb388);
}
}   // namespace f4m_142b6b230

// @f4 0x142b6b270
namespace f4m_142b6b270 {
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

// src: STRING "uDefaultLevelZone05min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb370;

void SettingDestructor_uDefaultLevelZone05min()
{
    DAT_1436eb370 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb370);

    FUN_141c91ef0(&DAT_1436eb370);
}
}   // namespace f4m_142b6b270

// @f4 0x142b6b2b0
namespace f4m_142b6b2b0 {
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

// src: STRING "uDefaultLevelZone06max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3b8;

void SettingDestructor_uDefaultLevelZone06max()
{
    DAT_1436eb3b8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb3b8);

    FUN_141c91ef0(&DAT_1436eb3b8);
}
}   // namespace f4m_142b6b2b0

// @f4 0x142b6b2f0
namespace f4m_142b6b2f0 {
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

// src: STRING "uDefaultLevelZone06min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3a0;

void SettingDestructor_uDefaultLevelZone06min()
{
    DAT_1436eb3a0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb3a0);

    FUN_141c91ef0(&DAT_1436eb3a0);
}
}   // namespace f4m_142b6b2f0

// @f4 0x142b6b330
namespace f4m_142b6b330 {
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

// src: STRING "uDefaultLevelZone07max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3e8;

void SettingDestructor_uDefaultLevelZone07max()
{
    DAT_1436eb3e8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb3e8);

    FUN_141c91ef0(&DAT_1436eb3e8);
}
}   // namespace f4m_142b6b330

// @f4 0x142b6b370
namespace f4m_142b6b370 {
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

// src: STRING "uDefaultLevelZone07min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb3d0;

void SettingDestructor_uDefaultLevelZone07min()
{
    DAT_1436eb3d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb3d0);

    FUN_141c91ef0(&DAT_1436eb3d0);
}
}   // namespace f4m_142b6b370

// @f4 0x142b6b3b0
namespace f4m_142b6b3b0 {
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

// src: STRING "uDefaultLevelZone08max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb418;

void SettingDestructor_uDefaultLevelZone08max()
{
    DAT_1436eb418 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb418);

    FUN_141c91ef0(&DAT_1436eb418);
}
}   // namespace f4m_142b6b3b0

// @f4 0x142b6b3f0
namespace f4m_142b6b3f0 {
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

// src: STRING "uDefaultLevelZone08min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb400;

void SettingDestructor_uDefaultLevelZone08min()
{
    DAT_1436eb400 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb400);

    FUN_141c91ef0(&DAT_1436eb400);
}
}   // namespace f4m_142b6b3f0

// @f4 0x142b6b430
namespace f4m_142b6b430 {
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

// src: STRING "uDefaultLevelZone09max" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb448;

void SettingDestructor_uDefaultLevelZone09max()
{
    DAT_1436eb448 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb448);

    FUN_141c91ef0(&DAT_1436eb448);
}
}   // namespace f4m_142b6b430

// @f4 0x142b6b470
namespace f4m_142b6b470 {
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

// src: STRING "uDefaultLevelZone09min" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436eb430;

void SettingDestructor_uDefaultLevelZone09min()
{
    DAT_1436eb430 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436eb430);

    FUN_141c91ef0(&DAT_1436eb430);
}
}   // namespace f4m_142b6b470

// @f4 0x142b6b590
namespace f4m_142b6b590 {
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
void DestroyNiPtrArray_142b6b590() {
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
}   // namespace f4m_142b6b590

// @f4 0x142b6b5f0
namespace f4m_142b6b5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6b5f0()
{
}
}   // namespace f4m_142b6b5f0

// @f4 0x142b6b600
namespace f4m_142b6b600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6b600()
{
}
}   // namespace f4m_142b6b600

// @f4 0x142b6b610
namespace f4m_142b6b610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6b610()
{
}
}   // namespace f4m_142b6b610

// @f4 0x142b6b620
namespace f4m_142b6b620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6b620()
{
}
}   // namespace f4m_142b6b620

// @f4 0x142b6b630
namespace f4m_142b6b630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9890;
void FUN_1404a5ef0(void *object);

void FUN_142b6b630() { FUN_1404a5ef0(&DAT_1459d9890); }
}   // namespace f4m_142b6b630

// @f4 0x142b6b830
namespace f4m_142b6b830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ebac0;
void FUN_1404a7aa0(void *object);

void FUN_142b6b830() { FUN_1404a7aa0(&DAT_1436ebac0); }
}   // namespace f4m_142b6b830

// @f4 0x142b6b8a0
namespace f4m_142b6b8a0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1404a9820(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d9a28;
extern ElementArray DAT_1459d9a10;
extern ElementArray DAT_1459d99f8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_1404a9820(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b6b8a0() {
    DestroyArray(&DAT_1459d9a28);
    DestroyArray(&DAT_1459d9a10);
    DestroyArray(&DAT_1459d99f8);
}
}   // namespace f4m_142b6b8a0

// @f4 0x142b6b990
namespace f4m_142b6b990 {
// Registers the BGSFootstep form factory and hands the registered factory to
// the form-manager setup routine.  src: RTTI (ConcreteFormFactory<BGSFootstep>
// vtable referenced here) and the callee addresses.

extern void* DAT_1436eee20;       // global BGSFootstep factory slot
extern char DAT_142c8f0c8[];      // vtable of ConcreteFormFactory<BGSFootstep, 0xHC>

void FUN_140151c30(unsigned char formType);
void FUN_140151af0(void* factory);

void FUN_142b6b990()
{
    DAT_1436eee20 = DAT_142c8f0c8;
    FUN_140151c30(0x72);
    FUN_140151af0(&DAT_1436eee20);
}
}   // namespace f4m_142b6b990

// @f4 0x142b6bb70
namespace f4m_142b6bb70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ef340;
void FUN_1404b3ce0(void *object);

void FUN_142b6bb70() { FUN_1404b3ce0(&DAT_1436ef340); }
}   // namespace f4m_142b6bb70

// @f4 0x142b6bc50
namespace f4m_142b6bc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9a88;
void FUN_1404b79d0(void *object);

void FUN_142b6bc50() { FUN_1404b79d0(&DAT_1459d9a88); }
}   // namespace f4m_142b6bc50

// @f4 0x142b6bc60
namespace f4m_142b6bc60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* DAT_1459d9a68;

void FUN_142b6bc60()
{
    DAT_1459d9a68 = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bc60

// @f4 0x142b6bc70
namespace f4m_142b6bc70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* DAT_1459d9b78;

void FUN_142b6bc70()
{
    DAT_1459d9b78 = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bc70

// @f4 0x142b6bc80
namespace f4m_142b6bc80 {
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

// The INI setting "fMusicDuckingSeconds:Audio".
extern SettingT<INISettingCollection> DAT_1436ef9b8;

// Exit-time destructor of the INI setting "fMusicDuckingSeconds:Audio".  src: STRING "fMusicDuckingSeconds:Audio" (the setting's key)
void DestroyINISetting_fMusicDuckingSeconds_Audio()
{
    DAT_1436ef9b8.~SettingT();
}
}   // namespace f4m_142b6bc80

// @f4 0x142b6bcc0
namespace f4m_142b6bcc0 {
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

// The INI setting "fMusicFinaleCrossFadeTimeIn:Audio".
extern SettingT<INISettingCollection> DAT_1436ef9e8;

// Exit-time destructor of the INI setting "fMusicFinaleCrossFadeTimeIn:Audio".  src: STRING "fMusicFinaleCrossFadeTimeIn:Audio" (the setting's key)
void DestroyINISetting_fMusicFinaleCrossFadeTimeIn_Audio()
{
    DAT_1436ef9e8.~SettingT();
}
}   // namespace f4m_142b6bcc0

// @f4 0x142b6bd00
namespace f4m_142b6bd00 {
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

// The INI setting "fMusicFinaleCrossFadeTimeOut:Audio".
extern SettingT<INISettingCollection> DAT_1436efa00;

// Exit-time destructor of the INI setting "fMusicFinaleCrossFadeTimeOut:Audio".  src: STRING "fMusicFinaleCrossFadeTimeOut:Audio" (the setting's key)
void DestroyINISetting_fMusicFinaleCrossFadeTimeOut_Audio()
{
    DAT_1436efa00.~SettingT();
}
}   // namespace f4m_142b6bd00

// @f4 0x142b6bd40
namespace f4m_142b6bd40 {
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

// The INI setting "fMusicUnDuckingSeconds:Audio".
extern SettingT<INISettingCollection> DAT_1436ef9d0;

// Exit-time destructor of the INI setting "fMusicUnDuckingSeconds:Audio".  src: STRING "fMusicUnDuckingSeconds:Audio" (the setting's key)
void DestroyINISetting_fMusicUnDuckingSeconds_Audio()
{
    DAT_1436ef9d0.~SettingT();
}
}   // namespace f4m_142b6bd40

// @f4 0x142b6bd80
namespace f4m_142b6bd80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* DAT_1459d9b88;

void FUN_142b6bd80()
{
    DAT_1459d9b88 = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bd80

// @f4 0x142b6bd90
namespace f4m_142b6bd90 {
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
void DestroyNiPtrArray_142b6bd90() {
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
}   // namespace f4m_142b6bd90

// @f4 0x142b6be20
namespace f4m_142b6be20 {
// Registers the BGSMusicTrackFormWrapper form factory with the form factory registry.
void FUN_142b6be20();

extern void* DAT_1436efc00;   // current form factory being registered
extern char  DAT_142c91488;   // ConcreteFormFactory<BGSMusicTrackFormWrapper> vtable
extern void FUN_140151c30(unsigned char a);
extern void FUN_140151af0(void* a);

void FUN_142b6be20()
{
    DAT_1436efc00 = &DAT_142c91488;
    FUN_140151c30(0x78u);
    FUN_140151af0(&DAT_1436efc00);
}
}   // namespace f4m_142b6be20

// @f4 0x142b6be80
namespace f4m_142b6be80 {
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
extern Setting DAT_1436efdf0;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b6be80()
{
    DAT_1436efdf0.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436efdf0);
    FUN_141c91ef0(&DAT_1436efdf0);
}
}   // namespace f4m_142b6be80

// @f4 0x142b6bef0
namespace f4m_142b6bef0 {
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

// src: STRING "uiReverbClassCount" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436efdd8;

void SettingDestructor_uiReverbClassCount()
{
    DAT_1436efdd8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436efdd8);

    FUN_141c91ef0(&DAT_1436efdd8);
}
}   // namespace f4m_142b6bef0

// @f4 0x142b6bf30
namespace f4m_142b6bf30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9bd0;
void FUN_1404bdc80(void *object);

void FUN_142b6bf30() { FUN_1404bdc80(&DAT_1459d9bd0); }
}   // namespace f4m_142b6bf30

// @f4 0x142b6bf70
namespace f4m_142b6bf70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436effd0;
void FUN_1400ab2d0(void *object);

void FUN_142b6bf70() { FUN_1400ab2d0(&DAT_1436effd0); }
}   // namespace f4m_142b6bf70

// @f4 0x142b6bfb0
namespace f4m_142b6bfb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_1436efff8;

void FUN_142b6bfb0()
{
    DAT_1436efff8 = &DAT_142c4df38;
}
}   // namespace f4m_142b6bfb0

// @f4 0x142b6bff0
namespace f4m_142b6bff0 {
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
void DestroyNiPtrArray_142b6bff0() {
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
}   // namespace f4m_142b6bff0
