// src/f4staging/f4blk_141ab0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141aba010
namespace f4m_141aba010 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


int FUN_141aba010(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace f4m_141aba010

// @f4 0x141aba020
namespace f4m_141aba020 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        }
        m_data[m_size++] = e;
    }
};

template <typename K>
struct hkMapOperations {};

template <typename K, typename V, typename Ops = hkMapOperations<K>>
class hkMapBase {
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);
    unsigned char pad00[0x10];
};

template <typename K, typename V>
class hkPointerMap {
public:
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>> m_map;

    void insert(K key, V val) {
        m_map.insert(DAT_14382a4d0, reinterpret_cast<unsigned __int64>(key), reinterpret_cast<unsigned __int64>(val));
    }
};

class hkFreeList {
public:
    struct Element {
        Element* m_next;
    };

    Element* m_free;
    unsigned __int64 m_elementSize;
    unsigned char pad10[0x30];
    unsigned char* m_top;
    unsigned char* m_blockEnd;
    unsigned char pad50[0x18];
    unsigned __int64 m_numFreeElements;

    void* alloc() {
        Element* el = m_free;
        if (el) {
            m_numFreeElements--;
            m_free = el->m_next;
            return el;
        }
        unsigned char* top = m_top;
        if (top >= m_blockEnd) {
            return addSpace();
        }
        m_numFreeElements--;
        m_top = top + m_elementSize;
        return top;
    }

protected:
    void* addSpace();
};

class hkTrackerTypeTreeNode;

class hkTrackerScanSnapshot {
public:
    struct Block {
        const hkTrackerTypeTreeNode* m_type;
        const unsigned char* m_start;
        unsigned __int64 m_size;
        int m_arraySize;
        int m_startReferenceIndex;
        int m_numReferences;

        Block(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size)
            : m_type(type),
              m_start(static_cast<const unsigned char*>(start)),
              m_size(size),
              m_arraySize(-1),
              m_startReferenceIndex(0),
              m_numReferences(0) {}
    };

    unsigned char pad00[0x10];
    hkArray<Block*> m_blocks;
    hkPointerMap<const void*, Block*> m_blockMap;
    unsigned char pad30[0xa0 - 0x30];
    hkFreeList m_blockFreeList;

    Block* addBlock(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size);
};

// src: PC_PDB_2019 0x141aba020
hkTrackerScanSnapshot::Block* hkTrackerScanSnapshot::addBlock(const hkTrackerTypeTreeNode* type, const void* start, unsigned __int64 size) {
    Block* block = new (m_blockFreeList.alloc()) Block(type, start, size);
    m_blocks.pushBack(block);
    m_blockMap.insert(start, block);
    return block;
}
}   // namespace f4m_141aba020

// @f4 0x141aba120
namespace f4m_141aba120 {
extern uint64_t FUN_1416dc990(uint64_t, uint64_t, uint64_t);

void FUN_141aba120(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = FUN_1416dc990((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(0));
  if (value1 == 0) {
    FUN_1416dc990((uint64_t)(argument1 + 0x20), (uint64_t)(argument2 - 0x10U & 0xfffffffffffffffe), (uint64_t)(0));
  }
  return;
}
}   // namespace f4m_141aba120

// @f4 0x141aba170
namespace f4m_141aba170 {
struct Allocator
{
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* DAT_14382a4d0;
extern "C" void FUN_1416dc6e0(void*);
extern "C" void FUN_1419e8e30(void*);

struct hkArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * 8);
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object
{
    uint8_t pad0[0x10];
    hkArray m10;
    uint8_t m20;
    uint8_t pad21[0x6f];
    hkArray m90;
    uint8_t ma0;
    uint8_t pada1[0x9f];
    int32_t m140;

    void FUN_141aba170();
};

void Object::FUN_141aba170()
{
    FUN_1419e8e30(&ma0);
    m90.clearAndDeallocate();
    m10.clearAndDeallocate();
    FUN_1416dc6e0(&m20);
    m140 = 0;
}
}   // namespace f4m_141aba170

// @f4 0x141aba280
namespace f4m_141aba280 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
class hkContainerHeapAllocator { public: static hkMemoryAllocator& get() { return DAT_14382a4d0; } static hkMemoryAllocator DAT_14382a4d0; };

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkSubString
{
    hkBool operator==(const char* str) const;
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    hkBool isNamedType() const;
    char pad00[8];
    hkSubString m_name;     // 0x08
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
class hkArray
{
public:
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkTrackerScanSnapshot : public hkReferencedObject
{
public:
    struct Block
    {
        const hkTrackerTypeTreeNode* m_type;
    };
    void findBlocksByType(const char* name, hkArray<Block*>& blocksOut) const;

    hkArray<Block*> m_blocks;       // 0x10
};

// src: PC_PDB_2019 0x141aba280
void hkTrackerScanSnapshot::findBlocksByType(const char* name, hkArray<Block*>& blocksOut) const
{
    blocksOut.m_size = 0;
    for (int i = 0; i < m_blocks.m_size; ++i)
    {
        Block* block = m_blocks.m_data[i];
        if (block->m_type && block->m_type->isNamedType() && block->m_type->m_name == name)
            blocksOut.pushBack(block);
    }
}
}   // namespace f4m_141aba280

// @f4 0x141aba380
namespace f4m_141aba380 {
struct LookupTable_141aba380 {
    char unk00[0x118];
    void* table;                 
    char unk120[0x8];
    uint8_t* base;               
};

int FUN_1416dc990(void* container, const char* key, uint64_t length);

uint8_t* FUN_141aba380(LookupTable_141aba380* table, const char* key)
{
    int index = FUN_1416dc990(&table->table, key, (uint64_t)-1);
    if (index >= 0)
        return table->base + index;
    return 0;
}
}   // namespace f4m_141aba380

// @f4 0x141aba3c0
namespace f4m_141aba3c0 {
class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;

// Havok 2014.1: hkStackTracer.h
class hkStackTracer
{
	public:
		class CallTree
		{
			public:
				struct Node;

			protected:
				hkArrayBase<Node> m_nodes;
				hkMemoryAllocator* m_allocator;
				int m_rootNode;
				int m_firstFreeNode;
		};
};

// Havok 2014.1: hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:
		typedef int ProviderId;
		struct Allocation;
		struct Provider;

	protected:
		hkMemoryAllocator* m_mem;
		hkArrayBase<Allocation> m_allocations;
		hkArrayBase<Provider> m_providers;
		ProviderId m_routerWiring[5];
		hkStackTracer::CallTree m_callTree;
};

// Havok 2014.1: hkFreeList.h
class hkFreeList
{
	public:
		struct Element;
		struct Block;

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

// Havok 2014.1: hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;
		struct Block;

		void setTraceText( hkUlong addr, const char* text );

	protected:
		hkArray<Block*> m_blocks;
		hkPointerMap<const void*, Block*> m_blockMap;
		hkMemorySnapshot m_rawSnapshot;
		hkArray<Block*> m_references;
		hkFreeList m_blockFreeList;
		hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
		hkPointerMap<hkUlong, int> m_traceMap;
		hkArray<char> m_traceText;
		hkArray<char> m_typeText;
		hkArray<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141aba3c0
void hkTrackerScanSnapshot::setTraceText( hkUlong addr, const char* text )
{
	const int index = m_traceMap.getWithDefault( addr, -1 );
	if ( index >= 0 )
	{
		return;
	}
	const int start = m_traceText.getSize();
	hkString::strCpy( m_traceText.expandBy( hkString::strLen( text ) + 1 ), text );
	m_traceMap.insert( addr, start );
}
}   // namespace f4m_141aba3c0

// @f4 0x141aba4a0
namespace f4m_141aba4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    void* m148; // +0x148
    int m150; // +0x150
};


void* FUN_141aba4a0(Object* apArg1)
{
    if (apArg1->m150 == 0)
    {
        return 0;
    }
    return apArg1->m148;
}
}   // namespace f4m_141aba4a0

// @f4 0x141aba4c0
namespace f4m_141aba4c0 {
extern unsigned char DAT_142e07828[];
extern unsigned char DAT_14382a4d0[];
int FUN_1416549e0(const char*);
void FUN_14175d530(void*, void*, const char*, int);
uint64_t FUN_1419e8d00(void*, uint64_t, uint64_t, uint64_t, void*, void*);
void* FUN_141a7c620(void*, void*);
void FUN_141a7c7d0(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1() throw();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

struct MemorySnapshot
{
    uint64_t data[12];
};

struct FreeList
{
    uint64_t data[14];
};

struct PointerMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct TrackerSnapshot
{
    uint64_t m0[3];
    MemorySnapshot m_rawSnapshot;
    const char* m_memSysStatistics;
    int m_numPasses;
};

struct TrackerLayoutCalculator : public hkReferencedObject
{
};

struct TrackerScanSnapshot : public hkReferencedObject
{
    hkArray<void*, hkContainerHeapAllocator> m_blocks;
    PointerMap m_blockMap;
    MemorySnapshot m_rawSnapshot;
    hkArray<void*, hkContainerHeapAllocator> m_references;
    FreeList m_blockFreeList;
    void* m_layoutCalc;
    PointerMap m_traceMap;
    hkArray<char, hkContainerHeapAllocator> m_traceText;
    hkArray<char, hkContainerHeapAllocator> m_typeText;
    hkArray<char, hkContainerHeapAllocator> m_memSysStatistics;
};

TrackerScanSnapshot* FUN_141aba4c0(TrackerScanSnapshot* self, const TrackerSnapshot* snapshot, TrackerLayoutCalculator* layoutCalc)
{
    *(uint32_t*)((uint8_t*)self + 8) = 0xffff0001;
    ((void**)self)[0] = DAT_142e07828;
    self->m_blocks._setDataUnchecked(0, 0, 0x80000000);
    self->m_blockMap.m_elem = 0;
    self->m_blockMap.m_numElems = 0;
    self->m_blockMap.m_hashMod = -1;
    FUN_141a7c620(&self->m_rawSnapshot, 0);
    self->m_references._setDataUnchecked(0, 0, 0x80000000);
    FUN_1419e8d00(&self->m_blockFreeList, 0x28, 8, 0x1000, 0, 0);
    if (layoutCalc)
    {
        HkAddReference(layoutCalc);
    }
    self->m_layoutCalc = layoutCalc;
    self->m_traceMap.m_elem = 0;
    self->m_traceMap.m_numElems = 0;
    self->m_traceMap.m_hashMod = -1;
    self->m_traceText._setDataUnchecked(0, 0, 0x80000000);
    self->m_typeText._setDataUnchecked(0, 0, 0x80000000);
    self->m_memSysStatistics._setDataUnchecked(0, 0, 0x80000000);
    FUN_141a7c7d0(&self->m_rawSnapshot, (void*)&snapshot->m_rawSnapshot);
    if (snapshot->m_numPasses != 0)
    {
        const char* p = snapshot->m_memSysStatistics;
        if (p != 0)
        {
            int len = FUN_1416549e0(p);
            FUN_14175d530(&self->m_memSysStatistics, DAT_14382a4d0, p, len + 1);
        }
    }
    return self;
}
}   // namespace f4m_141aba4c0

// @f4 0x141aba750
namespace f4m_141aba750 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Map{void* data;unsigned size,cap;void FUN_1416dc710(Heap*);void FUN_1416dc570();void Clear(){FUN_1416dc710(&DAT_14382a4d0);FUN_1416dc570();}};
struct Snapshot{unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;void FUN_141a7c970();};struct FreeList{unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58,unk60,unk68;void FUN_1419e8dd0();};
extern void* DAT_142e07828;extern void* DAT_142c4a7c0;
class hkTrackerScanSnapshot{public:void* vt;unsigned refs,unk0c;Array blocks;Map blockMap;Snapshot snapshot;Array references;FreeList freeList;Ref* calculator;Map traceMap;Array trace,type,statistics;~hkTrackerScanSnapshot();void FUN_141aba170();};
// src: PC_PDB_2019 0x141aba750
hkTrackerScanSnapshot::~hkTrackerScanSnapshot(){vt=&DAT_142e07828;FUN_141aba170();statistics.Clear(1);type.Clear(1);trace.Clear(1);traceMap.Clear();if(calculator)calculator->Drop();calculator=0;freeList.FUN_1419e8dd0();references.Clear(8);snapshot.FUN_141a7c970();blockMap.Clear();blocks.Clear(8);vt=&DAT_142c4a7c0;}
}   // namespace f4m_141aba750

// @f4 0x141abaa40
namespace f4m_141abaa40 {
struct Node_141abaa40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t FUN_141abaa40(Node_141abaa40** nodes, int count)
{
    if (count == 0)
        return 0;

    Node_141abaa40* current = nodes[0];
    uint64_t total = current->unk10;
    int i = 1;
    int n = count;

    while (i < n)
    {
        Node_141abaa40* node = nodes[i];
        uint64_t nodeStart = node->unk08;
        uint64_t currentStart = current->unk08;
        if (nodeStart >= currentStart && nodeStart < currentStart + current->unk10)
        {
        }
        else
        {
            total += node->unk10;
            current = node;
        }
        ++i;
    }

    return total;
}
}   // namespace f4m_141abaa40

// @f4 0x141abaab0
namespace f4m_141abaab0 {
void FUN_141abad90(void* object, int start, int count, void (*fn)(void*, int));

void FUN_141abaad0(void* object, int index);

void FUN_141abaab0(void* object, int count)
{
    if (count > 1)
        FUN_141abad90(object, 0, count - 1, FUN_141abaad0);
}
}   // namespace f4m_141abaab0

// @f4 0x141abaad0
namespace f4m_141abaad0 {
struct Block_141abaad0 {
    unsigned long long unk00;
    unsigned long long m_key;
    unsigned long long m_size;
};

struct CompareKey_141abaad0 {
    bool m_result;
};

// src: PC_PDB_2019 0x141abaad0
CompareKey_141abaad0* FUN_141abaad0(CompareKey_141abaad0* a,
                                   const Block_141abaad0* b,
                                   const Block_141abaad0* c)
{
    if (b->m_key == c->m_key) {
        a->m_result = b->m_size > c->m_size;
        return a;
    }
    a->m_result = b->m_key < c->m_key;
    return a;
}
}   // namespace f4m_141abaad0

// @f4 0x141abab00
namespace f4m_141abab00 {
// src: PC_PDB_2019 0x141abab00  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<void const*>(void const* t)
struct FUN_141abab00
{
    FUN_141abab00();
};

FUN_141abab00::FUN_141abab00()
{
}
}   // namespace f4m_141abab00

// @f4 0x141abab10
namespace f4m_141abab10 {
// src: PC_PDB_2019 0x141abab10  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<hkTrackerScanSnapshot::Block*>(hkTrackerScanSnapshot::Block* t)
struct FUN_141abab10
{
    FUN_141abab10();
};

FUN_141abab10::FUN_141abab10()
{
}
}   // namespace f4m_141abab10

// @f4 0x141abab20
namespace f4m_141abab20 {
// src: PC_PDB_2019 0x141abab20  static unsigned __int64 hkPointerMap<void const*,hkTrackerScanSnapshot::Block*,hkContainerHeapAllocator>::StoreCast<void const*>(void const* t)
struct FUN_141abab20
{
    FUN_141abab20();
};

FUN_141abab20::FUN_141abab20()
{
}
}   // namespace f4m_141abab20

// @f4 0x141abab30
namespace f4m_141abab30 {
// Empty stub: returns immediately without touching any state.
void FUN_141abab30() {
}
}   // namespace f4m_141abab30

// @f4 0x141abab40
namespace f4m_141abab40 {
// src: PC_PDB_2019 0x141abab40
// hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkTrackerScanSnapshot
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

template void hkArrayUtil::constructWithCopy<hkTrackerScanSnapshot::Block*>(hkTrackerScanSnapshot::Block** t, int n, hkTrackerScanSnapshot::Block* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace f4m_141abab40

// @f4 0x141abab70
namespace f4m_141abab70 {
// Empty stub: returns immediately without touching any state.
void FUN_141abab70() {
}
}   // namespace f4m_141abab70

// @f4 0x141abab80
namespace f4m_141abab80 {
// Empty stub: returns immediately without touching any state.
void FUN_141abab80() {
}
}   // namespace f4m_141abab80

// @f4 0x141abab90
namespace f4m_141abab90 {
class hkBool {
public:
    bool m_bool;
};

class hkTrackerScanSnapshot {
public:
    struct Block;
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSort(T* array, int n, Compare compare);

template <class T, class Compare>
void quickSortRecursive(T* array, int lb, int ub, Compare compare);

// The comparator that orders a snapshot's blocks.
typedef hkBool (*BlockCompare)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x141abab90
template <>
void hkAlgorithm::quickSort<const hkTrackerScanSnapshot::Block*, hkAlgorithm::BlockCompare>(
    const hkTrackerScanSnapshot::Block** array, int n, hkAlgorithm::BlockCompare compare)
{
    if (n > 1)
        hkAlgorithm::quickSortRecursive((hkTrackerScanSnapshot::Block**)array, 0, n - 1, compare);
}
}   // namespace f4m_141abab90

// @f4 0x141ababb0
namespace f4m_141ababb0 {
struct Block;

typedef bool (*BlockCompareFn)(const Block*, const Block*);

void FUN_141abad90(const Block** pArr, int iLow, int iHigh, BlockCompareFn comparator);

void FUN_141ababb0(const Block** pArr, int iSize, BlockCompareFn comparator)
{
    if (iSize > 1)
        FUN_141abad90(pArr, 0, iSize - 1, comparator);
}
}   // namespace f4m_141ababb0

// @f4 0x141ababd0
namespace f4m_141ababd0 {
// src: PC_PDB_2019 0x141ababd0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

class hkTrackerScanSnapshot { public: struct Block; };
typedef hkBool (*CmpFn)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkTrackerScanSnapshot::Block*, CmpFn>(hkTrackerScanSnapshot::Block** pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkTrackerScanSnapshot::Block* str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkTrackerScanSnapshot::Block* zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141ababd0

// @f4 0x141abad90
namespace f4m_141abad90 {
// src: PC_PDB_2019 0x141abad90

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

class hkTrackerScanSnapshot { public: struct Block; };
typedef hkBool (*CmpFn)(const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<const hkTrackerScanSnapshot::Block*, CmpFn>(const hkTrackerScanSnapshot::Block** pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) const hkTrackerScanSnapshot::Block* str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                const hkTrackerScanSnapshot::Block* zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141abad90
