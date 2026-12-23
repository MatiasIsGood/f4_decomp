// src/f4staging/f4blk_1402b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1402bc5c0
namespace f4m_1402bc5c0 {
// Reference-counted pointer to an engine object: releasing it deletes the object when the
// count reaches zero through its virtual DeleteThis.
class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long result = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (result == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount; // 08
};

template <class T>
class NiPointer
{
public:
    T* m_pObject; // 00

    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    ~NiPointer()
    {
        Release();
    }
};

template <class T>
struct BSTScrapSet
{
    struct Entry
    {
        T m_key; // 00
    };
};

// Arena allocator state shared by the B-tree policies.
struct BSTObjectArenaScrapAllocBase
{
    void* pArena; // 00
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc
{
};

void FUN_141b138c0(const BSTObjectArenaScrapAllocBase* allocator, void* pMemory);

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, bool Unique>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry aEntries[6];      // 00
        Node* aChildren[7];     // 30
        uint32_t uiActiveEntry; // 68
        uint32_t unk6C;         // 6C
        uint64_t unk70;         // 70
        uint64_t unk78;         // 78
    };

    struct NoOpFunctor
    {
    };

    ~BSTBTreePolicy(); // src: PC_PDB_2019 0x1402bc5c0

    BSTObjectArenaScrapAllocBase m_allocator; // 00
    uint32_t uiActiveEntry;                   // 08
    uint32_t uiAllocatedSize;                 // 0C
    Node* volatile pRoot;                     // 10
    Node* volatile pAvailNodes;               // 18

private:
    template <class Functor>
    void ClearNode(Node** ppNode, Functor& functor, bool bDeallocate);
};

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, bool Unique>
BSTBTreePolicy<Key, Value, Entry, Alloc, PageSize, Unique>::~BSTBTreePolicy()
{
    Node* pNode = pRoot;
    if (pNode)
    {
        if (pNode->uiActiveEntry)
        {
            NoOpFunctor functor;
            Entry* pEntry = pNode->aEntries;
            Node** ppChild = pNode->aChildren;
            uint32_t uiCount = pNode->uiActiveEntry;
            do
            {
                ClearNode(ppChild, functor, true);
                pEntry->m_key.Release();
                ++pEntry;
                ++ppChild;
            } while (--uiCount);
            ClearNode(ppChild, functor, true);
        }
        FUN_141b138c0(&m_allocator, pNode);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    Node* pAvail = pAvailNodes;
    while (pAvail)
    {
        Node* pCurrent = pAvail;
        pAvail = pAvail->aChildren[0];
        FUN_141b138c0(&m_allocator, pCurrent);
    }
    uiActiveEntry = 0;
}

template class BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace f4m_1402bc5c0

// @f4 0x1402bce10
namespace f4m_1402bce10 {

// A counted reference to a Gamebryo object.
template <class T>
class NiPointer
{
public:
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}

	T* m_pObject;   // 00
};

class NiAVObject : public NiRefObject
{
};

template <class T1, class T2>
struct BSTTuple
{
	T1 first;    // 00
	T2 second;   // 08
};

struct HavokBodySaveLoad
{
	char data[0x38];
};

// The heap behind a BSTObjectArena's pages.
struct BSTObjectArenaHeapAlloc
{
	void Deallocate(void* apPage) const;
};

// A queue of objects kept in pages of N; objects are read from the head page and written to the tail page.
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
	struct Page
	{
		T Items[N];
		Page* pNext;
	};

	~BSTObjectArena();

	__forceinline void PopPage(Page* pPage, Page* pNext)
	{
		if (pPage == pTail)
		{
			pWrite = 0;
			pRead = 0;
			ppTailLink = &pHead;
			pTail = 0;
		}
		else
			pRead = pNext->Items;
		Allocator::Deallocate(pPage);
		pHead = pNext;
	}
	__forceinline void Clear()
	{
		while (uiSize)
		{
			pRead->~T();
			++pRead;
			Page* pPage = pHead;
			T* pEnd = pPage->Items + N;
			if (pRead >= pEnd)
				PopPage(pPage, *reinterpret_cast<Page**>(pEnd));
			--uiSize;
		}
		while (pHead)
			PopPage(pHead, pHead->pNext);
		ppTailLink = &pHead;
		pTail = 0;
		pWrite = 0;
		pRead = 0;
		while (pFree)
		{
			Page* pNext = pFree->pNext;
			Allocator::Deallocate(pFree);
			pFree = pNext;
		}
	}

	Page* pHead;          // 00
	Page** ppTailLink;    // 08
	Page* pTail;          // 10
	Page* pFree;          // 18
	T* pWrite;            // 20
	T* pRead;             // 28
	unsigned int uiSize;  // 30
};

class FinalizeDismembermentData
{
public:
	~FinalizeDismembermentData();

	BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16> DetachObjects;   // 00
	BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16> UncullObjects;                     // 38
	BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> CachedHavokPhysicsSaveLoadData;        // 70
};

// src: PC_PDB_2019 0x1402bce10
// Empties the three queues, releasing the objects still in them, before the queues themselves are destroyed.
FinalizeDismembermentData::~FinalizeDismembermentData()
{
	DetachObjects.Clear();
	UncullObjects.Clear();
	CachedHavokPhysicsSaveLoadData.Clear();
}
}   // namespace f4m_1402bce10
