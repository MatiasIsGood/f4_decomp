// src/f4staging/f4blk_141700000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417060b0
namespace f4m_1417060b0 {
// BShkbUtils::SetupStateMachineTemplateMap
// src: PC_PDB_2019 0x1417060b0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class hkbNode
{
public:
	char pad00[0x40];
	unsigned short m_id;
	signed char m_cloneState;
	unsigned char m_type;
	void* m_nodeInfo;
};

class hkbStateMachine : public hkbNode
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class PreviousValueFunctor>
	bool SetAt(Entry* apTable, unsigned int auiHash, const Key& aKey, const Value& aValue, PreviousValueFunctor& aPreviousValueFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	bool Insert(const Key& aKey, const Value& aValue)
	{
		unsigned int uiHash = this->GetHash(aKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!this->SetAt(this->kAllocator.pEntries, uiHash, aKey, aValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

typedef BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> SMEntry;
typedef BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<SMEntry>, 8> SMTraits;

struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
class BSTHashMap
{
public:
	unsigned __int64 uiPad00;
	BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
		BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > kTable;

	bool Insert(const Key& aKey, const Value& aValue) { return kTable.Insert(aKey, aValue); }
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
	~BSTObjectArena();
	char pad00[0x40];
};

template <class T>
struct BSTScrapSetEntry
{
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
	~BSTBTreePolicy();
	char pad00[0x30];
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
	BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace BShkbUtils
{
	class GraphTraverser
	{
	public:
		GraphTraverser(int aiNodeTypes, hkbNode* apRoot);
		hkbNode* Next();

		BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> VisitQueue;
		BSTScrapSet<hkbNode*> SeenNodes;
	};

	void SetupStateMachineTemplateMap(hkbNode& arRootToTraverse, BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arIdToStateMachineTemplateMap)
	{
		GraphTraverser traverser(4, &arRootToTraverse);
		for (hkbNode* pNode = traverser.Next(); pNode; pNode = traverser.Next())
		{
			if (pNode->m_type == 8)
			{
				hkbStateMachine& rstateMachine = static_cast<hkbStateMachine&>(*pNode);
				arIdToStateMachineTemplateMap.Insert(pNode->m_id, &rstateMachine);
			}
		}
	}
}
}   // namespace f4m_1417060b0

// @f4 0x1417069f0
namespace f4m_1417069f0 {
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

private:
  void *Reserve() throw();

public:
  void push(const T &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pPos) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

class hkbNode : public hkReferencedObject {
public:
  char nodeData[0x43 - sizeof(hkReferencedObject)];
  unsigned char m_type;
};
class hkbBehaviorGraph : public hkbNode {
public:
  char graphData[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
};
class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char generatorData[0x88 - sizeof(hkbNode)];
  hkStringPtr m_behaviorName;
};
struct LoadedBehavior {
  hkbBehaviorGraph *graph;
  explicit LoadedBehavior(hkReferencedObject *value) throw();
  LoadedBehavior(const LoadedBehavior &other) throw();
  ~LoadedBehavior() throw() {
    if (graph)
      graph->removeReference();
  }
};
extern void FUN_141884380(LoadedBehavior *, hkReferencedObject *) throw();
extern void FUN_1418843d0(LoadedBehavior *, const LoadedBehavior &) throw();
inline LoadedBehavior::LoadedBehavior(hkReferencedObject *value) throw() {
  FUN_141884380(this, value);
}
inline LoadedBehavior::LoadedBehavior(const LoadedBehavior &other) throw() {
  FUN_1418843d0(this, other);
}

class BSResourceAssetLoader {
public:
  struct Methods {
    void *preceding[4];
    hkbBehaviorGraph *(*load)(BSResourceAssetLoader *, const char *,
                              const char *, const hkClass &);
  } *methods;
};
extern hkClass DAT_145b07470;
struct SeenNodeSet {
  char treeState[32];
  ~SeenNodeSet() throw();
};
extern void FUN_1416351a0(SeenNodeSet *) throw();
inline SeenNodeSet::~SeenNodeSet() throw() { FUN_1416351a0(this); }
namespace BShkbUtils {
class GraphTraverser {
  BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32> VisitQueue;
  SeenNodeSet SeenNodes;
  int Flags;

public:
  GraphTraverser(int, hkbNode *) throw();
  hkbNode *Next() throw();
};
} // namespace BShkbUtils
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
// src: PC_PDB_2019 0x1417069f0
hkbBehaviorGraph *
LoadBehaviorHelper(const char *apRootDir, const char *apFilename,
                   BSResourceAssetLoader &arResourceAssetLoader,
                   BehaviorArena &arUniqueGraphA) {
  hkRefPtr<hkbBehaviorGraph> graph;
  graph.setAndDontIncrementRefCount(arResourceAssetLoader.methods->load(
      &arResourceAssetLoader, apRootDir, apFilename, DAT_145b07470));
  if (graph) {
    LoadedBehavior temp(graph);
    int found = -1, index = 0;
    for (BehaviorArena::const_iterator it = arUniqueGraphA.begin(),
                                       end = arUniqueGraphA.end();
         it != end; ++index, ++it) {
      if ((*it).graph == temp.graph) {
        found = index;
        break;
      }
    }
    if (found == -1)
      arUniqueGraphA.push(temp);
    BShkbUtils::GraphTraverser traverser(12, graph->m_rootGenerator);
    while (graph) {
      hkbNode *node = traverser.Next();
      if (!node)
        break;
      if (node->m_type != 2)
        continue;
      const char *filename = static_cast<hkbBehaviorReferenceGenerator *>(node)
                                 ->m_behaviorName.cString();
      if (filename &&
          !LoadBehaviorHelper(apRootDir, filename, arResourceAssetLoader,
                              arUniqueGraphA)) {
        graph = static_cast<hkbBehaviorGraph *>(0);
        break;
      }
    }
  }
  return graph;
}
}   // namespace f4m_1417069f0
