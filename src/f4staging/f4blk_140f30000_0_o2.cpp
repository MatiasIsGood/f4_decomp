// src/f4staging/f4blk_140f30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x140f30040
namespace f4m_140f30040 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// class key unknown (no RTTI)
class IdleResultMovementData {
public:
    uint8_t bytes[0xE0];  // src: reasoned (the page holds 32 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_140f30040

// @f4 0x140f300c0
namespace f4m_140f300c0 {
class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlign);
};

struct IdleResultMovementData
{
    char data[0xe0];
};

template <unsigned int ALIGN>
class BSTObjectArenaScrapAlignAlloc
{
public:
    ScrapHeap* pHeap;

    void* AllocatePage(size_t aSize) { return pHeap->Allocate(aSize, ALIGN); }
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x140f300c0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->AllocatePage(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>;
}   // namespace f4m_140f300c0

// @f4 0x140f30160
namespace f4m_140f30160 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140f30160(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140f30160(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_140f30160

// @f4 0x140f301a0
namespace f4m_140f301a0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140f301a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140f301a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140f301a0

// @f4 0x140f301e0
namespace f4m_140f301e0 {
extern "C" {
bool __fastcall FUN_141b112d0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11360(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140f2ebd0(void*, uint32_t, uint32_t);
void __fastcall FUN_140f2ee50(void*, uint32_t, uint32_t);
void __fastcall FUN_1424891c0(void*);
}

struct ArrElem {
    uint8_t data[0x40];
    __forceinline ~ArrElem() {
        FUN_1424891c0(this);
    }
};

struct ArrAlloc {
    void* scrapHeap;
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140f301e0
    bool FUN_140f301e0(uint32_t newSize);
};

bool DynArray::FUN_140f301e0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b112d0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11360(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_140f2ebd0(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140f2ee50(this, newSize, size - newSize);
    } else {
        FUN_140f2ebd0(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140f301e0

// @f4 0x140f302d0
namespace f4m_140f302d0 {
// A location on the navmesh, 48 bytes with an out-of-line destructor (size and destructor from the
// PDB class facts; its fields are left opaque here because their types are not in the shared headers).
// src: PC_PDB_2019 0x1424891c0
class BSPathingLocation {
public:
	~BSPathingLocation();

private:
	uint64_t pData[6];
};

// A queued warp request: a pathing location, a point and a value, matching the parameter types of its
// Add and ConstructItems overloads (member order, names and the 64-byte size are inferred).
struct OptWarpToMessage {
	BSPathingLocation Location;
	NiPoint3 Point;
	uint32_t uiValue;
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140f302d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> OptWarpToMessageArray;

// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::DestructItems (a private member in the PDB): the
// shared symbol map binds its address under a different class name, so it is called by placeholder
// as a free function taking the array.
void FUN_140f2ee90(OptWarpToMessageArray* apArray, uint32_t aiStartIndex, uint32_t aiCount);

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140f302d0
template <>
bool OptWarpToMessageArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		OptWarpToMessage* pItems = static_cast<OptWarpToMessage*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~OptWarpToMessage();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(OptWarpToMessage));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(OptWarpToMessage));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		FUN_140f2ee90(this, aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_140f302d0

// @f4 0x140f303c0
namespace f4m_140f303c0 {
extern "C" {
bool __fastcall FUN_141b112d0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11360(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140f2eed0(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct SmartPtrScrapAlloc {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrScrapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x140f303c0
    bool FUN_140f303c0(uint32_t newSize);
};

bool SmartPtrArray::FUN_140f303c0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b112d0(this, newSize, sizeof(SmartPtr));
        } else {
            ok = FUN_141b11360(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140f2eed0(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140f303c0

// @f4 0x140f30510
namespace f4m_140f30510 {
// src: PC_PDB_2019 0x140f30510

// The reference-count policy of BSTSmartPointer: the object carries its own count.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

// An instruction that carries an actor along its path.  src: PDB 2019-10-20
class MovementMessage : public BSTSmartPointerIntrusiveRefCount
{
public:
    virtual ~MovementMessage(); // 0x00: the vtable's first entry is the deleting destructor
    long m_lRefCount;           // 0x08
};

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00
};

typedef BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> MovementMessagePtr;

// The heap allocator's two operations.  Their real names are BSTArrayHeapAllocator::Allocate and
// BSTArrayHeapAllocator::Reallocate (src: PC_PDB_2019 0x141b10ff0 and 0x141b11070); the shared header declares neither.
bool FUN_141b10ff0(void* apAllocator, uint32_t aiCount, uint32_t aiItemSize);
bool FUN_141b11070(void* apAllocator, uint32_t aiNewSize, uint32_t aiOldSize, uint32_t aiShiftCount, uint32_t aiBackCount,
                   uint32_t aiItemSize);

// The engine's dynamic array over a heap block: data at 0 and capacity at 8 (BSTArrayHeapAllocator), size at 0x10
// (BSTArrayBase).
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
private:
    // Releases the items [aiStart, aiStart + aiCount).
    // src: PC_PDB_2019 0x140f2ef20 (defined elsewhere)
    void DestructItems(uint32_t aiStart, uint32_t aiCount);

    // Installs an empty item in each of the aiCount slots that follow item aiStart.
    void ConstructItems(uint32_t aiStart, uint32_t aiCount)
    {
        T* pItem = (T*)data + aiStart;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            if (pItem)
                pItem->m_pObject = 0;
            ++pItem;
        }
    }

public:
    bool SetSize(uint32_t aiNewSize);
};

// Makes the array hold aiNewSize items: the items it already has keep their objects, the ones it gains are empty
// pointers, and the ones it loses drop their reference (the last one deletes the object).
// src: PC_PDB_2019 0x140f30510
template <>
bool BSTArray<MovementMessagePtr, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool bResult = true;
    if (!aiNewSize)
    {
        // Empty it: every item drops its reference, the block itself stays.
        if (data)
        {
            MovementMessagePtr* pItem = (MovementMessagePtr*)data;
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                MovementMessage* pMessage = pItem->m_pObject;
                if (pMessage && _InterlockedDecrement(&pMessage->m_lRefCount) == 0)
                    delete pMessage;
                ++pItem;
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        // Grow the block, then fill the items past the old count.
        if (!capacity)
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(MovementMessagePtr));
        else
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(MovementMessagePtr));
        if (!bResult)
            goto done;
        ConstructItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        // The block is big enough: release the items that fall off the end.
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        // The block is big enough: fill the items the new count adds.
        ConstructItems(size, aiNewSize - size);
    }
    size = aiNewSize;
done:
    return bResult;
}
}   // namespace f4m_140f30510

// @f4 0x140f30650
namespace f4m_140f30650 {
class BSPathingStreamWrite
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void WriteUInt32(uint32_t auiValue);
};

class MovementMessage
{
public:
    virtual void v00(); virtual void v01();
    virtual uint32_t GetType() const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
};

struct MovementMessagePtr { MovementMessage* p; };

struct MovementFactoryManager
{
    static bool FUN_140f30650(BSPathingStreamWrite& arStream, const MovementMessagePtr& aspObject);
};

bool MovementFactoryManager::FUN_140f30650(BSPathingStreamWrite& arStream, const MovementMessagePtr& aspObject)
{
    if (aspObject.p)
    {
        uint32_t uiType = aspObject.p->GetType();
        arStream.WriteUInt32(uiType);
        aspObject.p->Write(arStream);
        return true;
    }
    arStream.WriteUInt32(0);
    return true;
}
}   // namespace f4m_140f30650

// @f4 0x140f306b0
namespace f4m_140f306b0 {
uint64_t FUN_14248b260(uint64_t, uint64_t);
class DispatchInterface140f306b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140f306b0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140f306b0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140f306b0_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint8_t FUN_140f306b0(uint64_t arg1, uint64_t arg2)
{
    FUN_14248b260(arg2, arg1);
    const float value3 = *reinterpret_cast<const float*>(arg2 + 0x30);
    reinterpret_cast<DispatchInterface140f306b0_26*>(arg1)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x34);
    reinterpret_cast<DispatchInterface140f306b0_34*>(arg1)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg2 + 0x38);
    reinterpret_cast<DispatchInterface140f306b0_42*>(arg1)->Invoke(value9);
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    reinterpret_cast<DispatchInterface140f306b0_4e*>(arg1)->Invoke(value12);
    return 1;
}
}   // namespace f4m_140f306b0

// @f4 0x140f30710
namespace f4m_140f30710 {
struct Object_140f30710
{
    uint8_t unk00[0x30];
    float x;             
    float y;             
    float z;             
    uint32_t w;          
};

struct List_140f30710
{
    uint8_t unk00[8];
    Object_140f30710* items;   
    uint8_t unk10[8];
    uint32_t count;           
};

struct Writer_140f30710
{
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t value);
};

void FUN_14248b260(Object_140f30710* entry, Writer_140f30710* writer);

bool FUN_140f30710(Writer_140f30710* writer, List_140f30710* list)
{
    uint32_t count = list->count;
    writer->unk20(count);

    for (uint32_t i = 0; i < count; i++)
    {
        Object_140f30710* entry = &list->items[i];
        FUN_14248b260(entry, writer);
        writer->unk08(entry->x);
        writer->unk08(entry->y);
        writer->unk08(entry->z);
        writer->unk20(entry->w);
    }

    return true;
}
}   // namespace f4m_140f30710

// @f4 0x140f307c0
namespace f4m_140f307c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(float);
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(int);
};

struct Object3
{
    uint8_t pad0[0x30];
    float m30;
    float m34;
    float m38;
    int m3c;
};

extern "C" void FUN_14248b260(void*, Object2*);

bool FUN_140f307c0(Object2* arStream, Object* arVal)
{
    int countValue = arVal->m10;
    arStream->vf4(arVal->m10);
    if (countValue != 0)
    {
        __int64 offset = 0;
        unsigned __int64 count = (unsigned int)countValue;
        Object3* element;
        do
        {
            element = (Object3*)((uint8_t*)arVal->m0 + offset);
            FUN_14248b260((uint8_t*)arVal->m0 + offset, arStream);
            arStream->vf1(element->m30);
            arStream->vf1(element->m34);
            arStream->vf1(element->m38);
            arStream->vf4(element->m3c);
            offset = offset + 0x40;
            count = count - 1;
        } while (count != 0);
    }
    return true;
}
}   // namespace f4m_140f307c0

// @f4 0x140f30860
namespace f4m_140f30860 {
struct SaveWriter;

struct SaveEntry
{
    virtual ~SaveEntry();
    virtual void Load();
    virtual uint32_t Type() const;
    virtual void Save(SaveWriter& writer) const;
};

struct SaveEntries
{
    void* allocator;
    SaveEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct SaveWriter
{
    virtual ~SaveWriter();
    virtual void Begin();
    virtual void End();
    virtual void WriteByte(uint8_t value);
    virtual void WriteWord(uint32_t value);

    bool FUN_140f30860(const SaveEntries& records);
};

bool SaveWriter::FUN_140f30860(const SaveEntries& records)
{
    size_t remaining = records.count;
    WriteWord(static_cast<uint32_t>(remaining));
    if (static_cast<uint32_t>(remaining))
    {
        size_t index = 0;
        do
        {
            SaveEntry** entries = records.entries;
            if (entries[index])
            {
                const uint32_t type = entries[index]->Type();
                WriteWord(type);
                entries[index]->Save(*this);
            }
            else
            {
                WriteWord(0);
            }
            ++index;
        } while (--remaining);
    }
    return true;
}
}   // namespace f4m_140f30860

// @f4 0x140f308f0
namespace f4m_140f308f0 {
// An output stream; only the 32-bit write slot is used here.
class Stream_140f308f0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void WriteUInt32(uint32_t value);  // 0x20
};

// A saveable item that writes a type id followed by its own data.
class Item_140f308f0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual uint32_t GetType();                 // 0x10
    virtual void Save(Stream_140f308f0* stream); // 0x18
};

struct ItemArray_140f308f0 : public BSTArrayHeapAllocator
{
    Item_140f308f0** Items() { return (Item_140f308f0**)data; }

    BSTArrayBase base;      // 0x10
};

// Writes the item count, then for each item its type and data, or a zero type for an empty slot.
bool FUN_140f308f0(Stream_140f308f0* stream, ItemArray_140f308f0& items)
{
    uint32_t count = items.base.size;
    stream->WriteUInt32(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        Item_140f308f0*& item = items.Items()[i];
        if (item)
        {
            uint32_t type = item->GetType();
            stream->WriteUInt32(type);
            item->Save(stream);
        }
        else
        {
            stream->WriteUInt32(0);
        }
    }
    return true;
}
}   // namespace f4m_140f308f0

// @f4 0x140f30980
namespace f4m_140f30980 {
struct Cls_140f30980 {
    void* vtable;
};

extern "C" bool FUN_140f30980(Cls_140f30980* self, Cls_140f30980** other)
{
    Cls_140f30980* obj = *other;
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef uint32_t (*Fn10)(Cls_140f30980*);
        uint32_t v = reinterpret_cast<Fn10>(vt[2])(obj);
        void** svt = *reinterpret_cast<void***>(self);
        typedef void (*Fn20)(Cls_140f30980*, uint32_t);
        reinterpret_cast<Fn20>(svt[4])(self, v);
        Cls_140f30980* obj2 = *other;
        void** vt2 = *reinterpret_cast<void***>(obj2);
        typedef void (*Fn18)(Cls_140f30980*, Cls_140f30980*);
        reinterpret_cast<Fn18>(vt2[3])(obj2, self);
        return true;
    }
    void** svt = *reinterpret_cast<void***>(self);
    typedef void (*Fn20)(Cls_140f30980*, uint32_t);
    reinterpret_cast<Fn20>(svt[4])(self, 0);
    return true;
}
}   // namespace f4m_140f30980

// @f4 0x140f309e0
namespace f4m_140f309e0 {
// What values are written to, one after the other.
class ValueWriter {
public:
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteUInt32(uint32_t value);
};

// The part written first, by FUN_14248b260.
struct WrittenBase {
    void FUN_14248b260(ValueWriter* writer);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// Adds three numbers and a count to what its base writes.
struct WrittenObject : WrittenBase {
    void FUN_140f309e0(ValueWriter* writer);

    float unk30;
    float unk34;
    float unk38;
    uint32_t unk3C;
};

// Writes the base's part, then the three numbers and the count.
void WrittenObject::FUN_140f309e0(ValueWriter* writer)
{
    FUN_14248b260(writer);
    writer->WriteFloat(unk30);
    writer->WriteFloat(unk34);
    writer->WriteFloat(unk38);
    writer->WriteUInt32(unk3C);
}
}   // namespace f4m_140f309e0

// @f4 0x140f30bb0
namespace f4m_140f30bb0 {
class BSFixedString;
void FUN_141b10d00(BSTArrayBase* count);

template<size_t Capacity>
struct MovementNameArray {
    uint32_t capacity;
    union {
        void* heap;
        uintptr_t local[Capacity];
    } storage;
    BSTArrayBase count;

    MovementNameArray() : capacity(0x80000000u)
    {
        FUN_141b10d00(&count);
    }
};

struct MovementNameLists {
    MovementNameArray<8> arbiters;
    MovementNameArray<32> agents;
};

class MovementNameRegistry;
extern MovementNameRegistry* DAT_145ac6110;

struct MovementRegistrySingleton {
    MovementRegistrySingleton();
};

class MovementNameRegistry : public MovementNameLists, public MovementRegistrySingleton {
public:
    MovementNameRegistry();
};

inline MovementRegistrySingleton::MovementRegistrySingleton()
{
    DAT_145ac6110 = static_cast<MovementNameRegistry*>(this);
}

uint32_t FUN_140f37320(MovementNameArray<8>* names, const BSFixedString& name);
uint32_t FUN_140f37170(MovementNameArray<32>* names, const BSFixedString& name);
const BSFixedString& FUN_1424ff1f0();  // Path Manager Arbiter
const BSFixedString& FUN_14253b1c0();  // Planner Arbiter
const BSFixedString& FUN_1424e7e90();  // Handler Arbiter
const BSFixedString& FUN_1424f66f0();  // Tweener Arbiter
const BSFixedString& FUN_142539410();  // Post Update Arbiter

const BSFixedString& FUN_140f39710();  // Sprint Action Trigger
const BSFixedString& FUN_140f38dc0();  // Player Controls Actions Trigger
const BSFixedString& FUN_142547fd0();  // Angle Pass Through
const BSFixedString& FUN_142547ad0();  // Speed Pass Through
const BSFixedString& FUN_142548b70();  // Strafing Controller
const BSFixedString& FUN_1425049a0();  // Path Follower
const BSFixedString& FUN_1425028e0();  // Actor State
const BSFixedString& FUN_140282d10();  // Graph Driven Animation Driven Handler Agent
const BSFixedString& FUN_14253f280();  // Loaded Area Monitor
const BSFixedString& FUN_140283a80();  // Player Controls
const BSFixedString& FUN_1425492f0();  // NavMesh Bounds
const BSFixedString& FUN_14252e3b0();  // Static Avoider
const BSFixedString& FUN_142543e70();  // Actor Avoider
const BSFixedString& FUN_14254b4c0();  // Avoid Box
const BSFixedString& FUN_1424f8360();  // Fixed Delta
const BSFixedString& FUN_140f3f120();  // Node Follower
const BSFixedString& FUN_140f37de0();  // Direct Control
const BSFixedString& FUN_140f3bf60();  // Planner Direct Control
const BSFixedString& FUN_14254d7d0();  // Untweened Movement State
const BSFixedString& FUN_14254e800();  // Path Following Movement State
const BSFixedString& FUN_140f3a950();  // Stairs Helper
const BSFixedString& FUN_140f3ce80();  // FailSafe Warp
const BSFixedString& FUN_14254f8e0();  // Target Pos and Vel
const BSFixedString& FUN_140280da0();  // Animation Driven Handler Agent
const BSFixedString& FUN_142550a50();  // Store Planner Output
const BSFixedString& FUN_142551470();  // Standard Handler Agent

// src: each accessor interns a movement component name, starting with "Path Manager Arbiter".
MovementNameRegistry::MovementNameRegistry()
{
    FUN_140f37320(&arbiters, FUN_1424ff1f0());
    FUN_140f37320(&arbiters, FUN_14253b1c0());
    FUN_140f37320(&arbiters, FUN_1424e7e90());
    FUN_140f37320(&arbiters, FUN_1424f66f0());
    FUN_140f37320(&arbiters, FUN_142539410());

    FUN_140f37170(&agents, FUN_140f39710());
    FUN_140f37170(&agents, FUN_140f38dc0());
    FUN_140f37170(&agents, FUN_142547fd0());
    FUN_140f37170(&agents, FUN_142547ad0());
    FUN_140f37170(&agents, FUN_142548b70());
    FUN_140f37170(&agents, FUN_1425049a0());
    FUN_140f37170(&agents, FUN_1425028e0());
    FUN_140f37170(&agents, FUN_140282d10());
    FUN_140f37170(&agents, FUN_14253f280());
    FUN_140f37170(&agents, FUN_140283a80());
    FUN_140f37170(&agents, FUN_1425492f0());
    FUN_140f37170(&agents, FUN_14252e3b0());
    FUN_140f37170(&agents, FUN_142543e70());
    FUN_140f37170(&agents, FUN_14254b4c0());
    FUN_140f37170(&agents, FUN_1424f8360());
    FUN_140f37170(&agents, FUN_140f3f120());
    FUN_140f37170(&agents, FUN_140f37de0());
    FUN_140f37170(&agents, FUN_140f3bf60());
    FUN_140f37170(&agents, FUN_14254d7d0());
    FUN_140f37170(&agents, FUN_14254e800());
    FUN_140f37170(&agents, FUN_140f3a950());
    FUN_140f37170(&agents, FUN_140f3ce80());
    FUN_140f37170(&agents, FUN_14254f8e0());
    FUN_140f37170(&agents, FUN_140280da0());
    FUN_140f37170(&agents, FUN_142550a50());
    FUN_140f37170(&agents, FUN_142551470());
}
}   // namespace f4m_140f30bb0

// @f4 0x140f30e30
namespace f4m_140f30e30 {
// Sets up the handler registry (two handler lists), makes it the global instance and registers every handler.

struct Handler_140f30e30;

void FUN_141b10d00(void* list);

// The first handler list: a flag word and a list.
struct HandlerListA_140f30e30
{
    uint32_t flags;   // 00
    uint32_t unk04;   // 04
    void* unk08;      // 08
    void* unk10;      // 10
    void* unk18;      // 18
    void* unk20;      // 20
    void* unk28;      // 28
    void* unk30;      // 30
    void* unk38;      // 38
    void* unk40;      // 40
    void* list;       // 48
};

// The second handler list: a flag word, a table and a list.
struct HandlerListB_140f30e30
{
    uint32_t flags;      // 00
    uint32_t unk04;      // 04
    void* table[32];     // 08
    void* list;          // 108
};

struct Registry_140f30e30;

extern Registry_140f30e30* DAT_145ac6118;

// The base that makes a registry reachable as the global instance.
template <class T>
struct Singleton_140f30e30
{
};

struct Registry_140f30e30 : HandlerListA_140f30e30, HandlerListB_140f30e30, Singleton_140f30e30<Registry_140f30e30>
{
};

void FUN_140f37320(HandlerListA_140f30e30* list, Handler_140f30e30* handler);
void FUN_140f37170(HandlerListB_140f30e30* list, Handler_140f30e30* handler);
Handler_140f30e30* FUN_140280da0();
Handler_140f30e30* FUN_140282d10();
Handler_140f30e30* FUN_140283a80();
Handler_140f30e30* FUN_140f37de0();
Handler_140f30e30* FUN_140f38dc0();
Handler_140f30e30* FUN_140f39710();
Handler_140f30e30* FUN_140f3a950();
Handler_140f30e30* FUN_140f3bf60();
Handler_140f30e30* FUN_140f3ce80();
Handler_140f30e30* FUN_140f3f120();
Handler_140f30e30* FUN_1424e7e90();
Handler_140f30e30* FUN_1424f66f0();
Handler_140f30e30* FUN_1424f8360();
Handler_140f30e30* FUN_1424ff1f0();
Handler_140f30e30* FUN_1425028e0();
Handler_140f30e30* FUN_1425049a0();
Handler_140f30e30* FUN_14252e3b0();
Handler_140f30e30* FUN_142539410();
Handler_140f30e30* FUN_14253b1c0();
Handler_140f30e30* FUN_14253f280();
Handler_140f30e30* FUN_14253fff0();
Handler_140f30e30* FUN_142543e70();
Handler_140f30e30* FUN_142547010();
Handler_140f30e30* FUN_142547ad0();
Handler_140f30e30* FUN_142547fd0();
Handler_140f30e30* FUN_142548530();
Handler_140f30e30* FUN_142548b70();
Handler_140f30e30* FUN_1425492f0();
Handler_140f30e30* FUN_14254b4c0();
Handler_140f30e30* FUN_14254d7d0();
Handler_140f30e30* FUN_14254e800();
Handler_140f30e30* FUN_14254f8e0();
Handler_140f30e30* FUN_142550a50();
Handler_140f30e30* FUN_142551470();

Registry_140f30e30* FUN_140f30e30(Registry_140f30e30* registry)
{
    registry->HandlerListA_140f30e30::flags = 0x80000000;
    FUN_141b10d00(&registry->HandlerListA_140f30e30::list);
    registry->HandlerListB_140f30e30::flags = 0x80000000;
    FUN_141b10d00(&registry->HandlerListB_140f30e30::list);
    Singleton_140f30e30<Registry_140f30e30>& singleton = *registry;
    DAT_145ac6118 = static_cast<Registry_140f30e30*>(&singleton);

    FUN_140f37320(registry, FUN_1424ff1f0());
    FUN_140f37320(registry, FUN_14253b1c0());
    FUN_140f37320(registry, FUN_1424e7e90());
    FUN_140f37320(registry, FUN_1424f66f0());
    FUN_140f37320(registry, FUN_142539410());
    FUN_140f37170(registry, FUN_140f39710());
    FUN_140f37170(registry, FUN_140f38dc0());
    FUN_140f37170(registry, FUN_142548530());
    FUN_140f37170(registry, FUN_142547fd0());
    FUN_140f37170(registry, FUN_142547ad0());
    FUN_140f37170(registry, FUN_142548b70());
    FUN_140f37170(registry, FUN_1425049a0());
    FUN_140f37170(registry, FUN_1425028e0());
    FUN_140f37170(registry, FUN_14253fff0());
    FUN_140f37170(registry, FUN_142547010());
    FUN_140f37170(registry, FUN_140282d10());
    FUN_140f37170(registry, FUN_14253f280());
    FUN_140f37170(registry, FUN_140283a80());
    FUN_140f37170(registry, FUN_1425492f0());
    FUN_140f37170(registry, FUN_14252e3b0());
    FUN_140f37170(registry, FUN_142543e70());
    FUN_140f37170(registry, FUN_14254b4c0());
    FUN_140f37170(registry, FUN_1424f8360());
    FUN_140f37170(registry, FUN_140f3f120());
    FUN_140f37170(registry, FUN_140f37de0());
    FUN_140f37170(registry, FUN_140f3bf60());
    FUN_140f37170(registry, FUN_14254d7d0());
    FUN_140f37170(registry, FUN_14254e800());
    FUN_140f37170(registry, FUN_140f3a950());
    FUN_140f37170(registry, FUN_140f3ce80());
    FUN_140f37170(registry, FUN_14254f8e0());
    FUN_140f37170(registry, FUN_140280da0());
    FUN_140f37170(registry, FUN_142550a50());
    FUN_140f37170(registry, FUN_142551470());
    return registry;
}
}   // namespace f4m_140f30e30
