// src/f4staging/f4blk_1405d0000_a_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new.h>

// @f4 0x1405da140
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405da140 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// TESQuest::FillAliases
// src: PC_PDB_2019 0x1405da140

class TESQuest;
class BGSLocation;
class TESFile;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct AutoMemContext
{
	AutoMemContext(unsigned int auiContext) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
	~AutoMemContext() { DAT_146a8c9c0 = uiOld; }
	unsigned int uiOld;
};

class BSAutoWriteLock
{
public:
	explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
	~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
	BSReadWriteLock* pLock;
};

inline bool operator==(const BSFixedString& aLHS, const BSFixedString& aRHS) { return aLHS.pData == aRHS.pData; }

extern TESQuest* DAT_1459dafa8;
extern unsigned int DAT_1459dafb0;

extern BSFixedString DAT_1459da838;
extern BSFixedString DAT_1458e29a8;
extern BSFixedString DAT_1459da588;

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& aOther) : U(aOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& aOther) { this->iBits = aOther.iBits; return *this; }
	bool operator==(const BSPointerHandle& aOther) const { return this->iBits == aOther.iBits; }
	bool operator!=(const BSPointerHandle& aOther) const { return this->iBits != aOther.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern RefHandle DAT_1438cce04;
extern RefHandle DAT_145aa4390;

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
	class Entry
	{
	public:
		bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
		unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
		unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

		unsigned int iHandleEntryBits;
		NiPointer<BSHandleRefObject> spPointer;
	};
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class ManagerClass>
class BSPointerHandleManagerInterface
{
public:
	// @f4-second-body 0x14000ab60
	static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
	{
		if (arHandle.iBits)
		{
			const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
			const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
			const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
			arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
			if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
			{
				arHandle.iBits = 0;
				arspSmartPointerOut = 0;
			}
		}
		else
		{
			arspSmartPointerOut = 0;
		}
		return arspSmartPointerOut != 0;
	}
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
	// Q14: cast union member aInlineBits instead of (const char*)this + 8 to avoid Q4.
	inline const RefHandle* QBuffer() const
	{
		return (uiMode & 0x80000000) ? reinterpret_cast<const RefHandle*>(aInlineBits) : pData;
	}
	inline const RefHandle& operator[](unsigned int auiIndex) const
	{
		const RefHandle* p = (auiIndex < uiCount) ? &QBuffer()[auiIndex] : &DAT_1438cce04;
		return *p;
	}
	inline RefHandle GetFirst() const
	{
		const RefHandle* p = (0 < uiCount) ? QBuffer() : &DAT_1438cce04;
		return *p;
	}
	unsigned int QSize() const { return uiCount; }

	unsigned int uiMode;
	unsigned int unknown004;
	union
	{
		RefHandle* pData;
		unsigned int aInlineBits[N];
	};
	unsigned int uiCount;
	unsigned int unknown014;
};

namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 0,
		kStop = 1
	};

	template <class T>
	struct ArrayElementDeleter
	{
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	// Q14: element read through the allocator's inline buffer accessor; dead const-ref temporaries align pass-2 SIB order.
	T& operator[](unsigned int auiIndex)
	{
		T* const& rpKey0 = static_cast<T*>(this->QBuffer()) + 0;
		T* const& rpKey1 = static_cast<T*>(this->QBuffer()) + 1;
		(void)rpKey0;
		(void)rpKey1;
		return static_cast<T*>(this->QBuffer())[auiIndex];
	}
	const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
	template <class Functor>
	BSContainer::ForEachResult ForEach(Functor& arFunctor);
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiValue2);
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiValue2);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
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
	void* pHeap;
	Entry* pTable;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value mapped_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
	typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::key_type key_type;
	typedef typename Traits::mapped_type mapped_type;
	typedef typename Traits::entry_type entry_type;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& aFunctor);

	unsigned int unk00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiGood;
	entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::entry_type entry_type;
	typedef typename Traits::key_type key_type;
	typedef typename Traits::mapped_type mapped_type;
	typedef BSTScatterTableKernel<Traits> kernel_type;

	inline unsigned int Hash(unsigned int aKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, aKey, 0);
		return uiHash;
	}

	inline unsigned int Hash(const void* aKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
		return uiHash;
	}

	inline const entry_type* FindEntry(unsigned int auiHash, key_type aKey) const
	{
		const entry_type* pFound = 0;
		if (kAllocator.pTable)
		{
			const entry_type* pEntry = &kAllocator.pTable[auiHash & (this->uiSize - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == aKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != this->pTerminator);
			}
		}
		return pFound;
	}

	inline bool Contains(key_type aKey) const
	{
		unsigned int uiHash = Hash(aKey);
		return FindEntry(uiHash, aKey) != 0;
	}

	inline bool GetAt(key_type aKey, mapped_type& aValue) const
	{
		unsigned int uiHash = Hash(aKey);
		const entry_type* pEntry = FindEntry(uiHash, aKey);
		if (pEntry)
		{
			aValue = pEntry->value;
			return true;
		}
		return false;
	}

	inline void SetAt(const key_type& aKey, const mapped_type& aValue)
	{
		unsigned int uiHash = Hash(aKey);
		typename kernel_type::NoOpPreviousValueFunctor kFunctor;
		while (!static_cast<kernel_type&>(*this).SetAt(kAllocator.pTable, uiHash, aKey, aValue, kFunctor))
			Rehash();
	}

	unsigned int size() const { return this->uiSize - this->uiFree; }

	typename Traits::allocator_type kAllocator;

private:
	void Rehash();
};

struct BSTScatterTableHeader
{
	void* unknown000;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
	virtual ~BSTHashMap();
};

class BSTObjectArenaScrapAllocBase
{
public:
	BSTObjectArenaScrapAllocBase();
	void* unknown000;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
	struct Node
	{
		unsigned int aKeys[8];
		Node* apChildren[9];
		unsigned int uiCount;
		unsigned int unknown06c;
		unsigned int unknown070;
		unsigned int unknown074;
		unsigned int unknown078;
		unsigned int unknown07c;
	};

	BSTBTreePolicy()
	{
		unknown008 = 0;
		unknown00c = 8;
		pRoot = 0;
		unknown018 = 0;
		Node* pNode = static_cast<Node*>(allocator.Allocate(0x80));
		pNode->uiCount = 0;
		pNode->apChildren[0] = 0;
		pRoot = pNode;
	}
	~BSTBTreePolicy();
	bool SetAtImpl(const Key& arKey, const Value& arValue);
	bool Contains(Key aValue) const
	{
		if (!pRoot)
			return false;
		const Node* pNode = pRoot;
		do
		{
			// Q14: cache uiCount to match the single load and empty-node jump at +0x068f/+0x07bd.
			const unsigned int uiCount = pNode->uiCount;
			unsigned int uiLow = 0;
			unsigned int uiHigh = uiCount;
			while (uiLow < uiHigh)
			{
				unsigned int uiMid = (uiLow + uiHigh) >> 1;
				if (aValue <= pNode->aKeys[uiMid])
					uiHigh = uiMid;
				else
					uiLow = uiMid + 1;
			}
			if (uiHigh < uiCount && pNode->aKeys[uiHigh] == aValue)
				return true;
			pNode = pNode->apChildren[uiHigh];
		} while (pNode);
		return false;
	}

	Allocator allocator;
	unsigned int unknown008;
	unsigned int unknown00c;
	Node* pRoot;
	void* unknown018;
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
		T key;
		T value;
	};
	bool Contains(T aValue) const { return policy.Contains(aValue); }
	bool Insert(const T& arValue) { return policy.SetAtImpl(arValue, arValue); }

private:
	BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> policy;
};

class BSPrecisionTimer
{
public:
	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iTargetTime;
};

class PeriodicUpdateTimer : public BSPrecisionTimer
{
public:
	bool IsTimeUp() const { return GetTimer() - iStartTime > iTargetTime; }

	unsigned int uiUpdateCount;
	bool bStopped;
};

class BGSStoryEvent
{
public:
	BGSStoryEvent(const BGSStoryEvent& aEvent);
	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

	unsigned int uiID;
	unsigned int uiIndex;
	unsigned __int64 MemberArray[6];
};

class BGSBaseAlias
{
public:
	virtual ~BGSBaseAlias();
	virtual bool Load(TESFile* apFile);
	virtual void InitItem(TESForm* apForm);
	virtual const BSFixedString& QType() const = 0;
	virtual TESQuest* QExternalQuest() const = 0;
	virtual void ClearExternalQuest() = 0;
	virtual void UpdateFromExternalAlias() const = 0;
	virtual BGSBaseAlias* GetLinkedAlias() const = 0;

	unsigned int QForceToAlias() const;
	bool IsOptional() const { return ((uiFlags >> 1) & 1) != 0; }
	bool IsCreated() const { return ((uiFlags >> 11) & 1) != 0; }

	BSFixedString AliasName;
	TESQuest* pOwningQuest;
	unsigned int uiAliasID;
	unsigned int uiFlags;
	unsigned short eFillType;
};

class BGSRefAlias : public BGSBaseAlias
{
};

class BGSLocAlias : public BGSBaseAlias
{
};

typedef BSTHashMap<const BGSBaseAlias*, unsigned int, BSTDefaultScatterTable> ForceIntoMap;
extern ForceIntoMap DAT_143714130;

inline unsigned int QForcedIntoAlias(const BGSBaseAlias* apAlias)
{
	unsigned int uiForced = (unsigned int)-1;
	DAT_143714130.GetAt(apAlias, uiForced);
	return uiForced;
}

namespace
{
	struct SharedConditionCache
	{
	};
}

extern BSTArray<SharedConditionCache*, BSTArrayHeapAllocator> DAT_1459db068;

class TESQuest : public TESForm
{
public:
	bool FillAliases(const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool* apOutTimeOut);
	void ClearPartialAliasFill();
	void ReserveAliasedForms(bool abForce) const;
	BGSLocation* FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const;
	BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
	void StoreRefHandleInAlias(unsigned int auiAliasID, RefHandle ahHandle);


	uint64_t unk020;
	uint64_t unk028;
	uint64_t unk030;
	BSTArray<void*, BSTArrayHeapAllocator> InstanceDataA;
	unsigned int uiCurrentInstanceID;
	BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;
	BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
	// Q14: split BSTHashMap vptr from scatter base to omit spurious derived-to-base null check on this+0x88.
	void* pAliasedLocMap_vptr;
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8> > pAliasedLocMap;
	BSTArray<BSTSmallArray<RefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
	BSReadWriteLock AliasAccessLock;
	BGSLocation* pNonDormantLocation;
	void* pQuestCompleteXPGlobal;
	BSFixedString cSWFFile;
	uint64_t data;
	unsigned int uiEventID;
	BSTArray<void*, BSTArrayHeapAllocator> m_listStages;
	BSTArray<void*, BSTArrayHeapAllocator> m_listObjectives;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	void* objConditions;
	void* StoryManagerConditions;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	BSTArray<void*, BSTArrayHeapAllocator> ScenesA;
	void* pTextGlobalA;
	unsigned int uiTotalRefsAliased;
	unsigned short usCurrentStage;
	bool bAlreadyRun;
	uint64_t cFormEditorID_pString;
	uint64_t cFormEditorID_uiLength;
	const BGSStoryEvent* pStartEventData;

private:
	// Q14: defined later in the same unit (0x1405e0950); __declspec(noalias) preserves its callee-escape behavior.
	__declspec(noalias) RefHandle FindRefsForAlias(BGSRefAlias* apAlias, BSTSmallArray<RefHandle, 1>* apHandles, const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool& arTimedOut) const;
	void AddAliasedRefAt(unsigned int auiAliasID, RefHandle ahHandle);
	unsigned int GetAliasIndex(unsigned int auiAliasID) const;
	inline const RefHandle& GetAliasedRefAt(unsigned int auiIndex) const
	{
		return (0 < hAliasedHandlesA[auiIndex].QSize()) ? hAliasedHandlesA[auiIndex].QBuffer()[0] : DAT_1438cce04;
	}
};

inline BGSRefAlias* AsRefAlias(BGSBaseAlias* apAlias)
{
	if (apAlias && (apAlias->QType() == DAT_1459da838 || apAlias->QType() == DAT_1458e29a8))
		return static_cast<BGSRefAlias*>(apAlias);
	return 0;
}

inline BGSLocAlias* AsLocAlias(BGSBaseAlias* apAlias)
{
	if (apAlias && apAlias->QType() == DAT_1459da588)
		return static_cast<BGSLocAlias*>(apAlias);
	return 0;
}

bool TESQuest::FillAliases(const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool* apOutTimeOut)
{
	bool bResult = true;
	// Q14: hoist bAnyForced declaration so NColor keeps forcefilledmap in r14 and this in r13.
	bool bAnyForced = false;
	if (apOutTimeOut)
		*apOutTimeOut = false;

	bool bfindtimedout = false;
	// Q14: place rLocMap after bfindtimedout so lea r14, [rcx+0x90] schedules at +0x004e.
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8> >& rLocMap = pAliasedLocMap;
	bool bContinuing = this == DAT_1459dafa8;
	unsigned int uiStartIndex = bContinuing ? DAT_1459dafb0 : 0;
	// Q14: query pAliasedLocMap.size() directly to match Gopt reassociation at +0x006d..+0x0075.
	if (bContinuing || (pAliasedLocMap.size() + uiTotalRefsAliased == 0 && !pStartEventData))
	{
		BSAutoWriteLock lock(AliasAccessLock);
		pStartEventData = apTriggerEvent;

		unsigned int uiAliasCount = pAliasesA.size;
		for (unsigned int uiIndex = uiStartIndex; uiIndex < uiAliasCount && bResult; ++uiIndex)
		{
			BGSBaseAlias* pAlias = pAliasesA[uiIndex];
			bool bOptional = pAliasesA[uiIndex]->IsOptional();
			BGSRefAlias* pRefAlias = AsRefAlias(pAlias);
			if (pRefAlias)
			{
				if (pRefAlias->QType() == DAT_1458e29a8)
				{
					if (hAliasedHandlesA[uiIndex].QSize() == 0)
					{
						FindRefsForAlias(pRefAlias, &hAliasedHandlesA[uiIndex], apTriggerEvent, apTimer, bfindtimedout);
						if (!bfindtimedout)
						{
							unsigned int uiCount = hAliasedHandlesA[uiIndex].QSize();
							if (uiCount)
								uiTotalRefsAliased += uiCount;
							else if (!bOptional)
								bResult = false;
						}
					}
				}
				else if ((pRefAlias ? GetAliasedRefAt(uiIndex).iBits : DAT_1438cce04.iBits) == DAT_1438cce04.iBits && !pRefAlias->IsCreated())
				{
					RefHandle href;
					href = FindRefsForAlias(pRefAlias, 0, apTriggerEvent, apTimer, bfindtimedout);
					if (!bfindtimedout)
					{
						NiPointer<TESObjectREFR> spref;
						BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
						if (spref)
						{
							AddAliasedRefAt(uiIndex, href);
							StoreRefHandleInAlias(pRefAlias->QForceToAlias(), href);
						}
						else if (!bOptional)
							bResult = false;
					}
				}
			}
			else
			{
				BGSLocAlias* pLocAlias = AsLocAlias(pAliasesA[uiIndex]);
				if (pLocAlias)
				{
					// Q14: location lookup written as hash plus entry search with the key read once (a Contains wrapper is not inlined).
					const unsigned int uiKey = pLocAlias->uiAliasID;
					if (!rLocMap.FindEntry(rLocMap.Hash(uiKey), uiKey) && !pLocAlias->IsCreated())
					{
						BGSLocation* ploc = FindLocForAlias(pLocAlias, apTriggerEvent);
						if (ploc)
						{
							unsigned int uiAliasID = pLocAlias->uiAliasID;
							rLocMap.SetAt(uiAliasID, ploc);
							unsigned int uiforceinto = pLocAlias->QForceToAlias();
							// Q14: signed -1 comparison merges with DecRefCount -1 temp, lowering max_live 41 -> 40 for R3.
							if ((int)uiforceinto != -1)
								rLocMap.SetAt(uiforceinto, ploc);
						}
						else if (!bOptional)
							bResult = false;
					}
				}
			}
			// Q14: direct if/else-if avoids synthetic bContinue local and matches R4 reload scheduling.
			if (!bfindtimedout && (!bResult || uiIndex + 1 >= uiAliasCount))
			{
				if (bContinuing)
				{
					DAT_1459dafa8 = 0;
					DAT_1459dafb0 = 0;
				}
			}
			else if (bfindtimedout || (apTimer && apTimer->IsTimeUp()))
			{
				DAT_1459dafa8 = this;
				DAT_1459dafb0 = bfindtimedout ? uiIndex : uiIndex + 1;
				bResult = false;
				if (apOutTimeOut)
					*apOutTimeOut = true;
				pStartEventData = 0;
			}
		}
		if (this != DAT_1459dafa8)
		{
			if (bResult)
			{
				BSTScrapSet<unsigned int> forcefilledmap;
				for (unsigned int uiAliasIndex = 0; uiAliasIndex < uiAliasCount; ++uiAliasIndex)
				{
					const BGSBaseAlias* pAlias = pAliasesA[uiAliasIndex];
					unsigned int uiforced = QForcedIntoAlias(pAlias);
					if (uiforced != -1 && !forcefilledmap.Contains(uiforced))
					{
						bool bFilled = false;
						if (pAlias->IsCreated())
						{
							// Q14: set bAnyForced inside both branches to keep mov sil, 1 at +0x06ca and forcefilledmap > L1 offset.
							bAnyForced = true;
							bFilled = true;
						}
						else
						{
							bAnyForced = true;
							unsigned int uiAliasID = pAlias->uiAliasID;
							// Q14: aliased handle read written out at the call site.
							unsigned int uiBits;
							if (uiAliasID == (unsigned int)-2)
								uiBits = DAT_145aa4390.iBits;
							else
							{
								unsigned int uiIndex = GetAliasIndex(uiAliasID);
								uiBits = (uiIndex != (unsigned int)-1) ? hAliasedHandlesA[uiIndex][0].iBits : DAT_1438cce04.iBits;
							}
							bFilled = (uiBits != DAT_1438cce04.iBits) || (GetAliasedLoc(uiAliasID) != 0);
						}
						if (bFilled)
							forcefilledmap.Insert(uiforced);
					}
				}
				if (bAnyForced)
				{
					// Q14: uiAliasIndex < uiAliasCount && bResult triggers add rdi, 8 IVR in Loop 2 (R5-R9 exact).
					for (unsigned int uiAliasIndex = 0; uiAliasIndex < uiAliasCount && bResult; ++uiAliasIndex)
					{
						BGSBaseAlias* pAlias = pAliasesA[uiAliasIndex];
						if (pAlias->IsCreated() && !pAlias->IsOptional() && !forcefilledmap.Contains(pAlias->uiAliasID))
							bResult = false;
					}
				}
			}

			if (bResult)
			{
				ReserveAliasedForms(true);
				if (pStartEventData)
				{
					AutoMemContext kContext(0x57);
					pStartEventData = new BGSStoryEvent(*pStartEventData);
				}
				AddChange(0x10000000);
			}
			else
			{
				ClearPartialAliasFill();
			}

			BSContainer::ArrayElementDeleter<SharedConditionCache> kDeleter;
			DAT_1459db068.ForEach(kDeleter);
			if (DAT_1459db068.data)
			{
				DAT_1459db068.Deallocate();
				DAT_1459db068.size = 0;
			}
		}
	}
	return bResult;
}
}   // namespace f4m_1405da140
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
