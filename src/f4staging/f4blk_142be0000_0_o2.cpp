// src/f4staging/f4blk_142be0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142be0030
namespace f4m_142be0030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0030()
{
}
}   // namespace f4m_142be0030

// @f4 0x142be0040
namespace f4m_142be0040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0040()
{
}
}   // namespace f4m_142be0040

// @f4 0x142be0050
namespace f4m_142be0050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0050()
{
}
}   // namespace f4m_142be0050

// @f4 0x142be0060
namespace f4m_142be0060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0060()
{
}
}   // namespace f4m_142be0060

// @f4 0x142be0070
namespace f4m_142be0070 {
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
void DestroyNiPtrArray_142be0070() {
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
}   // namespace f4m_142be0070

// @f4 0x142be00d0
namespace f4m_142be00d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be00d0()
{
}
}   // namespace f4m_142be00d0

// @f4 0x142be00e0
namespace f4m_142be00e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be00e0()
{
}
}   // namespace f4m_142be00e0

// @f4 0x142be00f0
namespace f4m_142be00f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be00f0()
{
}
}   // namespace f4m_142be00f0

// @f4 0x142be0100
namespace f4m_142be0100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0100()
{
}
}   // namespace f4m_142be0100

// @f4 0x142be0110
namespace f4m_142be0110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0110()
{
}
}   // namespace f4m_142be0110

// @f4 0x142be0120
namespace f4m_142be0120 {
// An object held by the handle table: the reference count sits just past its vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// One slot of the handle table: the object pointer and the handle value.
struct HandleTableEntry
{
    BSHandleRefObject* object;  // 0x00
    uint64_t handleData;        // 0x08
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// Drops the table's reference to every object, last slot first, deleting those that reach zero.
// src: reasoned name (exit-time release of every reference held by the handle table)
void ReleaseHandleTableObjects()
{
    int slot = 0x1fffff;
    HandleTableEntry* entry = &DAT_1438cd038[0x200000];
    for (; slot >= 0; --slot)
    {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object)
        {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be0120

// @f4 0x142be0180
namespace f4m_142be0180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0180()
{
}
}   // namespace f4m_142be0180

// @f4 0x142be0190
namespace f4m_142be0190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0190()
{
}
}   // namespace f4m_142be0190

// @f4 0x142be01a0
namespace f4m_142be01a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be01a0()
{
}
}   // namespace f4m_142be01a0

// @f4 0x142be01b0
namespace f4m_142be01b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be01b0()
{
}
}   // namespace f4m_142be01b0

// @f4 0x142be0200
namespace f4m_142be0200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d10d28;
extern void* DAT_1437956b8;

void FUN_142be0200()
{
    DAT_1437956b8 = &DAT_142d10d28;
}
}   // namespace f4m_142be0200

// @f4 0x142be0210
namespace f4m_142be0210 {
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
void DestroyNiPtrArray_142be0210() {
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
}   // namespace f4m_142be0210

// @f4 0x142be0270
namespace f4m_142be0270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0270()
{
}
}   // namespace f4m_142be0270

// @f4 0x142be0280
namespace f4m_142be0280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0280()
{
}
}   // namespace f4m_142be0280

// @f4 0x142be0290
namespace f4m_142be0290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be0290()
{
}
}   // namespace f4m_142be0290

// @f4 0x142be02a0
namespace f4m_142be02a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be02a0()
{
}
}   // namespace f4m_142be02a0

// @f4 0x142be02b0
namespace f4m_142be02b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be02b0()
{
}
}   // namespace f4m_142be02b0

// @f4 0x142be02c0
namespace f4m_142be02c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be02c0()
{
}
}   // namespace f4m_142be02c0

// @f4 0x142be02d0
namespace f4m_142be02d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be02d0()
{
}
}   // namespace f4m_142be02d0

// @f4 0x142be02e0
namespace f4m_142be02e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be02e0()
{
}
}   // namespace f4m_142be02e0

// @f4 0x142be02f0
namespace f4m_142be02f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143795a58;
void FUN_140173ae0(void *object);

void FUN_142be02f0() { FUN_140173ae0(&DAT_143795a58); }
}   // namespace f4m_142be02f0

// @f4 0x142be0300
namespace f4m_142be0300 {
extern uint32_t DAT_143796298;
extern void* DAT_1437962a0;
extern uint32_t DAT_1437962c0;

void FUN_140ee26b0(void* array, int first, uint32_t count);
void FUN_141b11be0(void* array);
void FUN_141b10fc0(void* object);

void FUN_142be0300()
{
    if ((DAT_143796298 & 0x80000000) || DAT_1437962a0)
    {
        FUN_140ee26b0(&DAT_143796298, 0, DAT_1437962c0);
        FUN_141b11be0(&DAT_143796298);
        DAT_1437962c0 = 0;
    }
    FUN_141b10fc0(&DAT_1437962c0);
}
}   // namespace f4m_142be0300

// @f4 0x142be0360
namespace f4m_142be0360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7c50;
void FUN_141b41e60(void *object);

void FUN_142be0360() { FUN_141b41e60(&DAT_145ac7c50); }
}   // namespace f4m_142be0360

// @f4 0x142be0370
namespace f4m_142be0370 {
extern unsigned char DAT_143796270[];
void FUN_140ed38a0(void*, void (*)(), unsigned char);
void FUN_140edc450(void*);
void FUN_140ee46d0();

void FUN_142be0370()
{
    FUN_140ed38a0(DAT_143796270, FUN_140ee46d0, 1);
    FUN_140edc450(DAT_143796270);
}
}   // namespace f4m_142be0370

// @f4 0x142be03a0
namespace f4m_142be03a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7c08;
void FUN_141b41e60(void *object);

void FUN_142be03a0() { FUN_141b41e60(&DAT_145ac7c08); }
}   // namespace f4m_142be03a0

// @f4 0x142be03b0
namespace f4m_142be03b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac8af8;
void FUN_141b41e60(void *object);

void FUN_142be03b0() { FUN_141b41e60(&DAT_145ac8af8); }
}   // namespace f4m_142be03b0

// @f4 0x142be04c0
namespace f4m_142be04c0 {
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

// The INI setting "bDialogueCameraDrawDebug:Interface".
extern SettingT<INISettingCollection> DAT_143795f90;

// Exit-time destructor of the INI setting "bDialogueCameraDrawDebug:Interface".  src: STRING "bDialogueCameraDrawDebug:Interface" (the setting's key)
void DestroyINISetting_bDialogueCameraDrawDebug_Interface()
{
    DAT_143795f90.~SettingT();
}
}   // namespace f4m_142be04c0

// @f4 0x142be06c0
namespace f4m_142be06c0 {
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

// The INI setting "bLowHealthIModEnabled:Display".
extern SettingT<INISettingCollection> DAT_143796160;

// Exit-time destructor of the INI setting "bLowHealthIModEnabled:Display".  src: STRING "bLowHealthIModEnabled:Display" (the setting's key)
void DestroyINISetting_bLowHealthIModEnabled_Display()
{
    DAT_143796160.~SettingT();
}
}   // namespace f4m_142be06c0

// @f4 0x142be0740
namespace f4m_142be0740 {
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

// The INI setting "bPlayDialogueRotations:Dialogue".
extern SettingT<INISettingCollection> DAT_143795f00;

// Exit-time destructor of the INI setting "bPlayDialogueRotations:Dialogue".  src: STRING "bPlayDialogueRotations:Dialogue" (the setting's key)
void DestroyINISetting_bPlayDialogueRotations_Dialogue()
{
    DAT_143795f00.~SettingT();
}
}   // namespace f4m_142be0740

// @f4 0x142be0780
namespace f4m_142be0780 {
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

// The INI setting "bPlayerGrabThrowEnable:Gameplay".
extern SettingT<INISettingCollection> DAT_1437960d0;

// Exit-time destructor of the INI setting "bPlayerGrabThrowEnable:Gameplay".  src: STRING "bPlayerGrabThrowEnable:Gameplay" (the setting's key)
void DestroyINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    DAT_1437960d0.~SettingT();
}
}   // namespace f4m_142be0780

// @f4 0x142be0940
namespace f4m_142be0940 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2420(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7d18;
extern ElementArray DAT_145ac7d00;
extern ElementArray DAT_145ac7ce8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2420(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0940() {
    DestroyArray(&DAT_145ac7d18);
    DestroyArray(&DAT_145ac7d00);
    DestroyArray(&DAT_145ac7ce8);
}
}   // namespace f4m_142be0940

// @f4 0x142be0a30
namespace f4m_142be0a30 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2430(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7d78;
extern ElementArray DAT_145ac7d60;
extern ElementArray DAT_145ac7d48;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2430(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0a30() {
    DestroyArray(&DAT_145ac7d78);
    DestroyArray(&DAT_145ac7d60);
    DestroyArray(&DAT_145ac7d48);
}
}   // namespace f4m_142be0a30

// @f4 0x142be0b20
namespace f4m_142be0b20 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2440(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7dd8;
extern ElementArray DAT_145ac7dc0;
extern ElementArray DAT_145ac7da8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2440(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0b20() {
    DestroyArray(&DAT_145ac7dd8);
    DestroyArray(&DAT_145ac7dc0);
    DestroyArray(&DAT_145ac7da8);
}
}   // namespace f4m_142be0b20

// @f4 0x142be0c10
namespace f4m_142be0c10 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2450(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7e38;
extern ElementArray DAT_145ac7e20;
extern ElementArray DAT_145ac7e08;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2450(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0c10() {
    DestroyArray(&DAT_145ac7e38);
    DestroyArray(&DAT_145ac7e20);
    DestroyArray(&DAT_145ac7e08);
}
}   // namespace f4m_142be0c10

// @f4 0x142be0d00
namespace f4m_142be0d00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2460(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7cb8;
extern ElementArray DAT_145ac7ca0;
extern ElementArray DAT_145ac7c88;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2460(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0d00() {
    DestroyArray(&DAT_145ac7cb8);
    DestroyArray(&DAT_145ac7ca0);
    DestroyArray(&DAT_145ac7c88);
}
}   // namespace f4m_142be0d00

// @f4 0x142be0df0
namespace f4m_142be0df0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2470(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7e98;
extern ElementArray DAT_145ac7e80;
extern ElementArray DAT_145ac7e68;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2470(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0df0() {
    DestroyArray(&DAT_145ac7e98);
    DestroyArray(&DAT_145ac7e80);
    DestroyArray(&DAT_145ac7e68);
}
}   // namespace f4m_142be0df0

// @f4 0x142be0ee0
namespace f4m_142be0ee0 {
// FUN_142be0ee0: exit-time destruction of a static array of three arrays, last to first. Each
// array destroys its elements, frees its storage and tears down its count and allocator.

void FUN_140ee2480(BSTArrayHeapAllocator* a_allocator, uint32_t a_first, uint32_t a_count);
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

struct ElementArray
{
    ~ElementArray()
    {
        if (allocator.data) {
            FUN_140ee2480(&allocator, 0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern ElementArray DAT_145ac7ec8[3];

void FUN_142be0ee0()
{
    DAT_145ac7ec8[2].~ElementArray();
    DAT_145ac7ec8[1].~ElementArray();
    DAT_145ac7ec8[0].~ElementArray();
}
}   // namespace f4m_142be0ee0

// @f4 0x142be0fd0
namespace f4m_142be0fd0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140ee2490(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac7f58;
extern ElementArray DAT_145ac7f40;
extern ElementArray DAT_145ac7f28;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140ee2490(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be0fd0() {
    DestroyArray(&DAT_145ac7f58);
    DestroyArray(&DAT_145ac7f40);
    DestroyArray(&DAT_145ac7f28);
}
}   // namespace f4m_142be0fd0
