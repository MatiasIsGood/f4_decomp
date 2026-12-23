// src/f4staging/f4blk_141e20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141e21030
namespace f4m_141e21030 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
};

struct Object2
{
    int m0; // +0x0
};


void FUN_141e21030(Object* apArg1, Object2* apArg2)
{
    apArg1->vf1(apArg2->m0);
}
}   // namespace f4m_141e21030

// @f4 0x141e21040
namespace f4m_141e21040 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_141e21040(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_141e21040

// @f4 0x141e21050
namespace f4m_141e21050 {
struct hkThreadMemory
{
    virtual ~hkThreadMemory();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNum, int& reqNumInOut);
    uint8_t pad08[0x1b8];
};

void* FUN_141e20f60(hkThreadMemory* obj, int numBytes);
void FUN_141e20fc0(hkThreadMemory* obj, void* p, int numBytes);
void FUN_1417c6070(void* dst, const void* src, int numBytes);

// src: PC_PDB_2019 0x141e21050
void* hkThreadMemory::bufRealloc(void* pold, int oldNum, int& reqNumInOut)
{
    int copyNum = oldNum;
    void* result = FUN_141e20f60(this, reqNumInOut);
    if (result != 0)
    {
        if (reqNumInOut < copyNum)
            copyNum = reqNumInOut;
        FUN_1417c6070(result, pold, copyNum);
    }
    FUN_141e20fc0(this, pold, oldNum);
    return result;
}
}   // namespace f4m_141e21050

// @f4 0x141e210d0
namespace f4m_141e210d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void** ptrs, int numPtrs, int blockSize);
};

class hkThreadMemory : public hkMemoryAllocator
{
public:
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);

private:
    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    unsigned char m_free_list[272];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};

// src: PC_PDB_2019 0x141e210d0
void hkThreadMemory::blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize)
{
    if (blockSize <= 0x2000)
    {
        for (int index = 0; index < numPtrs; ++index)
            ptrsOut[index] = blockAlloc(blockSize);
        return;
    }

    m_memory->blockAllocBatch(ptrsOut, numPtrs, blockSize);
}
}   // namespace f4m_141e210d0

// @f4 0x141e21170
namespace f4m_141e21170 {
class hkMemoryAllocator_e21170
{
public:
    virtual ~hkMemoryAllocator_e21170();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void** ptrs, int numPtrs, int blockSize);
};

class hkThreadMemory_e21170 : public hkMemoryAllocator_e21170
{
public:
    virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);

private:
    hkMemoryAllocator_e21170* m_memory;
    int m_maxNumElemsOnFreeList;
    unsigned char m_free_list[272];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};

// src: PC_PDB_2019 0x141e21170
void hkThreadMemory_e21170::blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize)
{
    if (blockSize <= 0x2000)
    {
        for (int index = 0; index < numPtrs; ++index)
            blockFree(ptrsIn[index], blockSize);
        return;
    }

    m_memory->blockFreeBatch(ptrsIn, numPtrs, blockSize);
}
}   // namespace f4m_141e21170

// @f4 0x141e21210
namespace f4m_141e21210 {
extern const char DAT_142e454d8;

struct ThreadMemoryBlock_141e21210
{
    void* ptr;                              
    uint32_t size;                          
};

struct ThreadMemory_141e21210
{
    const void* vtable;                     
    uint64_t unk08;                         
    uint64_t unk10;                         
    ThreadMemoryBlock_141e21210 blocks[17]; 
};

void FUN_141e21730(ThreadMemory_141e21210* self);
void FUN_141e212e0(ThreadMemory_141e21210* self, uint32_t first, uint32_t second);

ThreadMemory_141e21210* FUN_141e21210(ThreadMemory_141e21210* self)
{
    self->vtable = &DAT_142e454d8;
    int index = 16;
    ThreadMemoryBlock_141e21210* block = self->blocks;
    do {
        --index;
        block->ptr = 0;
        block->size = 0;
        ++block;
    } while (index >= 0);
    FUN_141e21730(self);
    FUN_141e212e0(self, 0, 8);
    return self;
}
}   // namespace f4m_141e21210

// @f4 0x141e21270
namespace f4m_141e21270 {
extern const char DAT_142e454d8;

void FUN_141e21730(void* self);
void FUN_141e212e0(void* self, void* arg, int count);

struct hkThreadMemory1
{
    void* vtable;
    void* m_memory;
    int m_maxNumElemsOnFreeList;
    struct FreeList1
    {
        void* ptr;
        uint32_t count;
        uint32_t unk0c;
    } m_free_list[17];
};

hkThreadMemory1* FUN_141e21270(hkThreadMemory1* self, void* arg)
{
    self->vtable = (void*)&DAT_142e454d8;
    hkThreadMemory1::FreeList1* bucket = self->m_free_list;
    for (int i = 16; i >= 0; --i, ++bucket)
    {
        bucket->ptr = nullptr;
        bucket->count = 0;
    }
    FUN_141e21730(self);
    FUN_141e212e0(self, arg, 8);
    return self;
}
}   // namespace f4m_141e21270

// @f4 0x141e212e0
namespace f4m_141e212e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};


void FUN_141e212e0(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg2 != 0)
    {
        apArg1->m8 = apArg2;
        apArg1->m10 = apArg3;
        return;
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_141e212e0

// @f4 0x141e21300
namespace f4m_141e21300 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryRow
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
};

class hkThreadMemory
{
public:
    virtual void releaseCachedMemory();
    friend void FUN_141e21300(hkThreadMemory* object);
protected:
    void clearRow(int index);
public:
    uint8_t unknown008[0x18];
    MemoryRow unknown020[0x11];
};

void FUN_141e21300(hkThreadMemory* object)
{
    for (int index = 0x10; index >= 0; --index)
    {
        if (object->unknown020[index].unknown000 != 0)
            object->clearRow(index);
    }
}
}   // namespace f4m_141e21300

// @f4 0x141e21350
namespace f4m_141e21350 {
// src: PC_PDB_2019 (class name and member names; layout from the pack)
class hkThreadMemory : public hkMemoryAllocator {
public:
    enum {
        MEMORY_MAX_ALL_ROW = 17
    };

    // One row's cache of free blocks.  Reasoned layout.
    struct FreeList {
        void* m_head;
        int m_numElem;
    };

    hk_size_t getCachedSizeUnchecked();

    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[MEMORY_MAX_ALL_ROW];
    int m_row_to_size_lut[MEMORY_MAX_ALL_ROW];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};

// src: PC_PDB_2019 0x141e21350
hk_size_t hkThreadMemory::getCachedSizeUnchecked()
{
    int totalSize = 0;
    for (int i = 0; i < MEMORY_MAX_ALL_ROW; i++) {
        totalSize += m_free_list[i].m_numElem * m_row_to_size_lut[i];
    }
    return totalSize;
}
}   // namespace f4m_141e21350

// @f4 0x141e213c0
namespace f4m_141e213c0 {
class hkMemoryAllocator
{
public:
    struct MemoryStatistics
    {
        int64_t m_allocated;        // 0x00
        int64_t m_inUse;            // 0x08
        int64_t m_peakInUse;        // 0x10
        int64_t m_available;        // 0x18
        int64_t m_totalAvailable;   // 0x20
        int64_t m_largestBlock;     // 0x28
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

class hkThreadMemory : public hkMemoryAllocator
{
public:
    struct FreeList
    {
        void* m_head;               // 0x00
        int m_numElements;          // 0x08
        int m_pad;
    };

    virtual void getMemoryStatistics(MemoryStatistics& u) const;

    hkMemoryAllocator* m_memory;    // 0x08
    int m_maxNumElemsOnFreeList;    // 0x10
    FreeList m_free_list[17];       // 0x18
    int m_row_to_size_lut[17];      // 0x128
};

// src: PC_PDB_2019 0x141e213c0
void hkThreadMemory::getMemoryStatistics(MemoryStatistics& u) const
{
    u.m_allocated = -1;
    u.m_inUse = -1;
    u.m_peakInUse = -1;
    int64_t available = 0;
    for (int i = 0; i < 17; i++)
        available += m_free_list[i].m_numElements * m_row_to_size_lut[i];
    u.m_available = available;
    u.m_totalAvailable = -1;
    u.m_largestBlock = -1;
}
}   // namespace f4m_141e213c0

// @f4 0x141e21460
namespace f4m_141e21460 {
class hkMemoryAllocator
{
public:
    virtual void* allocatorFn0();
    virtual void* allocatorFn1();
    virtual void* allocatorFn2();
    virtual void* allocatorFn3();
    virtual void* allocatorFn4();
    virtual void* allocatorFn5();
    virtual void* allocatorFn6();
    virtual void* allocatorFn7();
    virtual void* allocatorFn8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;
};

struct hkThreadMemory : hkMemoryAllocator
{
    struct FreeList
    {
        void* m_blocks;
        int m_numBlocks;
    };

    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[17];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];

    virtual int getAllocatedSize(void const* obj, int numBytes) const;
};

// src: PC_PDB_2019 0x141e21460
int hkThreadMemory::getAllocatedSize(void const* obj, int numBytes) const
{
    if (numBytes <= 8192)
    {
        int row;
        if (numBytes <= 640)
        {
            __int64 index = (numBytes + 15) >> 4;
            row = m_small_size_to_row_lut[index];
        }
        else
        {
            __int64 index = (numBytes - 1) >> 10;
            row = m_large_size_to_row_lut[index];
        }
        numBytes = m_row_to_size_lut[row];
    }
    return m_memory->getAllocatedSize(obj, numBytes);
}
}   // namespace f4m_141e21460

// @f4 0x141e214c0
namespace f4m_141e214c0 {
// Havok 2014.1 hkThreadMemory.h
class hkThreadMemory : public hkMemoryAllocator
{
	public:
		struct FreeList
		{
			FreeList() : m_head(0), m_numElem(0) {}
			void put( void* p )
			{
				m_numElem += 1;
				FreeElem* fl = static_cast<FreeElem*>(p);
				fl->m_next = m_head;
				m_head = fl;
			}

			struct FreeElem	{ FreeElem* m_next; };
			FreeElem* m_head;
			int m_numElem;
		};

		virtual void* blockAlloc( int numBytes );
		virtual void blockFree( void* p, int numBytes );
		virtual void getMemoryStatistics( MemoryStatistics& u ) const;
		virtual int getAllocatedSize(const void* obj, int nbytes) const;

		enum
		{
			MEMORY_MAX_SMALL_ROW  = 13,
			MEMORY_MAX_ALL_ROW = (MEMORY_MAX_SMALL_ROW+4)
		};

	protected:

		enum { BATCH_SIZE=4 };

		void* onRowEmpty(int row);

	public:

		hkMemoryAllocator* m_memory;
		int m_maxNumElemsOnFreeList;
		FreeList m_free_list[MEMORY_MAX_ALL_ROW];
		int m_row_to_size_lut[MEMORY_MAX_ALL_ROW];
};

// src: PC_PDB_2019 0x141e214c0
void* hkThreadMemory::onRowEmpty(int row)
{
	if ( m_maxNumElemsOnFreeList == 0 )
	{
		return m_memory->blockAlloc( m_row_to_size_lut[row] );
	}
	else
	{
		void* ptrs[BATCH_SIZE];
		int numPtrs = hkMath::min2( m_maxNumElemsOnFreeList, (int)BATCH_SIZE );
		m_memory->blockAllocBatch( ptrs, numPtrs, m_row_to_size_lut[row] );
		FreeList& fl = m_free_list[row];
		for ( int i = 1; i < numPtrs; ++i )
		{
			fl.put( ptrs[i] );
		}
		return ptrs[0];
	}
}
}   // namespace f4m_141e214c0

// @f4 0x141e21570
namespace f4m_141e21570 {
// Havok 2014.1 hkThreadMemory.h
class hkThreadMemory : public hkMemoryAllocator
{
	public:
		struct FreeList
		{
			FreeList() : m_head(0), m_numElem(0) {}
			void put( void* p )
			{
				m_numElem += 1;
				FreeElem* fl = static_cast<FreeElem*>(p);
				fl->m_next = m_head;
				m_head = fl;
			}
			void* get()
			{
				if(void* p = m_head)
				{
					m_numElem -= 1;
					m_head = m_head->m_next;
					return p;
				}
				return 0;
			}

			struct FreeElem	{ FreeElem* m_next; };
			FreeElem* m_head;
			int m_numElem;
		};

		virtual void* blockAlloc( int numBytes );
		virtual void blockFree( void* p, int numBytes );
		virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);
		virtual void getMemoryStatistics( MemoryStatistics& u ) const;
		virtual int getAllocatedSize(const void* obj, int nbytes) const;

		enum
		{
			MEMORY_MAX_SMALL_ROW  = 13,
			MEMORY_MAX_ALL_ROW = (MEMORY_MAX_SMALL_ROW+4)
		};

	protected:

		enum { BATCH_SIZE=4 };

		void onRowFull(int row, void* p);

	public:

		hkMemoryAllocator* m_memory;
		int m_maxNumElemsOnFreeList;
		FreeList m_free_list[MEMORY_MAX_ALL_ROW];
		int m_row_to_size_lut[MEMORY_MAX_ALL_ROW];
};

// src: PC_PDB_2019 0x141e21570
void hkThreadMemory::onRowFull(int row, void* p)
{
	const int blockSize = m_row_to_size_lut[row];
	if ( m_maxNumElemsOnFreeList == 0 )
	{
		m_memory->blockFree( p, blockSize );
	}
	else
	{
		// give half of the list back to the main memory, in batches
		const int keep = m_maxNumElemsOnFreeList / 2;
		FreeList& fl = m_free_list[row];
		int numElem = fl.m_numElem;
		while ( numElem > keep )
		{
			void* ptrs[BATCH_SIZE];
			int numPtrs = hkMath::min2( (int)BATCH_SIZE, numElem - keep );
			for ( int i = 0; i < numPtrs; ++i )
			{
				ptrs[i] = fl.get();
			}
			numElem -= numPtrs;
			m_memory->blockFreeBatch( ptrs, numPtrs, blockSize );
		}
		fl.put( p );
	}
}
}   // namespace f4m_141e21570

// @f4 0x141e21680
namespace f4m_141e21680 {
// Havok's per-thread small-block cache: returns every cached block of one size row to the parent allocator.

namespace hkMath {
template <typename T>
inline T min2(T x, T y)
{
    return x < y ? x : y;
}
}

// src: RTTI (class key)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);
};

// src: RTTI (class key)
class hkThreadMemory : public hkMemoryAllocator {
public:
    enum { MAX_ROW = 17, BATCH_SIZE = 4 };

    // A singly linked list of free blocks of one size.
    struct Stack {
        Stack* m_next;
    };

    struct FreeList {
        void* get()
        {
            if (m_head) {
                m_numElem--;
                Stack* result = m_head;
                m_head = m_head->m_next;
                return result;
            }
            return 0;
        }

        Stack* m_head;   // 00
        int m_numElem;   // 08
        int unk0C;       // 0C
    };

    void clearRow(int rowIndex);

    hkMemoryAllocator* m_memory;           // 08
    uint64_t unk10;                        // 10
    FreeList m_free_list[MAX_ROW];         // 18
    int m_row_to_size_lut[MAX_ROW];        // 128
};

// src: PC_PDB_2019 0x141e21680
void hkThreadMemory::clearRow(int rowIndex)
{
    int blockSize = m_row_to_size_lut[rowIndex];
    FreeList& flist = m_free_list[rowIndex];
    int numElem = flist.m_numElem;
    while (numElem > 0) {
        void* blocks[BATCH_SIZE];
        int n = hkMath::min2(int(BATCH_SIZE), numElem);
        for (int i = 0; i < n; ++i) {
            blocks[i] = flist.get();
        }
        numElem -= n;
        m_memory->blockFreeBatch(blocks, n, blockSize);
    }
}
}   // namespace f4m_141e21680

// @f4 0x141e21730
namespace f4m_141e21730 {
// Per-thread small-block memory: free lists per size row plus the size/row lookup tables.
class hkThreadMemory
{
public:
    enum
    {
        MEMORY_MAX_ALL_ROW = 17,
        MEMORY_SMALL_BLOCK_RSHIFT_BITS = 4,
        MEMORY_MAX_SIZE_SMALL_BLOCK = 640,
        MEMORY_LARGE_BLOCK_RSHIFT_BITS = 10,
        MEMORY_MAX_SIZE_LARGE_BLOCK = 8192,
        MEMORY_SMALL_ROWS = (MEMORY_MAX_SIZE_SMALL_BLOCK >> MEMORY_SMALL_BLOCK_RSHIFT_BITS) + 1,
        MEMORY_LARGE_ROWS = MEMORY_MAX_SIZE_LARGE_BLOCK >> MEMORY_LARGE_BLOCK_RSHIFT_BITS
    };

    struct Stack
    {
        void* m_head;
        int m_numElem;
    };

    // Maps an allocation size to the free-list row that serves it.
    static __forceinline int constSizeToRow(int size)
    {
        if (size <= 16) return 1;
        if (size <= 32) return 2;
        if (size <= 48) return 3;
        if (size <= 64) return 4;
        if (size <= 96) return 5;
        if (size <= 128) return 6;
        if (size <= 160) return 7;
        if (size <= 192) return 8;
        if (size <= 256) return 9;
        if (size <= 320) return 10;
        if (size <= 512) return 11;
        if (size <= 640) return 12;
        if (size <= 1024) return 13;
        if (size <= 2048) return 14;
        if (size <= 4096) return 15;
        if (size <= 8192) return 16;
        __debugbreak();
        return -1;
    }

    void initLookupTables();

    void* m_vtable;                                               // 0x000
    void* m_memory;                                               // 0x008
    int m_maxNumElemsOnFreeList;                                  // 0x010
    Stack m_free_list[MEMORY_MAX_ALL_ROW];                        // 0x018
    int m_row_to_size_lookup_table[MEMORY_MAX_ALL_ROW];           // 0x128
    char m_small_size_to_row_lookup_table[MEMORY_SMALL_ROWS];     // 0x16c
    int m_large_size_to_row_lookup_table[MEMORY_LARGE_ROWS];      // 0x198
};

// src: reasoned name (fills hkThreadMemory size<->row lookup tables) 0x141e21730
// Builds the size-to-row and row-to-size lookup tables.
void hkThreadMemory::initLookupTables()
{
    for (int i = 0; i <= (MEMORY_MAX_SIZE_SMALL_BLOCK >> MEMORY_SMALL_BLOCK_RSHIFT_BITS); i++)
    {
        int size = i << MEMORY_SMALL_BLOCK_RSHIFT_BITS;
        int row = constSizeToRow(size);
        m_small_size_to_row_lookup_table[i] = char(row);
        m_row_to_size_lookup_table[row] = size;
    }

    for (int i = 0; i < MEMORY_LARGE_ROWS; i++)
    {
        int size = (i + 1) << MEMORY_LARGE_BLOCK_RSHIFT_BITS;
        int row = constSizeToRow(size);
        m_large_size_to_row_lookup_table[i] = row;
        m_row_to_size_lookup_table[row] = size;
    }
}
}   // namespace f4m_141e21730

// @f4 0x141e21990
namespace f4m_141e21990 {
// The smaller of two integers.
int32_t FUN_141e21990(int32_t a, int32_t b)
{
    return a < b ? a : b;
}
}   // namespace f4m_141e21990

// @f4 0x141e219a0
namespace f4m_141e219a0 {
void** FUN_141e219a0(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_141e219a0

// @f4 0x141e219b0
namespace f4m_141e219b0 {
// Reference: FNV hkpconstraintatomutil.cpp bucket thresholds. Target returns ordinal and breaks on unsupported size.
int FUN_141e219b0(int size){
if(size<=16)return 1;
if(size<=32)return 2;
if(size<=48)return 3;
if(size<=64)return 4;
if(size<=96)return 5;
if(size<=128)return 6;
if(size<=160)return 7;
if(size<=192)return 8;
if(size<=256)return 9;
if(size<=320)return 10;
if(size<=512)return 11;
if(size<=640)return 12;
if(size<=1024)return 13;
if(size<=2048)return 14;
if(size<=4096)return 15;
if(size<=8192)return 16;
__debugbreak();return -1;
}
}   // namespace f4m_141e219b0

// @f4 0x141e21a90
namespace f4m_141e21a90 {
struct FreeList_141e21a90 {
    void** head;
    int count;
};

// Pops a block off the free list (null when it is empty).
void** FUN_141e21a90(FreeList_141e21a90* list)
{
    void** block = list->head;
    if (block) {
        --list->count;
        list->head = static_cast<void**>(*block);
        return block;
    }
    return block;
}
}   // namespace f4m_141e21a90

// @f4 0x141e21ab0
namespace f4m_141e21ab0 {
struct LookupTable_141e21ab0
{
    uint8_t unk000[0x16c];
    int8_t smallTable[0x2c];      
    uint32_t unk198[0x3a];        
};

int FUN_141e21ab0(LookupTable_141e21ab0* table, int index)
{
    if (index <= 0x280)
    {
        int shifted = (index + 0xf) >> 4;
        return table->smallTable[shifted];
    }
    else
    {
        int shifted = (index - 1) >> 10;
        return (int)table->unk198[shifted];
    }
}
}   // namespace f4m_141e21ab0

// @f4 0x141e21af0
namespace f4m_141e21af0 {
// A node of an intrusive singly linked list: the link is its first member.
struct ListNode_141e21af0
{
	ListNode_141e21af0* m_next;  // 00
};

// The head of an intrusive singly linked list with a count of its nodes.
struct NodeStack_141e21af0
{
	ListNode_141e21af0* m_head;  // 00
	int m_count;                 // 08

	void FUN_141e21af0(ListNode_141e21af0* a_node);
};

// Pushes a_node onto the front of the list.
void NodeStack_141e21af0::FUN_141e21af0(ListNode_141e21af0* a_node)
{
	++m_count;
	a_node->m_next = m_head;
	m_head = a_node;
}
}   // namespace f4m_141e21af0

// @f4 0x141e21b00
namespace f4m_141e21b00 {
struct Object_141e21b00
{
    uint32_t FUN_141e21b00(int32_t index) const;

    uint8_t unk00[0x128];
    uint32_t values[1]; // 0x128
};

// Returns the value at the index.
uint32_t Object_141e21b00::FUN_141e21b00(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_141e21b00

// @f4 0x141e21cd0
namespace f4m_141e21cd0 {
extern "C" void FUN_141b0f450(void* self, void* other);
extern "C" void* FUN_141b0e330(void* self);
extern "C" void FUN_141b0e2f0(void* self, void* arg);
extern "C" void FUN_141b1e0b0(void* self);
extern "C" void FUN_14174c980(void* self);
extern "C" void* DAT_142c17408;
extern "C" void* DAT_142c17318;
extern "C" uint8_t DAT_142e9b628[];
extern "C" uint8_t DAT_142e9b698[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_141e21cd0 {
    void* vtbl0;
    void* vtbl8;
    uint8_t unk10[0x60];
    void* unk70;
};

extern "C" void FUN_141e21cd0(Cls_141e21cd0* self)
{
    self->vtbl0 = DAT_142e9b628;
    self->vtbl8 = DAT_142e9b698;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rax = FUN_141b0e330(DAT_1438cc980);
    if (rax == &self->vtbl8) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0e2f0(DAT_1438cc980, nullptr);
    }
    if (self->unk70 != nullptr) {
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(DAT_142c17408)(self->unk70, nullptr, 0x8000U);
    }
    reinterpret_cast<void(*)(void*)>(DAT_142c17318)(&self->unk10);
    FUN_141b1e0b0(&self->vtbl8);
    FUN_14174c980(self);
}
}   // namespace f4m_141e21cd0

// @f4 0x141e21d90
namespace f4m_141e21d90 {
class bhkThreadMemorySource;

void FUN_141e21e10(bhkThreadMemorySource* object, const uint32_t* value);

// src: RTTI (slot 1 of bhkThreadMemorySource's vtable); the function's name is not known. Hands the 32-bit value it is
// given, by address, to FUN_141e21e10.
void FUN_141e21d90(bhkThreadMemorySource* object, uint32_t value)
{
    FUN_141e21e10(object, &value);
}
}   // namespace f4m_141e21d90

// @f4 0x141e21db0
namespace f4m_141e21db0 {
extern "C" void FUN_141e239a0(void* self, void* ptr, int64_t index);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141e21db0 {
    uint8_t unk00[0x78];
    void* begin;
    uint8_t unk80[0x20];
    void* end;
};

extern "C" void FUN_141e21db0(Cls_141e21db0* self, void* ptr, uint32_t index)
{
    if (ptr >= self->begin && ptr < self->end) {
        FUN_141e239a0(self, ptr, static_cast<int64_t>(static_cast<int32_t>(index)));
        return;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, true);
}
}   // namespace f4m_141e21db0

// @f4 0x141e21f70
namespace f4m_141e21f70 {
extern "C" void FUN_141e239a0(void* self, void* ptr, int64_t index);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141e21db0 {
    uint8_t unk00[0x78];
    void* begin;
    uint8_t unk80[0x20];
    void* end;
};

extern "C" void FUN_141e21f70(Cls_141e21db0* self, void* ptr, uint32_t index)
{
    if (ptr >= self->begin && ptr < self->end) {
        FUN_141e239a0(self, ptr, static_cast<int64_t>(static_cast<int32_t>(index)));
        return;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, true);
}
}   // namespace f4m_141e21f70

// @f4 0x141e21fd0
namespace f4m_141e21fd0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);
extern "C" void FUN_141e239a0(void* self, void* ptr, int64_t size);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_141e21fd0 {
    uint8_t unk00[0x78];
    void* unk78;
    uint8_t unk80[0x20];
    void* unka0;
};

extern "C" void* FUN_141e21fd0(Cls_141e21fd0* self, void* dst, int32_t size, int32_t* srcLen)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* buf = reinterpret_cast<void*(*)(void*, int32_t*)>(vtbl[3])(self, srcLen);
    int32_t n = *srcLen;
    if (size < n) {
        n = size;
    }
    memcpy_s(buf, static_cast<size_t>(n), dst, static_cast<size_t>(n));
    if (dst >= self->unk78 && dst < self->unka0) {
        FUN_141e239a0(self, dst, static_cast<int64_t>(size));
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, dst, true);
    }
    return buf;
}
}   // namespace f4m_141e21fd0
