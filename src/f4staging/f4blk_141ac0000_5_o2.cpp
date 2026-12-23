// src/f4staging/f4blk_141ac0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac5340
namespace f4m_141ac5340 {
class hkTrackerTypeTreeNode; class hkTrackerLayoutCalculator;
class hkTrackerStringMapLayoutHandler { public: virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode*, hkTrackerLayoutCalculator*); };
// src: PC_PDB_2019 0x141ac5340
unsigned __int64 hkTrackerStringMapLayoutHandler::getSize(const hkTrackerTypeTreeNode*, hkTrackerLayoutCalculator*) { return 24; }
}   // namespace f4m_141ac5340

// @f4 0x141ac5350
namespace f4m_141ac5350 {
void FUN_1417c8d20();

void FUN_141ac5350(void)
{
    FUN_1417c8d20();
    return;
}
}   // namespace f4m_141ac5350

// @f4 0x141ac5360
namespace f4m_141ac5360 {
void FUN_1417c8d30();

void FUN_141ac5360(void)
{
    FUN_1417c8d30();
    return;
}
}   // namespace f4m_141ac5360

// @f4 0x141ac5370
namespace f4m_141ac5370 {
void FUN_1417c8d60();

void FUN_141ac5370(void)
{
    FUN_1417c8d60();
    return;
}
}   // namespace f4m_141ac5370

// @f4 0x141ac5380
namespace f4m_141ac5380 {
void FUN_1417c8d70();

void FUN_141ac5380(void)
{
    FUN_1417c8d70();
    return;
}
}   // namespace f4m_141ac5380

// @f4 0x141ac5390
namespace f4m_141ac5390 {
void FUN_1417c8e20();

void FUN_141ac5390(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_141ac5390

// @f4 0x141ac53a0
namespace f4m_141ac53a0 {
void FUN_1417c90b0(void*, void*);

void* FUN_141ac53a0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141ac53a0

// @f4 0x141ac5500
namespace f4m_141ac5500 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_141ac5500()
{
    return 8;
}
}   // namespace f4m_141ac5500

// @f4 0x141ac5510
namespace f4m_141ac5510 {
class hkTrackerTypeTreeNode {
public:
    enum Type { TYPE_NAMED = 0x10 };
    char pad[0x20];
    const hkTrackerTypeTreeNode* m_contains;
};

class hkTrackerTypeTreeCache {
public:
    const hkTrackerTypeTreeNode* newNamedNode(hkTrackerTypeTreeNode::Type type, const char* name, hkBool isConst);
};

struct hkTrackerLayoutBlock {
    const hkTrackerTypeTreeNode* m_type;
    const void* m_start;
    hk_size_t m_size;
    int m_arraySize;
    hkArray<const void*> m_references;

    __forceinline static void* operator new(hk_size_t sz) {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)sz);
    }
    __forceinline hkTrackerLayoutBlock(const hkTrackerTypeTreeNode* type, const void* start, hk_size_t size)
        : m_type(type), m_start(start), m_size(size), m_arraySize(-1) {}
};

class hkTrackerLayoutCalculator {
public:
    char pad[0x30];
    hkTrackerTypeTreeCache* m_typeCache;

    hk_size_t calcTypeSize(const hkTrackerTypeTreeNode* type);
    void getReferencesRecursive(hkTrackerLayoutBlock* block, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

struct hkQueueRaw {
    const char* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

struct hkTrackerQueueLayoutHandler {
    void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

void hkTrackerQueueLayoutHandler::getReferences(
    hkTrackerLayoutBlock* curBlock,
    const void* curData,
    const hkTrackerTypeTreeNode* curType,
    hkTrackerLayoutCalculator* layoutCalc,
    hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    hkTrackerTypeTreeCache* typeCache = layoutCalc->m_typeCache;
    const hkTrackerTypeTreeNode* elemType = curType->m_contains;
    hk_size_t elemSize = layoutCalc->calcTypeSize(elemType);
    const hkQueueRaw* q = (const hkQueueRaw*)curData;
    int cap = q->m_capacity;
    if (cap > 0) {
        int count = q->m_elementsInUse;
        const char* data = q->m_data;
        hk_size_t totalSize = (hk_size_t)cap * elemSize;
        curBlock->m_references.pushBack(data);
        const hkTrackerTypeTreeNode* bufType = typeCache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkQueue", false);
        hkTrackerLayoutBlock* bufBlock = new hkTrackerLayoutBlock(bufType, data, totalSize);
        newBlocks.pushBack(bufBlock);
        int idx = q->m_head;
        for (int i = 0; i < count; ++i) {
            layoutCalc->getReferencesRecursive(bufBlock, data + (hk_size_t)idx * elemSize, elemType, newBlocks);
            idx = (idx + 1) % cap;
        }
    }
}
}   // namespace f4m_141ac5510

// @f4 0x141ac56c0
namespace f4m_141ac56c0 {
// src: PC_PDB_2019 0x141ac56c0
// hkTrackerQueueLayoutHandler::getSize(hkTrackerTypeTreeNode const*, hkTrackerLayoutCalculator*)
unsigned __int64 FUN_141ac56c0(const void* node, void* calc)
{
    return 24;
}
}   // namespace f4m_141ac56c0

// @f4 0x141ac56d0
namespace f4m_141ac56d0 {
// src: PC_PDB_2019 0x141ac56d0  
struct FUN_141ac56d0
{
    uint8_t pad0[0xc];   // 0x00
    int value;                // 0xc
    int get() const;
};

int FUN_141ac56d0::get() const
{
    return value;
}
}   // namespace f4m_141ac56d0

// @f4 0x141ac56e0
namespace f4m_141ac56e0 {
// src: PC_PDB_2019 0x141ac56e0  int hkQueue<unsigned char>::getCapacity() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141ac56e0() const;
};

int hkArrayBase::FUN_141ac56e0() const
{
    return size;
}
}   // namespace f4m_141ac56e0

// @f4 0x141ac56f0
namespace f4m_141ac56f0 {
// src: PC_PDB_2019 0x141ac56f0  
struct FUN_141ac56f0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141ac56f0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141ac56f0

// @f4 0x141ac5700
namespace f4m_141ac5700 {
// src: PC_PDB_2019 0x141ac5700  int hkQueue<unsigned char>::getSize() const
struct FUN_141ac5700
{
    uint8_t pad0[0x14];   // 0x00
    int value;                // 0x14
    int get() const;
};

int FUN_141ac5700::get() const
{
    return value;
}
}   // namespace f4m_141ac5700

// @f4 0x141ac5710
namespace f4m_141ac5710 {
// Havok 2014.1 hkSubString.h

struct hkSubString

{

	hkBool operator==(const char* rhs) const;



	const char* m_start;

	const char* m_end;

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

			TYPE_END,

		};



		Type m_type;

		hkSubString m_name;

		int m_dimension;

		const hkTrackerTypeTreeNode* m_contains;

		const hkTrackerTypeTreeNode* m_next;

};



// Havok 2014.1 hkTrackerTypeTreeCache.h

class hkTrackerTypeTreeCache : public hkReferencedObject

{

	public:

		typedef hkTrackerTypeTreeNode Node;

		typedef hkTrackerTypeTreeNode::Type Type;



		const Node* newNamedNode(Type type, const char* name, hkBool allocName = true);

};



// Havok 2014.1 hkCachedHashMap.h

struct hkStringMapOperations {};



template <typename Operations, typename Allocator = hkContainerHeapAllocator>

class hkCachedHashMap

{

	public:

		hkCachedHashMap(Operations ops = Operations());

		~hkCachedHashMap();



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



// Havok 2014.1 hkStringMap.h

template <typename V, typename Allocator = hkContainerHeapAllocator>

class hkStringMap

{

	protected:

		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;

};



// Havok 2014.1 hkStorageStringMap.h

template <typename V, typename Allocator = hkContainerHeapAllocator>

class hkStorageStringMap : public hkStringMap<V, Allocator>

{

};



// Havok 2014.1 hkTrackerLayoutCalculator.h

class hkTrackerTypeLayout;



struct hkTrackerLayoutBlock

{

	__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkTrackerLayoutBlock)); return obj; }

	__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkTrackerLayoutBlock)); } }



	hkTrackerLayoutBlock(

		const hkTrackerTypeTreeNode* type,

		const void* start,

		hk_size_t size,

		int arraySize = -1 )

		: m_type(type), m_start(start), m_size(size), m_arraySize(arraySize)

	{}



	const hkTrackerTypeTreeNode* m_type;

	const void* m_start;

	hk_size_t m_size;

	int m_arraySize;

	hkArray< const void* > m_references;

};



class hkTrackerLayoutCalculator;



class hkTrackerLayoutHandler : public hkReferencedObject

{

	public:

		virtual void getReferences(

			hkTrackerLayoutBlock* curBlock,

			const void* curData,

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc,

			hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks ) = 0;

		virtual hk_size_t getSize(

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc ) = 0;

};



class hkTrackerLayoutCalculator : public hkReferencedObject

{

	public:

		typedef hkTrackerTypeTreeNode Node;



		hk_size_t calcTypeSize(const Node* type);

		hkTrackerTypeTreeCache* getTypeCache() const { return m_typeCache; }



	protected:

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;

		hkPointerMap<const Node*, int> m_reportedType;

		hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;

		hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;

		hkPointerMap<const Node*, hk_size_t> m_sizeMap;

};



// Havok 2014.1 hkTrackerPointerMapLayoutHandler.h

class hkTrackerPointerMapLayoutHandler : public hkTrackerLayoutHandler

{

	public:

		virtual void getReferences(

			hkTrackerLayoutBlock* curBlock,

			const void* curData,

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc,

			hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks );

		virtual hk_size_t getSize(

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc );

};



// hkMultiMap<hkUlong,hkUlong>::getMemSize, the instance hkPointerMultiMap uses (not bound in the shared map)

int FUN_1419eaba0(const void* map);



// src: PC_PDB_2019 0x141ac5710

void hkTrackerPointerMapLayoutHandler::getReferences(

	hkTrackerLayoutBlock* curBlock,

	const void* curData,

	const hkTrackerTypeTreeNode* curType,

	hkTrackerLayoutCalculator* layoutCalc,

	hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks )

{

	typedef hkMapBase<hkUlong, hkUlong> MapType;



	const hkTrackerTypeTreeNode* keyType = curType->m_contains;

	const hkTrackerTypeTreeNode* valueType = keyType->m_next;

	hkTrackerTypeTreeCache* typeCache = layoutCalc->getTypeCache();

	const bool keyIsPointer = keyType->m_type == hkTrackerTypeTreeNode::TYPE_POINTER;

	const bool valueIsPointer = valueType->m_type == hkTrackerTypeTreeNode::TYPE_POINTER;



	if (curType->m_name == "hkPointerMultiMap")

	{

		// hkMultiMap has the same storage as hkMapBase (Pair* m_elem, m_numElems, m_hashMod); hkMultiMap.h has no iterator

		const MapType* map = (const MapType*)curData;

		const void* start = map->getMemStart();

		const hk_size_t memSize = FUN_1419eaba0(curData);

		if (memSize == 0)

		{

			return;

		}

		curBlock->m_references.pushBack(start);



		const hkTrackerTypeTreeNode* bufferType = typeCache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkPointerMultiMap", false);

		hkTrackerLayoutBlock* block = new hkTrackerLayoutBlock(bufferType, start, memSize);

		newBlocks.pushBack(block);



		if (keyIsPointer || valueIsPointer)

		{

			layoutCalc->calcTypeSize(keyType);

			for (MapType::Iterator it = map->getIterator(); map->isValid(it); it = map->getNext(it))

			{

				if (keyIsPointer)

				{

					block->m_references.pushBack((const void*)map->getKey(it));

				}

				if (valueIsPointer)

				{

					block->m_references.pushBack((const void*)map->getValue(it));

				}

			}

		}

	}

	else

	{

		const MapType* map = (const MapType*)curData;

		const void* start = map->getMemStart();

		const hk_size_t memSize = map->getMemSize();

		if (memSize == 0)

		{

			return;

		}

		curBlock->m_references.pushBack(start);



		const hkTrackerTypeTreeNode* bufferType = typeCache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkPointerMap", false);

		hkTrackerLayoutBlock* block = new hkTrackerLayoutBlock(bufferType, start, memSize);

		newBlocks.pushBack(block);



		if (keyIsPointer || valueIsPointer)

		{

			layoutCalc->calcTypeSize(keyType);

			for (MapType::Iterator it = map->getIterator(); map->isValid(it); it = map->getNext(it))

			{

				if (keyIsPointer)

				{

					block->m_references.pushBack((const void*)map->getKey(it));

				}

				if (valueIsPointer)

				{

					block->m_references.pushBack((const void*)map->getValue(it));

				}

			}

		}

	}

}
}   // namespace f4m_141ac5710

// @f4 0x141ac5b90
namespace f4m_141ac5b90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1419417d0(void*, void*, const char*);

int FUN_141ac5b90(void* apArg1, Object* apArg2)
{
    __int64 tmp;
    FUN_1419417d0(&apArg2->m8, &tmp, "hkPointerMultiMap");
    return 0x10;
}
}   // namespace f4m_141ac5b90

// @f4 0x141ac5eb0
namespace f4m_141ac5eb0 {
struct HkTrackerTypeTreeNode
{
    int m_type;                              // 0x00
    void* m_nameData;                        // 0x08
    void* m_nameExtra;                       // 0x10
    int m_dimension;                         // 0x18
    int m_unknown1C;                         // 0x1c
    const HkTrackerTypeTreeNode* m_contains; // 0x20
};

void FUN_141abd0f0(void* apCalc, void* apBlock, const void* apData, const HkTrackerTypeTreeNode* apType, void* apArray);

// src: PC_PDB_2019 0x141ac5eb0
void FUN_141ac5eb0(void* apThis, void* apBlock, const void* apData, const HkTrackerTypeTreeNode* apType, void* apCalc, void* apArray)
{
    FUN_141abd0f0(apCalc, apBlock, apData, apType->m_contains, apArray);
}
}   // namespace f4m_141ac5eb0

// @f4 0x141ac5ed0
namespace f4m_141ac5ed0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_141ac5ed0()
{
    return 8;
}
}   // namespace f4m_141ac5ed0

// @f4 0x141ac5ee0
namespace f4m_141ac5ee0 {
// src: PC_PDB_2019 0x141ac5ee0  void*& hkPadSpu<void*>::ref() const
struct FUN_141ac5ee0
{
    FUN_141ac5ee0();
};

FUN_141ac5ee0::FUN_141ac5ee0()
{
}
}   // namespace f4m_141ac5ee0

// @f4 0x141ac5ef0
namespace f4m_141ac5ef0 {
extern uint64_t FUN_141654840(uint64_t, uint64_t);
extern uint64_t FUN_141abc640(uint64_t, uint64_t);
extern uint64_t FUN_141abcf10(uint64_t, uint64_t);
extern void FUN_141abd0f0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141ac5ef0(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5,uint64_t argument6)
{
  uint64_t value1;
  uint32_t *value2;
  int value3;
  int64_t value4;
  uint32_t *value5;
  uint64_t *value6;
  int value7;
  int64_t value8;

  value1 = *(uint64_t *)(argument5 + 0x30);
  value4 = FUN_141abcf10((uint64_t)(argument5), (uint64_t)(argument4));
  value7 = 0;
  if (0 < *(int *)(value4 + 0x20)) {
    value8 = 0;
    do {
      value5 = (uint32_t *)FUN_141abc640((uint64_t)(value1), (uint64_t)(0x13));
      value6 = (uint64_t *)(*(int64_t *)(value4 + 0x18) + value8);
      value2 = (uint32_t *)*value6;
      *value5 = *value2;
      *(uint64_t *)(value5 + 2) = *(uint64_t *)(value2 + 2);
      *(uint64_t *)(value5 + 4) = *(uint64_t *)(value2 + 4);
      value5[6] = value2[6];
      *(uint64_t *)(value5 + 8) = *(uint64_t *)(value2 + 8);
      *(uint64_t *)(value5 + 10) = *(uint64_t *)(value2 + 10);
      value3 = (int)FUN_141654840((uint64_t)(value6[2]), (uint64_t)("m_queueSemaphores"));
      if (value3 == 0) {
        value5[6] = 5;
      }
      else {
        value3 = (int)FUN_141654840((uint64_t)(value6[2]), (uint64_t)("m_jobFuncs"));
        if (value3 == 0) {
          value5[6] = 0xf;
        }
      }
      FUN_141abd0f0((uint64_t)(argument5), (uint64_t)(argument2), (uint64_t)((uint64_t)*(uint16_t *)(value6 + 1) + argument3), (uint64_t)(value5), (uint64_t)(argument6));
      value7 = value7 + 1;
      value8 = value8 + 0x20;
    } while (value7 < *(int *)(value4 + 0x20));
  }
  return;
}
}   // namespace f4m_141ac5ef0
