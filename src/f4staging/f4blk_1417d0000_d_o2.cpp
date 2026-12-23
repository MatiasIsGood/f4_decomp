// src/f4staging/f4blk_1417d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>

// @f4 0x1417dd000
namespace f4m_1417dd000 {
struct HashSlot_1417dd000
{
    uint32_t value;
};

struct HashTable_1417dd000
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1417dd000* slot, void* key, HashTable_1417dd000* table, int capacity, int mode);

HashSlot_1417dd000* FUN_1417dd000(HashTable_1417dd000* table, HashSlot_1417dd000* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417dd000

// @f4 0x1417dd050
namespace f4m_1417dd050 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1417dd260(void*);
void FUN_1417dd290(void*, void*);

void* FUN_1417dd050(Object* apArg1, Object2* apArg2)
{
    FUN_1417dd290(&apArg1->m10, apArg2);
    apArg1->m8 = 0;
    FUN_1417dd260(&apArg1->m38);
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1417dd050

// @f4 0x1417dd0a0
namespace f4m_1417dd0a0 {
struct PointerArray_1417dd0a0 {
    uint64_t* data;               
    uint32_t count;               
    uint32_t capacityBits;        
};

struct Owner_1417dd0a0 {
    uint64_t unk00;               
    uint64_t unk08;               
    uint64_t unk10;               
    uint64_t unk18;               
    uint64_t unk20;               
    uint64_t unk28;               
    uint64_t unk30;               
    uint64_t unk38;               
    uint64_t unk40;               
    uint64_t unk48;               
    uint64_t unk50;               
    PointerArray_1417dd0a0 array; 
};

extern char DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, PointerArray_1417dd0a0* array, uint32_t allocatorTag);

void FUN_1417dd0a0(Owner_1417dd0a0* owner, uint64_t value)
{
    PointerArray_1417dd0a0* array = &owner->array;

    if (array->count == (array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    array->data[(int64_t)(int32_t)array->count] = value;
    array->count++;
}
}   // namespace f4m_1417dd0a0

// @f4 0x1417dd0f0
namespace f4m_1417dd0f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        ::new (static_cast<void*>(m_data + m_size)) T(t);
        m_size++;
    }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
enum HK_MEMORY_CLASS { HK_MEMORY_CLASS_BASE };
class hkPackfileData {
public:
    struct Chunk {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };
    void addChunk(void* p, int n, HK_MEMORY_CLASS c);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hkArray<Chunk, hkContainerHeapAllocator> m_memory;   // 68
};

// src: PC_PDB_2019 0x1417dd0f0
void hkPackfileData::addChunk(void* p, int n, HK_MEMORY_CLASS c) {
    m_memory._pushBack(hkContainerHeapAllocator::get(), Chunk(p, n, c));
}
}   // namespace f4m_1417dd0f0

// @f4 0x1417dd160
namespace f4m_1417dd160 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * FUN_1417dd160(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417dd160

// @f4 0x1417dd200
namespace f4m_1417dd200 {
void FUN_1417dd200(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417dd200

// @f4 0x1417dd230
namespace f4m_1417dd230 {
void FUN_1417dd230(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x20;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417dd230

// @f4 0x1417dd260
namespace f4m_1417dd260 {
void FUN_1417dd260(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x28;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417dd260

// @f4 0x1417dd290
namespace f4m_1417dd290 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m20; // +0x20
};

void FUN_1417dd200(void*);

void FUN_1417dd290(Object* apArg1)
{
    apArg1->m8 = 0;
    FUN_1417dd200(&apArg1->m10);
    apArg1->m20 = 0xffffffff;
}
}   // namespace f4m_1417dd290

// @f4 0x1417dd2c0
namespace f4m_1417dd2c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd2c0)

struct hkMemoryAllocator_1417dd2c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417dd2c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dd2c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd2c0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd2c0<Elem_1417dd2c0>;
}   // namespace f4m_1417dd2c0

// @f4 0x1417dd320
namespace f4m_1417dd320 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd320)

struct hkMemoryAllocator_1417dd320 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417dd320 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1417dd320 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd320*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd320<Elem_1417dd320>;
}   // namespace f4m_1417dd320

// @f4 0x1417dd380
namespace f4m_1417dd380 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dd380)

struct hkMemoryAllocator_1417dd380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417dd380 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417dd380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417dd380() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd380*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd380<Elem_1417dd380>;
}   // namespace f4m_1417dd380

// @f4 0x1417dd3e0
namespace f4m_1417dd3e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd3e0)

struct hkMemoryAllocator_1417dd3e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417dd3e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dd3e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd3e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd3e0<Elem_1417dd3e0>;
}   // namespace f4m_1417dd3e0

// @f4 0x1417dd440
namespace f4m_1417dd440 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h, Common/Serialize/Data/hkDataObjectDeclarations.h

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1417dd440
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clear (src: PDB 1.10.155)
void FUN_1417dd200(hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >* map);

// src: PC_PDB_2019 0x1417dd440 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    FUN_1417dd200(this);
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace f4m_1417dd440

// @f4 0x1417dd4a0
namespace f4m_1417dd4a0 {
struct Writer_1417dd4a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void Append(void* data, uint32_t size);
};

struct Buffer_1417dd4a0 {
    void* data;
    uint32_t flags;
    int count;
};

void FUN_1417dd230(Buffer_1417dd4a0* buffer);

void FUN_1417dd4a0(Buffer_1417dd4a0* buffer, Writer_1417dd4a0* writer)
{
    FUN_1417dd230(buffer);

    if ((buffer->flags & 0x80000000) == 0) {
        uint32_t elementCount = (uint32_t)buffer->count;
        ++elementCount;
        writer->Append(buffer->data, elementCount << 5);
    }

    buffer->count = -1;
    buffer->data = 0;
    buffer->flags = 0;
}
}   // namespace f4m_1417dd4a0

// @f4 0x1417dd4f0
namespace f4m_1417dd4f0 {
struct BuilderState_1417dd4f0
{
    void* buffer;                   
    uint32_t flags;                 
    int32_t count;                  
};

struct Sink_1417dd4f0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* buffer, uint32_t bytes) = 0;
};

void FUN_1417dd260(BuilderState_1417dd4f0* state, Sink_1417dd4f0* sink);

void FUN_1417dd4f0(BuilderState_1417dd4f0* state, Sink_1417dd4f0* sink)
{
    FUN_1417dd260(state, sink);

    if (!(state->flags & 0x80000000))
    {
        uint32_t bytes = ((uint32_t)state->count + 1) * 40u;
        sink->unk10(state->buffer, bytes);
    }

    state->count = -1;
    state->buffer = 0;
    state->flags = 0;
}
}   // namespace f4m_1417dd4f0

// @f4 0x1417dd8e0
namespace f4m_1417dd8e0 {
struct PointerArray_1417dd0a0;

struct Object_1417dd8e0 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint32_t unk10;     
    uint32_t unk14;     
};

struct EntryArray_1417dd8e0 {
    Object_1417dd8e0* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,PointerArray_1417dd0a0*,uint32_t);

Object_1417dd8e0* FUN_1417dd8e0(EntryArray_1417dd8e0* array)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (PointerArray_1417dd0a0*)array, 0x18);

    Object_1417dd8e0* slot = &array->items[array->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    Object_1417dd8e0* result = &array->items[array->size];
    ++array->size;
    return result;
}
}   // namespace f4m_1417dd8e0

// @f4 0x1417dd950
namespace f4m_1417dd950 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd950
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace f4m_1417dd950

// @f4 0x1417dd9b0
namespace f4m_1417dd9b0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace f4m_1417dd9b0

// @f4 0x1417dda10
namespace f4m_1417dda10 {
struct Slot_1417dda10 {
    uint64_t key0;      
    uint64_t key1;      
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
};

struct HashTable_1417dda10 {
    Slot_1417dda10* slots;  
    uint32_t unk08;         
    int32_t mask;           
};

struct Key_1417dda10 {
    uint64_t key0;  
    uint64_t key1;  
};

int64_t FUN_1417dda10(HashTable_1417dda10* table, const Key_1417dda10* key)
{
    int32_t mask = table->mask;
    if (mask > 0) {
        uint64_t first = key->key0;
        Slot_1417dda10* slots = table->slots;
        uint32_t index = (uint32_t)(first >> 4) * 0x9E3779B1u & (uint32_t)mask;
        while (slots[index].key0 != (uint64_t)-1) {
            Slot_1417dda10* slot = &slots[index];
            if (slot->key0 == first && slot->key1 == key->key1)
                return index;
            index = (index + 1) & (uint32_t)mask;
        }
    }
    return mask + 1;
}
}   // namespace f4m_1417dda10

// @f4 0x1417dda70
namespace f4m_1417dda70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataObject_Handle
{
    uint64_t data[2];
};

class hkMemoryAllocator;
class Dummy;
struct hkContainerHeapAllocator;

template <typename Key>
struct hkMapOperations;

template <typename Key, typename Value, typename Operations>
class hkMapBase
{
public:
    Dummy* findOrInsertKey(hkMemoryAllocator& allocator, hkDataObject_Handle key, hkDataObject_Handle def);
};

template <typename Key, typename Value, typename Operations, typename Allocator>
class hkMap : public hkMapBase<Key, Value, Operations>
{
};

extern unsigned char DAT_14382a4d0[];

Dummy* FUN_1417dda70(hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>* const object, hkDataObject_Handle key, hkDataObject_Handle def)
{
    hkDataObject_Handle keyCopy = key;
    hkDataObject_Handle defCopy = def;
    return object->hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey((hkMemoryAllocator&)DAT_14382a4d0, keyCopy, defCopy);
}
}   // namespace f4m_1417dda70

// @f4 0x1417ddaa0
namespace f4m_1417ddaa0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ddaa0
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle def);
}   // namespace f4m_1417ddaa0

// @f4 0x1417dde40
namespace f4m_1417dde40 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417dde40
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::get(hkDataObject_Handle key, hkDataObject_Handle* out) const;
}   // namespace f4m_1417dde40

// @f4 0x1417ddf20
namespace f4m_1417ddf20 {
// src: PC_PDB_2019 0x1417ddf20

struct hkDataObject_Handle
{
    void* p0; // 0x00
    void* p1; // 0x08
};

class hkMap
{
public:
    void* m_table[2]; // 0x00
};

class hkSerializeMultiMap
{
public:
    void* m_valueChain[2]; // 0x00
    hkMap m_indexMap;      // 0x10
};

extern "C" int FUN_1417de200(const void*, hkDataObject_Handle, int);

extern "C" int FUN_1417ddf20(const hkSerializeMultiMap* self, hkDataObject_Handle k)
{
    return FUN_1417de200(&self->m_indexMap, k, -1);
}
}   // namespace f4m_1417ddf20

// @f4 0x1417ddf50
namespace f4m_1417ddf50 {
class hkMemoryAllocator;

// The container heap allocator object.
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hkDataObject_Handle {
    void* p0;
};

namespace Copier {
    struct PointerPatch {
        void* p0;
    };
}

template <class K>
struct hkMapOperations {
};

struct hkContainerHeapAllocator {
};

template <class K, class V, class Ops, class Allocator>
class hkMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class T>
class hkContainerArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
};

template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        K key;
        V value;
        int next;

        Value() : next(-1) {}
    };

protected:
    int getFreeIndex();

public:
    hkContainerArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
};

// Takes a value slot from the free chain, or appends a new empty one.
// src: PC_PDB_2019 0x1417ddf50
template <>
int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain.m_data[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    if (index == m_valueChain.getCapacity())
        hkArrayUtil::_reserveMore(DAT_14382a4d0, &m_valueChain, sizeof(Value));
    new (m_valueChain.m_data + m_valueChain.m_size) Value();
    m_valueChain.m_size++;
    return index;
}
}   // namespace f4m_1417ddf50
