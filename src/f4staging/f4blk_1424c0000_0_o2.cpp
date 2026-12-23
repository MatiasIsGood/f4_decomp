// src/f4staging/f4blk_1424c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include <intrin.h>
#include <utility>

// @f4 0x1424c0010
namespace f4m_1424c0010 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_1424c0010(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_1424c0010

// @f4 0x1424c0030
namespace f4m_1424c0030 {
void FUN_14250c8c0(const unsigned int* grid, void* context, unsigned int index);

// Converts a column/row pair into a cell index with the grid's width (its first field) and hands it to FUN_14250c8c0.
void FUN_1424c0030(const unsigned int* grid, void* context, unsigned int column, unsigned int row)
{
    FUN_14250c8c0(grid, context, *grid * row + column);
}
}   // namespace f4m_1424c0030

// @f4 0x1424c0070
namespace f4m_1424c0070 {
struct BSNavmeshClosedDoorInfo;  // BSNavmeshClosedDoorInfo

// BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>
struct BSNavmeshClosedDoorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshClosedDoorInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSNavmeshClosedDoorInfo) */);
}
}   // namespace f4m_1424c0070

// @f4 0x1424c00a0
namespace f4m_1424c00a0 {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshVertexArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BSNavmeshVertex) */);
}
}   // namespace f4m_1424c00a0

// @f4 0x1424c00d0
namespace f4m_1424c00d0 {
struct NiPointerBSNavmeshObstacleUndoData;  // NiPointer<BSNavmeshObstacleUndoData>

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleUndoDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSNavmeshObstacleUndoDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSNavmeshObstacleUndoData>) */);
}
}   // namespace f4m_1424c00d0

// @f4 0x1424c0100
namespace f4m_1424c0100 {
void FUN_1424c0100(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)



{

  if (argument5 != 0) {

    memcpy_s((void*)(argument1 + (uint64_t)argument2 * 2), (size_t)((uint64_t)argument5 * 2), (const void*)(argument3 + (argument4 & 0xffffffff) * 2), (size_t)((uint64_t)argument5 * 2));

    memcpy_s((void*)(argument1 + ((uint64_t)argument2 + 4) * 8), (size_t)((uint64_t)argument5 * 8), (const void*)(argument3 + ((argument4 & 0xffffffff) + 4) * 8), (size_t)((uint64_t)argument5 * 8));

  }

  return;

}
}   // namespace f4m_1424c0100

// @f4 0x1424c0190
namespace f4m_1424c0190 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1424c0190(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x18);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 10;
    }
    *reinterpret_cast<void**>(node + 0x18) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x70) = 0;
    return node;
}
}   // namespace f4m_1424c0190

// @f4 0x1424c01e0
namespace f4m_1424c01e0 {
// Does nothing (an empty override or callback).
void FUN_1424c01e0()
{
}
}   // namespace f4m_1424c01e0

// @f4 0x1424c01f0
namespace f4m_1424c01f0 {
// Does nothing (an empty override or callback).
void FUN_1424c01f0()
{
}
}   // namespace f4m_1424c01f0

// @f4 0x1424c0200
namespace f4m_1424c0200 {
// Does nothing (an empty override or callback).
void FUN_1424c0200()
{
}
}   // namespace f4m_1424c0200

// @f4 0x1424c0210
namespace f4m_1424c0210 {
void* FUN_1424c0210(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1424c0210

// @f4 0x1424c0220
namespace f4m_1424c0220 {
void* FUN_1424c0220(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1424c0220

// @f4 0x1424c0230
namespace f4m_1424c0230 {
void FUN_1424c0240();

void FUN_1424c0230(void)
{
    FUN_1424c0240();
    return;
}
}   // namespace f4m_1424c0230

// @f4 0x1424c0240
namespace f4m_1424c0240 {
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>, 32 bytes: a B-tree of entries)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    enum
    {
        kMaxEntries = 10,   // entries per node (the image's 128-byte nodes of 2-byte keys)
    };

    // src: PC_PDB_2019 (one node: its sorted entries, the children between them, the entry count)
    struct Node
    {
        Entry Entries[kMaxEntries];             // 0x00
        Node* pChildren[kMaxEntries + 1];
        unsigned int uiCount;
    };

    // Does nothing with the entry found.
    struct NoOpFunctor
    {
        void operator()(const Entry&) const {}
    };

    bool QContainsKeyImpl(const Key& arKey) const;

private:
    template <class F>
    static bool Search(const Node* apNode, const Key& arKey, F& arFunctor);

    char cData00[0x08];
    unsigned int uiActiveEntry;     // 0x08
    unsigned int uiAllocatedSize;   // 0x0c
    Node* pRoot;                    // 0x10
    Node* pAvailNodes;              // 0x18
};

// src: PC_PDB_2019 (BSTScrapSet<T>: a set of values in a scrap-heap B-tree)
template <class T>
class BSTScrapSet
{
public:
    // src: PC_PDB_2019 (BSTScrapSet<T>::Entry: the value)
    struct Entry
    {
        bool operator<(const T& arKey) const { return kKey < arKey; }
        bool operator==(const T& arKey) const { return kKey == arKey; }

        T kKey;
    };
};

// Looks the key up from a node down; the functor gets the entry found.
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
template <class F>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>::Search(const Node* apNode, const Key& arKey, F& arFunctor)
{
    bool bFound = false;
    do
    {
        const unsigned int uiCount = apNode->uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        while (uiLow < uiHigh)
        {
            const unsigned int uiMiddle = (uiLow + uiHigh) >> 1;
            if (arKey <= apNode->Entries[uiMiddle].kKey)
                uiHigh = uiMiddle;
            else
                uiLow = uiMiddle + 1;
        }
        if (uiHigh < uiCount && apNode->Entries[uiHigh] == arKey)
        {
            arFunctor(apNode->Entries[uiHigh]);
            bFound = true;
            break;
        }
        apNode = apNode->pChildren[uiHigh];
    } while (apNode);
    return bFound;
}

// Whether the key is in the tree.
// src: PC_PDB_2019 0x1424c0240
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>::QContainsKeyImpl(const Key& arKey) const
{
    if (pRoot)
    {
        NoOpFunctor kFunctor;
        return Search(pRoot, arKey, kFunctor);
    }
    return false;
}

template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(const unsigned short& arKey) const;
}   // namespace f4m_1424c0240

// @f4 0x1424c0440
namespace f4m_1424c0440 {
// src: reasoned name

void FUN_14255b0a0(void*, void*);

bool FUN_1424c0440(char* rcx, char* rdx)
{
    FUN_14255b0a0(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c0440

// @f4 0x1424c0460
namespace f4m_1424c0460 {
// src: reasoned name

void FUN_14250fcd0(void*, void*);

bool FUN_1424c0460(char* rcx, char* rdx)
{
    FUN_14250fcd0(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c0460

// @f4 0x1424c0480
namespace f4m_1424c0480 {
// src: reasoned name

void FUN_1425100e0(void*, void*);

bool FUN_1424c0480(char* rcx, char* rdx)
{
    FUN_1425100e0(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c0480

// @f4 0x1424c04a0
namespace f4m_1424c04a0 {
// src: reasoned name

void FUN_14255b010(void*, void*);

bool FUN_1424c04a0(char* rcx, char* rdx)
{
    FUN_14255b010(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c04a0

// @f4 0x1424c04c0
namespace f4m_1424c04c0 {
class DispatchInterface1424c04c0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1424c04c0_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424c04c0_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424c04c0_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424c04c0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t FUN_1424c04c0(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface1424c04c0_13*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface1424c04c0_20*>(arg1)->Invoke(arg2 + 0x4);
    reinterpret_cast<DispatchInterface1424c04c0_2d*>(arg1)->Invoke(arg2 + 0x8);
    reinterpret_cast<DispatchInterface1424c04c0_3a*>(arg1)->Invoke(arg2 + 0xc);
    reinterpret_cast<DispatchInterface1424c04c0_47*>(arg1)->Invoke(arg2 + 0x10);
    return 1;
}
}   // namespace f4m_1424c04c0

// @f4 0x1424c0520
namespace f4m_1424c0520 {
extern "C" void FUN_140748b20(void* self, uint32_t count);

struct FUN_1424c0520_Struct {
    void** vtable;
};

extern "C" bool FUN_1424c0520(FUN_1424c0520_Struct* self, void* param_rdx)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*FUN_VTABLE_FUNC)(void*, uint32_t*);
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[4]);
    func(self, &count);

    FUN_140748b20(param_rdx, count);

    uint32_t i = 0;
    if (count > 0) {
        do {
            uint16_t* data = *reinterpret_cast<uint16_t**>(param_rdx);
            void** vt = self->vtable;
            typedef void (*FUN_VTABLE_FUNC2)(void*, uint16_t*);
            FUN_VTABLE_FUNC2 func2 = reinterpret_cast<FUN_VTABLE_FUNC2>(vt[6]);
            func2(self, data + i);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424c0520

// @f4 0x1424c0590
namespace f4m_1424c0590 {
// A 12-byte element of the target array.
struct Item4c0590
{
	uint32_t unk00;  // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
};

// The array filled in: data at +0.
struct ItemArray4c0590
{
	Item4c0590* m_data;  // 00
};

struct Source4c0590;

// Sizes the array for a_count elements.
void FUN_140748cb0(ItemArray4c0590* a_array, uint32_t a_count);
// Fills one element from the source.
void FUN_14255b0a0(Item4c0590* a_item, Source4c0590* a_source);

// A source of elements: its fifth virtual reports how many there are.
struct Source4c0590
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void GetCount(uint32_t* a_count);

	bool FUN_1424c0590(ItemArray4c0590* a_array);
};

// Sizes the array for this source's element count and fills every element from the source; always true.
bool Source4c0590::FUN_1424c0590(ItemArray4c0590* a_array)
{
	uint32_t count;
	GetCount(&count);
	FUN_140748cb0(a_array, count);
	for (uint32_t i = 0; i < count; ++i) {
		FUN_14255b0a0(&a_array->m_data[i], this);
	}
	return true;
}
}   // namespace f4m_1424c0590

// @f4 0x1424c0600
namespace f4m_1424c0600 {
// A 24-byte element of the target array.
struct Item4c0600
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

// The array filled in: data at +0.
struct ItemArray4c0600
{
	Item4c0600* m_data;  // 00
};

struct Source4c0600;

// Sizes the array for a_count elements.
void FUN_140748d50(ItemArray4c0600* a_array, uint32_t a_count);
// Fills one element from the source.
void FUN_14250fcd0(Item4c0600* a_item, Source4c0600* a_source);

// A source of elements: its fifth virtual reports how many there are.
struct Source4c0600
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void GetCount(uint32_t* a_count);

	bool FUN_1424c0600(ItemArray4c0600* a_array);
};

// Sizes the array for this source's element count and fills every element from the source; always true.
bool Source4c0600::FUN_1424c0600(ItemArray4c0600* a_array)
{
	uint32_t count;
	GetCount(&count);
	FUN_140748d50(a_array, count);
	for (uint32_t i = 0; i < count; ++i) {
		FUN_14250fcd0(&a_array->m_data[i], this);
	}
	return true;
}
}   // namespace f4m_1424c0600

// @f4 0x1424c0670
namespace f4m_1424c0670 {
extern "C" void FUN_140748de0(void* self, uint32_t count);
extern "C" void FUN_1425100e0(void* item, void* src);

struct Cls_1424bc9e0 {
    void** vtable;
};

struct Arr_1424bc9e0 {
    void* data;
    uint32_t size;
};

extern "C" bool FUN_1424c0670(Cls_1424bc9e0* self, Arr_1424bc9e0* arr)
{
    uint32_t count;
    void (*fn)(Cls_1424bc9e0*, uint32_t*) = reinterpret_cast<void (*)(Cls_1424bc9e0*, uint32_t*)>(self->vtable[4]);
    fn(self, &count);
    FUN_140748de0(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + (static_cast<uint64_t>(i) << 4);
            FUN_1425100e0(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424c0670

// @f4 0x1424c06d0
namespace f4m_1424c06d0 {
// src: reasoned (a 12-byte element)
struct Element_1424c06d0
{
    uint32_t data[3];
};

// src: reasoned
struct ElementArray_1424c06d0
{
    Element_1424c06d0* data; // 0x00
};

void FUN_140748ee0(ElementArray_1424c06d0* array, uint32_t count); // resizes the array

// src: reasoned (a source with a count query in slot 4)
class Source_1424c06d0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void GetCount(uint32_t* count); // slot 4

    bool FUN_1424c06d0(ElementArray_1424c06d0* out);
};

void FUN_14255b010(Element_1424c06d0* element, Source_1424c06d0* source); // fills one element

// Sizes the array to the source's count and fills every element from the source. Always succeeds.
bool Source_1424c06d0::FUN_1424c06d0(ElementArray_1424c06d0* out)
{
    uint32_t count;
    GetCount(&count);
    FUN_140748ee0(out, count);
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_14255b010(&out->data[i], this);
    }
    return true;
}
}   // namespace f4m_1424c06d0

// @f4 0x1424c0740
namespace f4m_1424c0740 {
extern "C" bool FUN_140748f70(void* self, uint32_t size);

struct Vtbl_1424c0740 {
    void* fn00;
    void* fn08;
    void* fn10;
    void* fn18;
    void* fn20;
    void* fn28;
    void* fn30;
};

struct Src_1424c0740 {
    Vtbl_1424c0740* vtbl;
};

struct Waypoint_1424c0740 {
    uint32_t u00;
    uint32_t u04;
    uint32_t u08;
    uint32_t u0c;
    uint32_t u10;
};

struct Dst_1424c0740 {
    Waypoint_1424c0740* data;
};

extern "C" bool FUN_1424c0740(Src_1424c0740* self, Dst_1424c0740* dst)
{
    uint32_t count;
    reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn20)(self, &count);
    FUN_140748f70(dst, count);
    for (uint32_t i = 0; i < count; ++i) {
        Waypoint_1424c0740* wp = &dst->data[i];
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u00);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u04);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u08);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn30)(self, &wp->u0c);
        reinterpret_cast<void(*)(Src_1424c0740*, uint32_t*)>(self->vtbl->fn20)(self, &wp->u10);
    }
    return true;
}
}   // namespace f4m_1424c0740

// @f4 0x1424c07f0
namespace f4m_1424c07f0 {
extern "C" void FUN_1407491c0(void* self, uint32_t count);
extern "C" void FUN_1424f9ee0(void* item, void* arg);

struct Cls_1424bca60 {
    void** vtable;
};

extern "C" bool FUN_1424c07f0(Cls_1424bca60* self, void* list)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*GetCountFn)(Cls_1424bca60*, uint32_t*);
    reinterpret_cast<GetCountFn>(vtable[4])(self, &count);
    FUN_1407491c0(list, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(list);
            FUN_1424f9ee0(data + i, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424c07f0

// @f4 0x1424c0860
namespace f4m_1424c0860 {
struct MapEntry
{
    uint16_t mKey;
    uint16_t mVal;
    uint32_t mPad4;
    MapEntry* mNext;
};

struct ScatterTable
{
    uint32_t mPad0;
    uint32_t mCapacity;
    uint32_t mFreeCount;
    uint32_t mFreeIdx;
    uint64_t mPad10;
    uint64_t mPad18;
    MapEntry* mEntries;
};

struct HashMap
{
    uint64_t mPad0;
    ScatterTable mTable;
};

struct StreamRead
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void ReadUInt32(uint32_t& aOut); // +0x20
    virtual void vf5();
    virtual void ReadUInt16(uint16_t& aOut); // +0x30
};

void FUN_140747940(uint16_t*, uint16_t*);
void FUN_141b107a0(uint32_t*, uint16_t, uint32_t);
bool FUN_1407447f0(ScatterTable*, MapEntry*, uint32_t, uint16_t*, uint16_t*, bool*);
void FUN_140747b60(ScatterTable*);

static inline uint32_t CalcHash(uint16_t aKey)
{
    uint32_t h;
    FUN_141b107a0(&h, aKey, 0);
    return h;
}

bool FUN_1424c0860(StreamRead& aStream, HashMap& aMap)
{
    ScatterTable* tbl = &aMap.mTable;
    MapEntry* cur = tbl->mEntries;
    if (cur != 0)
    {
        uint32_t cap = tbl->mCapacity;
        if (cap != 0)
        {
            do
            {
                --cap;
                if (cur->mNext != 0)
                {
                    FUN_140747940(&cur->mKey, &cur->mVal);
                    cur->mNext = 0;
                }
                ++cur;
            } while (cap != 0);
        }
    }
    else
    {
        tbl->mCapacity = 0;
    }
    tbl->mFreeCount = tbl->mCapacity;
    tbl->mFreeIdx = tbl->mCapacity;

    uint32_t count;
    aStream.ReadUInt32(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint16_t key;
        uint16_t val;
        aStream.ReadUInt16(key);
        aStream.ReadUInt16(val);
        uint32_t hash = CalcHash(key);
        bool inserted;
        while (!FUN_1407447f0(tbl, tbl->mEntries, hash, &key, &val, &inserted))
        {
            FUN_140747b60(tbl);
        }
    }
    return true;
}
}   // namespace f4m_1424c0860

// @f4 0x1424c09a0
namespace f4m_1424c09a0 {
// src: reasoned name

void FUN_1424f9ee0(void*, void*);

bool FUN_1424c09a0(char* rcx, char* rdx)
{
    FUN_1424f9ee0(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c09a0

// @f4 0x1424c09c0
namespace f4m_1424c09c0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1424c09c0
{
    unsigned short key;
    unsigned short pad02;
    unsigned int pad04;
    Entry_FUN_1424c09c0* next;
};

struct Table_FUN_1424c09c0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1424c09c0* entries;
};

void FUN_1424c1290(Table_FUN_1424c09c0* table, Entry_FUN_1424c09c0* entries, unsigned int hash, Entry_FUN_1424c09c0* source);

void FUN_1424c09c0(Table_FUN_1424c09c0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1424c09c0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1424c09c0* entries = (Entry_FUN_1424c09c0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1424c09c0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1424c09c0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_1424c1290(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1424c09c0

// @f4 0x1424c0ad0
namespace f4m_1424c0ad0 {
class ScrapHeap;

struct ShortKeyScatterBucket1424c0ad0 {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket1424c0ad0* next;
};

struct ShortKeyScrapScatterTable1424c0ad0 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket1424c0ad0* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket1424c0ad0* buckets;
};

void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, size_t alignment);
void FUN_141b14580(ScrapHeap* heap, void* storage);
void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);
void FUN_1424c1430(ShortKeyScrapScatterTable1424c0ad0* table, ShortKeyScatterBucket1424c0ad0* buckets,
                   uint32_t hash, const ShortKeyScatterBucket1424c0ad0* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable_1424c0ad0(ShortKeyScrapScatterTable1424c0ad0* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket1424c0ad0* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket1424c0ad0* buckets = static_cast<ShortKeyScatterBucket1424c0ad0*>(
        FUN_141b13f70(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket1424c0ad0), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket1424c0ad0* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1424c1430(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->heap, oldBuckets);
    }
}
}   // namespace f4m_1424c0ad0

// @f4 0x1424c0ba0
namespace f4m_1424c0ba0 {
struct Inner_1424c0ba0
{
    char pad00[0x20];
    void* field20;                  // 0x20
};

struct Owner_1424c0ba0
{
    void FUN_1424c0ba0(uint16_t* message);

    char pad00[8];
    Inner_1424c0ba0 inner;          // 0x08
};

void FUN_141b107a0(uint32_t* out, uint32_t value, int flag);
void FUN_1424b9dd0(Inner_1424c0ba0* inner, void* field, uint32_t value, uint16_t* message, bool* extra);

void Owner_1424c0ba0::FUN_1424c0ba0(uint16_t* message)
{
    Inner_1424c0ba0* target = &inner;
    uint32_t value;
    bool extra;
    FUN_141b107a0(&value, *message, 0);
    FUN_1424b9dd0(target, target->field20, value, message, &extra);
}
}   // namespace f4m_1424c0ba0

// @f4 0x1424c0bf0
namespace f4m_1424c0bf0 {
struct UnkMap_1424c0bf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1424c0bf0
{
    uint64_t unk00;
    UnkMap_1424c0bf0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1424b9f50(UnkMap_1424c0bf0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1424c0bf0(UnkOwner_1424c0bf0* a_this, const uint32_t* a_key)
{
    UnkMap_1424c0bf0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1424b9f50(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1424c0bf0

// @f4 0x1424c0c40
namespace f4m_1424c0c40 {
uintptr_t FUN_1424b9dd0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1424c0c40(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1424b9dd0(self, a, b, c, scratch);
}
}   // namespace f4m_1424c0c40

// @f4 0x1424c0c60
namespace f4m_1424c0c60 {
uintptr_t FUN_1424b9e90(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1424c0c60(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1424b9e90(self, a, b, c, scratch);
}
}   // namespace f4m_1424c0c60

// @f4 0x1424c0c80
namespace f4m_1424c0c80 {
uintptr_t FUN_1424b9f50(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1424c0c80(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1424b9f50(self, a, b, c, scratch);
}
}   // namespace f4m_1424c0c80

// @f4 0x1424c0ca0
namespace f4m_1424c0ca0 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* FUN_1424c0ca0(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}
}   // namespace f4m_1424c0ca0

// @f4 0x1424c0d90
namespace f4m_1424c0d90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141b107a0(void*, int, int);
void FUN_1424b9e90(Object3*, void*, int32_t, void*, void*);

void FUN_1424c0d90(Object2* apArg1, Object* apArg2)
{
    int tmp;
    char tmp2;
    Object3* sub = (Object3*)&apArg1->m8;
    FUN_141b107a0(&tmp, apArg2->m0, 0);
    FUN_1424b9e90(sub, sub->m20, tmp, apArg2, &tmp2);
}
}   // namespace f4m_1424c0d90

// @f4 0x1424c0de0
namespace f4m_1424c0de0 {
struct SharedObject
{
    virtual ~SharedObject();
    volatile long references;
};

struct ResourceEntry
{
    SharedObject* resource;
    uint64_t key;

    void Release()
    {
        SharedObject* current = resource;
        if (current && !_InterlockedDecrement(&current->references))
        {
            delete current;
        }
    }
};

struct ResourceArray
{
    ResourceEntry* entries;
    uint64_t allocationState;
    uint32_t size;
};

void FUN_141b10d10(uint32_t* size, ResourceEntry* entries,
    uint32_t index, uint32_t end, uint32_t moveCount, uint32_t elementSize);

void FUN_1424c0de0(ResourceArray* array, uint32_t index, uint32_t count)
{
    const uint32_t trailing = array->size - index - count;
    const uint32_t moveCount = trailing < count ? trailing : count;
    ResourceEntry* entry = array->entries + index;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        }
        while (--remaining);
    }

    FUN_141b10d10(&array->size, array->entries, index,
        array->size - moveCount, moveCount, sizeof(ResourceEntry));
    array->size -= count;
}
}   // namespace f4m_1424c0de0

// @f4 0x1424c0ea0
namespace f4m_1424c0ea0 {
void FUN_1424c0ea0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace f4m_1424c0ea0

// @f4 0x1424c0f00
namespace f4m_1424c0f00 {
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

// A BSTArray of counted pointers.
struct PointerArray_1424c0f00 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1424c0f00(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1424c0f00::FUN_1424c0f00(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1424c0f00

// @f4 0x1424c0fa0
namespace f4m_1424c0fa0 {
struct QueueBlock
{
    void* entries[128];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);

void FUN_1424c0fa0(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        FUN_141b138c0(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_1424c0fa0
