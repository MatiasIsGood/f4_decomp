// src/f4staging/f4blk_142c00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142c0a210
namespace f4m_142c0a210 {
struct RefObject_142c0a210
{
    virtual ~RefObject_142c0a210();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c0a210* DAT_146723b90;

void FUN_142c0a210()
{
    RefObject_142c0a210* object = DAT_146723b90;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c0a210

// @f4 0x142c0a230
namespace f4m_142c0a230 {
struct RefObject_142c0a230
{
    virtual ~RefObject_142c0a230();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c0a230* DAT_146723b98;

void FUN_142c0a230()
{
    RefObject_142c0a230* object = DAT_146723b98;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c0a230

// @f4 0x142c0a250
namespace f4m_142c0a250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723ba0;
void FUN_141b41e60(void *object);

void FUN_142c0a250() { FUN_141b41e60(&DAT_146723ba0); }
}   // namespace f4m_142c0a250

// @f4 0x142c0a260
namespace f4m_142c0a260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c9838;
void FUN_1428cd910(void *object);

void FUN_142c0a260() { FUN_1428cd910(&DAT_1438c9838); }
}   // namespace f4m_142c0a260

// @f4 0x142c0a2c0
namespace f4m_142c0a2c0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146723bc8;
void FUN_1400b28c0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c0a2c0()
{
    if (DAT_146723bc8.heap.data) {
        FUN_1400b28c0(&DAT_146723bc8, 0, DAT_146723bc8.base.size);
        DAT_146723bc8.heap.Deallocate();
        DAT_146723bc8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146723bc8.base);
    FUN_141b11250(&DAT_146723bc8.heap);
}
}   // namespace f4m_142c0a2c0

// @f4 0x142c0a420
namespace f4m_142c0a420 {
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
extern void* DAT_1438c99a0;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iDirShadowSplits:Display" (the key of the setting at DAT_1438c99a0)
void DestroyINIPrefSetting_iDirShadowSplits_Display()
{
	DAT_1438c99a0 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_1438c99a0));
	FUN_141c91ef0(&DAT_1438c99a0);
}
}   // namespace f4m_142c0a420

// @f4 0x142c0a460
namespace f4m_142c0a460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c9a00;
void FUN_1428700b0(void *object);

void FUN_142c0a460() { FUN_1428700b0(&DAT_1438c9a00); }
}   // namespace f4m_142c0a460

// @f4 0x142c0a470
namespace f4m_142c0a470 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* DAT_146732700;

void FUN_142c0a470()
{
    CloseHandle(DAT_146732700);
}
}   // namespace f4m_142c0a470

// @f4 0x142c0a480
namespace f4m_142c0a480 {
struct QueuePage;
struct QueuePagePool;

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** nextLink;
    QueuePage* lastPage;
    QueuePagePool* pagePool;
    void* writeCursor;
    void* readCursor;
    uint32_t count;
};

struct ArrayStorage
{
    void* entries;
    size_t capacity;
};

void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    template<void (*Erase)(Array*, uint32_t, uint32_t)>
    void Dispose()
    {
        if (storage.entries)
        {
            Erase(this, 0, count);
            FUN_141b111f0(&storage);
            count = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(&storage);
    }
};

void FUN_142870660(Array* array, uint32_t first, uint32_t count);
void FUN_142870680(Array* array, uint32_t first, uint32_t count);
void FUN_14286fe90(PagedQueue* queue);
void FUN_14286ff90(PagedQueue* queue);

struct QueueGroup
{
    PagedQueue wideRecords;
    PagedQueue narrowRecords;
    Array pending;
    Array completed;
};

static const int32_t queueGroupCount = 3;
extern QueueGroup DAT_146732730[queueGroupCount];

void FUN_142c0a480()
{
    int32_t remaining = queueGroupCount - 1;
    QueueGroup* group = DAT_146732730 + queueGroupCount;
    do
    {
        --group;
        group->completed.Dispose<FUN_142870680>();
        group->pending.Dispose<FUN_142870660>();
        FUN_14286ff90(&group->narrowRecords);
        FUN_14286fe90(&group->wideRecords);
    } while (--remaining >= 0);
}
}   // namespace f4m_142c0a480

// @f4 0x142c0a540
namespace f4m_142c0a540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1467326f8;
void FUN_141b41e60(void *object);

void FUN_142c0a540() { FUN_141b41e60(&DAT_1467326f8); }
}   // namespace f4m_142c0a540

// @f4 0x142c0a550
namespace f4m_142c0a550 {
extern int DAT_146732728;
extern unsigned char DAT_146732710[];
extern void* DAT_146732718;
void FUN_141b10fc0(void*);
void FUN_141b114b0(void*);
void FUN_142870670(void*, int, int);

void FUN_142c0a550()
{
    if (DAT_146732718 != 0)
    {
        FUN_142870670(DAT_146732710, 0, DAT_146732728);
        FUN_141b114b0(DAT_146732710);
        DAT_146732728 = 0;
    }
    FUN_141b10fc0(&DAT_146732728);
}
}   // namespace f4m_142c0a550

// @f4 0x142c0ac20
namespace f4m_142c0ac20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0ac20()
{
}
}   // namespace f4m_142c0ac20

// @f4 0x142c0adb0
namespace f4m_142c0adb0 {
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
extern void* DAT_1438ca040;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at DAT_1438ca040)
void DestroyINISetting_iRenderPassCacheSize_Display()
{
	DAT_1438ca040 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ca040));
	FUN_141c91ef0(&DAT_1438ca040);
}
}   // namespace f4m_142c0adb0

// @f4 0x142c0ae00
namespace f4m_142c0ae00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0ae00()
{
}
}   // namespace f4m_142c0ae00

// @f4 0x142c0ae10
namespace f4m_142c0ae10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0ae10()
{
}
}   // namespace f4m_142c0ae10

// @f4 0x142c0aea0
namespace f4m_142c0aea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0aea0()
{
}
}   // namespace f4m_142c0aea0

// @f4 0x142c0aeb0
namespace f4m_142c0aeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0aeb0()
{
}
}   // namespace f4m_142c0aeb0

// @f4 0x142c0af00
namespace f4m_142c0af00 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;
};

extern ManagedArray DAT_146732d90;

void FUN_1416f2aa0(ManagedArray* array, uint32_t first, uint32_t count);
void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

void FUN_142c0af00()
{
    if (DAT_146732d90.storage.entries)
    {
        FUN_1416f2aa0(&DAT_146732d90, 0, DAT_146732d90.count);
        FUN_141b111f0(&DAT_146732d90.storage);
        DAT_146732d90.count = 0;
    }
    FUN_141b10fc0(&DAT_146732d90.count);
    return FUN_141b11250(&DAT_146732d90.storage);
}
}   // namespace f4m_142c0af00

// @f4 0x142c0af60
namespace f4m_142c0af60 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_142c0af60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void FUN_1416f2aa0(uint32_t first, uint32_t count) throw();

    ~BSTArray_142c0af60() throw()
    {
        if (data)
        {
            FUN_1416f2aa0(0, size);
            Deallocate();
            size = 0;
        }
    }
};

extern BSTArray_142c0af60<void*> DAT_146732da8;

void FUN_142c0af60()
{
    DAT_146732da8.~BSTArray_142c0af60();
}
}   // namespace f4m_142c0af60
