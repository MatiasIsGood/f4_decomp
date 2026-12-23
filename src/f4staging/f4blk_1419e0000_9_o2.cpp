// src/f4staging/f4blk_1419e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1419e9010
namespace f4m_1419e9010 {
struct Item_1419e9010 {
    Item_1419e9010* next;
};

struct Queue_1419e9010 {
    uint64_t unk00;
    uint64_t unk08;
    Item_1419e9010** headSlot;
    Item_1419e9010* tail;
    Item_1419e9010* freeList;
};

int FUN_1419e9aa0(Queue_1419e9010* queue, Item_1419e9010* item);

bool* FUN_1419e9010(Queue_1419e9010* queue, bool* empty, int maxCount, int* countOut)
{
    int count = 0;
    do {
        if (count >= maxCount)
            break;

        Item_1419e9010* item;
        if (queue->headSlot != 0) {
            item = *queue->headSlot;
            if (item == 0) {
                *countOut = count;
                *empty = true;
                queue->headSlot = 0;
                return empty;
            }
            if (FUN_1419e9aa0(queue, item)) {
                *queue->headSlot = item->next;
                item->next = queue->freeList;
                queue->freeList = item;
            } else {
                queue->headSlot = &item->next;
            }
        } else {
            item = queue->tail;
            if (item == 0) {
                *countOut = count;
                *empty = true;
                queue->headSlot = 0;
                return empty;
            }
            if (FUN_1419e9aa0(queue, item)) {
                queue->tail = item->next;
                item->next = queue->freeList;
                queue->freeList = item;
            } else {
                queue->headSlot = &item->next;
            }
        }
        ++count;
    } while (true);

    *countOut = count;
    *empty = queue->headSlot == 0;
    return empty;
}
}   // namespace f4m_1419e9010

// @f4 0x1419e9100
namespace f4m_1419e9100 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_1419e9700(Object*, void*);

void FUN_1419e9100(Object* apArg1)
{
    FUN_1419e9700(apArg1, apArg1->m20);
    apArg1->m20 = 0;
}
}   // namespace f4m_1419e9100

// @f4 0x1419e9130
namespace f4m_1419e9130 {
// Havok 2014.1 hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:

		typedef int ProviderId;
		typedef int AllocationId;

		enum StatusBits
		{
			STATUS_OVERHEAD,
			STATUS_USED,
			STATUS_UNUSED,
		};
		typedef hkEnum<StatusBits,hkInt8> Status;

		AllocationId addItem(ProviderId id, Status status, const void* address, int size);
};

// Havok 2014.1 hkFreeList.h
class hkFreeList
{
	public:

		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hkUint8* m_elementsAlloc;
			hkUint8* m_elements;
			hk_size_t m_numElements;
		};

	protected:

		void _moveTopToFree();

	public:

		int addToSnapshot(hkMemorySnapshot& snap, hkMemorySnapshot::Status usage, int parentId);

	protected:

		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:

		hk_size_t m_numFreeElements;
};

hkFreeList::Block* _sortByAllocationAddress( hkFreeList::Block* blocks );

// hkAlgorithm::sortList<hkFreeList::Element> (Havok 2014.1 hkSort.h), out-of-line copy the map does not name
hkFreeList::Element* FUN_1419ea040( hkFreeList::Element* head );

// src: PC_PDB_2019 0x1419e9130
int hkFreeList::addToSnapshot(hkMemorySnapshot& snap, hkMemorySnapshot::Status usage, int parentId)
{
	const hkMemorySnapshot::Status freeStatus = (usage == hkMemorySnapshot::STATUS_USED) ? hkMemorySnapshot::Status(hkMemorySnapshot::STATUS_UNUSED) : usage;

	for (Block* block = m_freeBlocks; block; block = block->m_next)
	{
		hkUint8* end = block->m_elements + block->m_numElements * m_elementSize;
		for (hkUint8* p = block->m_elements; p < end; p += m_elementSize)
		{
			snap.addItem(parentId, freeStatus, p, int(m_elementSize));
		}
	}

	if (m_activeBlocks || m_free)
	{
		m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
		_moveTopToFree();
		m_free = FUN_1419ea040(m_free);

		Element* curFree = m_free;
		for (Block* block = m_activeBlocks; block; block = block->m_next)
		{
			hkUint8* end = block->m_elements + block->m_numElements * m_elementSize;
			for (hkUint8* p = block->m_elements; p < end; p += m_elementSize)
			{
				if (p == (hkUint8*)curFree)
				{
					snap.addItem(parentId, freeStatus, p, int(m_elementSize));
					curFree = curFree->m_next;
				}
				else
				{
					snap.addItem(parentId, usage, p, int(m_elementSize));
				}
			}
		}
	}
	return 0;
}
}   // namespace f4m_1419e9130

// @f4 0x1419e92a0
namespace f4m_1419e92a0 {
class hkMemoryAllocator;

typedef unsigned char hkUint8;
typedef void (*hkMemoryWalkCallback)(void* start, unsigned __int64 size, bool allocated, int pool, void* param);

// src: PC_PDB_2019 (hkFreeList)
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;                        // 00
    };

    struct Block
    {
        Block* m_next;                          // 00
        void* m_base;                           // 08
        hkUint8* m_start;                       // 10
        unsigned __int64 m_numElements;         // 18
    };

    void walkMemory(hkMemoryWalkCallback callback, int pool, void* param);

protected:
    void _walkMemoryBlockList(Block* block, hkMemoryWalkCallback callback, int pool, void* param);
    void _moveTopToFree();

    Element* m_free;                            // 00
    unsigned __int64 m_elementSize;             // 08
    Block* m_lastIncrementalBlock;              // 10
    Block* m_activeBlocks;                      // 18
    Block* m_freeBlocks;                        // 20
    unsigned __int64 m_blockSize;               // 28
    unsigned __int64 m_align;                   // 30
    unsigned __int64 m_numBlockElements;        // 38
    hkUint8* m_top;                             // 40
    hkUint8* m_blockEnd;                        // 48
    hkMemoryAllocator* m_elementAllocator;      // 50
    hkMemoryAllocator* m_blockAllocator;        // 58
    unsigned __int64 m_totalNumElements;        // 60
    unsigned __int64 m_numFreeElements;         // 68
};

hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* blocks);

// hkAlgorithm::sortList<hkFreeList::Element> (template instance not bound in the symbol map, so called by address)
hkFreeList::Element* FUN_1419ea040(hkFreeList::Element* head);

// src: PC_PDB_2019 0x1419e92a0 (Havok/Common/Base/Memory/Allocator/FreeList/hkFreeList.cpp)
// Reports every element of the free list to the callback: free blocks first, then each element of the active blocks,
// flagged allocated unless it is on the (address-sorted) free element list.
void hkFreeList::walkMemory(hkMemoryWalkCallback callback, int pool, void* param)
{
    _walkMemoryBlockList(m_freeBlocks, callback, pool, param);

    if (m_activeBlocks == 0 && m_free == 0)
        return;

    m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
    _moveTopToFree();
    m_free = FUN_1419ea040(m_free);

    Element* freeElement = m_free;
    for (Block* block = m_activeBlocks; block; block = block->m_next)
    {
        hkUint8* cur = block->m_start;
        hkUint8* end = cur + m_elementSize * block->m_numElements;
        for (; cur < end; cur += m_elementSize)
        {
            if ((void*)cur == (void*)freeElement)
            {
                callback(cur, m_elementSize, false, pool, param);
                freeElement = freeElement->m_next;
            }
            else
            {
                callback(cur, m_elementSize, true, pool, param);
            }
        }
    }
}
}   // namespace f4m_1419e92a0

// @f4 0x1419e93a0
namespace f4m_1419e93a0 {
void* FUN_1419e93a0(void* base, uint64_t index)
{
    if (index <= 0x10)
        return (uint8_t*)base + 0x20;
    return (uint8_t*)base + index + 0x10;
}
}   // namespace f4m_1419e93a0

// @f4 0x1419e93c0
namespace f4m_1419e93c0 {
int FUN_1419e93c0(uint64_t *argument1)
{
  int value1;

  value1 = 0;
  for (; argument1 != (uint64_t *)0x0; argument1 = (uint64_t *)*argument1) {
    value1 = value1 + 1;
  }
  return value1;
}
}   // namespace f4m_1419e93c0

// @f4 0x1419e93f0
namespace f4m_1419e93f0 {
void* FUN_1419ea030(void* handle);

struct PairHolder_1419e93f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* first;   
    void* second;  
};

int32_t FUN_1419e93f0(PairHolder_1419e93f0* holder, void** out)
{
    holder->first = FUN_1419ea030(holder->first);
    holder->second = FUN_1419ea030(holder->second);

    int32_t count = 0;
    if (holder->first != 0) {
        out[0] = holder->first;
        count = 1;
    }
    if (holder->second != 0) {
        out[count] = holder->second;
        ++count;
    }
    return count;
}
}   // namespace f4m_1419e93f0

// @f4 0x1419e9450
namespace f4m_1419e9450 {
// Havok 2014.1 hkFreeList.h
class hkFreeList
{
	public:

		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hkUint8* m_elementsAlloc;
			hkUint8* m_elements;
			hk_size_t m_numElements;
		};

		static hk_size_t __cdecl bestBlockSize(hk_size_t elementSpace, hk_size_t align);

	protected:

		void* addSpace();

		void _addBlockElements(Block* block)
		{
			m_top = block->m_elements;
			m_blockEnd = block->m_elements + block->m_numElements * m_elementSize;
		}

	protected:

		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:

		hk_size_t m_numFreeElements;
};

// src: PC_PDB_2019 0x1419e9450
void* hkFreeList::addSpace()
{
	if (m_freeBlocks)
	{
		Block* block = m_freeBlocks;
		m_freeBlocks = block->m_next;

		_addBlockElements(block);

		block->m_next = m_activeBlocks;
		m_activeBlocks = block;

		m_numFreeElements--;

		void* data = reinterpret_cast<void*>(m_top);
		m_top += m_elementSize;
		return data;
	}

	if (m_blockSize <= 0)
	{
		hk_size_t numElements = hkMath::max2(hk_size_t(1), hk_size_t(256) / m_elementSize);
		m_blockSize = bestBlockSize(m_elementSize * numElements, m_align);
	}

	Block* block;
	if (m_blockAllocator)
	{
		block = static_cast<Block*>(m_blockAllocator->blockAlloc(sizeof(Block)));
		if (!block)
		{
			return 0;
		}

		int size = int(m_blockSize);
		void* mem = m_elementAllocator->bufAlloc(size);
		if (!mem)
		{
			m_blockAllocator->blockFree(block, sizeof(Block));
			return 0;
		}

		block->m_elementsAlloc = static_cast<hkUint8*>(mem);

		// HK_NEXT_MULTIPLE_OF (Havok 2014.1 hkBaseDefs.h)
		hkUint8* start = (hkUint8*)( ((hk_size_t(mem)) + ((m_align)-1)) & (~((m_align)+(hk_size_t(mem))*0-1)) );

		if (start == mem && size == int(m_blockSize))
		{
			block->m_numElements = m_numBlockElements;
			block->m_elements = static_cast<hkUint8*>(mem);
		}
		else
		{
			hk_size_t numElements = (size - (start - static_cast<hkUint8*>(mem))) / m_elementSize;
			block->m_elements = start;
			block->m_numElements = numElements;
		}
	}
	else
	{
		int size = int(m_blockSize);
		void* mem = m_elementAllocator->bufAlloc(size);
		if (!mem)
		{
			return 0;
		}

		block = static_cast<Block*>(mem);

		// HK_NEXT_MULTIPLE_OF (Havok 2014.1 hkBaseDefs.h)
		hkUint8* start = (hkUint8*)( ((hk_size_t(block + 1)) + ((m_align)-1)) & (~((m_align)+(hk_size_t(block + 1))*0-1)) );
		block->m_elementsAlloc = 0;

		block->m_numElements = (size - (start - static_cast<hkUint8*>(mem))) / m_elementSize;
		block->m_elements = start;
	}

	_addBlockElements(block);

	block->m_next = m_activeBlocks;
	m_activeBlocks = block;

	m_totalNumElements += block->m_numElements;
	m_numFreeElements += block->m_numElements - 1;

	void* data = reinterpret_cast<void*>(m_top);
	m_top += m_elementSize;
	return data;
}
}   // namespace f4m_1419e9450

// @f4 0x1419e9630
namespace f4m_1419e9630 {
int64_t FUN_1419e9630(uint64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = 0;
  for (value1 = (uint64_t *)*argument1; value1 != (uint64_t *)0x0; value1 = (uint64_t *)*value1)
  {
    value2 = value2 + 1;
  }
  value2 = value2 + (uint64_t)(argument1[9] - argument1[8]) / (uint64_t)argument1[1];
  for (value1 = (uint64_t *)argument1[4]; value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    value2 = value2 + value1[3];
  }
  return value2;
}
}   // namespace f4m_1419e9630

// @f4 0x1419e9690
namespace f4m_1419e9690 {
// src: PC_PDB_2019 0x1419e9690
// hkFreeList::_calcTotalNumElements
// Returns the number of elements held by the free list: the elements of its
// free blocks plus the elements of its active blocks.

class hkFreeList
{
public:
    struct Element;
    struct Block;

protected:
    unsigned __int64 _calcTotalNumElements() const;

    static unsigned __int64 _calcTotalNumElements(Block* block);

private:
    Element* m_free;                  // 0x00
    unsigned __int64 m_elementSize;   // 0x08
    Block* m_lastIncrementalBlock;    // 0x10
    Block* m_activeBlocks;            // 0x18
    Block* m_freeBlocks;              // 0x20
};

unsigned __int64 hkFreeList::_calcTotalNumElements() const
{
    return _calcTotalNumElements(m_freeBlocks) + _calcTotalNumElements(m_activeBlocks);
}
}   // namespace f4m_1419e9690

// @f4 0x1419e96d0
namespace f4m_1419e96d0 {
int64_t FUN_1419e96d0(uint64_t *argument1)
{
  int64_t value1;

  value1 = 0;
  for (; argument1 != (uint64_t *)0x0; argument1 = (uint64_t *)*argument1) {
    value1 = value1 + argument1[3];
  }
  return value1;
}
}   // namespace f4m_1419e96d0

// @f4 0x1419e9700
namespace f4m_1419e9700 {
// src: PC_PDB_2019 0x1419e9700
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);   // slot 2 (+0x10)
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);      // slot 4 (+0x20)
};

class hkFreeList
{
public:
    struct Block
    {
        Block* m_next;
        void* m_memory;
        void* m_pad10;
        unsigned __int64 m_numElements;
    };
    char pad[0x28];
    int m_blockSize;                        // +0x28
    char pad2c[0x24];
    hkMemoryAllocator* m_elementAllocator;  // +0x50
    hkMemoryAllocator* m_blockAllocator;    // +0x58
    unsigned __int64 m_totalNumElements;    // +0x60
    unsigned __int64 m_numFreeElements;     // +0x68
protected:
    int _freeBlocks(Block* cur);
};

int hkFreeList::_freeBlocks(Block* cur)
{
    int num = 0;
    while (cur)
    {
        m_totalNumElements -= cur->m_numElements;
        m_numFreeElements -= cur->m_numElements;
        num++;
        Block* next = cur->m_next;
        if (m_blockAllocator)
        {
            m_elementAllocator->bufFree(cur->m_memory, m_blockSize);
            m_blockAllocator->blockFree(cur, sizeof(Block));
        }
        else
        {
            m_elementAllocator->bufFree(cur, m_blockSize);
        }
        cur = next;
    }
    return num;
}
}   // namespace f4m_1419e9700

// @f4 0x1419e97b0
namespace f4m_1419e97b0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual int getAllocatedSize(const void* obj, int nbytes);  // 48
};

class hkFreeList
{
public:
	struct Block
	{
		Block* m_next;       // 00
		char* m_start;       // 08
		uint64_t unk10;      // 10
		uint64_t unk18;      // 18
	};

	size_t _calculateBlockAllocatedSize(Block* cur) const;

	uint8_t unk00[0x28];
	int m_blockSize;                        // 28
	uint8_t unk2C[0x24];
	hkMemoryAllocator* m_elementAllocator;  // 50
	hkMemoryAllocator* m_blockAllocator;    // 58
};

// src: PC_PDB_2019 0x1419e97b0
size_t hkFreeList::_calculateBlockAllocatedSize(Block* cur) const
{
	size_t total = 0;
	if (m_blockAllocator) {
		for (; cur; cur = cur->m_next) {
			total += m_blockAllocator->getAllocatedSize(cur, sizeof(Block));
			total += m_elementAllocator->getAllocatedSize(cur->m_start, m_blockSize);
		}
	} else {
		for (; cur; cur = cur->m_next)
			total += m_elementAllocator->getAllocatedSize(cur, m_blockSize);
	}
	return total;
}
}   // namespace f4m_1419e97b0

// @f4 0x1419e9870
namespace f4m_1419e9870 {
extern DWORD DAT_145b02960;

struct Allocator_1419e9870
{
    uint64_t unk00;                 
    uint64_t alignment;             
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    void* tlsValue;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
};

void FUN_1419e9870(Allocator_1419e9870* allocator, uint64_t start, uint64_t end, uint64_t size, void* tlsArg, uint64_t extra)
{
    void* tls = tlsArg;
    if (tls == 0) {
        tls = TlsGetValue(DAT_145b02960);
        tls = *(void**)((uint8_t*)tls + 0x58);
    }

    allocator->tlsValue = tls;
    allocator->unk00 = 0;
    allocator->unk18 = 0;
    allocator->unk20 = 0;
    allocator->unk58 = extra;
    allocator->unk28 = size;
    allocator->unk30 = end;
    allocator->unk40 = 0;
    allocator->unk48 = 0;
    allocator->unk68 = 0;
    allocator->unk60 = 0;
    allocator->unk10 = 0;

    uint64_t align = end;
    if (start < end) {
        align = end;
    } else {
        align = (start + end - 1) & ~(end - 1);
    }

    allocator->alignment = align;
    allocator->unk38 = size / align;
}
}   // namespace f4m_1419e9870

// @f4 0x1419e9920
namespace f4m_1419e9920 {
struct RangeNode_1419e9920 {
    RangeNode_1419e9920* next;
    uint8_t pad[8];
    uint8_t* begin;
    uint64_t count;
};

struct RangeList_1419e9920 {
    uint8_t pad[8];
    uint64_t stride;
};

void FUN_1419e9920(RangeList_1419e9920* list, RangeNode_1419e9920* node, void (*callback)(uint8_t*, uint64_t, int, int, void*), int arg4, void* arg5)
{
    if (!node)
        return;

    uint64_t stride = list->stride;
    do
    {
        uint8_t* begin = node->begin;
        uint8_t* end = begin + node->count * stride;
        while (begin < end)
        {
            callback(begin, stride, 0, arg4, arg5);
            stride = list->stride;
            begin += stride;
        }
        node = node->next;
    } while (node);
}
}   // namespace f4m_1419e9920

// @f4 0x1419e99d0
namespace f4m_1419e99d0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    char m_bool;
};

class hkMemoryAllocator;

class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    struct Block
    {
        Block* m_next;              // 0x00
        void* m_pad08;              // 0x08
        unsigned char* m_start;     // 0x10
        unsigned __int64 m_numElements; // 0x18
    };

    hkBool _checkFreeBlocks();

protected:
    unsigned __int64 _calcNumFreeElements() const;
    unsigned __int64 _calcTotalNumElements() const;

public:

    Element* m_free;                        // 0x00
    unsigned __int64 m_elementSize;         // 0x08
    Block* m_lastIncrementalBlock;          // 0x10
    Block* m_activeBlocks;                  // 0x18
    Block* m_freeBlocks;                    // 0x20
    unsigned __int64 m_blockSize;           // 0x28
    unsigned __int64 m_align;               // 0x30
    unsigned __int64 m_numBlockElements;    // 0x38
    unsigned char* m_top;                   // 0x40
    unsigned char* m_blockEnd;              // 0x48
    hkMemoryAllocator* m_elementAllocator;  // 0x50
    hkMemoryAllocator* m_blockAllocator;    // 0x58
    unsigned __int64 m_totalNumElements;    // 0x60
    unsigned __int64 m_numFreeElements;     // 0x68
};

// src: PC_PDB_2019 0x1419e99d0
hkBool hkFreeList::_checkFreeBlocks()
{
    if (_calcNumFreeElements() != m_numFreeElements)
        return false;
    if (_calcTotalNumElements() != m_totalNumElements)
        return false;

    Element* cur = m_free;
    while (cur)
    {
        unsigned __int64 addr = (unsigned __int64)cur;
        if ((addr & (m_align - 1)) != 0)
            return false;

        Block* block = m_activeBlocks;
        while (block)
        {
            unsigned __int64 start = (unsigned __int64)block->m_start;
            if (addr >= start && addr < start + block->m_numElements * m_elementSize)
                break;
            block = block->m_next;
        }
        if (!block)
            return false;

        unsigned __int64 offset = addr - (unsigned __int64)block->m_start;
        if (offset % m_elementSize != 0)
            return false;

        cur = cur->m_next;
    }
    return true;
}
}   // namespace f4m_1419e99d0

// @f4 0x1419e9c50
namespace f4m_1419e9c50 {
struct FreeList_1419e9c50
{
    void* head;          
    uint64_t stride;     
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t cursor;     
    uint64_t limit;      
};

void FUN_1419e9c50(FreeList_1419e9c50* list)
{
    uint64_t cursor = list->cursor;
    void* head = list->head;

    if (cursor < list->limit)
    {
        do
        {
            *(void**)cursor = head;
            head = (void*)cursor;
            cursor += list->stride;
        } while (cursor < list->limit);
    }

    list->head = head;
    list->limit = 0;
    list->cursor = 0;
}
}   // namespace f4m_1419e9c50

// @f4 0x1419e9c90
namespace f4m_1419e9c90 {
class hkFreeList
{
public:
    struct Block
    {
        Block* m_next;
        unsigned char* m_elementsAlloc;
        unsigned char* m_elements;
        unsigned __int64 m_numElements;
    };
};

// src: PC_PDB_2019 0x1419e9c90
hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* headPtr)
{
    if (!headPtr)
        return 0;

    hkFreeList::Block preHead;

    int insize = 1;
    hkFreeList::Block* p = headPtr;
    for (;;)
    {
        int nmerges = 0;
        preHead.m_next = 0;
        hkFreeList::Block* tail = &preHead;
        while (p)
        {
            ++nmerges;
            hkFreeList::Block* q = p;
            int psize = 0;
            while (psize < insize && q)
            {
                q = q->m_next;
                ++psize;
            }
            int qsize = insize;
            while (psize > 0 && qsize > 0 && q)
            {
                hkFreeList::Block* e;
                if (p->m_elementsAlloc <= q->m_elementsAlloc)
                {
                    e = p; p = p->m_next; --psize;
                }
                else
                {
                    e = q; q = q->m_next; --qsize;
                }
                tail->m_next = e;
                tail = e;
            }
            while (psize > 0)
            {
                tail->m_next = p;
                tail = p;
                p = p->m_next;
                --psize;
            }
            while (qsize > 0 && q)
            {
                tail->m_next = q;
                tail = q;
                q = q->m_next;
                --qsize;
            }
            p = q;
        }
        tail->m_next = 0;
        if (nmerges <= 1)
            return preHead.m_next;
        insize *= 2;
        p = preHead.m_next;
    }
}
}   // namespace f4m_1419e9c90

// @f4 0x1419e9d90
namespace f4m_1419e9d90 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e9d90)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1419e9d90 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1419e9d90* self, int size);

void* FUN_1419e9d90(int n, const char*) {
    StackAlloc_1419e9d90* s = reinterpret_cast<StackAlloc_1419e9d90*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1419e9d90

// @f4 0x1419e9de0
namespace f4m_1419e9de0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e9de0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1419e9de0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1419e9de0* self, void* ptr, int size);

void FUN_1419e9de0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1419e9de0* s = reinterpret_cast<StackAlloc_1419e9de0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1419e9de0

// @f4 0x1419e9e70
namespace f4m_1419e9e70 {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Memory/Allocator/FreeList/hkFreeList.h, Common/Base/Types/hkBaseTypes.h

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        __declspec(align(16)) T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    __declspec(align(16)) T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkFreeList::Element*, hkBool (*)(const hkFreeList::Element*, const hkFreeList::Element*)>(
    hkFreeList::Element** pArr, int d, int h, hkBool (*cmpLess)(const hkFreeList::Element*, const hkFreeList::Element*));
}   // namespace f4m_1419e9e70
