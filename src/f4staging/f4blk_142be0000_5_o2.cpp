// src/f4staging/f4blk_142be0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142be5020
namespace f4m_142be5020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5020()
{
}
}   // namespace f4m_142be5020

// @f4 0x142be5030
namespace f4m_142be5030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5030()
{
}
}   // namespace f4m_142be5030

// @f4 0x142be5040
namespace f4m_142be5040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5040()
{
}
}   // namespace f4m_142be5040

// @f4 0x142be5090
namespace f4m_142be5090 {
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
void FUN_142be5090()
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
}   // namespace f4m_142be5090

// @f4 0x142be50f0
namespace f4m_142be50f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be50f0()
{
}
}   // namespace f4m_142be50f0

// @f4 0x142be5100
namespace f4m_142be5100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5100()
{
}
}   // namespace f4m_142be5100

// @f4 0x142be5110
namespace f4m_142be5110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5110()
{
}
}   // namespace f4m_142be5110

// @f4 0x142be5120
namespace f4m_142be5120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5120()
{
}
}   // namespace f4m_142be5120

// @f4 0x142be5130
namespace f4m_142be5130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad2ff8;
void FUN_141b41e60(void *object);

void FUN_142be5130() { FUN_141b41e60(&DAT_145ad2ff8); }
}   // namespace f4m_142be5130

// @f4 0x142be5140
namespace f4m_142be5140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3000;
void FUN_141b41e60(void *object);

void FUN_142be5140() { FUN_141b41e60(&DAT_145ad3000); }
}   // namespace f4m_142be5140

// @f4 0x142be5150
namespace f4m_142be5150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3378;
void FUN_140f2d510(void *object);

void FUN_142be5150() { FUN_140f2d510(&DAT_145ad3378); }
}   // namespace f4m_142be5150

// @f4 0x142be5160
namespace f4m_142be5160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3048;
void FUN_140f2d5a0(void *object);

void FUN_142be5160() { FUN_140f2d5a0(&DAT_145ad3048); }
}   // namespace f4m_142be5160

// @f4 0x142be5170
namespace f4m_142be5170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3030;
void FUN_141b41e60(void *object);

void FUN_142be5170() { FUN_141b41e60(&DAT_145ad3030); }
}   // namespace f4m_142be5170

// @f4 0x142be5180
namespace f4m_142be5180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad39c8;

void FUN_142be5180()
{
    DAT_145ad39c8 = &DAT_142c69048;
}
}   // namespace f4m_142be5180

// @f4 0x142be5190
namespace f4m_142be5190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad39d0;
void FUN_141b41e60(void *object);

void FUN_142be5190() { FUN_141b41e60(&DAT_145ad39d0); }
}   // namespace f4m_142be5190

// @f4 0x142be51a0
namespace f4m_142be51a0 {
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
void DestroyNiPtrArray_142be51a0() {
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
}   // namespace f4m_142be51a0

// @f4 0x142be5200
namespace f4m_142be5200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5200()
{
}
}   // namespace f4m_142be5200

// @f4 0x142be5210
namespace f4m_142be5210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5210()
{
}
}   // namespace f4m_142be5210

// @f4 0x142be5220
namespace f4m_142be5220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5220()
{
}
}   // namespace f4m_142be5220

// @f4 0x142be5230
namespace f4m_142be5230 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3a00;

void FUN_142be5230()
{
    DAT_145ad3a00 = &DAT_142c69048;
}
}   // namespace f4m_142be5230

// @f4 0x142be5240
namespace f4m_142be5240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3a30;
void FUN_141b41e60(void *object);

void FUN_142be5240() { FUN_141b41e60(&DAT_145ad3a30); }
}   // namespace f4m_142be5240

// @f4 0x142be5250
namespace f4m_142be5250 {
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
void DestroyNiPtrArray_142be5250() {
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
}   // namespace f4m_142be5250

// @f4 0x142be52b0
namespace f4m_142be52b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be52b0()
{
}
}   // namespace f4m_142be52b0

// @f4 0x142be52c0
namespace f4m_142be52c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be52c0()
{
}
}   // namespace f4m_142be52c0

// @f4 0x142be52d0
namespace f4m_142be52d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be52d0()
{
}
}   // namespace f4m_142be52d0

// @f4 0x142be52e0
namespace f4m_142be52e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3a60;

void FUN_142be52e0()
{
    DAT_145ad3a60 = &DAT_142c69048;
}
}   // namespace f4m_142be52e0

// @f4 0x142be53b0
namespace f4m_142be53b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3a90;
void FUN_141b41e60(void *object);

void FUN_142be53b0() { FUN_141b41e60(&DAT_145ad3a90); }
}   // namespace f4m_142be53b0

// @f4 0x142be53c0
namespace f4m_142be53c0 {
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
void DestroyNiPtrArray_142be53c0() {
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
}   // namespace f4m_142be53c0

// @f4 0x142be5420
namespace f4m_142be5420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5420()
{
}
}   // namespace f4m_142be5420

// @f4 0x142be5430
namespace f4m_142be5430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5430()
{
}
}   // namespace f4m_142be5430

// @f4 0x142be5440
namespace f4m_142be5440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5440()
{
}
}   // namespace f4m_142be5440

// @f4 0x142be5450
namespace f4m_142be5450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3ac0;

void FUN_142be5450()
{
    DAT_145ad3ac0 = &DAT_142c69048;
}
}   // namespace f4m_142be5450

// @f4 0x142be54a0
namespace f4m_142be54a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3af0;
void FUN_141b41e60(void *object);

void FUN_142be54a0() { FUN_141b41e60(&DAT_145ad3af0); }
}   // namespace f4m_142be54a0

// @f4 0x142be54b0
namespace f4m_142be54b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_145ad3b00;

void FUN_142be54b0()
{
    DAT_145ad3b00 = &DAT_142d484d8;
}
}   // namespace f4m_142be54b0

// @f4 0x142be54c0
namespace f4m_142be54c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3b28;

void FUN_142be54c0()
{
    DAT_145ad3b28 = &DAT_142c69048;
}
}   // namespace f4m_142be54c0

// @f4 0x142be54d0
namespace f4m_142be54d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3b30;
void FUN_141b41e60(void *object);

void FUN_142be54d0() { FUN_141b41e60(&DAT_145ad3b30); }
}   // namespace f4m_142be54d0

// @f4 0x142be54e0
namespace f4m_142be54e0 {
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
void DestroyNiPtrArray_142be54e0() {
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
}   // namespace f4m_142be54e0

// @f4 0x142be5540
namespace f4m_142be5540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5540()
{
}
}   // namespace f4m_142be5540

// @f4 0x142be5550
namespace f4m_142be5550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5550()
{
}
}   // namespace f4m_142be5550

// @f4 0x142be5560
namespace f4m_142be5560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5560()
{
}
}   // namespace f4m_142be5560

// @f4 0x142be5570
namespace f4m_142be5570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3b60;
void FUN_141b41e60(void *object);

void FUN_142be5570() { FUN_141b41e60(&DAT_145ad3b60); }
}   // namespace f4m_142be5570

// @f4 0x142be5580
namespace f4m_142be5580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3b68;

void FUN_142be5580()
{
    DAT_145ad3b68 = &DAT_142c69048;
}
}   // namespace f4m_142be5580

// @f4 0x142be5590
namespace f4m_142be5590 {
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
extern void* DAT_143799e98;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bWarpOnConsecutiveFailures:Pathfinding" (the key of the setting at DAT_143799e98)
void DestroyINISetting_bWarpOnConsecutiveFailures_Pathfinding()
{
	DAT_143799e98 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143799e98));
	FUN_141c91ef0(&DAT_143799e98);
}
}   // namespace f4m_142be5590

// @f4 0x142be55d0
namespace f4m_142be55d0 {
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
extern void* DAT_143799f10;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMinFailureDistance:Pathfinding" (the key of the setting at DAT_143799f10)
void DestroyINISetting_fMinFailureDistance_Pathfinding()
{
	DAT_143799f10 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143799f10));
	FUN_141c91ef0(&DAT_143799f10);
}
}   // namespace f4m_142be55d0

// @f4 0x142be5610
namespace f4m_142be5610 {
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
extern void* DAT_143799ef8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fWarpMaxTime:Pathfinding" (the key of the setting at DAT_143799ef8)
void DestroyINISetting_fWarpMaxTime_Pathfinding()
{
	DAT_143799ef8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143799ef8));
	FUN_141c91ef0(&DAT_143799ef8);
}
}   // namespace f4m_142be5610

// @f4 0x142be5650
namespace f4m_142be5650 {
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
extern void* DAT_143799ee0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fWarpPathOffset:Pathfinding" (the key of the setting at DAT_143799ee0)
void DestroyINISetting_fWarpPathOffset_Pathfinding()
{
	DAT_143799ee0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143799ee0));
	FUN_141c91ef0(&DAT_143799ee0);
}
}   // namespace f4m_142be5650

// @f4 0x142be5690
namespace f4m_142be5690 {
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
extern void* DAT_143799ec8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fWarpRequestActorRadius:Pathfinding" (the key of the setting at DAT_143799ec8)
void DestroyINISetting_fWarpRequestActorRadius_Pathfinding()
{
	DAT_143799ec8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143799ec8));
	FUN_141c91ef0(&DAT_143799ec8);
}
}   // namespace f4m_142be5690

// @f4 0x142be56d0
namespace f4m_142be56d0 {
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
extern void* DAT_143799eb0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iWarpMaxPathFailureCount:Pathfinding" (the key of the setting at DAT_143799eb0)
void DestroyINISetting_iWarpMaxPathFailureCount_Pathfinding()
{
	DAT_143799eb0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143799eb0));
	FUN_141c91ef0(&DAT_143799eb0);
}
}   // namespace f4m_142be56d0

// @f4 0x142be5710
namespace f4m_142be5710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3b90;
void FUN_141b41e60(void *object);

void FUN_142be5710() { FUN_141b41e60(&DAT_145ad3b90); }
}   // namespace f4m_142be5710

// @f4 0x142be5720
namespace f4m_142be5720 {
// Dynamic atexit destructor for singleton reference counting // src: PDB 1.10.155

extern unsigned char DAT_1458cd038[];

struct SingletonEntry
{
	uint64_t *vtable;
	volatile long refCount;
};

void FUN_142be5720(void)
{
	int i = 0x1fffff;
	uint64_t **pSingleton = (uint64_t **)&DAT_1458cd038[-0x10];
	pSingleton += 2;
	do
	{
		pSingleton -= 2;
		SingletonEntry *pEntry = (SingletonEntry *)*pSingleton;
		if (pEntry != 0 && (_InterlockedDecrement(&pEntry->refCount) & 0x3ff) == 0)
		{
			((void(__fastcall *)(SingletonEntry *))pEntry->vtable[1])(pEntry);
		}
		--i;
	}
	while (i >= 0);
}
}   // namespace f4m_142be5720

// @f4 0x142be5780
namespace f4m_142be5780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5780()
{
}
}   // namespace f4m_142be5780

// @f4 0x142be5790
namespace f4m_142be5790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5790()
{
}
}   // namespace f4m_142be5790

// @f4 0x142be57a0
namespace f4m_142be57a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be57a0()
{
}
}   // namespace f4m_142be57a0

// @f4 0x142be57b0
namespace f4m_142be57b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3bc0;
void FUN_141b41e60(void *object);

void FUN_142be57b0() { FUN_141b41e60(&DAT_145ad3bc0); }
}   // namespace f4m_142be57b0

// @f4 0x142be57c0
namespace f4m_142be57c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3bc8;

void FUN_142be57c0()
{
    DAT_145ad3bc8 = &DAT_142c69048;
}
}   // namespace f4m_142be57c0

// @f4 0x142be57d0
namespace f4m_142be57d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3bf0;
void FUN_141b41e60(void *object);

void FUN_142be57d0() { FUN_141b41e60(&DAT_145ad3bf0); }
}   // namespace f4m_142be57d0

// @f4 0x142be57e0
namespace f4m_142be57e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad3c28;
void FUN_140f40bc0(void *object);

void FUN_142be57e0() { FUN_140f40bc0(&DAT_145ad3c28); }
}   // namespace f4m_142be57e0

// @f4 0x142be57f0
namespace f4m_142be57f0 {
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
void DestroyNiPtrArray_142be57f0() {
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
}   // namespace f4m_142be57f0

// @f4 0x142be5850
namespace f4m_142be5850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5850()
{
}
}   // namespace f4m_142be5850

// @f4 0x142be5860
namespace f4m_142be5860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5860()
{
}
}   // namespace f4m_142be5860

// @f4 0x142be5870
namespace f4m_142be5870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5870()
{
}
}   // namespace f4m_142be5870

// @f4 0x142be5880
namespace f4m_142be5880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5880()
{
}
}   // namespace f4m_142be5880

// @f4 0x142be5890
namespace f4m_142be5890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be5890()
{
}
}   // namespace f4m_142be5890

// @f4 0x142be58a0
namespace f4m_142be58a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be58a0()
{
}
}   // namespace f4m_142be58a0

// @f4 0x142be58b0
namespace f4m_142be58b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14379a588;
void FUN_140173ae0(void *object);

void FUN_142be58b0() { FUN_140173ae0(&DAT_14379a588); }
}   // namespace f4m_142be58b0

// @f4 0x142be58c0
namespace f4m_142be58c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42b0;
void FUN_141b41e60(void *object);

void FUN_142be58c0() { FUN_141b41e60(&DAT_145ad42b0); }
}   // namespace f4m_142be58c0

// @f4 0x142be58d0
namespace f4m_142be58d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42c0;
void FUN_141b41e60(void *object);

void FUN_142be58d0() { FUN_141b41e60(&DAT_145ad42c0); }
}   // namespace f4m_142be58d0

// @f4 0x142be5920
namespace f4m_142be5920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42d0;
void FUN_141b41e60(void *object);

void FUN_142be5920() { FUN_141b41e60(&DAT_145ad42d0); }
}   // namespace f4m_142be5920

// @f4 0x142be5970
namespace f4m_142be5970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42e0;
void FUN_141b41e60(void *object);

void FUN_142be5970() { FUN_141b41e60(&DAT_145ad42e0); }
}   // namespace f4m_142be5970

// @f4 0x142be5980
namespace f4m_142be5980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42f0;
void FUN_141b41e60(void *object);

void FUN_142be5980() { FUN_141b41e60(&DAT_145ad42f0); }
}   // namespace f4m_142be5980

// @f4 0x142be5990
namespace f4m_142be5990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4300;
void FUN_141b41e60(void *object);

void FUN_142be5990() { FUN_141b41e60(&DAT_145ad4300); }
}   // namespace f4m_142be5990

// @f4 0x142be59a0
namespace f4m_142be59a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4310;
void FUN_141b41e60(void *object);

void FUN_142be59a0() { FUN_141b41e60(&DAT_145ad4310); }
}   // namespace f4m_142be59a0

// @f4 0x142be59b0
namespace f4m_142be59b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4320;
void FUN_141b41e60(void *object);

void FUN_142be59b0() { FUN_141b41e60(&DAT_145ad4320); }
}   // namespace f4m_142be59b0

// @f4 0x142be59c0
namespace f4m_142be59c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4330;
void FUN_141b41e60(void *object);

void FUN_142be59c0() { FUN_141b41e60(&DAT_145ad4330); }
}   // namespace f4m_142be59c0

// @f4 0x142be59d0
namespace f4m_142be59d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4340;
void FUN_141b41e60(void *object);

void FUN_142be59d0() { FUN_141b41e60(&DAT_145ad4340); }
}   // namespace f4m_142be59d0

// @f4 0x142be59e0
namespace f4m_142be59e0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern void* DAT_14379a688;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAlwaysRunByDefault:Controls" (the key of the setting at DAT_14379a688)
void DestroyINIPrefSetting_bAlwaysRunByDefault_Controls()
{
	DAT_14379a688 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_14379a688));
	FUN_141c91ef0(&DAT_14379a688);
}
}   // namespace f4m_142be59e0

// @f4 0x142be5ae0
namespace f4m_142be5ae0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140f48c70(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad4388;
extern ElementArray DAT_145ad4370;
extern ElementArray DAT_145ad4358;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140f48c70(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142be5ae0() {
    DestroyArray(&DAT_145ad4388);
    DestroyArray(&DAT_145ad4370);
    DestroyArray(&DAT_145ad4358);
}
}   // namespace f4m_142be5ae0

// @f4 0x142be5cd0
namespace f4m_142be5cd0 {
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
extern void* DAT_14379a6a0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fGamepadHeadingSensitivityDefault:Controls" (the key of the setting at DAT_14379a6a0)
void DestroyINISetting_fGamepadHeadingSensitivityDefault_Controls()
{
	DAT_14379a6a0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379a6a0));
	FUN_141c91ef0(&DAT_14379a6a0);
}
}   // namespace f4m_142be5cd0

// @f4 0x142be5d10
namespace f4m_142be5d10 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern void* DAT_14379a6b8;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fGamepadHeadingSensitivity:Controls" (the key of the setting at DAT_14379a6b8)
void DestroyINIPrefSetting_fGamepadHeadingSensitivity_Controls()
{
	DAT_14379a6b8 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_14379a6b8));
	FUN_141c91ef0(&DAT_14379a6b8);
}
}   // namespace f4m_142be5d10
