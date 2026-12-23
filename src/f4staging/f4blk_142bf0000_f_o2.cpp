// src/f4staging/f4blk_142bf0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bff000
namespace f4m_142bff000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f7a8;

void FUN_142bff000()
{
    DAT_14384f7a8.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff000

// @f4 0x142bff050
namespace f4m_142bff050 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f778;

void FUN_142bff050()
{
    DAT_14384f778.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff050

// @f4 0x142bff0a0
namespace f4m_142bff0a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f790;

void FUN_142bff0a0()
{
    DAT_14384f790.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff0a0

// @f4 0x142bff0f0
namespace f4m_142bff0f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f7d8;

void FUN_142bff0f0()
{
    DAT_14384f7d8.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff0f0

// @f4 0x142bff140
namespace f4m_142bff140 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f820;

void FUN_142bff140()
{
    DAT_14384f820.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff140

// @f4 0x142bff190
namespace f4m_142bff190 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f838;

void FUN_142bff190()
{
    DAT_14384f838.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff190

// @f4 0x142bff1e0
namespace f4m_142bff1e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f7c0;

void FUN_142bff1e0()
{
    DAT_14384f7c0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff1e0

// @f4 0x142bff230
namespace f4m_142bff230 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f700;

void FUN_142bff230()
{
    DAT_14384f700.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff230

// @f4 0x142bff280
namespace f4m_142bff280 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384f6d0;

void FUN_142bff280()
{
    DAT_14384f6d0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff280

// @f4 0x142bff2d0
namespace f4m_142bff2d0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1461e2e90;

void FUN_142bff2d0()
{
    DeleteCriticalSection(&DAT_1461e2e90);
}
}   // namespace f4m_142bff2d0

// @f4 0x142bff2e0
namespace f4m_142bff2e0 {
// src: placeholder name FUN_142bff2e0 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff2e0)

extern SettingT<INISettingCollection> DAT_14384f8a0;

void FUN_142bff2e0()
{
    DAT_14384f8a0.~SettingT();
}
}   // namespace f4m_142bff2e0

// @f4 0x142bff330
namespace f4m_142bff330 {
// src: PC_PDB_2019 0x142bff330
// BSGraphics::`dynamic atexit destructor for 'bAsyncResourceCopies''
// Exit-time destructor of the async resource copy setting: re-points the object at its own vtable and removes it
// from the INI setting collection before the base Setting is destroyed.

extern SettingT<INISettingCollection> DAT_14384fcc8;

void FUN_142bff330()
{
    DAT_14384fcc8.~SettingT();
}
}   // namespace f4m_142bff330

// @f4 0x142bff380
namespace f4m_142bff380 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fc68;

void FUN_142bff380()
{
    DAT_14384fc68.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff380

// @f4 0x142bff3d0
namespace f4m_142bff3d0 {
extern SettingT<INISettingCollection> DAT_14384fce0;

// src: PC_PDB_2019 0x142bff3d0
void FUN_142bff3d0()
{
    DAT_14384fce0.~SettingT();
}
}   // namespace f4m_142bff3d0

// @f4 0x142bff420
namespace f4m_142bff420 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fc50;

void FUN_142bff420()
{
    DAT_14384fc50.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff420

// @f4 0x142bff470
namespace f4m_142bff470 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fc80;

void FUN_142bff470()
{
    DAT_14384fc80.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff470

// @f4 0x142bff4c0
namespace f4m_142bff4c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fc98;

void FUN_142bff4c0()
{
    DAT_14384fc98.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff4c0

// @f4 0x142bff510
namespace f4m_142bff510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146541ef0;
void FUN_141d213e0(void *object);

void FUN_142bff510() { FUN_141d213e0(&DAT_146541ef0); }
}   // namespace f4m_142bff510

// @f4 0x142bff520
namespace f4m_142bff520 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fc08;

void FUN_142bff520()
{
    DAT_14384fc08.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff520

// @f4 0x142bff570
namespace f4m_142bff570 {
// src: placeholder name FUN_142bff570 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff570)

extern SettingT<INISettingCollection> DAT_14384fc20;

void FUN_142bff570()
{
    DAT_14384fc20.~SettingT();
}
}   // namespace f4m_142bff570

// @f4 0x142bff5c0
namespace f4m_142bff5c0 {
// src: placeholder name FUN_142bff5c0 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff5c0)

extern SettingT<INISettingCollection> DAT_14384fc38;

void FUN_142bff5c0()
{
    DAT_14384fc38.~SettingT();
}
}   // namespace f4m_142bff5c0

// @f4 0x142bff610
namespace f4m_142bff610 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fbf0;

void FUN_142bff610()
{
    DAT_14384fbf0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff610

// @f4 0x142bff660
namespace f4m_142bff660 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_14384fcb0;

void FUN_142bff660()
{
    DAT_14384fcb0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff660

// @f4 0x142bff6c0
namespace f4m_142bff6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465422b8;
void FUN_141b41e60(void *object);

void FUN_142bff6c0() { FUN_141b41e60(&DAT_1465422b8); }
}   // namespace f4m_142bff6c0

// @f4 0x142bff6d0
namespace f4m_142bff6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465422c0;
void FUN_141b41e60(void *object);

void FUN_142bff6d0() { FUN_141b41e60(&DAT_1465422c0); }
}   // namespace f4m_142bff6d0

// @f4 0x142bff6e0
namespace f4m_142bff6e0 {
struct ArrayState_142bff6e0
{
    uint32_t count;                  
};

extern BSTArrayHeapAllocator DAT_146542af8;
extern ArrayState_142bff6e0 DAT_146542b08;

extern void FUN_141d34b10(BSTArrayHeapAllocator* array, uint32_t first, uint32_t count);
extern void FUN_141b10fc0(ArrayState_142bff6e0* state);
extern void FUN_141b11250(BSTArrayHeapAllocator* array);

void FUN_142bff6e0()
{
    try
    {
        if (DAT_146542af8.data != 0)
        {
            FUN_141d34b10(&DAT_146542af8, 0, DAT_146542b08.count);
            DAT_146542af8.Deallocate();
            DAT_146542b08.count = 0;
        }
    }
    catch (...)
    {
    }
    FUN_141b10fc0(&DAT_146542b08);
    __nop();
    FUN_141b11250(&DAT_146542af8);
}
}   // namespace f4m_142bff6e0

// @f4 0x142bff740
namespace f4m_142bff740 {
void FUN_141d34b20(void* arr, uint32_t itemSize, uint32_t count);
void FUN_141b111f0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* alloc);
extern "C" void* DAT_146542ae0;
extern "C" uint32_t DAT_146542af0;

struct Dtor {
    ~Dtor() { FUN_141b11250(&DAT_146542ae0); }
};

void FUN_142bff740() {
    Dtor d;
    if (DAT_146542ae0) {
        FUN_141d34b20(&DAT_146542ae0, 0, DAT_146542af0);
        FUN_141b111f0(&DAT_146542ae0);
        DAT_146542af0 = 0;
    }
    FUN_141b10fc0(&DAT_146542af0);
}
}   // namespace f4m_142bff740

// @f4 0x142bff7a0
namespace f4m_142bff7a0 {
struct ArrayState_142bff6e0;

struct ArrayState_142bff7a0
{
    uint32_t count;                  
};

extern BSTArrayHeapAllocator DAT_146542ac8;
extern ArrayState_142bff7a0 DAT_146542ad8;

extern void FUN_141d34b30(BSTArrayHeapAllocator* array, uint32_t first, uint32_t count);
void FUN_141b10fc0(ArrayState_142bff6e0*);
extern void FUN_141b11250(BSTArrayHeapAllocator* array);

void FUN_142bff7a0()
{
    try
    {
        if (DAT_146542ac8.data != 0)
        {
            FUN_141d34b30(&DAT_146542ac8, 0, DAT_146542ad8.count);
            DAT_146542ac8.Deallocate();
            DAT_146542ad8.count = 0;
        }
    }
    catch (...)
    {
    }
    FUN_141b10fc0((ArrayState_142bff6e0*)&DAT_146542ad8);
    __nop();
    FUN_141b11250(&DAT_146542ac8);
}
}   // namespace f4m_142bff7a0

// @f4 0x142bff800
namespace f4m_142bff800 {
// src: placeholder name FUN_142bff800 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff800)

extern SettingT<INISettingCollection> DAT_14384fd18;

void FUN_142bff800()
{
    DAT_14384fd18.~SettingT();
}
}   // namespace f4m_142bff800

// @f4 0x142bff850
namespace f4m_142bff850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bff850()
{
}
}   // namespace f4m_142bff850

// @f4 0x142bff860
namespace f4m_142bff860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146542b10;
void FUN_141b41e60(void *object);

void FUN_142bff860() { FUN_141b41e60(&DAT_146542b10); }
}   // namespace f4m_142bff860

// @f4 0x142bff870
namespace f4m_142bff870 {
// src: placeholder name FUN_142bff870 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff870)

extern SettingT<INISettingCollection> DAT_143850cf8;

void FUN_142bff870()
{
    DAT_143850cf8.~SettingT();
}
}   // namespace f4m_142bff870

// @f4 0x142bff900
namespace f4m_142bff900 {
// src: placeholder name FUN_142bff900 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff900)

extern SettingT<INISettingCollection> DAT_143851a48;

void FUN_142bff900()
{
    DAT_143851a48.~SettingT();
}
}   // namespace f4m_142bff900

// @f4 0x142bff950
namespace f4m_142bff950 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bff950()
{
}
}   // namespace f4m_142bff950

// @f4 0x142bff960
namespace f4m_142bff960 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_143851c40;

void FUN_142bff960()
{
    DAT_143851c40.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff960

// @f4 0x142bff9b0
namespace f4m_142bff9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146542bd8;
void FUN_141b41e60(void *object);

void FUN_142bff9b0() { FUN_141b41e60(&DAT_146542bd8); }
}   // namespace f4m_142bff9b0

// @f4 0x142bff9c0
namespace f4m_142bff9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146542ba8;
void FUN_141b41e60(void *object);

void FUN_142bff9c0() { FUN_141b41e60(&DAT_146542ba8); }
}   // namespace f4m_142bff9c0

// @f4 0x142bff9d0
namespace f4m_142bff9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146542bc0;
void FUN_141b41e60(void *object);

void FUN_142bff9d0() { FUN_141b41e60(&DAT_146542bc0); }
}   // namespace f4m_142bff9d0

// @f4 0x142bff9e0
namespace f4m_142bff9e0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_146542c88;

void FUN_142bff9e0()
{
    DeleteCriticalSection(&DAT_146542c88);
}
}   // namespace f4m_142bff9e0

// @f4 0x142bff9f0
namespace f4m_142bff9f0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* DAT_146542cb0; // bhkTaskSchedule::TasksAvailSema

void FUN_142bff9f0()
{
    CloseHandle(DAT_146542cb0);
}
}   // namespace f4m_142bff9f0

// @f4 0x142bffa00
namespace f4m_142bffa00 {
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

extern uint32_t DAT_146542cc8[];
extern uint64_t DAT_146542cb8[];

struct RefCounted
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    uint32_t m8;
};

static inline void release_ref(void* p)
{
    RefCounted* obj = (RefCounted*)p;
    if (((obj->m8 >> 16) & 0xffff) != 0)
    {
        long* addr = (long*)&obj->m8;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *addr;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(addr, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            obj->vf3();
        }
    }
}

void FUN_142bffa00(void)
{
    uint64_t* data = (uint64_t*)DAT_146542cb8[0];
    if (data != 0)
    {
        uint32_t count = (&DAT_146542cc8[0])[0];
        uint64_t* cur = data;
        uint64_t zero = 0;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* item = (void*)cur[0];
                if (item != 0)
                {
                    release_ref(item);
                }
                (&cur[0])[0] = zero;
                cur = (uint64_t*)((uint8_t*)cur + 8);
                remaining--;
            } while (remaining != 0);
        }
        FUN_141b111f0((void*)DAT_146542cb8);
        (&DAT_146542cc8[0])[0] = (uint32_t)zero;
    }
    FUN_141b10fc0((void*)DAT_146542cc8);
    FUN_141b11250((void*)DAT_146542cb8);
}
}   // namespace f4m_142bffa00

// @f4 0x142bffac0
namespace f4m_142bffac0 {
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
extern void* DAT_143851f10;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at DAT_143851f10)
void DestroyINISetting_bFindContactPointsOnAdd_HAVOK()
{
	DAT_143851f10 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143851f10));
	FUN_141c91ef0(&DAT_143851f10);
}
}   // namespace f4m_142bffac0

// @f4 0x142bffb00
namespace f4m_142bffb00 {
class Heap_142bffb00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Free(void* block, uint32_t size);  // slot 4
};
struct Element_142bffb00 {
    char data[0x40];
};
union Capacity_142bffb00 {
    int32_t raw;
    struct {
        uint32_t count : 30;
        uint32_t flags : 2;
    } bits;
};
extern char DAT_14382a4d0[];
extern void* DAT_143851fa0;
extern uint32_t DAT_143851fa8;
extern Capacity_142bffb00 DAT_143851fac;

// Frees the block at 0x143851fa0 (when owned, through the heap at 0x14382a4d0) and resets the buffer.
void FUN_142bffb00()
{
    Capacity_142bffb00 capacity = DAT_143851fac;
    DAT_143851fa8 = 0;
    if (capacity.raw >= 0) {
        reinterpret_cast<Heap_142bffb00*>(DAT_14382a4d0)->Free(DAT_143851fa0, capacity.bits.count * sizeof(Element_142bffb00));
    }
    DAT_143851fa0 = 0;
    DAT_143851fac.raw = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_142bffb00

// @f4 0x142bffb60
namespace f4m_142bffb60 {
struct RegistryEntry;

struct EntryAllocation
{
    uint8_t* data;
    size_t capacity;
};

extern EntryAllocation DAT_146542cd0;
extern uint32_t DAT_146542ce0;

void FUN_141d78900(RegistryEntry* entry);
void FUN_141b111f0(EntryAllocation* allocation);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(EntryAllocation* allocation);

void FUN_142bffb60()
{
    uint8_t* entry = DAT_146542cd0.data;
    if (entry)
    {
        uint32_t count = DAT_146542ce0;
        if (count)
        {
            size_t remaining = count;
            const size_t entrySize = 0xa8;
            do
            {
                FUN_141d78900(reinterpret_cast<RegistryEntry*>(entry));
                entry += entrySize;
            }
            while (--remaining);
        }
        FUN_141b111f0(&DAT_146542cd0);
        DAT_146542ce0 = 0;
    }
    FUN_141b10fc0(&DAT_146542ce0);
    return FUN_141b11250(&DAT_146542cd0);
}
}   // namespace f4m_142bffb60

// @f4 0x142bffbd0
namespace f4m_142bffbd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_146542c80;
extern void* DAT_146542c70;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142bffbd0()
{
    Object* value13 = (Object*)DAT_146542c70;
    if (DAT_146542c70 != 0)
    {
        Object* value12 = (Object*)DAT_146542c70;
        if (DAT_146542c80 != 0)
        {
            void* value = DAT_146542c70;
            int value2 = DAT_146542c80;
            unsigned __int64 cur = (unsigned int)value2;
            Object* cur2 = (Object*)value;
            Object2* value11;
            do
            {
                value11 = (Object2*)cur2->m0;
                if (cur2->m0 != 0)
                {
                    Object2* value10 = (Object2*)cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value5 = cur2->m0;
                        int value6 = cur2->m10;
                        Object2* cur3 = (Object2*)value5;
                        unsigned __int64 cur4 = (unsigned int)value6;
                        do
                        {
                            if (cur3->m0 != 0)
                            {
                                Object3* value9 = cur3->m0;
                                long count0 = _InterlockedDecrement((long*)&cur3->m0->m8);
                                if (count0 == 0)
                                {
                                    value9->vf1();
                                }
                            }
                            cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value10 = cur3;
                    }
                    FUN_141b111f0(cur2);
                    cur2->m10 = 0;
                    value11 = value10;
                }
                FUN_141b10fc0((uint8_t*)cur2 + 0x10);
                FUN_141b11250(cur2);
                cur = cur - 1;
                cur2 = (Object*)((uint8_t*)cur2 + 0x18);
            } while ((cur) != 0);
            value12 = cur2;
        }
        FUN_141b111f0(&DAT_146542c70);
        DAT_146542c80 = 0;
        value13 = value12;
    }
    FUN_141b10fc0(&DAT_146542c80);
    FUN_141b11250(&DAT_146542c70);
}
}   // namespace f4m_142bffbd0

// @f4 0x142bffcb0
namespace f4m_142bffcb0 {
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
extern void* DAT_143851f58;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at DAT_143851f58)
void DestroyINISetting_bDebugMultithreaded_HAVOK()
{
	DAT_143851f58 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143851f58));
	FUN_141c91ef0(&DAT_143851f58);
}
}   // namespace f4m_142bffcb0

// @f4 0x142bffcf0
namespace f4m_142bffcf0 {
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
extern void* DAT_143851f88;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at DAT_143851f88)
void DestroyINISetting_bEnableContactCaching_HAVOK()
{
	DAT_143851f88 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143851f88));
	FUN_141c91ef0(&DAT_143851f88);
}
}   // namespace f4m_142bffcf0

// @f4 0x142bffd30
namespace f4m_142bffd30 {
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
extern void* DAT_143851f40;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bEnableThreadSafetyChecks:HAVOK" (the key of the setting at DAT_143851f40)
void DestroyINISetting_bEnableThreadSafetyChecks_HAVOK()
{
	DAT_143851f40 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143851f40));
	FUN_141c91ef0(&DAT_143851f40);
}
}   // namespace f4m_142bffd30

// @f4 0x142bffd70
namespace f4m_142bffd70 {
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
extern void* DAT_143851f70;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at DAT_143851f70)
void DestroyINISetting_bUseWorldLock_HAVOK()
{
	DAT_143851f70 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143851f70));
	FUN_141c91ef0(&DAT_143851f70);
}
}   // namespace f4m_142bffd70

// @f4 0x142bffe70
namespace f4m_142bffe70 {
class RefObject_142bffe70 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142bffe70* DAT_146542c68;

// Releases the reference held at 0x146542c68 and clears it.
void FUN_142bffe70()
{
    if (DAT_146542c68) {
        DAT_146542c68->RemoveReference();
    }
    DAT_146542c68 = 0;
}
}   // namespace f4m_142bffe70

// @f4 0x142bffed0
namespace f4m_142bffed0 {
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
extern void* DAT_143851fb0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at DAT_143851fb0)
void DestroyINISetting_uNumSimSettleSteps_Cloth()
{
	DAT_143851fb0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143851fb0));
	FUN_141c91ef0(&DAT_143851fb0);
}
}   // namespace f4m_142bffed0

// @f4 0x142bfff10
namespace f4m_142bfff10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146543dc0;
void FUN_141b41e60(void *object);

void FUN_142bfff10() { FUN_141b41e60(&DAT_146543dc0); }
}   // namespace f4m_142bfff10

// @f4 0x142bfff20
namespace f4m_142bfff20 {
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
extern void* DAT_1438532e8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at DAT_1438532e8)
void DestroyINISetting_bUseCharacterRB_HAVOK()
{
	DAT_1438532e8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438532e8));
	FUN_141c91ef0(&DAT_1438532e8);
}
}   // namespace f4m_142bfff20

// @f4 0x142bfff60
namespace f4m_142bfff60 {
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
extern void* DAT_1438532d0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fCharControllerWarpDistSqr:HAVOK" (the key of the setting at DAT_1438532d0)
void DestroyINISetting_fCharControllerWarpDistSqr_HAVOK()
{
	DAT_1438532d0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438532d0));
	FUN_141c91ef0(&DAT_1438532d0);
}
}   // namespace f4m_142bfff60

// @f4 0x142bfffa0
namespace f4m_142bfffa0 {
class RefObject_142bfffa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142bfffa0* DAT_146543e10;

// Releases the reference held at 0x146543e10 and clears it.
void FUN_142bfffa0()
{
    if (DAT_146543e10) {
        DAT_146543e10->RemoveReference();
    }
    DAT_146543e10 = 0;
}
}   // namespace f4m_142bfffa0
