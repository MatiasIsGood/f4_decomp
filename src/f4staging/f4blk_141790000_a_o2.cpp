// src/f4staging/f4blk_141790000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14179a1b0
namespace f4m_14179a1b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141916e00(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14179a1b0(void* self, uint32_t flags) {
    FUN_141916e00(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_14179a1b0

// @f4 0x14179a200
namespace f4m_14179a200 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dc5e58[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_14179a200(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc5e58);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14179a200

// @f4 0x14179a240
namespace f4m_14179a240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14178a510(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14179a240(void* self, uint32_t flags) {
    FUN_14178a510(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0xa0);
    }
    return self;
}
}   // namespace f4m_14179a240

// @f4 0x14179a290
namespace f4m_14179a290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14191ac10(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14179a290(void* self, uint32_t flags) {
    FUN_14191ac10(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace f4m_14179a290

// @f4 0x14179a2e0
namespace f4m_14179a2e0 {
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

void FUN_14179a2e0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_14179a2e0

// @f4 0x14179a340
namespace f4m_14179a340 {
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

void FUN_14179a340(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_14179a340

// @f4 0x14179a3a0
namespace f4m_14179a3a0 {
// src: PC_PDB_2019 0x14179a3a0

struct hkMemoryAllocator_14179a3a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14179a3a0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14179a3a0(hkArrayBase_14179a3a0* self, hkMemoryAllocator_14179a3a0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14179a3a0

// @f4 0x14179a3f0
namespace f4m_14179a3f0 {
// src: PC_PDB_2019 0x14179a3f0

struct hkMemoryAllocator_14179a3f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14179a3f0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14179a3f0(hkArrayBase_14179a3f0* self, hkMemoryAllocator_14179a3f0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14179a3f0

// @f4 0x14179a440
namespace f4m_14179a440 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14179a440)

struct hkMemoryAllocator_14179a440 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14179a440 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_14179a440 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14179a440& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14179a440<Elem_14179a440>;
}   // namespace f4m_14179a440

// @f4 0x14179a4a0
namespace f4m_14179a4a0 {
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

void FUN_14179a4a0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_14179a4a0

// @f4 0x14179a500
namespace f4m_14179a500 {
// src: PC_PDB_2019 0x14179a500

struct hkMemoryAllocator_14179a500 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14179a500 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14179a500(hkArrayBase_14179a500* self, hkMemoryAllocator_14179a500* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14179a500

// @f4 0x14179a550
namespace f4m_14179a550 {
// src: PC_PDB_2019 0x14179a550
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

struct BuildWorkStruct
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

// src: PC_PDB_2019 0x14179a550
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<BuildWorkStruct>;
}   // namespace f4m_14179a550

// @f4 0x14179a5a0
namespace f4m_14179a5a0 {
struct RecordArray_14179c500;

struct Object_14179a5a0
{
    uint8_t unk00[512];                 
};

struct EntryArray_14179a5a0
{
    Object_14179a5a0* data;              
    int32_t size;                       
    uint32_t flags;                     
};
void FUN_1414d7200(void*,RecordArray_14179c500*,uint32_t);

Object_14179a5a0* FUN_14179a5a0(EntryArray_14179a5a0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (RecordArray_14179c500*)array, 0x200);

    return array->data + array->size++;
}
}   // namespace f4m_14179a5a0

// @f4 0x14179a5f0
namespace f4m_14179a5f0 {
class hkMemoryAllocator;

struct hkAabb16;

// src: PC_PDB_2019 (hknpHybridAabbTree<KeyType, ValueType, AabbType>::Node)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree
{
public:
	struct Node;
};
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node hknpHybridAabbTreeNode;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14179a5f0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<hknpHybridAabbTreeNode*>::_pushBack(hkMemoryAllocator& alloc, hknpHybridAabbTreeNode* const& e);
}   // namespace f4m_14179a5f0

// @f4 0x14179a640
namespace f4m_14179a640 {
struct RecordArray_14179c500;

struct Object_14179a640
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_14179a640
{
    Object_14179a640* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,RecordArray_14179c500*,uint32_t);

void FUN_14179a640(EntryArray_14179a640* array, void* allocator, const Object_14179a640* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(allocator, (RecordArray_14179c500*)array, 0x20);

    Object_14179a640* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_14179a640

// @f4 0x14179a6a0
namespace f4m_14179a6a0 {
struct RecordArray_14179c500;

struct Object_14179a6a0 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
};

struct EntryArray_14179a6a0 {
    Object_14179a6a0* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};
void FUN_1414d7200(void*,RecordArray_14179c500*,uint32_t);

void FUN_14179a6a0(EntryArray_14179a6a0* array, void* lock, const Object_14179a6a0* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, (RecordArray_14179c500*)array, 0x18);

    Object_14179a6a0* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk04 = entry->unk04;
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
        slot->unk10 = entry->unk10;
        slot->unk14 = entry->unk14;
    }
    ++array->size;
}
}   // namespace f4m_14179a6a0

// @f4 0x14179a720
namespace f4m_14179a720 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;

struct HashSlot_14179a720
{
    uint32_t value;
};

struct HashTable_14179a720
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

HashSlot_14179a720* FUN_14179a720(HashTable_14179a720* table, HashSlot_14179a720* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_14179a7c0*)slot, key, (HashTable_14179a7c0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a720

// @f4 0x14179a770
namespace f4m_14179a770 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;
struct HashSlot_14179a720;
struct HashTable_14179a720;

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
void FUN_1414d7140(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

HashSlot* FUN_14179a770(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_14179a7c0*)((HashSlot_14179a720*)slot), key, (HashTable_14179a7c0*)((HashTable_14179a720*)table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a770

// @f4 0x14179a7c0
namespace f4m_14179a7c0 {
struct HashSlot_14179a7c0
{
    uint32_t value;
};

struct HashTable_14179a7c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_14179a7c0* slot, void* key, HashTable_14179a7c0* table, int capacity, int mode);

HashSlot_14179a7c0* FUN_14179a7c0(HashTable_14179a7c0* table, HashSlot_14179a7c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a7c0

// @f4 0x14179a810
namespace f4m_14179a810 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;
struct HashSlot_14179a720;
struct HashTable_14179a720;

struct HashSlot_14179a810
{
    uint32_t value;
};

struct HashTable_14179a810
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

HashSlot_14179a810* FUN_14179a810(HashTable_14179a810* table, HashSlot_14179a810* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_14179a7c0*)((HashSlot_14179a720*)slot), key, (HashTable_14179a7c0*)((HashTable_14179a720*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14179a810

// @f4 0x14179a870
namespace f4m_14179a870 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14179a870 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14179a870
template <>
void hkArrayBase<Elem_14179a870>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14179a870)));
    }
    m_size = n;
}
}   // namespace f4m_14179a870

// @f4 0x14179a8d0
namespace f4m_14179a8d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14179a8d0 {
    uint8_t unk00[20];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14179a8d0
template <>
void hkArrayBase<Elem_14179a8d0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14179a8d0)));
    }
    m_size = n;
}
}   // namespace f4m_14179a8d0

// @f4 0x14179a930
namespace f4m_14179a930 {
class hkMemoryAllocator;

struct hkResult {
    hkResult() {}

    int m_enum;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem);
};

class hkRadixSort {
public:
    struct SortData32 {
        uint32_t m_key;
        uint32_t m_userData;
    };
};

template <typename T>
class hkArrayBase {
public:
    void _setSize(hkMemoryAllocator& alloc, int size);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x14179a930
template <>
void hkArrayBase<hkRadixSort::SortData32>::_setSize(hkMemoryAllocator& alloc, int size)
{
    int capacity = getCapacity();
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkRadixSort::SortData32));
    }
    m_size = size;
}
}   // namespace f4m_14179a930

// @f4 0x14179a9f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179a9f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?allocateLeafDataIdx@?$hknpHybridAabbTree@IIUhkAabb16@@@@QEAAIXZ
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		unsigned char pad_0008[0x8];
		hkAabb16 m_aabbs[31];
	};
	unsigned int allocateLeafDataIdx();
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
unsigned int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::allocateLeafDataIdx()
{
    ++m_numLeaves;
    unsigned int freeIdx;
    if (m_freeLeafDataIdx.getSize() != 0) {
        freeIdx = m_freeLeafDataIdx.back();
        m_freeLeafDataIdx.popBack();
        LeafData& leaf = m_leafDatas[(int)freeIdx];
        leaf.m_numAabbs = 0;
        leaf.m_age = 0;
        return freeIdx;
    }
    freeIdx = m_leafDatas.getSize();
    m_leafDatas.expandOne();
    LeafData& leaf = m_leafDatas[(int)freeIdx];
    leaf.m_numAabbs = 0;
    leaf.m_age = 0;
    return freeIdx;
}
}   // namespace f4m_14179a9f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179af80
namespace f4m_14179af80 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};

void FUN_141797940(void*, int);
void FUN_141915f10(void*, void*, int);

void FUN_14179af80(void* apArg1, Object* apArg2)
{
    FUN_141915f10(apArg1, &apArg2->m10, apArg2->m0);
    FUN_141797940(&apArg2->m10, apArg2->m0);
}
}   // namespace f4m_14179af80

// @f4 0x14179afd0
namespace f4m_14179afd0 {
// src: PC_PDB_2019 0x14179afd0

extern "C" unsigned long DAT_145b02f18;
extern "C" const char DAT_142c630d0[];

struct hkMonitorStreamCommand
{
	const char* m_commandAndMonitor;
	unsigned int m_time0;
	unsigned int m_pad;
};

struct hkMonitorStream
{
	char m_pad0[8];
	hkMonitorStreamCommand* m_cur;
	char m_pad1[8];
	hkMonitorStreamCommand* m_end;
};

static __forceinline void timer_begin(hkMonitorStream* tls, const char* name)
{
	if (tls->m_cur < tls->m_end)
	{
		hkMonitorStreamCommand* cur = tls->m_cur;
		cur->m_commandAndMonitor = name;
		unsigned long long stamp = __rdtsc();
		cur->m_time0 = (unsigned int)stamp;
		tls->m_cur = cur + 1;
	}
}


struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_direction.getComponent<3>();
	}
};

struct hknpCollisionQuery
{
	char m_pad[32];
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	hkFlags<int, unsigned int> m_flags;
};

class hknpCollisionQueryCollector
{
public:
	char m_pad[0x10];
	hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShape : public hkReferencedObject
{
public:
	virtual int vf4() const { return 0; }
	virtual int vf5() const { return 0; }
	virtual void vf6() const {}
	virtual void* vf7() { return 0; }
	virtual int vf8() const { return 0; }
	virtual const void* vf9(void*, int) const { return 0; }
	virtual void vf10() const {}
	virtual void vf11() const {}
	virtual int vf12() const { return 0; }
	virtual void vf13() const {}
	virtual int vf14() const { return 0; }
	virtual int vf15() const { return 0; }
	virtual float vf16() const { return 0; }
	virtual void vf17() const {}
	virtual int vf18() const { return 0; }
	virtual void* vf19() const { return 0; }
	virtual int vf20() const { return 0; }
	virtual int vf21() const { return 0; }
	virtual void castRayImpl(
		hknpCollisionQueryContext* queryContext,
		hknpRayCastQuery const& query,
		hknpQueryFilterData const& targetShapeFilterData,
		hknpShapeQueryInfo const& targetShapeInfo,
		hknpCollisionQueryCollector* __restrict collector) const = 0;
};

static __forceinline void hknpShapeQueryInterface_setEOT(hkSimdFloat32 const& frac, hkSimdFloat32* eot)
{
	eot->setMin(*eot, frac);
}

class hknpShapeQueryInterface
{
public:
	static void castRay(
		hknpCollisionQueryContext* queryContext,
		hknpRayCastQuery const& query,
		hknpShape const& targetShape,
		hknpQueryFilterData const& targetShapeFilterData,
		hknpShapeQueryInfo const& targetShapeInfo,
		hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::castRay(
	hknpCollisionQueryContext* queryContext,
	hknpRayCastQuery const& query,
	hknpShape const& targetShape,
	hknpQueryFilterData const& targetShapeFilterData,
	hknpShapeQueryInfo const& targetShapeInfo,
	hknpCollisionQueryCollector* collector)
{
	hknpCollisionQueryCollector* __restrict c = collector;
	hkMonitorStream* _timerStreamPtr56 = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
	timer_begin(_timerStreamPtr56, "TtCastRay");
	hknpShapeQueryInterface_setEOT(query.m_ray.getFraction(), &c->m_earlyOutThreshold);
	targetShape.castRayImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, c);
	timer_begin(_timerStreamPtr56, DAT_142c630d0);
}
}   // namespace f4m_14179afd0
