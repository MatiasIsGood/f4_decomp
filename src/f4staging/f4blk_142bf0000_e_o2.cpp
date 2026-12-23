// src/f4staging/f4blk_142bf0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142bfe030
namespace f4m_142bfe030 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145c08f88;

void FUN_142bfe030()
{
    DeleteCriticalSection(&DAT_145c08f88);
}
}   // namespace f4m_142bfe030

// @f4 0x142bfe040
namespace f4m_142bfe040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143848b40;
void FUN_141ba5e60(void *object);

void FUN_142bfe040() { FUN_141ba5e60(&DAT_143848b40); }
}   // namespace f4m_142bfe040

// @f4 0x142bfe050
namespace f4m_142bfe050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0a080;
void FUN_141b41e60(void *object);

void FUN_142bfe050() { FUN_141b41e60(&DAT_145c0a080); }
}   // namespace f4m_142bfe050

// @f4 0x142bfe060
namespace f4m_142bfe060 {
struct RefObject_142bfe060
{
    virtual ~RefObject_142bfe060();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe060* DAT_145c0a0b0;

void FUN_142bfe060()
{
    RefObject_142bfe060* object = DAT_145c0a0b0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe060

// @f4 0x142bfe080
namespace f4m_142bfe080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe080()
{
}
}   // namespace f4m_142bfe080

// @f4 0x142bfe090
namespace f4m_142bfe090 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145c0a238;

void FUN_142bfe090()
{
    DeleteCriticalSection(&DAT_145c0a238);
}
}   // namespace f4m_142bfe090

// @f4 0x142bfe0a0
namespace f4m_142bfe0a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfe0a0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe0a0

// @f4 0x142bfe0b0
namespace f4m_142bfe0b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfe0b0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe0b0

// @f4 0x142bfe0c0
namespace f4m_142bfe0c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfe0c0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfe0c0

// @f4 0x142bfe0d0
namespace f4m_142bfe0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0a390;
void FUN_141b41e60(void *object);

void FUN_142bfe0d0() { FUN_141b41e60(&DAT_145c0a390); }
}   // namespace f4m_142bfe0d0

// @f4 0x142bfe0e0
namespace f4m_142bfe0e0 {
struct RefObject_142bfe0e0
{
    virtual ~RefObject_142bfe0e0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe0e0* DAT_145c0a450;

void FUN_142bfe0e0()
{
    RefObject_142bfe0e0* object = DAT_145c0a450;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe0e0

// @f4 0x142bfe100
namespace f4m_142bfe100 {
struct RefObject_142bfe100
{
    virtual ~RefObject_142bfe100();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe100* DAT_145c0a500;

void FUN_142bfe100()
{
    RefObject_142bfe100* object = DAT_145c0a500;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe100

// @f4 0x142bfe120
namespace f4m_142bfe120 {
extern "C" void* DAT_145c0a5e0;
extern "C" void* DAT_145c0a600;
extern "C" void FUN_141b1b950(void* a, void* b);
extern "C" void FUN_141b3d920(void* p);
extern "C" void FUN_141b1b940(void* p);

extern "C" void FUN_142bfe120()
{
    void* node = DAT_145c0a5e0;
    if (node != nullptr) {
        do {
            FUN_141b1b950(&DAT_145c0a5e0, node);
            node = DAT_145c0a5e0;
        } while (node != nullptr);
    }
    if (DAT_145c0a600 != nullptr) {
        FUN_141b3d920(DAT_145c0a600);
    }
    FUN_141b1b940(&DAT_145c0a5e0);
}
}   // namespace f4m_142bfe120

// @f4 0x142bfe170
namespace f4m_142bfe170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfe170()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe170

// @f4 0x142bfe180
namespace f4m_142bfe180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfe180()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe180

// @f4 0x142bfe190
namespace f4m_142bfe190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfe190()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfe190

// @f4 0x142bfe1a0
namespace f4m_142bfe1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0a708;
void FUN_141bdeef0(void *object);

void FUN_142bfe1a0() { FUN_141bdeef0(&DAT_145c0a708); }
}   // namespace f4m_142bfe1a0

// @f4 0x142bfe1b0
namespace f4m_142bfe1b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e1bf18;
extern void* DAT_145c0a740;

void FUN_142bfe1b0()
{
    DAT_145c0a740 = &DAT_142e1bf18;
}
}   // namespace f4m_142bfe1b0

// @f4 0x142bfe1c0
namespace f4m_142bfe1c0 {
struct RefObject_142bfe1c0
{
    virtual ~RefObject_142bfe1c0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe1c0* DAT_145c0a7d8;

void FUN_142bfe1c0()
{
    RefObject_142bfe1c0* object = DAT_145c0a7d8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe1c0

// @f4 0x142bfe1e0
namespace f4m_142bfe1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0a800;
void FUN_141b41e60(void *object);

void FUN_142bfe1e0() { FUN_141b41e60(&DAT_145c0a800); }
}   // namespace f4m_142bfe1e0

// @f4 0x142bfe1f0
namespace f4m_142bfe1f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfe1f0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe1f0

// @f4 0x142bfe200
namespace f4m_142bfe200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfe200()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe200

// @f4 0x142bfe210
namespace f4m_142bfe210 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfe210()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfe210

// @f4 0x142bfe220
namespace f4m_142bfe220 {
struct RefObject_142bfe220
{
    virtual ~RefObject_142bfe220();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe220* DAT_145c0bb58;

void FUN_142bfe220()
{
    RefObject_142bfe220* object = DAT_145c0bb58;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe220

// @f4 0x142bfe240
namespace f4m_142bfe240 {
struct RefObject_142bfe240
{
    virtual ~RefObject_142bfe240();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe240* DAT_145c0bd78;

void FUN_142bfe240()
{
    RefObject_142bfe240* object = DAT_145c0bd78;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe240

// @f4 0x142bfe260
namespace f4m_142bfe260 {
struct RefObject_142bfe260
{
    virtual ~RefObject_142bfe260();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe260* DAT_145c0bd88;

void FUN_142bfe260()
{
    RefObject_142bfe260* object = DAT_145c0bd88;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe260

// @f4 0x142bfe280
namespace f4m_142bfe280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0bdf8;
void FUN_141b41e60(void *object);

void FUN_142bfe280() { FUN_141b41e60(&DAT_145c0bdf8); }
}   // namespace f4m_142bfe280

// @f4 0x142bfe290
namespace f4m_142bfe290 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfe290()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe290

// @f4 0x142bfe2a0
namespace f4m_142bfe2a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfe2a0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfe2a0

// @f4 0x142bfe2b0
namespace f4m_142bfe2b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfe2b0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfe2b0

// @f4 0x142bfe2c0
namespace f4m_142bfe2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c0c368;
void FUN_141b41e60(void *object);

void FUN_142bfe2c0() { FUN_141b41e60(&DAT_145c0c368); }
}   // namespace f4m_142bfe2c0

// @f4 0x142bfe2d0
namespace f4m_142bfe2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe2d0()
{
}
}   // namespace f4m_142bfe2d0

// @f4 0x142bfe2e0
namespace f4m_142bfe2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe2e0()
{
}
}   // namespace f4m_142bfe2e0

// @f4 0x142bfe2f0
namespace f4m_142bfe2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe2f0()
{
}
}   // namespace f4m_142bfe2f0

// @f4 0x142bfe300
namespace f4m_142bfe300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145e4fcc8;
void FUN_141b41e60(void *object);

void FUN_142bfe300() { FUN_141b41e60(&DAT_145e4fcc8); }
}   // namespace f4m_142bfe300

// @f4 0x142bfe310
namespace f4m_142bfe310 {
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
extern void* DAT_14384d110;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bForbidNifErrorMarkers:General" (the key of the setting at DAT_14384d110)
void DestroyINISetting_bForbidNifErrorMarkers_General()
{
	DAT_14384d110 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384d110));
	FUN_141c91ef0(&DAT_14384d110);
}
}   // namespace f4m_142bfe310

// @f4 0x142bfe350
namespace f4m_142bfe350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145edb4f0;
void FUN_141c929c0(void *object);

void FUN_142bfe350() { FUN_141c929c0(&DAT_145edb4f0); }
}   // namespace f4m_142bfe350

// @f4 0x142bfe390
namespace f4m_142bfe390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe390()
{
}
}   // namespace f4m_142bfe390

// @f4 0x142bfe3a0
namespace f4m_142bfe3a0 {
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
extern void* DAT_14384dd38;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBSTaskTime:General" (the key of the setting at DAT_14384dd38)
void DestroyINISetting_fBSTaskTime_General()
{
	DAT_14384dd38 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384dd38));
	FUN_141c91ef0(&DAT_14384dd38);
}
}   // namespace f4m_142bfe3a0

// @f4 0x142bfe4e0
namespace f4m_142bfe4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145fff0f8;
void FUN_141b41e60(void *object);

void FUN_142bfe4e0() { FUN_141b41e60(&DAT_145fff0f8); }
}   // namespace f4m_142bfe4e0

// @f4 0x142bfe4f0
namespace f4m_142bfe4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe4f0()
{
}
}   // namespace f4m_142bfe4f0

// @f4 0x142bfe500
namespace f4m_142bfe500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe500()
{
}
}   // namespace f4m_142bfe500

// @f4 0x142bfe510
namespace f4m_142bfe510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe510()
{
}
}   // namespace f4m_142bfe510

// @f4 0x142bfe520
namespace f4m_142bfe520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14384e390;
void FUN_140173ae0(void *object);

void FUN_142bfe520() { FUN_140173ae0(&DAT_14384e390); }
}   // namespace f4m_142bfe520

// @f4 0x142bfe530
namespace f4m_142bfe530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146098cf8;
void FUN_141b41e60(void *object);

void FUN_142bfe530() { FUN_141b41e60(&DAT_146098cf8); }
}   // namespace f4m_142bfe530

// @f4 0x142bfe540
namespace f4m_142bfe540 {
struct RefObject_142bfe540
{
    virtual ~RefObject_142bfe540();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe540* DAT_146098d00;

void FUN_142bfe540()
{
    RefObject_142bfe540* object = DAT_146098d00;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe540

// @f4 0x142bfe560
namespace f4m_142bfe560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe560()
{
}
}   // namespace f4m_142bfe560

// @f4 0x142bfe570
namespace f4m_142bfe570 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146098d30;
void FUN_141cc5760(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfe570()
{
    if (DAT_146098d30.heap.data) {
        FUN_141cc5760(&DAT_146098d30, 0, DAT_146098d30.base.size);
        DAT_146098d30.heap.Deallocate();
        DAT_146098d30.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146098d30.base);
    FUN_141b11250(&DAT_146098d30.heap);
}
}   // namespace f4m_142bfe570

// @f4 0x142bfe5d0
namespace f4m_142bfe5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146098d88;
void FUN_141b41e60(void *object);

void FUN_142bfe5d0() { FUN_141b41e60(&DAT_146098d88); }
}   // namespace f4m_142bfe5d0

// @f4 0x142bfe5e0
namespace f4m_142bfe5e0 {
// src: reasoned name. An engine string handle (8 bytes).
struct StringHandle_142bfe5e0 {
    void* data;
};
extern StringHandle_142bfe5e0 DAT_146098d50[5];
void FUN_141b41e60(StringHandle_142bfe5e0* string);  // releases a string

// Destroys the 5 strings of the global array at 0x146098d50 at exit, last first.
void FUN_142bfe5e0()
{
    StringHandle_142bfe5e0* string = DAT_146098d50 + 5;
    int count = 4;
    do {
        --string;
        FUN_141b41e60(string);
    } while (--count >= 0);
}
}   // namespace f4m_142bfe5e0

// @f4 0x142bfe620
namespace f4m_142bfe620 {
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
extern void* DAT_14384e6f8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bFadePortals:LOD" (the key of the setting at DAT_14384e6f8)
void DestroyINISetting_bFadePortals_LOD()
{
	DAT_14384e6f8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e6f8));
	FUN_141c91ef0(&DAT_14384e6f8);
}
}   // namespace f4m_142bfe620

// @f4 0x142bfe660
namespace f4m_142bfe660 {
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
extern void* DAT_14384e6e0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPortalFadeMultiplier:LOD" (the key of the setting at DAT_14384e6e0)
void DestroyINISetting_fPortalFadeMultiplier_LOD()
{
	DAT_14384e6e0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e6e0));
	FUN_141c91ef0(&DAT_14384e6e0);
}
}   // namespace f4m_142bfe660

// @f4 0x142bfe6a0
namespace f4m_142bfe6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146098df0;
void FUN_141b41e60(void *object);

void FUN_142bfe6a0() { FUN_141b41e60(&DAT_146098df0); }
}   // namespace f4m_142bfe6a0

// @f4 0x142bfe6b0
namespace f4m_142bfe6b0 {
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
extern void* DAT_14384e770;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bCullingBatch:General" (the key of the setting at DAT_14384e770)
void DestroyINISetting_bCullingBatch_General()
{
	DAT_14384e770 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e770));
	FUN_141c91ef0(&DAT_14384e770);
}
}   // namespace f4m_142bfe6b0

// @f4 0x142bfe6f0
namespace f4m_142bfe6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe6f0()
{
}
}   // namespace f4m_142bfe6f0

// @f4 0x142bfe700
namespace f4m_142bfe700 {
struct RefObject_142bfe700
{
    virtual ~RefObject_142bfe700();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe700* DAT_14609a030;

void FUN_142bfe700()
{
    RefObject_142bfe700* object = DAT_14609a030;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe700

// @f4 0x142bfe720
namespace f4m_142bfe720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe720()
{
}
}   // namespace f4m_142bfe720

// @f4 0x142bfe730
namespace f4m_142bfe730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609a058;
void FUN_141b41e60(void *object);

void FUN_142bfe730() { FUN_141b41e60(&DAT_14609a058); }
}   // namespace f4m_142bfe730

// @f4 0x142bfe740
namespace f4m_142bfe740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfe740()
{
}
}   // namespace f4m_142bfe740

// @f4 0x142bfe750
namespace f4m_142bfe750 {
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
extern void* DAT_14384e8a8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBendableSplineSagPct:General" (the key of the setting at DAT_14384e8a8)
void DestroyINISetting_fBendableSplineSagPct_General()
{
	DAT_14384e8a8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e8a8));
	FUN_141c91ef0(&DAT_14384e8a8);
}
}   // namespace f4m_142bfe750

// @f4 0x142bfe790
namespace f4m_142bfe790 {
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
extern void* DAT_14384e8c0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBendableSplineSegmentLengthPct:General" (the key of the setting at DAT_14384e8c0)
void DestroyINISetting_fBendableSplineSegmentLengthPct_General()
{
	DAT_14384e8c0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e8c0));
	FUN_141c91ef0(&DAT_14384e8c0);
}
}   // namespace f4m_142bfe790

// @f4 0x142bfe7d0
namespace f4m_142bfe7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609a098;
void FUN_141b41e60(void *object);

void FUN_142bfe7d0() { FUN_141b41e60(&DAT_14609a098); }
}   // namespace f4m_142bfe7d0

// @f4 0x142bfe7e0
namespace f4m_142bfe7e0 {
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
extern void* DAT_14384e988;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDefault1stPersonFOV:Display" (the key of the setting at DAT_14384e988)
void DestroyINISetting_fDefault1stPersonFOV_Display()
{
	DAT_14384e988 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e988));
	FUN_141c91ef0(&DAT_14384e988);
}
}   // namespace f4m_142bfe7e0

// @f4 0x142bfe820
namespace f4m_142bfe820 {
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
extern void* DAT_14384e970;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDefaultWorldFOV:Display" (the key of the setting at DAT_14384e970)
void DestroyINISetting_fDefaultWorldFOV_Display()
{
	DAT_14384e970 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e970));
	FUN_141c91ef0(&DAT_14384e970);
}
}   // namespace f4m_142bfe820

// @f4 0x142bfe860
namespace f4m_142bfe860 {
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
extern void* DAT_14384e958;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNear1stPersonDistance:Display" (the key of the setting at DAT_14384e958)
void DestroyINISetting_fNear1stPersonDistance_Display()
{
	DAT_14384e958 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e958));
	FUN_141c91ef0(&DAT_14384e958);
}
}   // namespace f4m_142bfe860

// @f4 0x142bfe8a0
namespace f4m_142bfe8a0 {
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
extern void* DAT_14384e940;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNearDistance:Display" (the key of the setting at DAT_14384e940)
void DestroyINISetting_fNearDistance_Display()
{
	DAT_14384e940 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e940));
	FUN_141c91ef0(&DAT_14384e940);
}
}   // namespace f4m_142bfe8a0

// @f4 0x142bfe8e0
namespace f4m_142bfe8e0 {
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
extern void* DAT_14384e910;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNoLODFarDistanceMax:Display" (the key of the setting at DAT_14384e910)
void DestroyINISetting_fNoLODFarDistanceMax_Display()
{
	DAT_14384e910 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e910));
	FUN_141c91ef0(&DAT_14384e910);
}
}   // namespace f4m_142bfe8e0

// @f4 0x142bfe920
namespace f4m_142bfe920 {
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
extern void* DAT_14384e8f8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNoLODFarDistanceMin:Display" (the key of the setting at DAT_14384e8f8)
void DestroyINISetting_fNoLODFarDistanceMin_Display()
{
	DAT_14384e8f8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e8f8));
	FUN_141c91ef0(&DAT_14384e8f8);
}
}   // namespace f4m_142bfe920

// @f4 0x142bfe960
namespace f4m_142bfe960 {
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
extern void* DAT_14384e928;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNoLODFarDistancePct:Display" (the key of the setting at DAT_14384e928)
void DestroyINISetting_fNoLODFarDistancePct_Display()
{
	DAT_14384e928 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14384e928));
	FUN_141c91ef0(&DAT_14384e928);
}
}   // namespace f4m_142bfe960

// @f4 0x142bfeab0
namespace f4m_142bfeab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfeab0()
{
}
}   // namespace f4m_142bfeab0

// @f4 0x142bfeac0
namespace f4m_142bfeac0 {
// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared in BSTArray.h yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<T>::DestroyItems for the two element types (trivial element destructors).
void FUN_141cf3260(void* array, uint32_t first, uint32_t count);
void FUN_141cf3250(void* array, uint32_t first, uint32_t count);

struct FirstArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~FirstArray()
    {
        Clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    void Clear()
    {
        if (data)
        {
            FUN_141cf3260(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

struct SecondArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~SecondArray()
    {
        Clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    void Clear()
    {
        if (data)
        {
            FUN_141cf3250(this, 0, size);
            Deallocate();
            size = 0;
        }
    }
};

// One 0xD0-byte entry of the table; only the two arrays need cleanup.
struct TableEntry
{
    FirstArray first;    // 00
    SecondArray second;  // 18
    float values[40];    // 30
};

extern TableEntry DAT_14609a2a0[32];

// Destroys the 32-entry table at exit.
void FUN_142bfeac0()
{
    TableEntry* entry = DAT_14609a2a0 + 32;
    int count = 32;
    while (--count >= 0)
    {
        --entry;
        entry->first.Clear();
        entry->second.Clear();
        entry->second.~SecondArray();
        entry->first.~FirstArray();
    }
}
}   // namespace f4m_142bfeac0

// @f4 0x142bfebb0
namespace f4m_142bfebb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfebb0()
{
}
}   // namespace f4m_142bfebb0

// @f4 0x142bfebc0
namespace f4m_142bfebc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609bcb0;
void FUN_141cf4530(void *object);

void FUN_142bfebc0() { FUN_141cf4530(&DAT_14609bcb0); }
}   // namespace f4m_142bfebc0

// @f4 0x142bfebd0
namespace f4m_142bfebd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfebd0()
{
}
}   // namespace f4m_142bfebd0

// @f4 0x142bfebe0
namespace f4m_142bfebe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609bdd8;
void FUN_141b41e60(void *object);

void FUN_142bfebe0() { FUN_141b41e60(&DAT_14609bdd8); }
}   // namespace f4m_142bfebe0

// @f4 0x142bfebf0
namespace f4m_142bfebf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfebf0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfebf0

// @f4 0x142bfec00
namespace f4m_142bfec00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfec00()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfec00

// @f4 0x142bfec10
namespace f4m_142bfec10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfec10()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfec10

// @f4 0x142bfec20
namespace f4m_142bfec20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609be70;
void FUN_141b41e60(void *object);

void FUN_142bfec20() { FUN_141b41e60(&DAT_14609be70); }
}   // namespace f4m_142bfec20

// @f4 0x142bfec30
namespace f4m_142bfec30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609bec8;
void FUN_141b41e60(void *object);

void FUN_142bfec30() { FUN_141b41e60(&DAT_14609bec8); }
}   // namespace f4m_142bfec30

// @f4 0x142bfec40
namespace f4m_142bfec40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609bee0;
void FUN_141b41e60(void *object);

void FUN_142bfec40() { FUN_141b41e60(&DAT_14609bee0); }
}   // namespace f4m_142bfec40

// @f4 0x142bfec50
namespace f4m_142bfec50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14609bf48;
void FUN_141b41e60(void *object);

void FUN_142bfec50() { FUN_141b41e60(&DAT_14609bf48); }
}   // namespace f4m_142bfec50

// @f4 0x142bfec60
namespace f4m_142bfec60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfec60()
{
}
}   // namespace f4m_142bfec60

// @f4 0x142bfec70
namespace f4m_142bfec70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfec70()
{
}
}   // namespace f4m_142bfec70

// @f4 0x142bfec80
namespace f4m_142bfec80 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1461e2ed0;

void FUN_142bfec80()
{
    DeleteCriticalSection(&DAT_1461e2ed0);
}
}   // namespace f4m_142bfec80

// @f4 0x142bfec90
namespace f4m_142bfec90 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f850;

void FUN_142bfec90()
{
    DAT_14384f850.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfec90

// @f4 0x142bfece0
namespace f4m_142bfece0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f718;

void FUN_142bfece0()
{
    DAT_14384f718.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfece0

// @f4 0x142bfed30
namespace f4m_142bfed30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f760;

void FUN_142bfed30()
{
    DAT_14384f760.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfed30

// @f4 0x142bfed80
namespace f4m_142bfed80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f808;

void FUN_142bfed80()
{
    DAT_14384f808.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfed80

// @f4 0x142bfedd0
namespace f4m_142bfedd0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f648;

void FUN_142bfedd0()
{
    DAT_14384f648.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfedd0

// @f4 0x142bfee20
namespace f4m_142bfee20 {
// src: placeholder name FUN_142bfee20 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bfee20)

extern SettingT<INISettingCollection> DAT_14384f888;

void FUN_142bfee20()
{
    DAT_14384f888.~SettingT();
}
}   // namespace f4m_142bfee20

// @f4 0x142bfee70
namespace f4m_142bfee70 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f730;

void FUN_142bfee70()
{
    DAT_14384f730.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfee70

// @f4 0x142bfeec0
namespace f4m_142bfeec0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f7f0;

void FUN_142bfeec0()
{
    DAT_14384f7f0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfeec0

// @f4 0x142bfef10
namespace f4m_142bfef10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f868;

void FUN_142bfef10()
{
    DAT_14384f868.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfef10

// @f4 0x142bfef60
namespace f4m_142bfef60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f6e8;

void FUN_142bfef60()
{
    DAT_14384f6e8.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfef60

// @f4 0x142bfefb0
namespace f4m_142bfefb0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f748;

void FUN_142bfefb0()
{
    DAT_14384f748.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfefb0
