// src/f4staging/f4blk_141880000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141883230
namespace f4m_141883230 {
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}
	__forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			this->clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

class hkbNode;
class hkbBehaviorGraph;

struct hkbNodeChildInfo
{
	hkbNode* m_node;
	void* m_childPtr;
	void* m_pad;
};

class hkbNode
{
public:
	enum GetChildrenFlagBits { FLAG_NONE = 0 };
	struct ChildrenInfo
	{
		__forceinline ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos) : m_childInfos(childInfos) {}
		hkArray<hkbNodeChildInfo>& m_childInfos;
	};
	virtual ~hkbNode();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual int getMaxNumChildren(GetChildrenFlagBits flags);
	virtual void getChildren(GetChildrenFlagBits flags, ChildrenInfo& childrenInfo);

	char m_pad8[0x43 - 8];
	unsigned char m_type;
};

class hkbBehaviorGraph : public hkbNode
{
};

class hkbUtils
{
public:
	struct NodeBehaviorPair
	{
		__forceinline NodeBehaviorPair(hkbNode* node, const hkbBehaviorGraph* behavior) : m_node(node), m_behavior(behavior) {}
		hkbNode* m_node;
		const hkbBehaviorGraph* m_behavior;
	};
private:
	static void collectNodesLeafFirstInternal(hkbNode* rootNodeTemplate, hkbBehaviorGraph const* behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>& nodeInfo, hkPointerMap<hkbNode const*, int, hkContainerHeapAllocator>& nodeToIndexMap);
};

// src: PC_PDB_2019 0x141883230
void hkbUtils::collectNodesLeafFirstInternal(hkbNode* rootNodeTemplate, hkbBehaviorGraph const* behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>& nodeInfo, hkPointerMap<hkbNode const*, int, hkContainerHeapAllocator>& nodeToIndexMap)
{
	if (behavior && rootNodeTemplate->m_type == 1)
	{
		behavior = static_cast<const hkbBehaviorGraph*>(rootNodeTemplate);
	}

	hkLocalArray<hkbNodeChildInfo> childInfos(rootNodeTemplate->getMaxNumChildren((hkbNode::GetChildrenFlagBits)flags));
	hkbNode::ChildrenInfo childrenInfo(childInfos);
	rootNodeTemplate->getChildren((hkbNode::GetChildrenFlagBits)flags, childrenInfo);

	int numChildren = childInfos.getSize();
	if (numChildren > 0)
	for (int i = 0; i < numChildren; i++)
	{
		hkbNode* child = childInfos[i].m_node;
		if (child && !nodeToIndexMap.isValid(nodeToIndexMap.findKey(child)))
		{
			collectNodesLeafFirstInternal(child, behavior, flags, nodeInfo, nodeToIndexMap);
		}
	}

	nodeToIndexMap.insert(rootNodeTemplate, nodeInfo.getSize());
	nodeInfo.pushBack(NodeBehaviorPair(rootNodeTemplate, behavior));
}
}   // namespace f4m_141883230

// @f4 0x141883990
namespace f4m_141883990 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141883990
extern unsigned int DAT_145b02960;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap_141883990 : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap_141883990()
	{
		this->clearAndDeallocate(DAT_14382a4d0);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(DAT_14382a4d0);
	}
};

template class hkLocalPointerMap_141883990<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace f4m_141883990
