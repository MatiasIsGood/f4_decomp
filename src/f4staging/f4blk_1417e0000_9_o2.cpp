// src/f4staging/f4blk_1417e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1417e9040
namespace f4m_1417e9040 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

};

inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o)
    {
        return getHandle() == o.getHandle();
    }

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e9040
bool hkDataObject::operator!=(const hkDataObject& o)
{
    return !(o.getHandle() == getHandle());
}
}   // namespace f4m_1417e9040

// @f4 0x1417e9120
namespace f4m_1417e9120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void removeReference() throw()
    {
        m_refFlags--;
        if (--m_refCount == 0)
            delete this;
    }

    uint16_t m_refFlags;    // 0x08
    uint16_t pad0a;
    int m_refCount;         // 0x0c
};

class hkDataObject
{
public:
    ~hkDataObject() throw()
    {
        if (m_impl)
            m_impl->removeReference();
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x1417e9120
    void* FUN_1417e9120(uint32_t flags);

    hkDataObjectImpl* m_impl;   // 0x00
};

void* hkDataObject::FUN_1417e9120(uint32_t flags)
{
    this->hkDataObject::~hkDataObject();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1417e9120

// @f4 0x1417e91d0
namespace f4m_1417e91d0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1417e91d0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e91d0

// @f4 0x1417e9230
namespace f4m_1417e9230 {
// src: PC_PDB_2019 0x1417e9230

struct hkMemoryAllocator_1417e9230 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1417e9230 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1417e9230(hkArrayBase_1417e9230* self, hkMemoryAllocator_1417e9230* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1417e9230

// @f4 0x1417e9280
namespace f4m_1417e9280 {
// src: PC_PDB_2019 0x1417e9280

struct hkMemoryAllocator_1417e9280 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1417e9280 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1417e9280(hkArrayBase_1417e9280* self, hkMemoryAllocator_1417e9280* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1417e9280

// @f4 0x1417e92d0
namespace f4m_1417e92d0 {
// src: PC_PDB_2019 0x1417e92d0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed_1417e92d0
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e92d0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417e92d0>;
}   // namespace f4m_1417e92d0

// @f4 0x1417e9320
namespace f4m_1417e9320 {
// src: PC_PDB_2019 0x1417e9320
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed_1417e9320
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e9320
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417e9320>;
}   // namespace f4m_1417e9320

// @f4 0x1417e9370
namespace f4m_1417e9370 {
// src: PC_PDB_2019 0x1417e9370
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed_1417e9370
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e9370
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417e9370>;
}   // namespace f4m_1417e9370

// @f4 0x1417e93c0
namespace f4m_1417e93c0 {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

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
void FUN_1414d7140(HashSlot_1417e1cc0*,void*,HashTable_1417e1cc0*,int,int);

HashSlot* FUN_1417e93c0(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1417e1cc0*)slot, key, (HashTable_1417e1cc0*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e93c0

// @f4 0x1417e9410
namespace f4m_1417e9410 {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

struct HashSlot_1417e9410
{
    uint32_t value;
};

struct HashTable_1417e9410
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1417e1cc0*, void*, HashTable_1417e1cc0*, int, int);

HashSlot_1417e9410* FUN_1417e9410(HashTable_1417e9410* table, HashSlot_1417e9410* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_1417e1cc0*>(slot), key, reinterpret_cast<HashTable_1417e1cc0*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e9410

// @f4 0x1417e9e40
namespace f4m_1417e9e40 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * FUN_1417e9e40(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xa8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e9e40

// @f4 0x1417e9e70
namespace f4m_1417e9e70 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * FUN_1417e9e70(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x68)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e9e70
