// src/f4staging/f4blk_141610000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1416161c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1416161c0 {
#define BSTARRAY_SPECIAL_MEMBERS

// Exchanges two values.
template <class T>
inline void BSSwap(T& arA, T& arB)
{
    T kTemp = arA;
    arA = arB;
    arB = kTemp;
}

extern char DAT_143789d28[];   // deadbeef: the shared empty-table sentinel

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;    // 0x00
};

// src: PC_PDB_2019 (BSTScatterTable: the kernel's counts, sentinel and entry block)
class BSTScatterTableKernelData
{
public:
    BSTScatterTableKernelData() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(DAT_143789d28), pEntries(0) {}
    ~BSTScatterTableKernelData();

    // Exchanges the contents with another table.
    void Swap(BSTScatterTableKernelData* apOther)
    {
        BSSwap(apOther->uiCapacity, uiCapacity);
        BSSwap(apOther->uiFree, uiFree);
        BSSwap(apOther->uiGood, uiGood);
        BSSwap(apOther->pSentinel, pSentinel);
        BSSwap(apOther->pEntries, pEntries);
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    void* pSentinel;            // 0x10
    unsigned __int64 uiPad18;   // 0x18: the allocator
    void* pEntries;             // 0x20
};

// The 8 bytes before a hash map's scatter table (BSTHashMapBase<BSTHashMapTraits<K, V, Table> >).
// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>, 48 bytes)
class BSTHashMapBase
{
public:
    unsigned __int64 uiPad00;   // 0x00
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase, public BSTScatterTableKernelData
{
};

template <class K, class V> struct BSTDefaultScatterTable;

template <class T, class RefCount> class BSTSmartPointer;
class BoundAnimationData;
struct BSTSmartPointerIntrusiveRefCount;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Exchanges the contents with another array.
    void Swap(BSTArray& arOther)
    {
        BSSwap(arOther.size, size);
        BSSwap(arOther.capacity, this->capacity);
        BSSwap(arOther.data, this->data);
    }
};

// src: PC_PDB_2019 (SubgraphClipData, 88 bytes)
class SubgraphClipData
{
public:
    SubgraphClipData(const BSFixedString& arRootBehaviorC, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
        BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> >& aspBoundAnimHolder, bool abShouldBePermanent,
        bool abBindingsAddedToSingletonC);

    BSFixedString RootBehaviorName;                                                                         // 0x00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> mAnimationToAnimationFilepath;         // 0x08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> > spBoundAnimHolderA;    // 0x38
    bool bPermanent;                                                                                        // 0x50
    bool bBindingsAddedToSingleton;                                                                         // 0x51
};

// Names the root behavior and takes over the animation file map and the bound animations.
// src: PC_PDB_2019 0x1416161c0
SubgraphClipData::SubgraphClipData(const BSFixedString& arRootBehaviorC,
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> >& aspBoundAnimHolder, bool abShouldBePermanent,
    bool abBindingsAddedToSingletonC)
    : RootBehaviorName(arRootBehaviorC), bPermanent(abShouldBePermanent), bBindingsAddedToSingleton(abBindingsAddedToSingletonC)
{
    mAnimationToAnimationFilepath.Swap(&rmAnimationToAnimationFilepath);
    spBoundAnimHolderA.Swap(aspBoundAnimHolder);
}
}   // namespace f4m_1416161c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141616cf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141616cf0 {
// src: PC_PDB_2019 0x141616cf0
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
	class Entry;
}

// The engine's interned string handle (the kit header does not declare its destructor yet).  src: PC_PDB_2019 (layout)
class BSFixedString
{
public:
	~BSFixedString();

	BSStringPool::Entry* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		T* pData = static_cast<T*>(Allocator::QBuffer());
		if (pData)
		{
			DestructItems(pData, size);
			Allocator::Deallocate();
			size = 0;
		}
	}

private:
	static void DestructItems(T* apData, unsigned int auiCount)
	{
		for (unsigned int i = 0; i < auiCount; ++i)
			apData[i].~T();
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace
{
	// Element types: only the size and the string at +8 of the third are known.
	struct AnimBoundEntryA
	{
		uint64_t uiUnknown00;   // meaning unknown
	};

	struct AnimBoundEntryB
	{
		uint64_t uiUnknown00;   // meaning unknown
	};

	struct AnimBoundEntryC
	{
		uint64_t uiUnknown00;   // meaning unknown
		BSFixedString strName;  // guess: name from type
	};

	struct AnimBoundDataTemp
	{
		~AnimBoundDataTemp();

		BSFixedString strName;                       // 00
		uint64_t uiUnknown08;                        // 08 meaning unknown
		BSScrapArray<AnimBoundEntryA> kArrayA;       // 10
		BSScrapArray<AnimBoundEntryB> kArrayB;       // 30
		BSScrapArray<AnimBoundEntryC> kArrayC;       // 50
	};

	// src: PC_PDB_2019 0x141616cf0
	AnimBoundDataTemp::~AnimBoundDataTemp()
	{
	}
}

void FUN_141616cf0_ref(AnimBoundDataTemp* p) { p->~AnimBoundDataTemp(); }
}   // namespace f4m_141616cf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
