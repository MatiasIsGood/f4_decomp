// src/f4staging/f4blk_142bf0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bf5000
namespace f4m_142bf5000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc250;
void FUN_141b41e60(void *object);

void FUN_142bf5000() { FUN_141b41e60(&DAT_145adc250); }
}   // namespace f4m_142bf5000

// @f4 0x142bf5010
namespace f4m_142bf5010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc260;
void FUN_141b41e60(void *object);

void FUN_142bf5010() { FUN_141b41e60(&DAT_145adc260); }
}   // namespace f4m_142bf5010

// @f4 0x142bf5020
namespace f4m_142bf5020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc270;
void FUN_141b41e60(void *object);

void FUN_142bf5020() { FUN_141b41e60(&DAT_145adc270); }
}   // namespace f4m_142bf5020

// @f4 0x142bf5030
namespace f4m_142bf5030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc280;
void FUN_141b41e60(void *object);

void FUN_142bf5030() { FUN_141b41e60(&DAT_145adc280); }
}   // namespace f4m_142bf5030

// @f4 0x142bf5040
namespace f4m_142bf5040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc290;
void FUN_141b41e60(void *object);

void FUN_142bf5040() { FUN_141b41e60(&DAT_145adc290); }
}   // namespace f4m_142bf5040

// @f4 0x142bf5050
namespace f4m_142bf5050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2a0;
void FUN_141b41e60(void *object);

void FUN_142bf5050() { FUN_141b41e60(&DAT_145adc2a0); }
}   // namespace f4m_142bf5050

// @f4 0x142bf5060
namespace f4m_142bf5060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2b0;
void FUN_141b41e60(void *object);

void FUN_142bf5060() { FUN_141b41e60(&DAT_145adc2b0); }
}   // namespace f4m_142bf5060

// @f4 0x142bf5070
namespace f4m_142bf5070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2c0;
void FUN_141b41e60(void *object);

void FUN_142bf5070() { FUN_141b41e60(&DAT_145adc2c0); }
}   // namespace f4m_142bf5070

// @f4 0x142bf5080
namespace f4m_142bf5080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2d0;
void FUN_141b41e60(void *object);

void FUN_142bf5080() { FUN_141b41e60(&DAT_145adc2d0); }
}   // namespace f4m_142bf5080

// @f4 0x142bf51d0
namespace f4m_142bf51d0 {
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
void DestroyNiPtrArray_142bf51d0() {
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
}   // namespace f4m_142bf51d0

// @f4 0x142bf5230
namespace f4m_142bf5230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf5230()
{
}
}   // namespace f4m_142bf5230

// @f4 0x142bf5240
namespace f4m_142bf5240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf5240()
{
}
}   // namespace f4m_142bf5240

// @f4 0x142bf5250
namespace f4m_142bf5250 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);

extern "C" void* DAT_145adc368;
extern "C" uint32_t DAT_145adc378;

extern "C" void FUN_142bf5250()
{
    void* data = DAT_145adc368;
    if (data != nullptr) {
        uint32_t size = DAT_145adc378;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                FUN_141b41e60(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&DAT_145adc368)->Deallocate();
        DAT_145adc378 = 0;
    }
    FUN_141b10fc0(&DAT_145adc378);
    FUN_141b11250(&DAT_145adc368);
}
}   // namespace f4m_142bf5250

// @f4 0x142bf52c0
namespace f4m_142bf52c0 {
// src: RTTI BSHandleRefObject (reference count in the low 10 bits)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCountAndHandle;
};

// One slot of the handle table: the referenced object and its handle bits.
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t handleBits;
};

extern HandleTableEntry DAT_1438cd038[0x200000];   // the handle table

// src: reasoned name (exit-time destructor: releases every handle table slot, last to first)
void DestroyHandleTable()
{
    int remaining = 0x200000 - 1;
    HandleTableEntry* entry = DAT_1438cd038 + 0x200000;
    do {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCountAndHandle) & 0x3FF) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bf52c0

// @f4 0x142bf5370
namespace f4m_142bf5370 {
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
void DestroyNiPtrArray_142bf5370() {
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
}   // namespace f4m_142bf5370

// @f4 0x142bf53d0
namespace f4m_142bf53d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf53d0()
{
}
}   // namespace f4m_142bf53d0

// @f4 0x142bf53e0
namespace f4m_142bf53e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf53e0()
{
}
}   // namespace f4m_142bf53e0

// @f4 0x142bf53f0
namespace f4m_142bf53f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf53f0()
{
}
}   // namespace f4m_142bf53f0

// @f4 0x142bf5400
namespace f4m_142bf5400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf5400()
{
}
}   // namespace f4m_142bf5400

// @f4 0x142bf5410
namespace f4m_142bf5410 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1412b23c0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adc468;
extern ElementArray DAT_145adc450;
extern ElementArray DAT_145adc438;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_1412b23c0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bf5410() {
    DestroyArray(&DAT_145adc468);
    DestroyArray(&DAT_145adc450);
    DestroyArray(&DAT_145adc438);
}
}   // namespace f4m_142bf5410

// @f4 0x142bf5540
namespace f4m_142bf5540 {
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
void FUN_142bf5540()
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
}   // namespace f4m_142bf5540

// @f4 0x142bf55a0
namespace f4m_142bf55a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf55a0()
{
}
}   // namespace f4m_142bf55a0

// @f4 0x142bf55b0
namespace f4m_142bf55b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf55b0()
{
}
}   // namespace f4m_142bf55b0

// @f4 0x142bf55c0
namespace f4m_142bf55c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf55c0()
{
}
}   // namespace f4m_142bf55c0

// @f4 0x142bf55d0
namespace f4m_142bf55d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf55d0()
{
}
}   // namespace f4m_142bf55d0

// @f4 0x142bf56a0
namespace f4m_142bf56a0 {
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
void DestroyNiPtrArray_142bf56a0() {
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
}   // namespace f4m_142bf56a0

// @f4 0x142bf5720
namespace f4m_142bf5720 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

extern ArrayStorage DAT_145adc4f8;
extern uint32_t DAT_145adc508;

void FUN_1412b5f10(ArrayStorage* storage, uint32_t first, uint32_t count);
void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

void FUN_142bf5720()
{
    if (DAT_145adc4f8.entries)
    {
        FUN_1412b5f10(&DAT_145adc4f8, 0, DAT_145adc508);
        FUN_141b111f0(&DAT_145adc4f8);
        DAT_145adc508 = 0;
    }
    FUN_141b10fc0(&DAT_145adc508);
    return FUN_141b11250(&DAT_145adc4f8);
}
}   // namespace f4m_142bf5720

// @f4 0x142bf57c0
namespace f4m_142bf57c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a080;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2DiffuseColorB:Interface" (the key of the setting at DAT_14380a080)
void DestroyINISetting_fBookLight2DiffuseColorB_Interface()
{
	DAT_14380a080 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a080));
	FUN_141c91ef0(&DAT_14380a080);
}
}   // namespace f4m_142bf57c0

// @f4 0x142bf5800
namespace f4m_142bf5800 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a068;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2DiffuseColorG:Interface" (the key of the setting at DAT_14380a068)
void DestroyINISetting_fBookLight2DiffuseColorG_Interface()
{
	DAT_14380a068 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a068));
	FUN_141c91ef0(&DAT_14380a068);
}
}   // namespace f4m_142bf5800

// @f4 0x142bf5840
namespace f4m_142bf5840 {
extern "C" {
extern uint64_t DAT_14380a050;
extern void** DAT_145edb528;
void FUN_140024120();
void FUN_141c91ef0(void* obj);
}

class INISettingCollection {};
template <class T> class SettingT {
public:
    virtual void Unk0() {}
};
template class SettingT<INISettingCollection>;

// FUN_142bf5840: initialize the global INI setting object.
void FUN_142bf5840()
{
    SettingT<INISettingCollection> obj;
    DAT_14380a050 = *(uint64_t*)&obj;
    FUN_140024120();
    void** reg = (void**)DAT_145edb528;
    void** vt = (void**)reg[0];
    ((void(__fastcall*)(void*, void*))vt[2])(reg, &DAT_14380a050);
    FUN_141c91ef0(&DAT_14380a050);
}
}   // namespace f4m_142bf5840

// @f4 0x142bf5880
namespace f4m_142bf5880 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a0b0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2DimmerValue:Interface" (the key of the setting at DAT_14380a0b0)
void DestroyINISetting_fBookLight2DimmerValue_Interface()
{
	DAT_14380a0b0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a0b0));
	FUN_141c91ef0(&DAT_14380a0b0);
}
}   // namespace f4m_142bf5880

// @f4 0x142bf58c0
namespace f4m_142bf58c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a098;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2Radius:Interface" (the key of the setting at DAT_14380a098)
void DestroyINISetting_fBookLight2Radius_Interface()
{
	DAT_14380a098 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a098));
	FUN_141c91ef0(&DAT_14380a098);
}
}   // namespace f4m_142bf58c0

// @f4 0x142bf5900
namespace f4m_142bf5900 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a008;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2X:Interface" (the key of the setting at DAT_14380a008)
void DestroyINISetting_fBookLight2X_Interface()
{
	DAT_14380a008 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a008));
	FUN_141c91ef0(&DAT_14380a008);
}
}   // namespace f4m_142bf5900

// @f4 0x142bf5940
namespace f4m_142bf5940 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a020;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2Y:Interface" (the key of the setting at DAT_14380a020)
void DestroyINISetting_fBookLight2Y_Interface()
{
	DAT_14380a020 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a020));
	FUN_141c91ef0(&DAT_14380a020);
}
}   // namespace f4m_142bf5940

// @f4 0x142bf5980
namespace f4m_142bf5980 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_14380a038;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLight2Z:Interface" (the key of the setting at DAT_14380a038)
void DestroyINISetting_fBookLight2Z_Interface()
{
	DAT_14380a038 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14380a038));
	FUN_141c91ef0(&DAT_14380a038);
}
}   // namespace f4m_142bf5980

// @f4 0x142bf59c0
namespace f4m_142bf59c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809fc0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightDiffuseColorB:Interface" (the key of the setting at DAT_143809fc0)
void DestroyINISetting_fBookLightDiffuseColorB_Interface()
{
	DAT_143809fc0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809fc0));
	FUN_141c91ef0(&DAT_143809fc0);
}
}   // namespace f4m_142bf59c0

// @f4 0x142bf5a00
namespace f4m_142bf5a00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809fa8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightDiffuseColorG:Interface" (the key of the setting at DAT_143809fa8)
void DestroyINISetting_fBookLightDiffuseColorG_Interface()
{
	DAT_143809fa8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809fa8));
	FUN_141c91ef0(&DAT_143809fa8);
}
}   // namespace f4m_142bf5a00

// @f4 0x142bf5a40
namespace f4m_142bf5a40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809f90;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightDiffuseColorR:Interface" (the key of the setting at DAT_143809f90)
void DestroyINISetting_fBookLightDiffuseColorR_Interface()
{
	DAT_143809f90 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809f90));
	FUN_141c91ef0(&DAT_143809f90);
}
}   // namespace f4m_142bf5a40

// @f4 0x142bf5a80
namespace f4m_142bf5a80 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809ff0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightDimmerValue:Interface" (the key of the setting at DAT_143809ff0)
void DestroyINISetting_fBookLightDimmerValue_Interface()
{
	DAT_143809ff0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809ff0));
	FUN_141c91ef0(&DAT_143809ff0);
}
}   // namespace f4m_142bf5a80

// @f4 0x142bf5ac0
namespace f4m_142bf5ac0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809fd8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightRadius:Interface" (the key of the setting at DAT_143809fd8)
void DestroyINISetting_fBookLightRadius_Interface()
{
	DAT_143809fd8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809fd8));
	FUN_141c91ef0(&DAT_143809fd8);
}
}   // namespace f4m_142bf5ac0

// @f4 0x142bf5b00
namespace f4m_142bf5b00 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809f48;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightX:Interface" (the key of the setting at DAT_143809f48)
void DestroyINISetting_fBookLightX_Interface()
{
	DAT_143809f48 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809f48));
	FUN_141c91ef0(&DAT_143809f48);
}
}   // namespace f4m_142bf5b00

// @f4 0x142bf5b40
namespace f4m_142bf5b40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809f60;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightY:Interface" (the key of the setting at DAT_143809f60)
void DestroyINISetting_fBookLightY_Interface()
{
	DAT_143809f60 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809f60));
	FUN_141c91ef0(&DAT_143809f60);
}
}   // namespace f4m_142bf5b40

// @f4 0x142bf5b80
namespace f4m_142bf5b80 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143809f78;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBookLightZ:Interface" (the key of the setting at DAT_143809f78)
void DestroyINISetting_fBookLightZ_Interface()
{
	DAT_143809f78 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143809f78));
	FUN_141c91ef0(&DAT_143809f78);
}
}   // namespace f4m_142bf5b80
