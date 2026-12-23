// src/f4staging/f4blk_142b60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b68030
namespace f4m_142b68030 {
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
void FUN_142b68030()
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
}   // namespace f4m_142b68030

// @f4 0x142b681a0
namespace f4m_142b681a0 {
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
void DestroyNiPtrArray_142b681a0() {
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
}   // namespace f4m_142b681a0

// @f4 0x142b68240
namespace f4m_142b68240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8cb8;
void FUN_140388110(void *object);

void FUN_142b68240() { FUN_140388110(&DAT_1436e8cb8); }
}   // namespace f4m_142b68240

// @f4 0x142b68250
namespace f4m_142b68250 {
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
void DestroyNiPtrArray_142b68250() {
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
}   // namespace f4m_142b68250

// @f4 0x142b682b0
namespace f4m_142b682b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8d18;
void FUN_1401249a0(void *object);

void FUN_142b682b0() { FUN_1401249a0(&DAT_1436e8d18); }
}   // namespace f4m_142b682b0

// @f4 0x142b682c0
namespace f4m_142b682c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8ce8;
void FUN_140388050(void *object);

void FUN_142b682c0() { FUN_140388050(&DAT_1436e8ce8); }
}   // namespace f4m_142b682c0

// @f4 0x142b682d0
namespace f4m_142b682d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b682d0()
{
}
}   // namespace f4m_142b682d0

// @f4 0x142b682e0
namespace f4m_142b682e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b682e0()
{
}
}   // namespace f4m_142b682e0

// @f4 0x142b682f0
namespace f4m_142b682f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b682f0()
{
}
}   // namespace f4m_142b682f0

// @f4 0x142b68300
namespace f4m_142b68300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68300()
{
}
}   // namespace f4m_142b68300

// @f4 0x142b68310
namespace f4m_142b68310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68310()
{
}
}   // namespace f4m_142b68310

// @f4 0x142b68320
namespace f4m_142b68320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68320()
{
}
}   // namespace f4m_142b68320

// @f4 0x142b68330
namespace f4m_142b68330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8d48;
void FUN_1403881d0(void *object);

void FUN_142b68330() { FUN_1403881d0(&DAT_1436e8d48); }
}   // namespace f4m_142b68330

// @f4 0x142b68340
namespace f4m_142b68340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e8c88;
void FUN_140388290(void *object);

void FUN_142b68340() { FUN_140388290(&DAT_1436e8c88); }
}   // namespace f4m_142b68340

// @f4 0x142b68350
namespace f4m_142b68350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6500;
void FUN_1402d1cf0(void *object);

void FUN_142b68350() { FUN_1402d1cf0(&DAT_1459d6500); }
}   // namespace f4m_142b68350

// @f4 0x142b68360
namespace f4m_142b68360 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140389b60(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d6598;
extern ElementArray DAT_1459d6580;
extern ElementArray DAT_1459d6568;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140389b60(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b68360() {
    DestroyArray(&DAT_1459d6598);
    DestroyArray(&DAT_1459d6580);
    DestroyArray(&DAT_1459d6568);
}
}   // namespace f4m_142b68360

// @f4 0x142b68450
namespace f4m_142b68450 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140389b70(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d65f8;
extern ElementArray DAT_1459d65e0;
extern ElementArray DAT_1459d65c8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140389b70(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b68450() {
    DestroyArray(&DAT_1459d65f8);
    DestroyArray(&DAT_1459d65e0);
    DestroyArray(&DAT_1459d65c8);
}
}   // namespace f4m_142b68450

// @f4 0x142b68540
namespace f4m_142b68540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6620;
void FUN_1407ed030(void *object);

void FUN_142b68540() { FUN_1407ed030(&DAT_1459d6620); }
}   // namespace f4m_142b68540

// @f4 0x142b68580
namespace f4m_142b68580 {
class BGSLocationRefType;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

extern ConcreteFormFactory<BGSLocationRefType, 5> DAT_1436e8ea0;

// At-exit destructor of the location ref type factory: unregisters form type 5.
void FUN_142b68580()
{
    DAT_1436e8ea0.ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68580

// @f4 0x142b68640
namespace f4m_142b68640 {
struct ShaderParticleGeometryFactory {
    const void* const* dispatch;
};

extern ShaderParticleGeometryFactory DAT_1436e9100;
extern const void* const DAT_142c845d8[];

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(ShaderParticleGeometryFactory* factory);

void FUN_142b68640()
{
    const uint8_t shaderParticleGeometryFormType = 0x3b;
    DAT_1436e9100.dispatch = DAT_142c845d8;
    FUN_140151c30(shaderParticleGeometryFormType);
    FUN_140151af0(&DAT_1436e9100);
}
}   // namespace f4m_142b68640

// @f4 0x142b68670
namespace f4m_142b68670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68670()
{
}
}   // namespace f4m_142b68670

// @f4 0x142b68680
namespace f4m_142b68680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68680()
{
}
}   // namespace f4m_142b68680

// @f4 0x142b68690
namespace f4m_142b68690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68690()
{
}
}   // namespace f4m_142b68690

// @f4 0x142b686a0
namespace f4m_142b686a0 {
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
void DestroyNiPtrArray_142b686a0() {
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
}   // namespace f4m_142b686a0

// @f4 0x142b68700
namespace f4m_142b68700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68700()
{
}
}   // namespace f4m_142b68700

// @f4 0x142b68710
namespace f4m_142b68710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68710()
{
}
}   // namespace f4m_142b68710

// @f4 0x142b68720
namespace f4m_142b68720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68720()
{
}
}   // namespace f4m_142b68720

// @f4 0x142b68730
namespace f4m_142b68730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68730()
{
}
}   // namespace f4m_142b68730

// @f4 0x142b68740
namespace f4m_142b68740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68740()
{
}
}   // namespace f4m_142b68740

// @f4 0x142b68750
namespace f4m_142b68750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68750()
{
}
}   // namespace f4m_142b68750

// @f4 0x142b68760
namespace f4m_142b68760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68760()
{
}
}   // namespace f4m_142b68760

// @f4 0x142b687c0
namespace f4m_142b687c0 {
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
void FUN_142b687c0()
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
}   // namespace f4m_142b687c0

// @f4 0x142b68820
namespace f4m_142b68820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68820()
{
}
}   // namespace f4m_142b68820

// @f4 0x142b68830
namespace f4m_142b68830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68830()
{
}
}   // namespace f4m_142b68830

// @f4 0x142b688a0
namespace f4m_142b688a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d67c0;
void FUN_14039a210(void *object);

void FUN_142b688a0() { FUN_14039a210(&DAT_1459d67c0); }
}   // namespace f4m_142b688a0

// @f4 0x142b688b0
namespace f4m_142b688b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6718;
void FUN_1402d1cf0(void *object);

void FUN_142b688b0() { FUN_1402d1cf0(&DAT_1459d6718); }
}   // namespace f4m_142b688b0

// @f4 0x142b688c0
namespace f4m_142b688c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6ab8;
void FUN_1402d1cf0(void *object);

void FUN_142b688c0() { FUN_1402d1cf0(&DAT_1459d6ab8); }
}   // namespace f4m_142b688c0

// @f4 0x142b688d0
namespace f4m_142b688d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6788;
void FUN_1402d1cf0(void *object);

void FUN_142b688d0() { FUN_1402d1cf0(&DAT_1459d6788); }
}   // namespace f4m_142b688d0

// @f4 0x142b688e0
namespace f4m_142b688e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6750;
void FUN_1402d1cf0(void *object);

void FUN_142b688e0() { FUN_1402d1cf0(&DAT_1459d6750); }
}   // namespace f4m_142b688e0

// @f4 0x142b689e0
namespace f4m_142b689e0 {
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

// The INI setting "sDefaultLandDiffuseTexture:Landscape".
extern SettingT<INISettingCollection> DAT_1436e9730;

// Exit-time destructor of the INI setting "sDefaultLandDiffuseTexture:Landscape".  src: STRING "sDefaultLandDiffuseTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandDiffuseTexture_Landscape()
{
    DAT_1436e9730.~SettingT();
}
}   // namespace f4m_142b689e0

// @f4 0x142b68a20
namespace f4m_142b68a20 {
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

// The INI setting "sDefaultLandNormalTexture:Landscape".
extern SettingT<INISettingCollection> DAT_1436e9748;

// Exit-time destructor of the INI setting "sDefaultLandNormalTexture:Landscape".  src: STRING "sDefaultLandNormalTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandNormalTexture_Landscape()
{
    DAT_1436e9748.~SettingT();
}
}   // namespace f4m_142b68a20

// @f4 0x142b68a60
namespace f4m_142b68a60 {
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

// The INI setting "sDefaultLandSpecularTexture:Landscape".
extern SettingT<INISettingCollection> DAT_1436e9760;

// Exit-time destructor of the INI setting "sDefaultLandSpecularTexture:Landscape".  src: STRING "sDefaultLandSpecularTexture:Landscape" (the setting's key)
void DestroyINISetting_sDefaultLandSpecularTexture_Landscape()
{
    DAT_1436e9760.~SettingT();
}
}   // namespace f4m_142b68a60

// @f4 0x142b68f50
namespace f4m_142b68f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68f50()
{
}
}   // namespace f4m_142b68f50

// @f4 0x142b68f60
namespace f4m_142b68f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68f60()
{
}
}   // namespace f4m_142b68f60

// @f4 0x142b68fa0
namespace f4m_142b68fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b68fa0()
{
}
}   // namespace f4m_142b68fa0

// @f4 0x142b68fb0
namespace f4m_142b68fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6cf8;
void FUN_1400aa980(void *object);

void FUN_142b68fb0() { FUN_1400aa980(&DAT_1459d6cf8); }
}   // namespace f4m_142b68fb0

// @f4 0x142b68fc0
namespace f4m_142b68fc0 {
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
void DestroyNiPtrArray_142b68fc0() {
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
}   // namespace f4m_142b68fc0
