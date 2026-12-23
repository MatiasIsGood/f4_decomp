// src/f4staging/f4blk_142bf0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bfd020
namespace f4m_142bfd020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143843ce8;
void FUN_141b042b0(void *object);

void FUN_142bfd020() { FUN_141b042b0(&DAT_143843ce8); }
}   // namespace f4m_142bfd020

// @f4 0x142bfd030
namespace f4m_142bfd030 {
extern "C" void* DAT_142e0a208;
extern "C" void FUN_141b00fbc(void* self);
extern "C" uint8_t DAT_145b59760;

extern "C" void FUN_142bfd030()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(&DAT_145b59760);
    int count = 7;
    do {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &DAT_142e0a208;
        FUN_141b00fbc(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bfd030

// @f4 0x142bfd080
namespace f4m_142bfd080 {
struct Object_142bfd080
{
    void* vtable;          
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    uint64_t unk28;        
    uint64_t unk30;        
    uint64_t unk38;        
    uint64_t unk40;        
    uint64_t unk48;        
};

extern "C" {
    extern Object_142bfd080 DAT_145b0dc50;
    extern void* DAT_142e0a208;
}
void FUN_141b00fbc(void*);

void FUN_142bfd080()
{
    Object_142bfd080* object = &DAT_145b0dc50;
    int count = 0xf;
    void* vtable = &DAT_142e0a208;
    do {
        --object;
        object->vtable = vtable;
        FUN_141b00fbc((void*)object);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bfd080

// @f4 0x142bfd0e0
namespace f4m_142bfd0e0 {
extern "C" {
extern uint8_t DAT_145b0e4e0;
extern void* DAT_142e0a208;
}

void FUN_141b00fbc(void* object);

struct WrapperObject_142bfd0e0
{
    void* vtable;                    
};

void FUN_142bfd0e0()
{
    char* cursor = (char*)&DAT_145b0e4e0;
    int i = 15;
    void* vtable = &DAT_142e0a208;
    do {
        cursor -= 0x88;
        ((WrapperObject_142bfd0e0*)cursor)->vtable = vtable;
        FUN_141b00fbc(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bfd0e0

// @f4 0x142bfd130
namespace f4m_142bfd130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b59760;
void FUN_141b41e60(void *object);

void FUN_142bfd130() { FUN_141b41e60(&DAT_145b59760); }
}   // namespace f4m_142bfd130

// @f4 0x142bfd140
namespace f4m_142bfd140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b59768;
void FUN_141b41e60(void *object);

void FUN_142bfd140() { FUN_141b41e60(&DAT_145b59768); }
}   // namespace f4m_142bfd140

// @f4 0x142bfd150
namespace f4m_142bfd150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b597f0;
void FUN_141b41e60(void *object);

void FUN_142bfd150() { FUN_141b41e60(&DAT_145b597f0); }
}   // namespace f4m_142bfd150

// @f4 0x142bfd390
namespace f4m_142bfd390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5ae30;
void FUN_141b0f940(void *object);

void FUN_142bfd390() { FUN_141b0f940(&DAT_145b5ae30); }
}   // namespace f4m_142bfd390

// @f4 0x142bfd3a0
namespace f4m_142bfd3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5bb70;
void FUN_141b16330(void *object);

void FUN_142bfd3a0() { FUN_141b16330(&DAT_145b5bb70); }
}   // namespace f4m_142bfd3a0

// @f4 0x142bfd3b0
namespace f4m_142bfd3b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e0afb8;
extern void* DAT_143845988;

void FUN_142bfd3b0()
{
    DAT_143845988 = &DAT_142e0afb8;
}
}   // namespace f4m_142bfd3b0

// @f4 0x142bfd3c0
namespace f4m_142bfd3c0 {
struct Record_142bfd3c0 { unsigned char unknown[8]; volatile long refs; };
extern Record_142bfd3c0* DAT_145b5bbf8;

void FUN_142bfd3c0()
{
    Record_142bfd3c0* object = DAT_145b5bbf8;
    if (object)
        _InterlockedDecrement(&object->refs);
}
}   // namespace f4m_142bfd3c0

// @f4 0x142bfd3e0
namespace f4m_142bfd3e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfd3e0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfd3e0

// @f4 0x142bfd3f0
namespace f4m_142bfd3f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfd3f0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfd3f0

// @f4 0x142bfd400
namespace f4m_142bfd400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfd400()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfd400

// @f4 0x142bfd410
namespace f4m_142bfd410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5bda8;
void FUN_141b41e60(void *object);

void FUN_142bfd410() { FUN_141b41e60(&DAT_145b5bda8); }
}   // namespace f4m_142bfd410

// @f4 0x142bfd420
namespace f4m_142bfd420 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5bdf0;
void FUN_141b273b0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfd420()
{
    if (DAT_145b5bdf0.heap.data) {
        FUN_141b273b0(&DAT_145b5bdf0, 0, DAT_145b5bdf0.base.size);
        DAT_145b5bdf0.heap.Deallocate();
        DAT_145b5bdf0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b5bdf0.base);
    FUN_141b11250(&DAT_145b5bdf0.heap);
}
}   // namespace f4m_142bfd420

// @f4 0x142bfd480
namespace f4m_142bfd480 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5bdc0;
void FUN_141b273c0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfd480()
{
    if (DAT_145b5bdc0.heap.data) {
        FUN_141b273c0(&DAT_145b5bdc0, 0, DAT_145b5bdc0.base.size);
        DAT_145b5bdc0.heap.Deallocate();
        DAT_145b5bdc0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b5bdc0.base);
    FUN_141b11250(&DAT_145b5bdc0.heap);
}
}   // namespace f4m_142bfd480

// @f4 0x142bfd4e0
namespace f4m_142bfd4e0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5be20;
void FUN_141b273d0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfd4e0()
{
    if (DAT_145b5be20.heap.data) {
        FUN_141b273d0(&DAT_145b5be20, 0, DAT_145b5be20.base.size);
        DAT_145b5be20.heap.Deallocate();
        DAT_145b5be20.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b5be20.base);
    FUN_141b11250(&DAT_145b5be20.heap);
}
}   // namespace f4m_142bfd4e0

// @f4 0x142bfd540
namespace f4m_142bfd540 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5be08;
void FUN_141b273b0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfd540()
{
    if (DAT_145b5be08.heap.data) {
        FUN_141b273b0(&DAT_145b5be08, 0, DAT_145b5be08.base.size);
        DAT_145b5be08.heap.Deallocate();
        DAT_145b5be08.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b5be08.base);
    FUN_141b11250(&DAT_145b5be08.heap);
}
}   // namespace f4m_142bfd540

// @f4 0x142bfd5a0
namespace f4m_142bfd5a0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5bdd8;
void FUN_141b273c0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfd5a0()
{
    if (DAT_145b5bdd8.heap.data) {
        FUN_141b273c0(&DAT_145b5bdd8, 0, DAT_145b5bdd8.base.size);
        DAT_145b5bdd8.heap.Deallocate();
        DAT_145b5bdd8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b5bdd8.base);
    FUN_141b11250(&DAT_145b5bdd8.heap);
}
}   // namespace f4m_142bfd5a0

// @f4 0x142bfd600
namespace f4m_142bfd600 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b5be38;
void FUN_141b273d0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfd600()
{
    if (DAT_145b5be38.heap.data) {
        FUN_141b273d0(&DAT_145b5be38, 0, DAT_145b5be38.base.size);
        DAT_145b5be38.heap.Deallocate();
        DAT_145b5be38.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b5be38.base);
    FUN_141b11250(&DAT_145b5be38.heap);
}
}   // namespace f4m_142bfd600

// @f4 0x142bfd660
namespace f4m_142bfd660 {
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
extern void* DAT_143846308;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fBigVibrationFactor:Controls" (the key of the setting at DAT_143846308)
void DestroyINISetting_fBigVibrationFactor_Controls()
{
	DAT_143846308 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143846308));
	FUN_141c91ef0(&DAT_143846308);
}
}   // namespace f4m_142bfd660

// @f4 0x142bfd6a0
namespace f4m_142bfd6a0 {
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
extern void* DAT_1438462f0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSmallVibrationFactor:Controls" (the key of the setting at DAT_1438462f0)
void DestroyINISetting_fSmallVibrationFactor_Controls()
{
	DAT_1438462f0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438462f0));
	FUN_141c91ef0(&DAT_1438462f0);
}
}   // namespace f4m_142bfd6a0

// @f4 0x142bfd6e0
namespace f4m_142bfd6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5be60;
void FUN_141b41e60(void *object);

void FUN_142bfd6e0() { FUN_141b41e60(&DAT_145b5be60); }
}   // namespace f4m_142bfd6e0

// @f4 0x142bfd6f0
namespace f4m_142bfd6f0 {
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
extern void* DAT_143846320;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sControlsRemapFile" (the key of the setting at DAT_143846320)
void DestroyINISetting_sControlsRemapFile()
{
	DAT_143846320 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143846320));
	FUN_141c91ef0(&DAT_143846320);
}
}   // namespace f4m_142bfd6f0

// @f4 0x142bfd9f0
namespace f4m_142bfd9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5cd80;
void FUN_141b41e60(void *object);

void FUN_142bfd9f0() { FUN_141b41e60(&DAT_145b5cd80); }
}   // namespace f4m_142bfd9f0

// @f4 0x142bfda00
namespace f4m_142bfda00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5cd78;
void FUN_141b41e60(void *object);

void FUN_142bfda00() { FUN_141b41e60(&DAT_145b5cd78); }
}   // namespace f4m_142bfda00

// @f4 0x142bfdcc0
namespace f4m_142bfdcc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfdcc0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfdcc0

// @f4 0x142bfdcd0
namespace f4m_142bfdcd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfdcd0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfdcd0

// @f4 0x142bfdce0
namespace f4m_142bfdce0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfdce0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfdce0

// @f4 0x142bfdcf0
namespace f4m_142bfdcf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfdcf0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfdcf0

// @f4 0x142bfdd00
namespace f4m_142bfdd00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfdd00()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfdd00

// @f4 0x142bfdd10
namespace f4m_142bfdd10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfdd10()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfdd10

// @f4 0x142bfdd20
namespace f4m_142bfdd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b67558;
void FUN_141b42fd0(void *object);

void FUN_142bfdd20() { FUN_141b42fd0(&DAT_145b67558); }
}   // namespace f4m_142bfdd20

// @f4 0x142bfdd30
namespace f4m_142bfdd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b67568;
void FUN_141b42fd0(void *object);

void FUN_142bfdd30() { FUN_141b42fd0(&DAT_145b67568); }
}   // namespace f4m_142bfdd30

// @f4 0x142bfdd40
namespace f4m_142bfdd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b67580;
void FUN_141b45160(void *object);

void FUN_142bfdd40() { FUN_141b45160(&DAT_145b67580); }
}   // namespace f4m_142bfdd40

// @f4 0x142bfdd50
namespace f4m_142bfdd50 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145be7da0;

void FUN_142bfdd50()
{
    DeleteCriticalSection(&DAT_145be7da0);
}
}   // namespace f4m_142bfdd50

// @f4 0x142bfdd60
namespace f4m_142bfdd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145be7dc8;
void FUN_141b41e60(void *object);

void FUN_142bfdd60() { FUN_141b41e60(&DAT_145be7dc8); }
}   // namespace f4m_142bfdd60

// @f4 0x142bfdd70
namespace f4m_142bfdd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145be7de0;
void FUN_141b4a560(void *object);

void FUN_142bfdd70() { FUN_141b4a560(&DAT_145be7de0); }
}   // namespace f4m_142bfdd70

// @f4 0x142bfdd80
namespace f4m_142bfdd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145be80b0;
void FUN_141b52eb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfdd80()
{
    if (DAT_145be80b0.heap.data) {
        FUN_141b52eb0(&DAT_145be80b0, 0, DAT_145be80b0.base.size);
        DAT_145be80b0.heap.Deallocate();
        DAT_145be80b0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145be80b0.base);
    FUN_141b11250(&DAT_145be80b0.heap);
}
}   // namespace f4m_142bfdd80

// @f4 0x142bfdde0
namespace f4m_142bfdde0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* DAT_145bfcfd0;

void FUN_142bfdde0()
{
    CloseHandle(DAT_145bfcfd0);
}
}   // namespace f4m_142bfdde0

// @f4 0x142bfddf0
namespace f4m_142bfddf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfddf0()
{
}
}   // namespace f4m_142bfddf0

// @f4 0x142bfde00
namespace f4m_142bfde00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfde00()
{
}
}   // namespace f4m_142bfde00

// @f4 0x142bfde10
namespace f4m_142bfde10 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* DAT_145c010c0;

void FUN_142bfde10()
{
    CloseHandle(DAT_145c010c0);
}
}   // namespace f4m_142bfde10

// @f4 0x142bfde20
namespace f4m_142bfde20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfde20()
{
}
}   // namespace f4m_142bfde20

// @f4 0x142bfde30
namespace f4m_142bfde30 {
struct Element_142bfde30 {
    char data[0xa78];
};
extern Element_142bfde30 DAT_145be80d0[32];
void FUN_141b159c0(Element_142bfde30* element);  // destroys one element

// Destroys the 32 elements of the global array at 0x145be80d0 at exit, last first.
void FUN_142bfde30()
{
    Element_142bfde30* element = DAT_145be80d0 + 32;
    int count = 31;
    do {
        --element;
        FUN_141b159c0(element);
    } while (--count >= 0);
}
}   // namespace f4m_142bfde30

// @f4 0x142bfdea0
namespace f4m_142bfdea0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// The part of the element type that lies before its reference count: its own vtable and 0x1a8 bytes of fields not
// read here.
class OwnerHead
{
public:
	virtual ~OwnerHead();

	uint64_t unk008, unk010, unk018, unk020, unk028, unk030;  // 008-037
	uint64_t unk038, unk040, unk048, unk050, unk058, unk060;  // 038-067
	uint64_t unk068, unk070, unk078, unk080, unk088, unk090;  // 068-097
	uint64_t unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 098-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0;  // 0C8-0F7
	uint64_t unk0F8, unk100, unk108, unk110, unk118, unk120;  // 0F8-127
	uint64_t unk128, unk130, unk138, unk140, unk148, unk150;  // 128-157
	uint64_t unk158, unk160, unk168, unk170, unk178, unk180;  // 158-187
	uint64_t unk188, unk190, unk198, unk1A0, unk1A8;  // 188-1AF
};

// The element type: the reference-counted base sits at +0x1b0, after OwnerHead.
class Owner : public OwnerHead, public NiRefObject
{
};

// A static array of 18 reference-counted pointers to Owner; FUN_142bfdea0 is its atexit destructor.
extern NiPointer<Owner> DAT_145c05310[18];

void FUN_142bfdea0()
{
	NiPointer<Owner>* element = DAT_145c05310 + 18;
	for (int count = 17; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bfdea0

// @f4 0x142bfdef0
namespace f4m_142bfdef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c053b0;
void FUN_141b6bc90(void *object);

void FUN_142bfdef0() { FUN_141b6bc90(&DAT_145c053b0); }
}   // namespace f4m_142bfdef0

// @f4 0x142bfdf00
namespace f4m_142bfdf00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfdf00()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfdf00

// @f4 0x142bfdf10
namespace f4m_142bfdf10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfdf10()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfdf10

// @f4 0x142bfdf20
namespace f4m_142bfdf20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfdf20()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfdf20

// @f4 0x142bfdf30
namespace f4m_142bfdf30 {
namespace BSResource {

// A place that resource files are read from.
class Location
{
public:
    virtual ~Location()
    {
        if (mounted)
            Unmount();
    }
    virtual unsigned int DoMount();
    virtual void DoUnmount();
    // nine more slots follow

    void Unmount() { DoUnmount(); }

    bool mounted;               // 0x8
};

namespace {
// The root location: hands requests on to the registered locations.
class LocationTree : public Location
{
public:
    virtual ~LocationTree() {}

    Location* pFirst;           // 0x10
    Location* pLast;            // 0x18
};
}

}
extern BSResource::LocationTree DAT_145c07e90;

// Exit-time destructor of the root location in BSResource::GetLocationRoot.
void FUN_142bfdf30()
{
    DAT_145c07e90.LocationTree::~LocationTree();
}
}   // namespace f4m_142bfdf30

// @f4 0x142bfdf60
namespace f4m_142bfdf60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c08c88;
void FUN_141b41e60(void *object);

void FUN_142bfdf60() { FUN_141b41e60(&DAT_145c08c88); }
}   // namespace f4m_142bfdf60

// @f4 0x142bfdf70
namespace f4m_142bfdf70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c08c90;
void FUN_141b8b760(void *object);

void FUN_142bfdf70() { FUN_141b8b760(&DAT_145c08c90); }
}   // namespace f4m_142bfdf70

// @f4 0x142bfdfb0
namespace f4m_142bfdfb0 {
struct RefObject_142bfdfb0
{
    virtual ~RefObject_142bfdfb0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfdfb0* DAT_145c08ed0;

void FUN_142bfdfb0()
{
    RefObject_142bfdfb0* object = DAT_145c08ed0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfdfb0

// @f4 0x142bfdfd0
namespace f4m_142bfdfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c08ef8;
void FUN_141b41e60(void *object);

void FUN_142bfdfd0() { FUN_141b41e60(&DAT_145c08ef8); }
}   // namespace f4m_142bfdfd0

// @f4 0x142bfdfe0
namespace f4m_142bfdfe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145c08f00;
void FUN_141b41e60(void *object);

void FUN_142bfdfe0() { FUN_141b41e60(&DAT_145c08f00); }
}   // namespace f4m_142bfdfe0
