// src/f4staging/f4blk_141ab0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141abc210
namespace f4m_141abc210 {
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_append  // src: PC_PDB_2019 0x141abc210
// The element type and the array header as the game lays them out.  // src: PDB 1.10.155
struct hkClassAlloc
{
	const char* m_typeName;
	unsigned __int64 m_size;
	void* m_ptr;
	int m_flags;
};

struct hkArrayBaseClassAlloc
{
	hkClassAlloc* m_data;
	int m_size;
	int m_capacityAndFlags;

	void FUN_141abc210(void* alloc, const hkClassAlloc* a, int numtoinsert);
};

typedef int hkResult;

// hkArrayUtil::_reserve  // src: PDB 1.10.155
extern "C" void FUN_1414d7140(hkResult* result, void* alloc, void** data, int capacity, int itemSize);

void hkArrayBaseClassAlloc::FUN_141abc210(void* alloc, const hkClassAlloc* a, int numtoinsert)
{
	const int newSize = m_size + numtoinsert;
	const int capacity = m_capacityAndFlags & 0x3FFFFFFF;
	if (newSize > capacity)
	{
		std::atomic_signal_fence(std::memory_order_seq_cst);
		if (capacity < newSize)
		{
			int newCapacity = newSize;
			const int doubled = capacity * 2;
			if (newSize < doubled)
				newCapacity = doubled;
			hkResult result;
			FUN_1414d7140(&result, alloc, (void**)&m_data, newCapacity, 32);
		}
	}
	hkClassAlloc* dest = m_data + m_size;
	const __int64 count = numtoinsert;
	std::atomic_signal_fence(std::memory_order_seq_cst);
	for (__int64 i = 0; i < count; ++i)
	{
		hkClassAlloc* current = dest + i;
		if (current)
			*current = a[i];
	}
	m_size = newSize;
}
}   // namespace f4m_141abc210

// @f4 0x141abc2d0
namespace f4m_141abc2d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141abc2d0)

struct hkMemoryAllocator_141abc2d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141abc2d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141abc2d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141abc2d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141abc2d0<Elem_141abc2d0>;
}   // namespace f4m_141abc2d0

// @f4 0x141abc330
namespace f4m_141abc330 {
struct Entry_141abc330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141abc330
{
    Entry_141abc330* data;
    int32_t size;
    uint32_t flags;
};

void FUN_1414d7200(void* lock, EntryArray_141abc330* array, uint32_t itemSize);

Entry_141abc330* FUN_141abc330(EntryArray_141abc330* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141abc330

// @f4 0x141abc380
namespace f4m_141abc380 {
struct HashSlot_141ab6830;
struct HashTable_141ab6830;

struct HashSlot_141abc380
{
    uint32_t value;
};

struct HashTable_141abc380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ab6830*,void*,HashTable_141ab6830*,int,int);

HashSlot_141abc380* FUN_141abc380(HashTable_141abc380* table, HashSlot_141abc380* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ab6830*)slot, key, (HashTable_141ab6830*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141abc380

// @f4 0x141abc3e0
namespace f4m_141abc3e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141abc3e0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abc3e0
template <>
void hkArrayBase<Elem_141abc3e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141abc3e0)));
    }
    m_size = n;
}
}   // namespace f4m_141abc3e0

// @f4 0x141abc570
namespace f4m_141abc570 {
struct LookupTable_141abc570
{
    uint8_t unk000[0x158];
    uint8_t table;  
};

void* FUN_1417c8ad0(void* table, const void* key);
void FUN_1417c90b0(void* table, uint8_t* found, void* entry);
void* FUN_1417c8e20(void* table, void* entry);

uint8_t* FUN_141abc570(LookupTable_141abc570* self, uint8_t* found, const void* key, void** result)
{
    void* table = &self->table;
    void* entry = FUN_1417c8ad0(table, key);
    uint8_t local;
    FUN_1417c90b0(table, &local, entry);
    if (local != 0)
    {
        void* value = FUN_1417c8e20(table, entry);
        *found = 1;
        *result = value;
    }
    else
    {
        *result = 0;
        *found = 0;
    }
    return found;
}
}   // namespace f4m_141abc570

// @f4 0x141abc620
namespace f4m_141abc620 {
struct Object;

struct Object
{
    uint8_t pad0[0x158];
    unsigned char m158; // +0x158
};

void FUN_1417c8ee0(void*);

void FUN_141abc620(Object* apArg1)
{
    FUN_1417c8ee0(&apArg1->m158);
}
}   // namespace f4m_141abc620

// @f4 0x141abc640
namespace f4m_141abc640 {
// src: PC_PDB_2019 0x141abc640

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_NONE = 0
    };

    hkTrackerTypeTreeNode(Type type) throw();
};

class hkFreeList {
public:
    void* m_free;
    size_t m_elementSize;
    char m_pad10[0x30];
    char* m_top;
    char* m_end;
    char m_pad50[0x18];
    size_t m_numFreeElements;

    inline void* allocate() {
        void* elem = m_free;
        if (elem) {
            m_numFreeElements--;
            m_free = *(void**)elem;
            return elem;
        }
        if (m_top >= m_end) {
            return addSpace();
        }
        void* result = m_top;
        m_numFreeElements--;
        m_top += m_elementSize;
        return result;
    }

protected:
    void* addSpace();
};

class hkTrackerTypeTreeCache {
public:
    char m_pad0[0xb8];
    hkFreeList m_nodeFreeList;

    hkTrackerTypeTreeNode* newNode(hkTrackerTypeTreeNode::Type type);
};

hkTrackerTypeTreeNode* hkTrackerTypeTreeCache::newNode(hkTrackerTypeTreeNode::Type type)
{
    void* p = m_nodeFreeList.allocate();
    if (p) {
        return new (p) hkTrackerTypeTreeNode(type);
    }
    return 0;
}
}   // namespace f4m_141abc640

// @f4 0x141abc7a0
namespace f4m_141abc7a0 {
struct hkBool
{
    char m_bool;
};

struct hkSubString
{
    char m_data[16];
};

struct hkTrackerTypeTreeNode
{
    enum Type : int
    {
        TYPE_NAMED = 16
    };
    Type m_type;
    char pad04[4];
    hkSubString m_name;
    int m_dimension;
    char pad1c[4];
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
};

struct hkFreeList
{
    struct Element
    {
        Element* m_next;
    };
    Element* m_free;
    uint64_t m_elementSize;
    char pad10[0x30];
    uint8_t* m_top;
    uint8_t* m_blockEnd;
    char pad50[0x18];
    uint64_t m_numFreeElements;
};

struct hkReferencedObject
{
    char pad00[16];
};

struct hkTrackerTypeTreeCache : hkReferencedObject
{
    const hkTrackerTypeTreeNode* m_builtInTypes[21];
    hkFreeList m_nodeFreeList;
    char m_textMap[24];
    char m_namedTypeMap[24];
    char m_expressionTypeMap[24];

    const hkTrackerTypeTreeNode* getNamedNode(const char* name) const;
    const char* newText(const char* text);
    const hkTrackerTypeTreeNode* FUN_141abc7a0(hkTrackerTypeTreeNode::Type type, const char* name, hkBool allocName);
};

extern "C" hkTrackerTypeTreeNode* FUN_141abc8a0(hkTrackerTypeTreeCache* self, const char* name);
extern "C" void* FUN_1419e9450(hkFreeList* self);
extern "C" hkTrackerTypeTreeNode* FUN_141ab9fc0(hkTrackerTypeTreeNode* self, hkTrackerTypeTreeNode::Type type);
extern "C" const char* FUN_141abc8c0(hkTrackerTypeTreeCache* self, const char* text);
extern "C" void FUN_1419416c0(hkSubString* self, const char* text);
extern "C" void FUN_1417c8ee0(void* map, const char* key, const hkTrackerTypeTreeNode* value);

// src: PC_PDB_2019 0x141abc7a0
const hkTrackerTypeTreeNode* hkTrackerTypeTreeCache::FUN_141abc7a0(hkTrackerTypeTreeNode::Type type, const char* name, hkBool allocName)
{
    const hkTrackerTypeTreeNode* found = FUN_141abc8a0(this, name);
    if (found != 0 && found->m_next == 0)
    {
        if (found->m_type == type || type == hkTrackerTypeTreeNode::TYPE_NAMED)
            return found;
        ((hkTrackerTypeTreeNode*)found)->m_type = type;
        return found;
    }

    hkFreeList* freeList = &m_nodeFreeList;
    hkFreeList::Element* space = freeList->m_free;
    if (space != 0)
    {
        --freeList->m_numFreeElements;
        freeList->m_free = space->m_next;
    }
    else
    {
        space = (hkFreeList::Element*)freeList->m_top;
        if (space >= (hkFreeList::Element*)freeList->m_blockEnd)
        {
            space = (hkFreeList::Element*)FUN_1419e9450(freeList);
        }
        else
        {
            --freeList->m_numFreeElements;
            freeList->m_top = (uint8_t*)space + freeList->m_elementSize;
        }
    }

    hkTrackerTypeTreeNode* node;
    if (space != 0)
        node = FUN_141ab9fc0((hkTrackerTypeTreeNode*)space, type);
    else
        node = 0;

    if (allocName.m_bool != 0)
        name = FUN_141abc8c0(this, name);

    FUN_1419416c0(&node->m_name, name);
    FUN_1417c8ee0(&m_namedTypeMap, name, node);
    return node;
}
}   // namespace f4m_141abc7a0

// @f4 0x141abc8a0
namespace f4m_141abc8a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x140];
    unsigned char m140; // +0x140
};

void FUN_1417c8e30(void*, void*, int);

void FUN_141abc8a0(Object* apArg1, void* apArg2)
{
    FUN_1417c8e30(&apArg1->m140, apArg2, 0);
}
}   // namespace f4m_141abc8a0

// @f4 0x141abc8c0
namespace f4m_141abc8c0 {
// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	hkUlong getKey(Iterator i) const;
	hkBool isValid(Iterator i) const;
	void insert(hkUlong key, hkUlong val);
	Iterator findKey(hkUlong key) const;

protected:
	struct Elem
	{
		hkUlong hash;
		hkUlong key;
		hkUlong value;
	};

	Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	Operations m_ops;
};

void FUN_1417c93d0(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, Dummy* i, hkUlong v);

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

	__forceinline void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }
	__forceinline Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
	const char* getKey(Iterator i) const { return reinterpret_cast<const char*>(m_map.getKey(i)); }
	void setValue(Iterator i, V v) { FUN_1417c93d0(&m_map, i, hkUlong(v)); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }

protected:
	hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
	typedef typename hkStringMap<V>::Iterator Iterator;

	__forceinline const char* insert(const char* key, V val)
	{
		Iterator it = this->findKey(key);
		const char* ret;
		if (!this->isValid(it))
		{
			ret = hkString::strDup(key, Allocator().get(this));
			hkStringMap<V, Allocator>::insert(ret, val);
		}
		else
		{
			ret = this->getKey(it);
			this->setValue(it, val);
		}
		return ret;
	}
};

// Havok 2014.1 hkFreeList.h
class hkFreeList
{
public:
	struct Element;
	struct Block;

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
	hk_size_t m_numFreeElements;
};

// Havok 2014.1 hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
public:
	enum Type
	{
		TYPE_UNKNOWN,
		TYPE_POINTER,
		TYPE_REFERENCE,
		TYPE_CLASS_TEMPLATE,
		TYPE_INT8,
		TYPE_INT16,
		TYPE_INT32,
		TYPE_INT64,
		TYPE_UINT8,
		TYPE_UINT16,
		TYPE_UINT32,
		TYPE_UINT64,
		TYPE_FLOAT32,
		TYPE_FLOAT64,
		TYPE_BOOL,
		TYPE_VOID,
		TYPE_NAMED,
		TYPE_ENUM,
		TYPE_CLASS,
		TYPE_ARRAY,
		TYPE_INT_VALUE,
		TYPE_END
	};
};

// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
	typedef hkTrackerTypeTreeNode Node;

	const char* newText(const char* text);

protected:
	typedef hkStorageStringMap<int> TextMap;
	typedef hkStringMap<const Node*> ExpressionTypeMap;
	typedef hkStringMap<const Node*> NamedTypeMap;

	const Node* m_builtInTypes[hkTrackerTypeTreeNode::TYPE_END];
	hkFreeList m_nodeFreeList;
	TextMap m_textMap;
	NamedTypeMap m_namedTypeMap;
	ExpressionTypeMap m_expressionTypeMap;
};

// src: PC_PDB_2019 0x141abc8c0
const char* hkTrackerTypeTreeCache::newText(const char* text)
{
	TextMap::Iterator iter = m_textMap.findKey(text);
	if (m_textMap.isValid(iter))
	{
		return m_textMap.getKey(iter);
	}
	return m_textMap.insert(text, 1);
}
}   // namespace f4m_141abc8c0

// @f4 0x141abc9b0
namespace f4m_141abc9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x6f];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
};

void FUN_1417c8a70(void*);
void FUN_1417f0620(void*);
void FUN_1419e8dd0(void*);

void FUN_141abc9b0(Object* apArg1)
{
    FUN_1419e8dd0(&apArg1->mb8);
    FUN_1417f0620(&apArg1->m128);
    FUN_1417c8a70(&apArg1->m158);
    FUN_1417c8a70(&apArg1->m140);
}
}   // namespace f4m_141abc9b0

// @f4 0x141abca00
namespace f4m_141abca00 {
// src: PC_PDB_2019 0x141abca00
// hkTrackerTypeTreeCache::hkTrackerTypeTreeCache

extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

void FUN_1419e8d00(void* pThis, unsigned __int64 auiA, unsigned __int64 auiB, unsigned __int64 auiC,
                   void* pAllocator, void* pAllocator2);
struct hkStringMapOperations
{
    unsigned char m_uiValue;
};

void FUN_1417c88c0(void* pThis, hkStringMapOperations aOperations);
void FUN_1416550c0(void* pDest, int aiValue, unsigned __int64 auiSize);

class hkTrackerTypeTreeNode;

class hkTrackerTypeTreeCache
{
public:
    hkTrackerTypeTreeCache();
    virtual ~hkTrackerTypeTreeCache();

    unsigned int m_uiFlags;                  // +0x08
    unsigned char m_uiPad0C[0x04];           // +0x0C
    unsigned char m_typeInfo[0x20];          // +0x10
    hkTrackerTypeTreeNode* m_nodes[12];      // +0x30
    unsigned char m_typeInfo2[0x28];         // +0x90
    unsigned char m_freeList[0x70];          // +0xB8
    unsigned char m_typeExpressionMap[0x18]; // +0x128
    unsigned char m_newExpressionMap[0x18];  // +0x140
    unsigned char m_namedExpressionMap[0x18];// +0x158

    hkTrackerTypeTreeNode* FUN_141abc640(int aeType);
};

hkTrackerTypeTreeCache::hkTrackerTypeTreeCache()
{
    m_uiFlags = 0xFFFF0001;

    FUN_1419e8d00(m_freeList, 0x30, 8, 0x400,
                  *(void**)((char*)TlsGetValue(DAT_145b02960) + 0x58), 0);
    FUN_1417c88c0(m_typeExpressionMap, hkStringMapOperations());
    FUN_1417c88c0(m_newExpressionMap, hkStringMapOperations());
    FUN_1417c88c0(m_namedExpressionMap, hkStringMapOperations());

    FUN_1416550c0(m_typeInfo, 0, 0xa8);

    for (int i = 4; i <= 0xF; ++i)
        m_nodes[i - 4] = FUN_141abc640(i);
}
}   // namespace f4m_141abca00

// @f4 0x141abcae0
namespace f4m_141abcae0 {
// src: PC_PDB_2019 0x141abcae0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkTrackerTypeTreeNode
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator>;
}   // namespace f4m_141abcae0

// @f4 0x141abcb10
namespace f4m_141abcb10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x6f];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1417c8910(void*);
void FUN_1417f0620(void*);
void FUN_1419e8dd0(void*);

void* FUN_141abcb10(Object* apArg1)
{
    FUN_1417c8910(&apArg1->m158);
    FUN_1417c8910(&apArg1->m140);
    FUN_1417f0620(&apArg1->m128);
    FUN_1417c8910(&apArg1->m128);
    FUN_1419e8dd0(&apArg1->mb8);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141abcb10

// @f4 0x141abcb80
namespace f4m_141abcb80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141abcb80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abcb80

// @f4 0x141abcbe0
namespace f4m_141abcbe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xac];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x6f];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
void FUN_1417c8910(void*);
void FUN_1417f0620(void*);
void FUN_1419e8dd0(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141abcbe0(Object* apArg1, int apArg2)
{
    FUN_1417c8910(&apArg1->m158);
    FUN_1417c8910(&apArg1->m140);
    FUN_1417f0620(&apArg1->m128);
    FUN_1417c8910(&apArg1->m128);
    FUN_1419e8dd0(&apArg1->mb8);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value6 = 0x170;
        if (apArg1->ma != 0xffff)
        {
            value6 = apArg1->ma;
        }
        Object2* result6 = (Object2*)TlsGetValue(DAT_145b02960);
        result6->m58->vf2(apArg1, value6);
    }
    return apArg1;
}
}   // namespace f4m_141abcbe0

// @f4 0x141abcce0
namespace f4m_141abcce0 {
void FUN_1417c90b0(void*, void*);

void* FUN_141abcce0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141abcce0

// @f4 0x141abcd00
namespace f4m_141abcd00 {
// hkTrackerLayoutCalculator::addHandler
// src: PC_PDB_2019 0x141abcd00

struct hkStringMapOperations;

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
};

// hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::setValue
void FUN_1417c93d0(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, class Dummy* it, hkUlong val);

namespace hkString {
char* __cdecl strDup(const char* src, hkMemoryAllocator& alloc);
}

// A string map that owns copies of its keys.
template <typename V>
class hkStorageStringMap {
public:
    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
    typedef Map::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    __forceinline void insert(const char* key, V val)
    {
        Iterator it = findKey(key);
        if (!isValid(it)) {
            const char* k = hkString::strDup(key, hkContainerHeapAllocator::s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
        } else {
            const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
            FUN_1417c93d0(&m_map, it, hkUlong(val));
        }
    }

    Map m_map;
};

class hkTrackerLayoutHandler : public hkReferencedObject {
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    void addHandler(const char* name, hkTrackerLayoutHandler* handler);

protected:
    hkUint8 m_pad10[0x28];
    hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;  // 38
};

void hkTrackerLayoutCalculator::addHandler(const char* name, hkTrackerLayoutHandler* handler)
{
    hkStorageStringMap<hkTrackerLayoutHandler*>::Iterator it = m_handlers.findKey(name);
    if (m_handlers.isValid(it)) {
        m_handlers.getValue(it)->removeReference();
    }
    handler->addReference();
    m_handlers.insert(name, handler);
}
}   // namespace f4m_141abcd00

// @f4 0x141abcf10
namespace f4m_141abcf10 {
extern uint8_t DAT_14382a4d0[];
extern uint64_t FUN_1416dc990(uint64_t, uint64_t, uint64_t);
extern void FUN_1416dca50(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141abe760(uint64_t, uint64_t);

int64_t FUN_141abcf10(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = FUN_1416dc990((uint64_t)(argument1 + 0x10), (uint64_t)(argument2), (uint64_t)(0));
  if (value1 == 0) {
    value1 = FUN_141abe760((uint64_t)(argument1), (uint64_t)(argument2));
    if (value1 != 0) {
      FUN_1416dca50((uint64_t)(argument1 + 0x10), (uint64_t)(DAT_14382a4d0), (uint64_t)(argument2), (uint64_t)(value1));
    }
  }
  return value1;
}
}   // namespace f4m_141abcf10

// @f4 0x141abcf80
namespace f4m_141abcf80 {
class hkTrackerTypeTreeNode;

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		void setLayout(const Node*, const hkTrackerTypeLayout* layout);

	protected:
		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
};

// src: PC_PDB_2019 0x141abcf80
void hkTrackerLayoutCalculator::setLayout(const Node* node, const hkTrackerTypeLayout* layout)
{
	hkPointerMap<const Node*, const hkTrackerTypeLayout*>::Iterator iter = m_layoutMap.findKey(node);
	if (m_layoutMap.isValid(iter))
	{
		const hkTrackerTypeLayout* old = m_layoutMap.getValue(iter);
		old->removeReference();
	}
	layout->addReference();
	m_layoutMap.insert(node, layout);
}
}   // namespace f4m_141abcf80
