// src/f4staging/f4blk_141750000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x14175e040
namespace f4m_14175e040 {
extern void FUN_141764e00(uint64_t, uint64_t);

int64_t FUN_14175e040(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(argument1 + 0x20) + -0x10 + (int64_t)*(int *)(argument1 + 0x28) * 8);
  FUN_141764e00((uint64_t)(argument2), (uint64_t)(*(uint64_t *)
                         (*(int64_t *)(argument1 + 0x20) + -8 +
                         (int64_t)*(int *)(argument1 + 0x28) * 8)));
  *(uint64_t *)(value1 + 8) = 0;
  *(int *)(argument1 + 0x28) = *(int *)(argument1 + 0x28) + -1;
  return value1;
}
}   // namespace f4m_14175e040

// @f4 0x14175e090
namespace f4m_14175e090 {
extern void FUN_141764e00(uint64_t, uint64_t);

void FUN_14175e090(int64_t argument1,uint64_t argument2,uint64_t argument3,int argument4)
{
  *(uint64_t *)(*(int64_t *)(argument1 + 0x20) + (int64_t)argument4 * 8) = 0;
  *(uint8_t *)(argument1 + 0x18) = 1;
  FUN_141764e00((uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_14175e090

// @f4 0x14175e0c0
namespace f4m_14175e0c0 {
struct hkBlockStreamBase
{
    struct Block;
};

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };
template <> struct TraitValue<hkBlockStreamBase::Block*> { enum { value = 1 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x14175e0c0
template void hkArrayUtil::construct<hkBlockStreamBase::Block*>(hkBlockStreamBase::Block** t, int n, hkTrait::TraitBool<true>);
}   // namespace f4m_14175e0c0

// @f4 0x14175e0d0
namespace f4m_14175e0d0 {
void FUN_14175e0d0(uint64_t *argument1,int argument2,int64_t argument3)
{
  uint64_t *value1;
  int64_t value2;

  value2 = (int64_t)argument2;
  if (0 < argument2) {
    value1 = argument1;
    do {
      *value1 = *(uint64_t *)((argument3 - (int64_t)argument1) + (int64_t)value1);
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_14175e0d0

// @f4 0x14175e100
namespace f4m_14175e100 {
// src: PC_PDB_2019 0x14175e100
// hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block*>(hkBlockStreamBase::Block** t, int n, hkBlockStreamBase::Block* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace f4m_14175e100

// @f4 0x14175e130
namespace f4m_14175e130 {
struct PointerArray_14175e130 {
    void** data;
};

void** FUN_14175e130(const PointerArray_14175e130* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_14175e130

// @f4 0x14175e140
namespace f4m_14175e140 {
struct PointerArray_14175e140 {
    void** data;
};

void** FUN_14175e140(const PointerArray_14175e140* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_14175e140

// @f4 0x14175e150
namespace f4m_14175e150 {
// src: PC_PDB_2019 0x14175e150  hkPadSpu<hkBlockStreamAllocator*>::operator hkBlockStreamAllocator*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* FUN_14175e150() const;
};

void* hkPadSpu::FUN_14175e150() const
{
    return ptr;
}
}   // namespace f4m_14175e150

// @f4 0x14175e160
namespace f4m_14175e160 {
// src: PC_PDB_2019 0x14175e160
// hkArrayBase<hkBlockStreamBase::Block*>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkBlockStreamBase::Block*>::_insertAt(hkMemoryAllocator& alloc, int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace f4m_14175e160

// @f4 0x14175e180
namespace f4m_14175e180 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkBlockStreamBase { struct Block; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175e180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkBlockStreamBase::Block*>::_pushBack(hkMemoryAllocator& alloc, hkBlockStreamBase::Block* const& t);
}   // namespace f4m_14175e180

// @f4 0x14175e1d0
namespace f4m_14175e1d0 {
struct HashSlot_14175e1d0
{
    uint32_t value;
};

struct HashTable_14175e1d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_14175e1d0* slot, void* key, HashTable_14175e1d0* table, int capacity, int mode);

HashSlot_14175e1d0* FUN_14175e1d0(HashTable_14175e1d0* table, HashSlot_14175e1d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14175e1d0

// @f4 0x14175e220
namespace f4m_14175e220 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x14175e220
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkBlockStreamBase { 
struct Block;
} 

template void hkArrayBase<hkBlockStreamBase::Block*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkBlockStreamBase::Block* const* p, int numtoinsert);
}   // namespace f4m_14175e220

// @f4 0x14175e350
namespace f4m_14175e350 {
// src: PC_PDB_2019 0x14175e350
// hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkContainerTempAllocator
{
};

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

// The engine's allocator instances.
extern hkMemoryAllocator DAT_14382a4d0;
extern hkMemoryAllocator DAT_14382a4d0;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(DAT_14382a4d0, i, t, count);
}

template void hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt(int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace f4m_14175e350

// @f4 0x14175e3c0
namespace f4m_14175e3c0 {
// FUN_14175e3c0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_14175e3c0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_14175e3c0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_14175e3c0(const uint64_t& t);
}   // namespace f4m_14175e3c0

// @f4 0x14175e490
namespace f4m_14175e490 {
struct HashSlot_14175e1d0;
struct HashTable_14175e1d0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_14175e1d0*,void*,HashTable_14175e1d0*,int,int);

HashSlot* FUN_14175e490(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_14175e1d0*)slot, &DAT_14382a4d0, (HashTable_14175e1d0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14175e490

// @f4 0x14175e520
namespace f4m_14175e520 {
struct StringSource_14175e520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** unk20;
};

struct StringResult_14175e520
{
    void* data;          
    void* chars;         
    uint32_t unk10;      
    uint32_t length;     
};

void FUN_14175e520(StringResult_14175e520* result, StringSource_14175e520* source)
{
    void* block = *source->unk20;
    result->data = block;

    void* chars = (uint8_t*)block + 0x20;
    result->chars = chars;

    uint32_t length = *(uint16_t*)block;
    result->length = length;
    result->unk10 = 0x7fffffff;
    if (length == 0)
        chars = 0;
    result->chars = chars;
}
}   // namespace f4m_14175e520

// @f4 0x14175e560
namespace f4m_14175e560 {
struct Source_14175e560 {
    char* data;               
    uint16_t unk08;           
    uint16_t prefix;          
    uint32_t count;           
};

struct Dest_14175e560 {
    char* base;               
    char* region;             
    uint32_t remaining;       
    uint32_t prefix;          
};

void FUN_14175e560(Dest_14175e560* dest, const Source_14175e560* source)
{
    uint32_t count = source->count;
    if (count == 0) {
        dest->region = 0;
        return;
    }
    char* data = source->data;
    uint16_t skip = source->unk08;
    char* region = data + 0x20 + skip;
    dest->base = data;
    char* empty = 0;
    uint32_t prefix = source->prefix;
    uint32_t remaining = count - prefix;
    dest->prefix = prefix;
    if (prefix == 0)
        region = empty;
    dest->remaining = remaining;
    dest->region = region;
}
}   // namespace f4m_14175e560

// @f4 0x14175e5b0
namespace f4m_14175e5b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Block
{
    uint16_t unknown000;
    uint8_t unknown002[0x06];
    Block* unknown008;
    uint8_t unknown010[0x10];
    uint8_t unknown020;
    uint8_t unknown021[0x5f];
    uint8_t unknown080;
};

struct Reader
{
    Block* unknown000;
    void const* unknown008;
    int32_t unknown010;
    int32_t unknown014;
};

void const* FUN_14175e5b0(Reader* reader)
{
    int32_t remaining = reader->unknown010;
    if (remaining == 0)
    {
        reader->unknown000 = NULL;
        reader->unknown008 = NULL;
        return NULL;
    }
    Block* block = reader->unknown000;
    Block* next = block->unknown008;
    reader->unknown000 = next;
    if (next == NULL)
    {
        reader->unknown008 = NULL;
        return NULL;
    }
    int32_t count = next->unknown000;
    int32_t chunk = remaining;
    if (count < remaining)
        chunk = count;
    if (chunk <= 0)
    {
        reader->unknown008 = NULL;
        return NULL;
    }
    void const* advanced = &next->unknown020;
    int32_t newRemaining = remaining - chunk;
    reader->unknown014 = chunk;
    reader->unknown008 = advanced;
    reader->unknown010 = newRemaining;
    _mm_prefetch((char const*)next->unknown008, _MM_HINT_NTA);
    _mm_prefetch((char const*)&next->unknown080, _MM_HINT_NTA);
    return advanced;
}
}   // namespace f4m_14175e5b0

// @f4 0x14175e620
namespace f4m_14175e620 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Stream
    {
    public:
        uint8_t unknown000[0x20];
        void** unknown020;
    };

    class Writer
    {
    public:
        Stream* stream;
        void* unknown008;
        uint32_t unknown010;
        uint32_t unknown014;
        hkThreadLocalBlockStreamAllocator* allocator;
    };
};

void FUN_14175e620(hkBlockStreamBase::Writer* writer, hkThreadLocalBlockStreamAllocator* allocator, hkBlockStreamBase::Stream* stream)
{
    void** blocks = stream->unknown020;
    void* first = *blocks;
    writer->unknown010 = 0;
    writer->unknown014 = 0;
    writer->allocator = allocator;
    writer->stream = stream;
    _mm_prefetch((const char*)first, _MM_HINT_NTA);
    writer->unknown008 = first;
}
}   // namespace f4m_14175e620

// @f4 0x14175e650
namespace f4m_14175e650 {
void FUN_14175e650(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  uint16_t value1;
  uint16_t *value2;

  value2 = *(uint16_t **)(*(int64_t *)(argument3 + 0x20) + -8 + (int64_t)*(int *)(argument3 + 0x28) * 8)
  ;
  argument1[3] = argument2;
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = (uint32_t)value2[1];
  value1 = *value2;
  *(uint32_t *)((int64_t)argument1 + 0x14) = (uint32_t)value1;
  *(int *)(argument3 + 8) = *(int *)(argument3 + 8) - (uint32_t)value1;
  argument1[1] = (int64_t)value2;
  return;
}
}   // namespace f4m_14175e650

// @f4 0x14175e690
namespace f4m_14175e690 {
class hkBlockStreamBase
{
public:
	class Writer
	{
	public:
		void batchReserveAndAdvance(int numElements, int elementSize);

	protected:
		void* allocateAndAccessNewBlock();

	public:
		uint8_t unk00[0x10];
		int m_currentByteLocation;     // 10
		int m_numElementsInCurrentBlock;  // 14
	};
};

static inline int Min2(int a, int b) { return a < b ? a : b; }

// src: PC_PDB_2019 0x14175e690
void hkBlockStreamBase::Writer::batchReserveAndAdvance(int numElements, int elementSize)
{
	const int byteLocation = m_currentByteLocation;
	const int numInBlock = Min2(numElements, (0xFE0 - byteLocation) / elementSize);
	if (numInBlock > 0) {
		m_currentByteLocation = numInBlock * elementSize + byteLocation;
		m_numElementsInCurrentBlock += numInBlock;
		numElements -= numInBlock;
	}
	const int perBlock = 0xFE0 / elementSize;
	while (numElements > 0) {
		const int num = Min2(numElements, perBlock);
		allocateAndAccessNewBlock();
		m_numElementsInCurrentBlock += num;
		m_currentByteLocation += num * elementSize;
		numElements -= num;
	}
}
}   // namespace f4m_14175e690

// @f4 0x14175e740
namespace f4m_14175e740 {
struct Object_14175e740
{
    uint8_t unk00[8];           
    uint32_t written;           
    uint8_t unk0c[0x1c];        
    int unk28;                  
};

struct Object2_14175e740
{
    uint32_t value;             
    uint64_t unk08;             
};

struct Stream_14175e740
{
    Object_14175e740* buffer;   
    Object2_14175e740* current;   
    uint32_t unk10;             
    uint32_t length;            
    void* source;               
};

void FUN_14175e040(Object_14175e740* buffer, void* source);

void FUN_14175e740(Stream_14175e740* stream)
{
    uint32_t length = stream->length;

    if (length == 0 && stream->buffer->unk28 > 1)
    {
        FUN_14175e040(stream->buffer, stream->source);
        stream->current = 0;
        return;
    }

    uint32_t high = stream->unk10;
    Object2_14175e740* current = stream->current;
    current->unk08 = 0;
    current->value = ((uint16_t)high << 16) | (uint16_t)length;
    stream->buffer->written += length;
    stream->current = 0;
}
}   // namespace f4m_14175e740

// @f4 0x14175e7b0
namespace f4m_14175e7b0 {
struct Node_14175e7b0 {
    uint32_t packedValue;          
    uint32_t unk04;                
    Node_14175e7b0* next;          
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t payload;              
};

struct Owner_14175e7b0 {
    uint64_t unk00;                
    uint32_t count;                
    uint32_t unk0c;                
};

struct Cursor_14175e7b0 {
    Owner_14175e7b0* owner;        
    Node_14175e7b0* node;          
    uint32_t key;                  
    uint32_t count;                
    void* context;                 
};

Node_14175e7b0* FUN_14175dfb0(Owner_14175e7b0* owner, void* context);

uint64_t* FUN_14175e7b0(Cursor_14175e7b0* cursor)
{
    Node_14175e7b0* result = FUN_14175dfb0(cursor->owner, cursor->context);

    uint32_t key = cursor->key;
    uint32_t count = cursor->count;
    Node_14175e7b0* oldNode = cursor->node;

    oldNode->next = result;
    oldNode->packedValue = ((uint16_t)key << 16) | (uint16_t)count;
    cursor->owner->count += count;
    cursor->node = result;
    cursor->key = 0;
    cursor->count = 0;

    return &result->payload;
}
}   // namespace f4m_14175e7b0

// @f4 0x14175e810
namespace f4m_14175e810 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    uint8_t m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    void* __restrict m18; // +0x18
    unsigned int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
};

void FUN_14175e520(void*, void*, Object*);

int FUN_14175e810(Object2* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m18 = 1;
    FUN_14175e520(apArg1, apArg3, apArg3);
    (&apArg1->m18)[0] = apArg3;
    uint32_t value = (&apArg1->m14)[0];
    apArg1->m28 = apArg2;
    (&apArg1->m20)[0] = value;
    return value;
}
}   // namespace f4m_14175e810

// @f4 0x14175e860
namespace f4m_14175e860 {
struct Result_14175e860
{
    uint64_t unk00;          
    void* object08;          
    uint32_t unk10;          
    uint32_t value14;        
    void* target18;          
    uint32_t value20;        
    uint32_t unk24;          
    void* arg28;             
};

struct Source_14175e860
{
    void* first00;           
    uint32_t unk08;          
    uint32_t count0c;        
};

struct Target_14175e860
{
    uint8_t unk00[0x18];     
    uint8_t flag18;          
};

void FUN_14175e560(Result_14175e860* result, Source_14175e860* source, Target_14175e860* target, void* arg4);

void FUN_14175e860(Result_14175e860* result, void* arg2, Target_14175e860* target, void* arg4, Source_14175e860* __restrict source)
{
    if (source->count0c == 0)
    {
        result->object08 = 0;
        return;
    }

    target->flag18 = 1;
    FUN_14175e560(result, source, target, arg4);

    uint32_t value = result->value14;
    result->value20 = value;
    result->target18 = target;
    result->arg28 = arg2;

    if (source->first00 == 0 || source->count0c == 0)
        result->value20 = 0;
}
}   // namespace f4m_14175e860

// @f4 0x14175e8e0
namespace f4m_14175e8e0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0xc];
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x2];
    int m4; // +0x4
};


void FUN_14175e090(void*, void*, void*, int);
void* FUN_14175e5b0(Object*);

void* FUN_14175e8e0(Object* apArg1)
{
    Object2* value = apArg1->m0;
    int value2 = apArg1->m20;
    void* result = FUN_14175e5b0(apArg1);
    apArg1->m20 = apArg1->m14;
    if (value->m0 == value2)
    {
        FUN_14175e090(apArg1->m18, apArg1->m28, value, value->m4);
    }
    else
    {
        _InterlockedExchangeAdd((long*)&(*(int*)&value->m0), -value2);
    }
    return result;
}
}   // namespace f4m_14175e8e0

// @f4 0x14175e950
namespace f4m_14175e950 {
// src: PC_PDB_2019 0x14175e950  hkBlockStreamBase::RandomAccessConsumer::consumeCurrentBlock

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{

// A block of stream elements: the first word counts the elements still in use, the second its
// capacity; readers release elements with an atomic 32-bit read-modify-write on the count.
struct Block
{
    unsigned short m_numElements;   // 0x00
    unsigned short m_capacity;      // 0x02
    int m_blockIndex;               // 0x04
};

class Stream
{
protected:
    void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator* __restrict allocator,
                            Block* __restrict block, int index);

    friend class RandomAccessConsumer;
};

class RandomAccessConsumer
{
public:
    Stream* m_blockStream;                           // 0x00
    int m_debugOffset;                               // 0x08
    hkThreadLocalBlockStreamAllocator* m_allocator;  // 0x10
    Block* m_currentBlock;                           // 0x18
    int m_numElementsToFreeInCurrentBlock;           // 0x20

protected:
    void consumeCurrentBlock();
};

void RandomAccessConsumer::consumeCurrentBlock()
{
    if (m_blockStream)
    {
        Block* block = m_currentBlock;
        if (block->m_numElements == m_numElementsToFreeInCurrentBlock)
        {
            m_blockStream->freeBlockWithIndex(m_allocator, block, block->m_blockIndex);
        }
        else
        {
            // Give the elements back while other threads may still be reading the block.
            reinterpret_cast<std::atomic<int>*>(&block->m_numElements)
                ->fetch_sub(m_numElementsToFreeInCurrentBlock);
        }
    }
}

}
}   // namespace f4m_14175e950

// @f4 0x14175e990
namespace f4m_14175e990 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct BlockHeader
    {
        uint16_t elementCount;
        uint8_t unknown002[0x6];
        BlockHeader* nextBlock;
        uint8_t unknown010[0x10];
    };

    class Reader
    {
    public:
        BlockHeader* currentBlock;
        void* currentData;
        int blocksLeft;
        int blockElementsLeft;
    };

    class Modifier : public Reader
    {
    public:
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

void* FUN_14175e990(hkBlockStreamBase::Modifier* const object)
{
    if (object->blocksLeft == 0)
    {
        object->currentBlock = nullptr;
        object->currentData = nullptr;
        return nullptr;
    }
    object->currentBlock = object->currentBlock->nextBlock;
    if (object->currentBlock == nullptr)
    {
        object->currentData = nullptr;
        return nullptr;
    }
    int numElements = object->currentBlock->elementCount;
    int elementsToUse = object->blocksLeft;
    if (numElements < object->blocksLeft)
        elementsToUse = numElements;
    if (elementsToUse <= 0)
    {
        object->currentData = nullptr;
        return nullptr;
    }
    object->blockElementsLeft = elementsToUse;
    object->blocksLeft -= elementsToUse;
    object->currentData = object->currentBlock + 1;
    return object->currentBlock + 1;
}
}   // namespace f4m_14175e990

// @f4 0x14175e9f0
namespace f4m_14175e9f0 {
int FUN_14175e9f0(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14175e9f0

// @f4 0x14175ea00
namespace f4m_14175ea00 {
// FUN_14175ea00: adds a byte offset to a buffer pointer.
char* FUN_14175ea00(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_14175ea00

// @f4 0x14175ea10
namespace f4m_14175ea10 {
class hkBlockStreamBase { public: class Block { public: volatile long elementCount; void atomicDecreaseElementCount(int numElementsToFree); }; };
// src: PC_PDB_2019 0x14175ea10
void hkBlockStreamBase::Block::atomicDecreaseElementCount(int numElementsToFree) { _InterlockedExchangeAdd(&elementCount, -numElementsToFree); }
}   // namespace f4m_14175ea10

// @f4 0x14175ea20
namespace f4m_14175ea20 {
class hkCriticalSection { public: static unsigned int atomicExchangeAdd(unsigned int* var, int increment); };
// src: PC_PDB_2019 0x14175ea20
unsigned int hkCriticalSection::atomicExchangeAdd(unsigned int* var, int increment) { return _InterlockedExchangeAdd(reinterpret_cast<long*>(var), increment); }
}   // namespace f4m_14175ea20

// @f4 0x14175ea30
namespace f4m_14175ea30 {
struct Obj_14175ea30
{
    char pad[32];
    char f;
};

void* FUN_14175ea30(Obj_14175ea30* p)
{
    return &p->f;
}
}   // namespace f4m_14175ea30

// @f4 0x14175ea40
namespace f4m_14175ea40 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h and
// hkBlockStreamBaseBlock.inl, Common/Base/Container/BlockStream/hkBlockStreamBaseStream.h,
// Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h and hkBlockStreamBaseIterators.inl,
// Common/Base/Types/hkBaseTypes.h

typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

class hkBlockStreamAllocator;

namespace hkBlockStreamBase
{
    class Stream;

    struct Block
    {
    public:
        typedef hkUint16 CountType;

        void setNumElements(CountType numElements);
        void setBytesUsed(CountType numBytes);

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
    };

    inline void Block::setNumElements(CountType numElements)
    {
        m_numElementsAndBytesUsed = ((m_numElementsAndBytesUsed & 0xffff0000) | (static_cast<hkUint32>(numElements)));
    }

    inline void Block::setBytesUsed(CountType numBytes)
    {
        m_numElementsAndBytesUsed = ((static_cast<hkUint32>(numBytes) << 16) | (m_numElementsAndBytesUsed & 0x0000ffff));
    }

    class Stream
    {
    public:
        friend class Writer;

    protected:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    protected:
        // src: PDB 1.10.155
        void finalizeLastBlock(Block* __restrict thisBlock, Block* __restrict nextBlockPpu, int thisBlockNumElements,
                               int bytesUsed);

    public:
        Stream* m_blockStream;
    };

    // src: PDB 1.10.155 (function name, parameter names)
    void Writer::finalizeLastBlock(Block* __restrict thisBlock, Block* __restrict nextBlockPpu,
                                   int thisBlockNumElements, int bytesUsed)
    {
        thisBlock->m_next = nextBlockPpu;
        thisBlock->setNumElements(Block::CountType(thisBlockNumElements));
        thisBlock->setBytesUsed(Block::CountType(bytesUsed));
        m_blockStream->m_numTotalElements += thisBlockNumElements;
    }
}
}   // namespace f4m_14175ea40

// @f4 0x14175ea60
namespace f4m_14175ea60 {
struct Obj_14175ea60
{
    char pad[2];
    unsigned short f;
};

unsigned short FUN_14175ea60(Obj_14175ea60* p)
{
    return p->f;
}
}   // namespace f4m_14175ea60

// @f4 0x14175ea70
namespace f4m_14175ea70 {
// src: PC_PDB_2019 0x14175ea70  hkBlockStreamBase::Consumer::getCurrentBlock
struct Consumer
{
    void* currentBlock;       // 0x00
    void* getCurrentBlock();
};

void* Consumer::getCurrentBlock()
{
    return currentBlock;
}
}   // namespace f4m_14175ea70

// @f4 0x14175ea80
namespace f4m_14175ea80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkBlockStreamBase
{
public:
    class Block
    {
    public:
        void FUN_14175ea80(unsigned short bytesUsed);

        uint32_t bytesUsedAndFlags;
    };
};

void hkBlockStreamBase::Block::FUN_14175ea80(unsigned short bytesUsed)
{
    bytesUsedAndFlags = (bytesUsedAndFlags & 0xffff) | (static_cast<uint32_t>(bytesUsed) << 16);
}
}   // namespace f4m_14175ea80

// @f4 0x14175ea90
namespace f4m_14175ea90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void FUN_14175ea90(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14175ea90

// @f4 0x14175eaa0
namespace f4m_14175eaa0 {
class hkBlockStreamAllocator;
class hkBlockStreamBase {
public:
    class Stream;
    struct Block {
        void setNumElements(uint16_t numElements);
        uint32_t m_numElementsAndBytesUsed;   // 00
        int m_blockIndexInStream;             // 04
        Block* m_next;                        // 08
        hkBlockStreamAllocator* m_allocator;  // 10
        Stream* m_blockStream;                // 18
        uint8_t m_data[4064];                 // 20
    };
};

// src: PC_PDB_2019 0x14175eaa0
void hkBlockStreamBase::Block::setNumElements(uint16_t numElements) {
    m_numElementsAndBytesUsed = (m_numElementsAndBytesUsed & 0xffff0000) | numElements;
}
}   // namespace f4m_14175eaa0

// @f4 0x14175eab0
namespace f4m_14175eab0 {
namespace hkBlockStreamBase
{
	struct Block
	{
		unsigned short m_numElements;
		unsigned short m_bytesUsed;
		int m_blockIndexInStream;
		Block* m_next;
	};

	struct Stream
	{
		void* m_allocator;
		int m_numTotalElements;
	};

	class Writer
	{
	public:
		Stream* m_blockStream;
		Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
	};

	class Range
	{
	public:
		Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;

		void setEndPoint(const Writer* __restrict it);
	};
}

// src: PC_PDB_2019 0x14175eab0
void hkBlockStreamBase::Range::setEndPoint(const Writer* __restrict it)
{
	const int numElements = it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems + m_numElements;
	if (numElements)
	{
		Block* startBlock = m_startBlock;
		if (startBlock != it->m_currentBlock && startBlock->m_numElements == m_startBlockNumElements)
		{
			startBlock = startBlock->m_next;
			m_startByteLocation = 0;
			m_startBlockNumElements = 0;
		}

		const unsigned short endCount = startBlock == it->m_currentBlock
			? static_cast<unsigned short>(it->m_currentBlockNumElems)
			: startBlock->m_numElements;
		m_startBlock = startBlock;
		m_startBlockNumElements = static_cast<unsigned short>(endCount - m_startBlockNumElements);
	}
	m_numElements = numElements;
}
}   // namespace f4m_14175eab0

// @f4 0x14175eb10
namespace f4m_14175eb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MotionEntry
{
    uint8_t unknown000[0x3f];
    uint8_t active;
    uint8_t unknown040[0x40];
};

struct hknpMotionManager
{
    uint8_t unknown000[8];
    MotionEntry* motions;
    uint8_t unknown010[0x1c];
    uint32_t count;
};

class MotionIterator
{
public:
    const hknpMotionManager* motionManager;
    uint32_t index;
};

MotionIterator* FUN_14175eb10(MotionIterator* object, const hknpMotionManager& manager)
{
    object->motionManager = &manager;
    object->index = 1;
    if (manager.count >= 1)
    {
        while (object->index <= manager.count)
        {
            int64_t slot = static_cast<int32_t>(object->index);
            if (manager.motions[slot].active != 0)
                return object;
            uint32_t next = static_cast<uint32_t>(slot + 1);
            object->index = next;
        }
    }
    object->index = 0x7fffffff;
    return object;
}
}   // namespace f4m_14175eb10

// @f4 0x14175eb70
namespace f4m_14175eb70 {
struct Bounds_14175eb70
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
    uint32_t unk18;   
    uint32_t unk1c;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint32_t unk38;   
    uint32_t unk3c;   
};

Bounds_14175eb70* FUN_14175eb70(Bounds_14175eb70* bounds)
{
    uint32_t zero = 0;
    bounds->unk14 = 0x80000000;
    memset(&bounds->unk08, zero, 12);
    bounds->unk1c = 0x7fffffff;
    bounds->unk20 = 0x7fffffff;
    memset(&bounds->unk28, zero, 20);
    bounds->unk3c = 0x80000000;
    return bounds;
}
}   // namespace f4m_14175eb70

// @f4 0x14175ece0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14175ece0 {
#define g_vectorfConstants DAT_143828450

class hknpBodyManager;
struct hknpMotionId
    : hkHandle<unsigned int, 0x7fffffff, struct hknpMotionIdDiscriminant> {
  explicit hknpMotionId(unsigned int value) { m_value = value; }
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 65535,
               struct hknpMotionPropertiesIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 65535,
                   struct hknpMotionPropertiesIdBaseDiscriminant>
      Base;
  explicit hknpMotionPropertiesId(int v) : Base(v) {}
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  unsigned m_firstAttachedBodyId, m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpSpaceSplitter {
public:
  void *m_vtable;
  hkArray<unsigned> m_linksSortedForMultithreadedSolving;
  unsigned m_type;
  int m_numGridCells;
};
class hknpMotionManager {
public:
  struct CellData {
    hkArray<hknpMotionId> m_solverIdToMotionId;
  };
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  hkBool m_motionBufferIsUserOwned;
  unsigned m_firstFreeMotionId, m_firstMarkedMotionId, m_numAllocatedMotions,
      m_numMarkedMotions, m_peakMotionIndex;
  hkArray<CellData> m_activeMotionGrid;
  hkBool m_isLocked;
  hkBool relocateMotionBuffer(hknpMotion *, unsigned);
  void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);
};
// src: PC_PDB_2019 0x14175ece0
void hknpMotionManager::initialize(hknpMotion *userMotionBuffer, int capacity,
                                   hknpBodyManager *bodyManager,
                                   hknpSpaceSplitter &splitter) {
  m_bodyManager = bodyManager;
  relocateMotionBuffer(userMotionBuffer, capacity);
  hknpMotion &motion = m_motions[0];
  hkString::memClear16(&motion, sizeof(motion) / 16);
  motion.m_orientation.setIdentity();
  motion.m_cellIndex = 255;
  motion.m_motionPropertiesId = hknpMotionPropertiesId(0);
  m_motions[0].m_spaceSplitterWeight = 1;
  int cells = splitter.m_numGridCells;
  m_activeMotionGrid.setSize(cells);
  for (int i = 0; i < cells; ++i) {
    hkArray<hknpMotionId> &ids = m_activeMotionGrid[i].m_solverIdToMotionId;
    ids.reserve(4 * capacity / cells);
    ids.pushBack(hknpMotionId(0));
  }
  m_firstFreeMotionId = 1;
  m_numAllocatedMotions = 1;
  m_numMarkedMotions = 0;
  m_peakMotionIndex = 0;
  m_isLocked = false;
}
}   // namespace f4m_14175ece0
#pragma pop_macro("g_vectorfConstants")
