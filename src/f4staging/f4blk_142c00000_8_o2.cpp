// src/f4staging/f4blk_142c00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142c08000
namespace f4m_142c08000 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146721918;
void FUN_1427d00f0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c08000()
{
    if (DAT_146721918.heap.data) {
        FUN_1427d00f0(&DAT_146721918, 0, DAT_146721918.base.size);
        DAT_146721918.heap.Deallocate();
        DAT_146721918.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146721918.base);
    FUN_141b11250(&DAT_146721918.heap);
}
}   // namespace f4m_142c08000

// @f4 0x142c08530
namespace f4m_142c08530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146721930;
void FUN_141b41e60(void *object);

void FUN_142c08530() { FUN_141b41e60(&DAT_146721930); }
}   // namespace f4m_142c08530

// @f4 0x142c08550
namespace f4m_142c08550 {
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
extern void* DAT_1438c4e80;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fLODMultTrees:LOD" (the key of the setting at DAT_1438c4e80)
void DestroyINISetting_fLODMultTrees_LOD()
{
	DAT_1438c4e80 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c4e80));
	FUN_141c91ef0(&DAT_1438c4e80);
}
}   // namespace f4m_142c08550

// @f4 0x142c08590
namespace f4m_142c08590 {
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
extern void* DAT_1438c4e98;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iFadeNodeMinNearDistance:LOD" (the key of the setting at DAT_1438c4e98)
void DestroyINISetting_iFadeNodeMinNearDistance_LOD()
{
	DAT_1438c4e98 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c4e98));
	FUN_141c91ef0(&DAT_1438c4e98);
}
}   // namespace f4m_142c08590

// @f4 0x142c085d0
namespace f4m_142c085d0 {
struct RefObject_142c085d0
{
    virtual ~RefObject_142c085d0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c085d0* DAT_146721a20;

void FUN_142c085d0()
{
    RefObject_142c085d0* object = DAT_146721a20;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c085d0

// @f4 0x142c085f0
namespace f4m_142c085f0 {
struct RefObject_142c085f0
{
    virtual ~RefObject_142c085f0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c085f0* DAT_146721a28;

void FUN_142c085f0()
{
    RefObject_142c085f0* object = DAT_146721a28;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c085f0

// @f4 0x142c08610
namespace f4m_142c08610 {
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
extern void* DAT_1438c4fb8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bMeshLODRenderAllLevels:LOD" (the key of the setting at DAT_1438c4fb8)
void DestroyINISetting_bMeshLODRenderAllLevels_LOD()
{
	DAT_1438c4fb8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c4fb8));
	FUN_141c91ef0(&DAT_1438c4fb8);
}
}   // namespace f4m_142c08610

// @f4 0x142c08790
namespace f4m_142c08790 {
// src: CommonLibF4 (RE::Setting / RE::SettingCollection)
class Setting
{
public:
    virtual ~Setting();
};

// src: CommonLibF4 (RE::SettingCollection: destructor, Add, Remove)
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

// src: PDB 1.10.155 (Setting: vtable, data, name)
struct SettingStorage
{
    const void* __vftable;  // 00
    uint64_t data;          // 08
    const char* name;       // 10
};

// src: PDB 1.10.155 (fMeshLODFadeTimeDefault, a SettingT<INISettingCollection>)
extern SettingStorage DAT_1438c4f88;
// src: PDB 1.10.155 (SettingT<INISettingCollection>::`vftable')
extern const unsigned char DAT_142c4a930[];
// src: PDB 1.10.155 (SettingT<INISettingCollection>::pCollection)
extern SettingCollection* DAT_145edb528;

extern void FUN_140024120();                     // SettingT<INISettingCollection>::InitCollection
extern void FUN_141c91ef0(Setting* setting);     // Setting::~Setting

// src: PDB 1.10.155
// BSFadeNode::`dynamic atexit destructor for 'fMeshLODFadeTimeDefault''
void FUN_142c08790()
{
    DAT_1438c4f88.__vftable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c4f88));
    FUN_141c91ef0(reinterpret_cast<Setting*>(&DAT_1438c4f88));
}
}   // namespace f4m_142c08790

// @f4 0x142c08990
namespace f4m_142c08990 {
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
extern void* DAT_1438c5050;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fLeafAnimDampenDistEnd:Display" (the key of the setting at DAT_1438c5050)
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display()
{
	DAT_1438c5050 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_1438c5050));
	FUN_141c91ef0(&DAT_1438c5050);
}
}   // namespace f4m_142c08990

// @f4 0x142c089d0
namespace f4m_142c089d0 {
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
extern void* DAT_1438c5038;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fLeafAnimDampenDistStart:Display" (the key of the setting at DAT_1438c5038)
void DestroyINIPrefSetting_fLeafAnimDampenDistStart_Display()
{
	DAT_1438c5038 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_1438c5038));
	FUN_141c91ef0(&DAT_1438c5038);
}
}   // namespace f4m_142c089d0

// @f4 0x142c08a10
namespace f4m_142c08a10 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146721b58;
void FUN_1427d9260(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c08a10()
{
    if (DAT_146721b58.heap.data) {
        FUN_1427d9260(&DAT_146721b58, 0, DAT_146721b58.base.size);
        DAT_146721b58.heap.Deallocate();
        DAT_146721b58.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146721b58.base);
    FUN_141b11250(&DAT_146721b58.heap);
}
}   // namespace f4m_142c08a10

// @f4 0x142c08a70
namespace f4m_142c08a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c50d0;
void FUN_1427d84a0(void *object);

void FUN_142c08a70() { FUN_1427d84a0(&DAT_1438c50d0); }
}   // namespace f4m_142c08a70

// @f4 0x142c08a80
namespace f4m_142c08a80 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_146721b50;
extern void* DAT_146721b40;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142c08a80()
{
    Object* value7 = (Object*)DAT_146721b40;
    if (DAT_146721b40 != 0)
    {
        Object* value6 = (Object*)DAT_146721b40;
        if (DAT_146721b50 != 0)
        {
            void* value = DAT_146721b40;
            int value2 = DAT_146721b50;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_146721b40);
        DAT_146721b50 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_146721b50);
    FUN_141b11250(&DAT_146721b40);
}
}   // namespace f4m_142c08a80

// @f4 0x142c08b00
namespace f4m_142c08b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c08b00()
{
}
}   // namespace f4m_142c08b00

// @f4 0x142c08b10
namespace f4m_142c08b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c5110;
void FUN_1427d83d0(void *object);

void FUN_142c08b10() { FUN_1427d83d0(&DAT_1438c5110); }
}   // namespace f4m_142c08b10

// @f4 0x142c08b20
namespace f4m_142c08b20 {
extern "C" void* DAT_146721d28;
extern "C" void* DAT_146721bd8;

extern "C" void FUN_142c08b20()
{
    void* p = DAT_146721d28;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    void* q = DAT_146721bd8;
    if (q != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(q) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtable[1])(q);
        }
    }
}
}   // namespace f4m_142c08b20

// @f4 0x142c08b70
namespace f4m_142c08b70 {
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

// A static array of thirteen reference-counted pointers; FUN_142c08b70 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_146721f60[13];

void FUN_142c08b70()
{
	NiPointer<NiRefObject>* element = DAT_146721f60 + 13;
	for (int count = 12; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142c08b70

// @f4 0x142c08bc0
namespace f4m_142c08bc0 {
struct RefObject_142c08bc0
{
    virtual ~RefObject_142c08bc0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c08bc0* DAT_146721fc8;

void FUN_142c08bc0()
{
    RefObject_142c08bc0* object = DAT_146721fc8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c08bc0

// @f4 0x142c08d60
namespace f4m_142c08d60 {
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
extern void* DAT_1438c5168;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iTrilinearThreshold:Display" (the key of the setting at DAT_1438c5168)
void DestroyINISetting_iTrilinearThreshold_Display()
{
	DAT_1438c5168 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c5168));
	FUN_141c91ef0(&DAT_1438c5168);
}
}   // namespace f4m_142c08d60

// @f4 0x142c08df0
namespace f4m_142c08df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c78a8;
void FUN_141ade320(void *object);

void FUN_142c08df0() { FUN_141ade320(&DAT_1438c78a8); }
}   // namespace f4m_142c08df0

// @f4 0x142c08e00
namespace f4m_142c08e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c78d8;
void FUN_14280c3e0(void *object);

void FUN_142c08e00() { FUN_14280c3e0(&DAT_1438c78d8); }
}   // namespace f4m_142c08e00

// @f4 0x142c08e10
namespace f4m_142c08e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c7908;
void FUN_14280c4a0(void *object);

void FUN_142c08e10() { FUN_14280c4a0(&DAT_1438c7908); }
}   // namespace f4m_142c08e10

// @f4 0x142c08e20
namespace f4m_142c08e20 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1467222a8;
void FUN_140035cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c08e20()
{
    if (DAT_1467222a8.heap.data) {
        FUN_140035cb0(&DAT_1467222a8, 0, DAT_1467222a8.base.size);
        DAT_1467222a8.heap.Deallocate();
        DAT_1467222a8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1467222a8.base);
    FUN_141b11250(&DAT_1467222a8.heap);
}
}   // namespace f4m_142c08e20

// @f4 0x142c08e80
namespace f4m_142c08e80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1467222d8;
void FUN_140035cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c08e80()
{
    if (DAT_1467222d8.heap.data) {
        FUN_140035cb0(&DAT_1467222d8, 0, DAT_1467222d8.base.size);
        DAT_1467222d8.heap.Deallocate();
        DAT_1467222d8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1467222d8.base);
    FUN_141b11250(&DAT_1467222d8.heap);
}
}   // namespace f4m_142c08e80

// @f4 0x142c08ee0
namespace f4m_142c08ee0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_1467222c0;
void FUN_140035cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c08ee0()
{
    if (DAT_1467222c0.heap.data) {
        FUN_140035cb0(&DAT_1467222c0, 0, DAT_1467222c0.base.size);
        DAT_1467222c0.heap.Deallocate();
        DAT_1467222c0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1467222c0.base);
    FUN_141b11250(&DAT_1467222c0.heap);
}
}   // namespace f4m_142c08ee0

// @f4 0x142c08f40
namespace f4m_142c08f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c7938;
void FUN_1400ab2d0(void *object);

void FUN_142c08f40() { FUN_1400ab2d0(&DAT_1438c7938); }
}   // namespace f4m_142c08f40

// @f4 0x142c08f50
namespace f4m_142c08f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c7968;
void FUN_1427b3d50(void *object);

void FUN_142c08f50() { FUN_1427b3d50(&DAT_1438c7968); }
}   // namespace f4m_142c08f50

// @f4 0x142c08f60
namespace f4m_142c08f60 {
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
extern void* DAT_1438c7888;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUsePreCulledObjects:Display" (the key of the setting at DAT_1438c7888)
void DestroyINISetting_bUsePreCulledObjects_Display()
{
	DAT_1438c7888 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c7888));
	FUN_141c91ef0(&DAT_1438c7888);
}
}   // namespace f4m_142c08f60

// @f4 0x142c08fa0
namespace f4m_142c08fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c08fa0()
{
}
}   // namespace f4m_142c08fa0

// @f4 0x142c08ff0
namespace f4m_142c08ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146722320;
void FUN_141cf08a0(void *object);

void FUN_142c08ff0() { FUN_141cf08a0(&DAT_146722320); }
}   // namespace f4m_142c08ff0
