// src/f4staging/f4blk_142bf0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bf4000
namespace f4m_142bf4000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe68;
void FUN_141b427e0(void *object);

void FUN_142bf4000() { FUN_141b427e0(&DAT_145adbe68); }
}   // namespace f4m_142bf4000

// @f4 0x142bf4090
namespace f4m_142bf4090 {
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
void DestroyNiPtrArray_142bf4090() {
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
}   // namespace f4m_142bf4090

// @f4 0x142bf40f0
namespace f4m_142bf40f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf40f0()
{
}
}   // namespace f4m_142bf40f0

// @f4 0x142bf4100
namespace f4m_142bf4100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4100()
{
}
}   // namespace f4m_142bf4100

// @f4 0x142bf4110
namespace f4m_142bf4110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4110()
{
}
}   // namespace f4m_142bf4110

// @f4 0x142bf4120
namespace f4m_142bf4120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4120()
{
}
}   // namespace f4m_142bf4120

// @f4 0x142bf4130
namespace f4m_142bf4130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4130()
{
}
}   // namespace f4m_142bf4130

// @f4 0x142bf4140
namespace f4m_142bf4140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4140()
{
}
}   // namespace f4m_142bf4140

// @f4 0x142bf4150
namespace f4m_142bf4150 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_14129f670(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adbf68;
extern ElementArray DAT_145adbf50;
extern ElementArray DAT_145adbf38;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_14129f670(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bf4150() {
    DestroyArray(&DAT_145adbf68);
    DestroyArray(&DAT_145adbf50);
    DestroyArray(&DAT_145adbf38);
}
}   // namespace f4m_142bf4150

// @f4 0x142bf4640
namespace f4m_142bf4640 {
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
extern void* DAT_143808950;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fLockpickingBrightness:Interface" (the key of the setting at DAT_143808950)
void DestroyINISetting_fLockpickingBrightness_Interface()
{
	DAT_143808950 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143808950));
	FUN_141c91ef0(&DAT_143808950);
}
}   // namespace f4m_142bf4640

// @f4 0x142bf4780
namespace f4m_142bf4780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbf00;
void FUN_141b41e60(void *object);

void FUN_142bf4780() { FUN_141b41e60(&DAT_145adbf00); }
}   // namespace f4m_142bf4780

// @f4 0x142bf4790
namespace f4m_142bf4790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbef8;
void FUN_141b41e60(void *object);

void FUN_142bf4790() { FUN_141b41e60(&DAT_145adbef8); }
}   // namespace f4m_142bf4790

// @f4 0x142bf47a0
namespace f4m_142bf47a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbef0;
void FUN_141b41e60(void *object);

void FUN_142bf47a0() { FUN_141b41e60(&DAT_145adbef0); }
}   // namespace f4m_142bf47a0

// @f4 0x142bf47b0
namespace f4m_142bf47b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbee8;
void FUN_141b41e60(void *object);

void FUN_142bf47b0() { FUN_141b41e60(&DAT_145adbee8); }
}   // namespace f4m_142bf47b0

// @f4 0x142bf47c0
namespace f4m_142bf47c0 {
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
void DestroyNiPtrArray_142bf47c0() {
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
}   // namespace f4m_142bf47c0

// @f4 0x142bf4820
namespace f4m_142bf4820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbfd8;
void FUN_141b41e60(void *object);

void FUN_142bf4820() { FUN_141b41e60(&DAT_145adbfd8); }
}   // namespace f4m_142bf4820

// @f4 0x142bf4830
namespace f4m_142bf4830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbfe8;
void FUN_141b41e60(void *object);

void FUN_142bf4830() { FUN_141b41e60(&DAT_145adbfe8); }
}   // namespace f4m_142bf4830

// @f4 0x142bf4870
namespace f4m_142bf4870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbfd0;
void FUN_141b41e60(void *object);

void FUN_142bf4870() { FUN_141b41e60(&DAT_145adbfd0); }
}   // namespace f4m_142bf4870

// @f4 0x142bf4880
namespace f4m_142bf4880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbfc8;
void FUN_141b41e60(void *object);

void FUN_142bf4880() { FUN_141b41e60(&DAT_145adbfc8); }
}   // namespace f4m_142bf4880

// @f4 0x142bf4890
namespace f4m_142bf4890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbfe0;
void FUN_141b41e60(void *object);

void FUN_142bf4890() { FUN_141b41e60(&DAT_145adbfe0); }
}   // namespace f4m_142bf4890

// @f4 0x142bf48a0
namespace f4m_142bf48a0 {
extern void* DAT_145adc128;
extern uint32_t DAT_145adc130;
extern void* DAT_145adc138;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bf48a0()
{
    const bool isSet = (DAT_145adc130 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145adc128, &DAT_145adc128, DAT_145adc138);
        DAT_145adc128 = 0;
    }
    DAT_145adc130 = 0;
}
}   // namespace f4m_142bf48a0

// @f4 0x142bf48f0
namespace f4m_142bf48f0 {
extern void* DAT_145adc108;
extern uint32_t DAT_145adc110;
extern void* DAT_145adc118;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bf48f0()
{
    const bool isSet = (DAT_145adc110 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145adc108, &DAT_145adc108, DAT_145adc118);
        DAT_145adc108 = 0;
    }
    DAT_145adc110 = 0;
}
}   // namespace f4m_142bf48f0

// @f4 0x142bf4940
namespace f4m_142bf4940 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145adc160;
void FUN_1400b2cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bf4940()
{
    if (DAT_145adc160.heap.data) {
        FUN_1400b2cb0(&DAT_145adc160, 0, DAT_145adc160.base.size);
        DAT_145adc160.heap.Deallocate();
        DAT_145adc160.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145adc160.base);
    FUN_141b11250(&DAT_145adc160.heap);
}
}   // namespace f4m_142bf4940

// @f4 0x142bf49a0
namespace f4m_142bf49a0 {
extern BSTArrayHeapAllocator DAT_145adc148;
extern BSTArrayBase DAT_145adc158;
void FUN_140b5b440(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145adc148: its items (FUN_140b5b440), its block, then the base and allocator.
void FUN_142bf49a0()
{
    char* item = static_cast<char*>(DAT_145adc148.data);
    if (item) {
        uint32_t count = DAT_145adc158.size;
        if (count) {
            size_t n = count;
            do {
                FUN_140b5b440(item);
                item += 0x40;
            } while (--n);
        }
        DAT_145adc148.Deallocate();
        DAT_145adc158.size = 0;
    }
    FUN_141b10fc0(&DAT_145adc158);
    FUN_141b11250(&DAT_145adc148);
}
}   // namespace f4m_142bf49a0

// @f4 0x142bf4c90
namespace f4m_142bf4c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adc188;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bf4c90()
{
    void* rbx = DAT_145adc188;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145adc188 = 0;
    }
}
}   // namespace f4m_142bf4c90

// @f4 0x142bf4cf0
namespace f4m_142bf4cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adc178;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bf4cf0()
{
    void* rbx = DAT_145adc178;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145adc178 = 0;
    }
}
}   // namespace f4m_142bf4cf0

// @f4 0x142bf4d50
namespace f4m_142bf4d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adc1a8;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bf4d50()
{
    void* rbx = DAT_145adc1a8;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145adc1a8 = 0;
    }
}
}   // namespace f4m_142bf4d50

// @f4 0x142bf4db0
namespace f4m_142bf4db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adc198;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bf4db0()
{
    void* rbx = DAT_145adc198;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145adc198 = 0;
    }
}
}   // namespace f4m_142bf4db0

// @f4 0x142bf4e10
namespace f4m_142bf4e10 {
// Same code as 0x142b43e00 (matched). Original name unknown.

extern uint64_t DAT_145adc0f8;

void FUN_142bf4e10() { DAT_145adc0f8 = 0; }
}   // namespace f4m_142bf4e10

// @f4 0x142bf4f20
namespace f4m_142bf4f20 {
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
void DestroyNiPtrArray_142bf4f20() {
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
}   // namespace f4m_142bf4f20

// @f4 0x142bf4f80
namespace f4m_142bf4f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4f80()
{
}
}   // namespace f4m_142bf4f80

// @f4 0x142bf4f90
namespace f4m_142bf4f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4f90()
{
}
}   // namespace f4m_142bf4f90

// @f4 0x142bf4fa0
namespace f4m_142bf4fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4fa0()
{
}
}   // namespace f4m_142bf4fa0

// @f4 0x142bf4fb0
namespace f4m_142bf4fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4fb0()
{
}
}   // namespace f4m_142bf4fb0

// @f4 0x142bf4fc0
namespace f4m_142bf4fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4fc0()
{
}
}   // namespace f4m_142bf4fc0

// @f4 0x142bf4fd0
namespace f4m_142bf4fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf4fd0()
{
}
}   // namespace f4m_142bf4fd0

// @f4 0x142bf4fe0
namespace f4m_142bf4fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc230;
void FUN_141b41e60(void *object);

void FUN_142bf4fe0() { FUN_141b41e60(&DAT_145adc230); }
}   // namespace f4m_142bf4fe0

// @f4 0x142bf4ff0
namespace f4m_142bf4ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc240;
void FUN_141b41e60(void *object);

void FUN_142bf4ff0() { FUN_141b41e60(&DAT_145adc240); }
}   // namespace f4m_142bf4ff0
