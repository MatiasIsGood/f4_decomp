#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"

class TESBoundObject;
class TESContainer;
class ExtraDataList;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// the data handler's flags (src: PC_PDB_2019 layout, bClearingData at 0x100d)
class TESDataHandler
{
public:
	unsigned char pad_0000[0x100d];
	bool bClearingData;
};

// the save/load manager's global flags (src: PC_PDB_2019 layout)
class BGSSaveLoadGame
{
public:
	unsigned char pad_0000[0x360];
	unsigned int iGlobalFlags;
};

// src: PC_PDB_2019 layouts of the inventory item, its stacks and the stack functors
class BGSInventoryItem
{
public:
	class Stack
	{
	public:
		unsigned char pad_0000[0x10];
		Stack* pNext;
		ExtraDataList* pExtra;
		const ExtraDataList* QExtra() const { return pExtra; }
	};
	class StackDataCompareFunctor
	{
	public:
		virtual bool CompareData(const Stack& arStack) = 0;
		virtual bool UseDefaultStackIfNoMatch() const;
	};
	class StackDataWriteFunctor
	{
	public:
		StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
		virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
		bool bShouldSplitStacks;
		bool bTransferEquippedToSplitStack;
	};
	class CheckStackIDFunctor : public StackDataCompareFunctor
	{
	public:
		CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
		virtual bool CompareData(const Stack& arStack);
		unsigned int uiTargetIndex;
	};

	template <class F>
	void ForEachStack(F& arFunc) const
	{
		Stack* pStack = spStackData;
		bool bContinue;
		do
		{
			if (!pStack)
				break;
			bContinue = arFunc(*pStack);
			pStack = pStack->pNext;
		} while (bContinue);
	}

	TESBoundObject* pObject;
	Stack* spStackData;
};

// src: PC_PDB_2019 layout of the inventory list (items at 0x58, lock at 0x78)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
	BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
	float fCachedWeight;
	unsigned int hOwner;
	BSReadWriteLock RWLock;
};

namespace
{
	class ClearOriginalReferenceFunctor : public BGSInventoryItem::StackDataWriteFunctor
	{
	public:
		virtual void WriteDataImpl(TESBoundObject& arObject, BGSInventoryItem::Stack& arStack);
	};
}

// BSReadWriteLock::LockForRead / UnlockRead
void FUN_141b10930(BSReadWriteLock* apLock) throw();
void FUN_141b10bf0(BSReadWriteLock* apLock) throw();

template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { FUN_141b10930(&arLock); }
	static void Unlock(T& arLock) { FUN_141b10bf0(&arLock); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

// the intrusive smart pointer over the reference (handle reference count)
template <class T>
class RefPointer
{
public:
	RefPointer() : pObject(0) {}
	~RefPointer()
	{
		if (pObject)
			pObject->DecRefCount();
	}
	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }

	T* pObject;
};

bool FUN_14011b060(TESDataHandler* apDataHandler, unsigned int aiFormID) throw();
void FUN_140cdd070(BGSSaveLoadGame* apSaveLoadGame, TESForm* apForm) throw();
RefHandle* FUN_14008b660(const ExtraDataList* apExtraList, RefHandle* ahHandle) throw();
__declspec(noalias) bool FUN_14000ac90(const RefHandle& ahHandle, RefPointer<TESObjectREFR>& arSmartPointer) throw();
RefHandle* FUN_14000a8a0(RefHandle* ahHandle, TESObjectREFR* apRef) throw();
RefHandle* FUN_14008b620(const ExtraDataList* apExtraList, RefHandle* ahHandle) throw();
TESContainer* FUN_140154b60(TESForm* apForm, unsigned int aiType) throw();
BGSInventoryItem& FUN_1401a5f80() throw();
void FUN_1401ac7f0(BGSInventoryList* apInventoryList, TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
                   BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apCompareCallback)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue) throw();
bool FUN_14042f280(TESBoundObject* apLhs, TESBoundObject* apRhs) throw();

// TESContainer::ForEachContainerObject<lambda>: the lambda by address
void FUN_14041ef50(TESContainer* apContainer, void* apFunc) throw();

extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* DAT_145a73360;
extern RefHandle DAT_1438cce04;

inline bool TestBoolFlag(unsigned int auiFlags, unsigned int auiBit)
{
	return ((auiFlags >> auiBit) & 1) != 0;
}

inline RefHandle GetCurrentHandle(TESObjectREFR* apRef)
{
	RefHandle hHandle;
	if ((apRef->m_uiRefCount & 0x3FF) == 0)
		hHandle = DAT_1438cce04;
	else
		FUN_14000a8a0(&hHandle, apRef);
	return hHandle;
}

struct ItemIt { BGSInventoryItem* p; };
class ItemIter
{
public:
	explicit ItemIter(BGSInventoryItem* ap) : p(ap) {}
	BGSInventoryItem& operator*() const { return *p; }
	ItemIter& operator++() { ++p; return *this; }
	bool operator!=(const ItemIter& o) const { return p != o.p; }
	BGSInventoryItem* p;
};
inline ItemIter ItemBegin(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& a) { return ItemIter(!a.size ? 0 : (BGSInventoryItem*)a.QBuffer()); }
inline ItemIter ItemEnd(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& a) { return ItemIter(!a.size ? 0 : (BGSInventoryItem*)a.QBuffer() + a.size); }
template <class T> inline T GetArg(const T& r) { return r; }

template <class F>
__forceinline void ForEachInventoryItem(TESObjectREFR* apContainerRef, F& arFunc)
{
	BGSInventoryList* pInventoryList = apContainerRef->pInventoryList;
	if (pInventoryList)
	{
		BSAutoReadLock kLock(pInventoryList->RWLock);
		ItemIter kIt = ItemBegin(pInventoryList->DataA);
		ItemIter kEnd = ItemEnd(pInventoryList->DataA);
		for (; kIt != kEnd; ++kIt)
		{
			if (!arFunc(*kIt))
				break;
		}
	}
	else if (apContainerRef->data.pObjectReference)
	{
		TESContainer* pContainer = FUN_140154b60((TESForm*)apContainerRef->data.pObjectReference, 0x544E4343);
		if (pContainer)
		{
			BGSInventoryItem& rScratch = FUN_1401a5f80();
			auto kContainerFunc = [&rScratch, &arFunc](void* apEntry) -> bool { return arFunc(rScratch); };
			FUN_14041ef50(pContainer, &kContainerFunc);
		}
	}
}

// src: PC_PDB_2019 0x1403f3cf0
void FUN_1403f3cf0(TESObjectREFR* apThis, bool abDeleted)
{
	if (abDeleted)
	{
		TESDataHandler* pDataHandler = DAT_1458cf080;
		if (pDataHandler && !TestBoolFlag(apThis->iFormFlags, 10) && !pDataHandler->bClearingData && FUN_14011b060(pDataHandler, apThis->iFormID) &&
		    !TestBoolFlag(apThis->iFormFlags, 14) && !TestBoolFlag(DAT_145a73360->iGlobalFlags, 1))
		{
			FUN_140cdd070(DAT_145a73360, apThis);

			RefHandle hContainer;
			const RefHandle& rhContainer = *FUN_14008b660(apThis->spExtraList.pPtr, &hContainer);
			RefPointer<TESObjectREFR> spcontref;
			FUN_14000ac90(rhContainer, spcontref);
			if (spcontref && spcontref->pInventoryList)
			{
				RefHandle hthis = GetCurrentHandle(apThis);
				unsigned int foundstack = 0xFFFFFFFF;
				auto kFinder = [apThis, &hthis, &foundstack](BGSInventoryItem& arItem) -> bool {
					if (arItem.pObject == apThis->data.pObjectReference)
					{
						unsigned int stackindex = 0;
						auto kStackFunc = [&](BGSInventoryItem::Stack& arStack) -> bool {
							RefHandle hOriginal;
							if (*FUN_14008b620(arStack.QExtra(), &hOriginal) == hthis)
								foundstack = stackindex;
							else
								++stackindex;
							return foundstack == 0xFFFFFFFF;
						};
						arItem.ForEachStack(kStackFunc);
					}
					return foundstack == 0xFFFFFFFF;
				};
				ForEachInventoryItem(spcontref, kFinder);
				if (foundstack != 0xFFFFFFFF)
				{
					BGSInventoryItem::CheckStackIDFunctor comparefunc(foundstack);
					ClearOriginalReferenceFunctor writefunc;
					FUN_1401ac7f0(spcontref->pInventoryList, apThis->data.pObjectReference, comparefunc, writefunc, &FUN_14042f280, false);
				}
			}
		}
	}
	apThis->TESForm::SetDelete(abDeleted);
}
