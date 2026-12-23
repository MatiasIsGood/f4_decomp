// src/f4staging/f4blk_1428e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x1428e6010
namespace f4m_1428e6010 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e6010(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e6010

// @f4 0x1428e6040
namespace f4m_1428e6040 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e6040(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e6040

// @f4 0x1428e6070
namespace f4m_1428e6070 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e6070(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e6070

// @f4 0x1428e60a0
namespace f4m_1428e60a0 {
// Vtable layout of the heap-block allocator: the release routine is the third
// entry (offset 0x10).  src: reasoned from allocator vtable slot 2.
struct BlockReleaseOps {
    void* reserved0;
    void* reserved1;
    void (*release)(void* allocator, void* block);
};

// An owning heap block: allocator object, data pointer just past the 0x10-byte
// allocation header, and the accompanying size/count word.
struct HeapBlock {
    void** allocator;
    void* data;
    void* count;
};

// Destroying the block releases its allocation and clears the owner's fields.
// src: reasoned — allocator vtable slot 2 (Deallocate), header 0x10, clears data/count.
void ReleaseHeapBlock(HeapBlock* block)
{
    void* data = block->data;
    if (data) {
        void** allocator = block->allocator;
        ((BlockReleaseOps*)*allocator)->release(allocator, static_cast<char*>(data) - 0x10);
    }
    memset(&block->data, 0, 2 * sizeof(void*));
}
}   // namespace f4m_1428e60a0

// @f4 0x1428e60d0
namespace f4m_1428e60d0 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e60d0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e60d0

// @f4 0x1428e6100
namespace f4m_1428e6100 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e6100(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e6100

// @f4 0x1428e6130
namespace f4m_1428e6130 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e6130(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e6130

// @f4 0x1428e6160
namespace f4m_1428e6160 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e6160(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e6160

// @f4 0x1428e6190
namespace f4m_1428e6190 {
class Allocator_1428e6190 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Deallocate(void* block);  // slot 2
};
struct Buffer_1428e6190 {
    Allocator_1428e6190* allocator;  // 00
    char* data;                      // 08
};

// Frees the data's block (16 bytes before it) through the allocator, if there is data.
void FUN_1428e6190(Buffer_1428e6190* buffer)
{
    char* data = buffer->data;
    if (data) {
        buffer->allocator->Deallocate(data - 0x10);
    }
}
}   // namespace f4m_1428e6190

// @f4 0x1428e61b0
namespace f4m_1428e61b0 {
struct BlockAllocator
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Deallocate(void* a_block);
};

// Two buffers whose blocks carry a 16-byte header in front of the data.
struct BufferPair
{
	BlockAllocator* m_allocator;
	char* m_first;
	char* m_second;
	int m_current;
	int m_count;
	int m_capacity;

	void FUN_1428e61b0();
};

void BufferPair::FUN_1428e61b0()
{
	if (m_first)
		m_allocator->Deallocate(m_first - 16);
	if (m_second)
		m_allocator->Deallocate(m_second - 16);
	m_current = -1;
	m_first = 0;
	m_second = 0;
	m_count = 0;
	m_capacity = 0;
}
}   // namespace f4m_1428e61b0

// @f4 0x1428e6200
namespace f4m_1428e6200 {
struct FUN_1428e6200_Struct
{
    void* allocator;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" void FUN_1428e6200(FUN_1428e6200_Struct* self)
{
    uint64_t p1 = self->unk08;
    if (p1 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p1 - 0x10));
    }

    uint64_t p2 = self->unk10;
    if (p2 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p2 - 0x10));
    }

    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(&self->unk1c) = 0;
}
}   // namespace f4m_1428e6200

// @f4 0x1428e6250
namespace f4m_1428e6250 {
// FUN_1428e6250 -- destructor: releases two allocator-backed smart-pointer
// members and clears them. src: stripped symbol; shape from disassembly.
struct RObj_1428e6250 { void** vtable; };

struct SmartPtrB {   // +0x20, torn down first
    RObj_1428e6250* alloc;
    void* ptr;
    void* aux;
    ~SmartPtrB()
    {
        void* p = ptr;
        if (p)
        {
            RObj_1428e6250* a = alloc;
            void* arg = (char*)p - 0x10;
            void** vt = a->vtable;
            ((void (*)(RObj_1428e6250*, void*))vt[2])(a, arg);
        }
        ptr = 0;
        aux = 0;
    }
};

struct SmartPtrA {   // +0x08, torn down second
    RObj_1428e6250* alloc;
    void* ptr;
    void* aux;
    ~SmartPtrA()
    {
        void* p = ptr;
        if (p)
        {
            RObj_1428e6250* a = alloc;
            void* arg = p ? (char*)p - 0x10 : 0;
            void** vt = a->vtable;
            ((void (*)(RObj_1428e6250*, void*))vt[2])(a, arg);
        }
        aux = 0; ptr = 0;
    }
};

struct Holder_1428e6250 {
    char pad[8];
    SmartPtrA m_a;
    SmartPtrB m_b;
    ~Holder_1428e6250();
};
Holder_1428e6250::~Holder_1428e6250()
{
}
}   // namespace f4m_1428e6250

// @f4 0x1428e62c0
namespace f4m_1428e62c0 {
namespace Umbra
{
    // src: RTTI for Allocator and reasoned names for its virtual operations
    class Allocator
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(size_t size, const char* description) = 0;
        virtual void deallocate(void* memory) = 0;
    };

    // src: Base::newArray symbol and reasoned names for the array cleanup
    struct Base
    {
        Allocator* allocator;

        void deleteArray(void* data) const
        {
            const size_t arrayHeaderSize = 16;
            if (data)
            {
                Allocator* owner = allocator;
                char* allocation = static_cast<char*>(data) - arrayHeaderSize;
                owner->deallocate(allocation);
            }
        }
    };

    // src: symbol names for Umbra arrays and reasoned field names
    struct ArrayStorage : Base
    {
        void* data;
        int size;
        int capacity;

        ~ArrayStorage()
        {
            deleteArray(data);
            data = nullptr;
            size = 0;
            capacity = 0;
        }
    };

    // src: reasoned name for the buffers and counters of a subdivision hash table
    // Q14: The buffer owner releases storage before the base resets the counters.
    struct HashState
    {
        Allocator* subdivisionAllocator;
        Allocator* hashAllocator;
        void* entries;
        void* buckets;
        int freeEntry;
        int size;
        int capacity;

        ~HashState()
        {
            freeEntry = -1;
            size = 0;
            capacity = 0;
        }
    };

    // src: reasoned name for the allocator and the state it owns
    struct HashStorage : HashState
    {
        ~HashStorage()
        {
            release(entries);
            release(buckets);
            entries = nullptr;
            buckets = nullptr;
        }

        // src: reasoned name for releasing a hash buffer via its allocation header
        void release(void* data)
        {
            if (data)
            {
                Allocator* owner = hashAllocator;
                const size_t arrayHeaderSize = 16;
                char* allocation = static_cast<char*>(data) - arrayHeaderSize;
                owner->deallocate(allocation);
            }
        }
    };

    // src: reasoned name for a hash table with two auxiliary arrays
    struct SubdivisionStorage : HashStorage
    {
        ArrayStorage nodes;
        ArrayStorage splits;

        ~SubdivisionStorage();
    };

    // src: reasoned destructor name from member destruction order
    SubdivisionStorage::~SubdivisionStorage()
    {
    }
}
}   // namespace f4m_1428e62c0

// @f4 0x1428e6380
namespace f4m_1428e6380 {
// Stand-in for the custom allocator/deleter held by the owning object.
struct Alloc_1428e6380
{
    virtual ~Alloc_1428e6380();
    virtual void reserved() = 0;
    virtual void deallocate(void* apBlock) = 0;
};

// The owning object at 0x1428e6380: allocator at +0x90, block at +0x98,
// block end at +0xa0. catchFlag exists only for the rethrow handler's read.
struct Owner_1428e6380
{
    unsigned char pad[0x90];
    void* allocator;
    void* block;
    void* blockEnd;
    volatile unsigned char catchFlag;
};

void FUN_1428e7440(Owner_1428e6380* object);

// src: PC_PDB_2019 0x1428e6380
void FUN_1428e6380(Owner_1428e6380* object)
{
    try
    {
        FUN_1428e7440(object);
    }
    catch (...)
    {
        (void)object->catchFlag;
        throw;
    }
    if (object->block != nullptr)
    {
        Alloc_1428e6380* allocator = (Alloc_1428e6380*)object->allocator;
        char* block = (char*)object->block;
        allocator->deallocate(block ? block - 0x10 : block);
    }
    object->block = nullptr;
    object->blockEnd = nullptr;
}
}   // namespace f4m_1428e6380

// @f4 0x1428e63d0
namespace f4m_1428e63d0 {
namespace Umbra {
class Allocator {
public:
  virtual ~Allocator();
  virtual void *allocate(size_t, const char *) = 0;
  virtual void deallocate(void *) = 0;
};

template <class T> class Array {
public:
  Allocator *m_allocator;
  T *m_data;
  int m_capacity;
  int m_size;

  static void freeArray(Allocator *allocator, T *array) {
    char *base = reinterpret_cast<char *>(array) - 16;
    int count = *reinterpret_cast<int *>(base);
    while (count)
      array[--count].~T();
    allocator->deallocate(base);
  }

  ~Array() {
    if (m_data)
      freeArray(m_allocator, m_data);
    m_data = 0;
    m_capacity = 0;
    m_size = 0;
  }
};
} // namespace Umbra
using namespace Umbra;

void FUN_1428e7440(void *self);

class GeneratorStorage {
public:
  char pad00[0x90];
  Array<int> a90;

  ~GeneratorStorage() { FUN_1428e7440(this); }
};

namespace Umbra {
class RuntimeTomeGenerator {
public:
  char pad00[0x68];
  Array<int> generatorTiles;
  char pad80[0x30];
  Array<int> firstIndices;
  Array<int> scratch;
  Array<int> emptyTiles;
  Array<int> af8;
  char pad110[0x38];
  Array<int> a148;
  Array<int> a160;
  char pad178[8];
  Array<int> a180;
  Array<int> a198;
  GeneratorStorage storage;

  ~RuntimeTomeGenerator();
};

// The outer destructor releases embedded members in reverse declaration order.
RuntimeTomeGenerator::~RuntimeTomeGenerator() {}
}
}   // namespace f4m_1428e63d0

// @f4 0x1428e6900
namespace f4m_1428e6900 {
struct Chunk_1428e6900
{
    void* base;         // 0x00
    char* cursor;       // 0x08
    uint64_t limit;     // 0x10
};

struct Mark_1428e6900
{
    uint32_t start;
    uint32_t end;
};

struct ScrapStack_1428e6900
{
    char pad00[8];
    Mark_1428e6900 marks[16];       // 0x08
    int topMark;                    // 0x88
    char pad8c[0xc];
    Chunk_1428e6900* chunks;        // 0x98
    char pada0[4];
    int chunkCount;                 // 0xa4

    void* FUN_1428e6900(uint32_t* outOffset, uint32_t size);
};

void* ScrapStack_1428e6900::FUN_1428e6900(uint32_t* outOffset, uint32_t size)
{
    uint32_t aligned = (size + 15) & 0xfffffff0;
    Chunk_1428e6900* chunk = &chunks[chunkCount - 1];
    char* block = chunk->cursor;
    memset(block, 0, aligned);
    chunk->cursor += aligned;
    *outOffset = marks[topMark].end - marks[topMark].start;
    marks[topMark].end += aligned;
    return block;
}
}   // namespace f4m_1428e6900

// @f4 0x1428e69c0
namespace f4m_1428e69c0 {
namespace Umbra {
class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(unsigned __int64 size, const char* info);
    virtual void deallocate(void* block);
};
}
Umbra::Allocator* FUN_1428e39d0();
namespace Umbra {
class DataPtr {
public:
    void* getPtr(void* base) const
    {
        if (!offset)
            return 0;
        return (unsigned char*)base + offset;
    }
    unsigned int offset;
};
struct StackFrame {
    unsigned int start;
    unsigned int end;
};
struct HeapBlock {
    unsigned char* base;
    unsigned char* cur;
    unsigned __int64 end;
};
template<class T>
inline void deleteArray(T* p, Allocator* a)
{
    if (p) {
        unsigned char* block = (unsigned char*)p - 16;
        // The array's element count is stored at the start of its 16-byte header.
        // Q14: the loop is empty for the element types used here
        int count = *(int*)block;
        for (int i = 0; i < count; i++)
            p[i].~T();
        a->deallocate(block);
    }
}
template<class T>
class Array {
public:
    Array(Allocator* a)
    {
        setAllocator(a);
        m_array = 0;
        m_capacity = 0;
        m_size = 0;
    }
    ~Array()
    {
        deleteArray(m_array, m_allocator);
        m_array = 0;
        m_capacity = 0;
        m_size = 0;
    }
    void setAllocator(Allocator* a)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = FUN_1428e39d0();
    }
    bool reset(int size);
    T& operator[](int index)
    {
        return m_array[index];
    }
    int getSize() const
    {
        return m_size;
    }
    Allocator* m_allocator;
    T* m_array;
    int m_capacity;
    int m_size;
};
class Vector3 {
public:
    Vector3()
    {
    }
    Vector3(float ax, float ay, float az)
        : x(ax), y(ay), z(az)
    {
    }
    Vector3& operator=(const Vector3& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
class AABB {
public:
    void setMin(const Vector3& v)
    {
        m_min = v;
    }
    void setMax(const Vector3& v)
    {
        m_max = v;
    }
    const Vector3& getMin() const
    {
        return m_min;
    }
    const Vector3& getMax() const
    {
        return m_max;
    }
    Vector3 m_min;
    Vector3 m_max;
};
struct ImpTile {
    int getNumPortals() const
    {
        return m_numPortals;
    }
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned int unk28;
    unsigned char m_flags;
    unsigned char unk2d;
    unsigned short unk2e;
    unsigned int unk30;
    unsigned short m_numPortals;
};
struct TileSlot {
    ImpTile* m_tile;
    unsigned __int64 unk08;
    unsigned int unk10;
    int m_numPortals;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
};
struct ClusterRange {
    int m_start;
    int m_count;
};
struct ClusterPortalBlock {
    ClusterRange m_range;
    int unk08;
    int unk0c;
    int unk10;
};
struct ExtTile {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};
struct KDTree {
    unsigned __int64 unk00;
};
}
struct UmbraTomeHeader {
    unsigned __int64 unk00;
    int m_size;
    int unk0c;
    int unk10;
    Umbra::AABB m_aabb;
    unsigned char unk2c[0x74];
    Umbra::DataPtr m_tiles;
    unsigned int unka4;
    unsigned __int64 unka8;
    unsigned int unkb0;
    Umbra::DataPtr m_clusterStarts;
    Umbra::DataPtr m_clusterPortalStarts;
};
struct UmbraTreeNode {
    int getNumExtPortals() const
    {
        return m_numExtPortals;
    }
    unsigned char unk00[0x7c];
    int m_numPortals;
    unsigned int m_portalBlocks;
    unsigned int unk84;
    unsigned __int64 unk88;
    int m_numExtPortals;
    unsigned char unk94[0x1c];
    int m_lastChild;
    int m_hasChildren;
    unsigned int m_childStarts;
};
namespace Umbra {
class RuntimeStructBuilder;
}
bool FUN_1428f2ea0(Umbra::RuntimeStructBuilder* builder, Umbra::Allocator* a, unsigned __int64 size);
namespace Umbra {
class RuntimeStructBuilder {
public:
    void init(Allocator* a)
    {
        m_allocator = a;
        m_blocks.setAllocator(a);
        FUN_1428f32c0(&m_blocks, 16);
        FUN_1428f32c0(&m_blocks, 0);
        m_stack[0].start = 0;
        m_stack[0].end = 0;
        m_depth = 0;
        m_building = 0;
        m_flag8d = 0;
    }
    void abortStruct()
    {
        m_depth--;
    }
    int popBlock()
    {
        m_stack[m_depth - 1].end = m_stack[m_depth].end;
        int size = (int)(m_stack[m_depth].end - m_stack[m_depth].start);
        m_depth--;
        return size;
    }
    static void FUN_1428f32c0(Array<HeapBlock>* a, int size);
    unsigned char* finish(Allocator* a);
    Allocator* m_allocator;
    StackFrame m_stack[16];
    int m_depth;
    unsigned char m_building;
    unsigned char m_flag8d;
    Array<HeapBlock> m_blocks;
    unsigned __int64 unka8;
};
namespace TomeCollection {
enum ErrorCode {
    SUCCESS = 0,
    ERROR_OUT_OF_MEMORY = 1,
    ERROR_INVALID_INPUT = 2,
    ERROR_ALREADY_EXISTS = 3
};
}
class RuntimeTomeGenerator {
public:
    struct ExternalPortal {
        int link;
    };
    struct ResultSize {
        int m_used;
        int m_numClusters;
    };
    struct Result {
        Allocator* m_allocator;
        unsigned char* m_tome;
        int m_capacity;
        ResultSize m_size;
    };
    TomeCollection::ErrorCode buildTome(Result& result, const Result* prev, unsigned __int64 heapSize);
    AABB& getAABBByIndex(AABB& out, int index);
    Allocator* m_allocator;
    Allocator* m_outputAllocator;
    int unk10;
    int m_workBitCount;
    int unk18;
    int m_finalBitCount;
    KDTree m_kdTree;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    UmbraTreeNode** m_trees;
    int m_numClusters;
    int unk64;
    Array<TileSlot> m_tiles;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    Array<int> m_clusterPortalStarts;
    Array<int> m_tileOrder;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    int unkf0;
    int m_numDataPtrs;
    Array<DataPtr> m_dataPtrs;
    int m_numTileOrder;
    bool m_partial;
    unsigned char unk115;
    unsigned short unk116;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    Array<int> m_prevTileMap;
    unsigned __int64 m_portalCursor;
    Array<RuntimeTomeGenerator::ExternalPortal> m_extPortals;
    Array<int> m_workBits;
    RuntimeStructBuilder m_builder;
    ExtTile* m_extTiles;
    TomeCollection::ErrorCode m_error;
};
}
using namespace Umbra;
bool FUN_1428f2ea0(RuntimeStructBuilder* builder, Allocator* a, unsigned __int64 size);
bool FUN_1428e76d0(RuntimeTomeGenerator* gen);
bool FUN_1428f2dd0(RuntimeStructBuilder* builder, unsigned __int64 size, unsigned __int64 alignment);
// @f4-second-body 0x1428e4800
inline UmbraTomeHeader* FUN_1428e4800(RuntimeStructBuilder* builder, DataPtr* out)
{
    unsigned int start = builder->m_stack[builder->m_depth].end;
    HeapBlock& block = builder->m_blocks.m_array[builder->m_blocks.m_size - 1];
    unsigned char* p = block.cur;
    memset(p, 0, 0x150);
    block.cur += 0x150;
    out->offset = builder->m_stack[builder->m_depth].end - builder->m_stack[builder->m_depth].start;
    builder->m_stack[builder->m_depth].end += 0x150;
    unsigned int end = builder->m_stack[builder->m_depth].end;
    builder->m_depth++;
    builder->m_stack[builder->m_depth].start = start;
    builder->m_stack[builder->m_depth].end = end;
    return (UmbraTomeHeader*)p;
}
void* FUN_1428e6900(RuntimeStructBuilder* builder, DataPtr* field, unsigned __int64 size);
bool FUN_1428ea720(RuntimeTomeGenerator* gen, UmbraTomeHeader* tome, RuntimeTomeGenerator::Result& out,
                   const RuntimeTomeGenerator::Result* prev);
bool FUN_1428f2fd0(Array<unsigned int>* a, int size);
void FUN_1428e9f20(RuntimeTomeGenerator* gen, Array<int>* neighbours, KDTree* tree, int depth, AABB* bounds,
                   int tile);
void FUN_1428eb8d0(RuntimeTomeGenerator* gen, int tile, Array<int>* neighbours,
                   const RuntimeTomeGenerator::Result* prev, int* numPortals);
void FUN_1428e8010(RuntimeTomeGenerator* gen, int tile);
void FUN_1428ee000(RuntimeTomeGenerator* gen, int tile, Array<int>* neighbours, bool external,
                   Array<unsigned int>* bits, const RuntimeTomeGenerator::Result* prev);
bool FUN_1428f01f0(RuntimeTomeGenerator* gen, ExtTile* ext, int numPortals, int tile,
                   const RuntimeTomeGenerator::Result* prev, Array<unsigned int>* bits, int portalCount);
void* FUN_1428ea4c0(RuntimeTomeGenerator* gen, DataPtr* slot, AABB& bounds, int index);
void FUN_1428e9380(RuntimeTomeGenerator* gen, int tile, int index, int depth, Array<unsigned int>* bits,
                   int* numPortals);
void FUN_1428e79f0(RuntimeTomeGenerator* gen, int cluster, int portal);
void FUN_1428eff80(RuntimeTomeGenerator* gen, int cluster);
struct UmbraPrevTome {
    unsigned char unk00[0x2c];
    unsigned int m_numBits;
};
// Umbra::RuntimeTomeGenerator::buildTome  // src: PDB 1.10.155
TomeCollection::ErrorCode RuntimeTomeGenerator::buildTome(Result& result, const Result* prev,
                                                          unsigned __int64 heapSize)
{
    m_builder.init(m_allocator);
    // Q14: the reference and the flag are shaped for the bytes
    const unsigned __int64& size = heapSize;
    bool ok = true;
    if (size)
        ok = FUN_1428f2ea0(&m_builder, m_outputAllocator, size);
    if (!ok)
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    result.m_size.m_used = 0;
    result.m_size.m_numClusters = 0;
    result.m_tome = 0;
    result.m_capacity = 0;
    result.m_allocator = 0;
    if (!FUN_1428e76d0(this))
        return m_error;
    if (!FUN_1428f2dd0(&m_builder, 0x150, 0x10000)) {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
    DataPtr tomePtr;
    UmbraTomeHeader* tome = FUN_1428e4800(&m_builder, &tomePtr);
    m_builder.m_building = 0;
    if (!FUN_1428ea720(this, tome, result, prev)) {
        m_builder.abortStruct();
        result.m_size.m_used = 0;
        result.m_size.m_numClusters = 0;
        result.m_tome = 0;
        result.m_capacity = 0;
        result.m_allocator = 0;
        return m_error;
    }
    m_workBits.setAllocator(m_allocator);
    m_extPortals.setAllocator(m_allocator);
    if (!m_workBits.reset(m_workBitCount) || !m_extPortals.reset(0x200)) {
        m_builder.abortStruct();
        result.m_size.m_used = 0;
        result.m_size.m_numClusters = 0;
        result.m_tome = 0;
        result.m_capacity = 0;
        result.m_allocator = 0;
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
    m_extPortals.reset(0);
    if (!FUN_1428f2dd0(&m_builder, m_numTileOrder * sizeof(ImpTile*) + 16, 0x10000)) {
        m_builder.abortStruct();
        result.m_size.m_used = 0;
        result.m_size.m_numClusters = 0;
        result.m_tome = 0;
        result.m_capacity = 0;
        result.m_allocator = 0;
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
    {
        ImpTile** tiles = (ImpTile**)FUN_1428e6900(&m_builder, &tome->m_tiles, m_numTileOrder * sizeof(ImpTile*));
        m_builder.m_building = 0;
        m_portalCursor = 0;
        // Q14: named reference shaped for the bytes
        Array<DataPtr>& dataPtrs = m_dataPtrs;
        dataPtrs.setAllocator(m_allocator);
        Array<unsigned int> bits(m_allocator);
        Array<int> neighbours(m_allocator);
        if (!m_dataPtrs.reset(m_numDataPtrs) || !FUN_1428f2fd0(&bits, 4) || !neighbours.reset(16)) {
            m_builder.abortStruct();
            result.m_size.m_used = 0;
            result.m_size.m_numClusters = 0;
            result.m_tome = 0;
            result.m_capacity = 0;
            result.m_allocator = 0;
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        }
        for (int i = 0; i < m_numTileOrder; i++) {
            int tile = m_tileOrder[i];
            ImpTile*& tileOut = tiles[i];
            tileOut = 0;
            if (tile < 0)
                continue;
            if (tile < m_tiles.getSize() && !(m_tiles[tile].m_tile->m_flags & 1))
                continue;
            memset(m_workBits.m_array, 0, m_workBits.m_size * sizeof(int));
            m_extPortals.reset(0);
            neighbours.reset(0);
            AABB bounds;
            if (tile >= m_tiles.getSize() || m_tiles[tile].m_numPortals != 0) {
                int portalCount = 0;
                bounds.setMin(tome->m_aabb.getMin());
                // Q14: named reference shaped for the bytes
                const AABB& box = tome->m_aabb;
                bounds.setMax(box.getMax());
                FUN_1428e9f20(this, &neighbours, &m_kdTree, 0, &bounds, tile);
                FUN_1428eb8d0(this, tile, &neighbours, prev, &portalCount);
                FUN_1428e8010(this, tile);
                FUN_1428ee000(this, tile, &neighbours, true, &bits, prev);
                int numPortals = tile >= m_tiles.getSize() ? 1 : m_tiles[tile].m_tile->getNumPortals();
                if (!FUN_1428f01f0(this, &m_extTiles[i], numPortals, tile, prev, &bits, portalCount)) {
                    m_builder.abortStruct();
                    result.m_size.m_used = 0;
                    result.m_size.m_numClusters = 0;
                    result.m_tome = 0;
                    result.m_capacity = 0;
                    result.m_allocator = 0;
                    return m_error;
                }
            }
            if (tile >= m_tiles.getSize()) {
                DataPtr* slot = &m_dataPtrs.m_array[tile - m_tiles.getSize()];
                tileOut = (ImpTile*)FUN_1428ea4c0(this, slot, getAABBByIndex(bounds, tile), i);
            } else {
                tileOut = m_tiles[tile].m_tile;
            }
            if (!tileOut) {
                m_builder.abortStruct();
                result.m_size.m_used = 0;
                result.m_size.m_numClusters = 0;
                result.m_tome = 0;
                result.m_capacity = 0;
                result.m_allocator = 0;
                return m_error;
            }
        }
        neighbours.reset(0);
        for (int i = 0; i < m_numTileOrder; i++) {
            int tile = m_tileOrder[i];
            if (tile < 0 || tile >= m_tiles.getSize() || (m_tiles[tile].m_tile->m_flags & 1))
                continue;
            int portalCount = 0;
            memset(m_workBits.m_array, 0, m_workBits.m_size * sizeof(int));
            m_extPortals.reset(0);
            if (prev && m_prevTileMap.m_size != 0 && m_prevTileMap.m_array[i] != -1) {
                unsigned int numBits = ((const UmbraPrevTome*)prev->m_tome)->m_numBits;
                if (!FUN_1428f2fd0(&bits, ((int)(numBits >> 5) + 31) >> 5)) {
                    m_builder.abortStruct();
                    result.m_size.m_used = 0;
                    result.m_size.m_numClusters = 0;
                    result.m_tome = 0;
                    result.m_capacity = 0;
                    result.m_allocator = 0;
                    m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
                    return TomeCollection::ERROR_OUT_OF_MEMORY;
                }
                memset(bits.m_array, 0, bits.m_size * 4);
            } else {
                FUN_1428f2fd0(&bits, 0);
            }
            FUN_1428e9380(this, tile, i, 0, &bits, &portalCount);
            if (!FUN_1428f01f0(this, &m_extTiles[i], m_tiles[tile].m_tile->getNumPortals(), tile, prev, &bits,
                portalCount)) {
                m_builder.abortStruct();
                result.m_size.m_used = 0;
                result.m_size.m_numClusters = 0;
                result.m_tome = 0;
                result.m_capacity = 0;
                result.m_allocator = 0;
                return m_error;
            }
            tiles[i] = m_tiles[tile].m_tile;
        }
        m_workBits.reset(m_finalBitCount);
        if (!FUN_1428f2dd0(&m_builder, (m_numClusters + 1) * sizeof(int) * 2 + 32, 0x10000)) {
            m_builder.abortStruct();
            result.m_size.m_used = 0;
            result.m_size.m_numClusters = 0;
            result.m_tome = 0;
            result.m_capacity = 0;
            result.m_allocator = 0;
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        }
        int* clusterStarts = (int*)FUN_1428e6900(&m_builder, &tome->m_clusterStarts, (m_numClusters + 1) * sizeof(int));
        int* portalStarts =
            (int*)FUN_1428e6900(&m_builder, &tome->m_clusterPortalStarts, (m_numClusters + 1) * sizeof(int));
        m_builder.m_building = 0;
        int numPortals = 0;
        int numClusterPortals = 0;
        for (int c = 0; c < m_numClusters; c++) {
            memset(m_workBits.m_array, 0, m_workBits.m_size * sizeof(int));
            m_extPortals.reset(0);
            for (int p = m_clusterPortalStarts[c]; p < m_clusterPortalStarts[c] + m_trees[c]->getNumExtPortals(); p++)
                FUN_1428e79f0(this, c, p);
            FUN_1428eff80(this, c);
            clusterStarts[c] = numPortals;
            portalStarts[c] = numClusterPortals;
            numPortals += m_trees[c]->m_numPortals;
            UmbraTreeNode* tree = m_trees[c];
            int treePortals;
            if (tree->m_hasChildren) {
                const int* childStarts = (const int*)((const unsigned char*)tree + tree->m_childStarts);
                treePortals = childStarts[tree->m_lastChild];
            } else {
                const ClusterPortalBlock* blocks =
                    (const ClusterPortalBlock*)((const unsigned char*)tree + tree->m_portalBlocks);
                ClusterPortalBlock last = blocks[tree->m_numPortals - 1];
                treePortals = last.m_range.m_start + last.m_range.m_count;
            }
            int extPortals = m_extPortals.m_size;
            numClusterPortals += extPortals + treePortals;
        }
        clusterStarts[m_numClusters] = numPortals;
        portalStarts[m_numClusters] = numClusterPortals;
        m_workBits.reset(0);
        m_extPortals.reset(0);
        tome->m_size = m_builder.popBlock();
        unsigned char* data = m_builder.finish(m_outputAllocator);
        if (!data) {
            result.m_size.m_used = 0;
            result.m_size.m_numClusters = 0;
            result.m_tome = 0;
            result.m_capacity = 0;
            result.m_allocator = 0;
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        }
        void** outTiles = (void**)((UmbraTomeHeader*)data)->m_tiles.getPtr(data);
        for (int i = 0; i < m_numTileOrder; i++) {
            int tile = m_tileOrder[i];
            if (tile >= m_tiles.getSize()) {
                DataPtr ptr = m_dataPtrs.m_array[tile - m_tiles.getSize()];
                outTiles[i] = ptr.getPtr(data);
            }
        }
        result.m_allocator = m_outputAllocator;
        result.m_tome = data;
        result.m_size.m_numClusters = m_numClusters;
        if (m_partial)
            m_error = TomeCollection::ERROR_ALREADY_EXISTS;
        return m_error;
    }
}
}   // namespace f4m_1428e69c0
