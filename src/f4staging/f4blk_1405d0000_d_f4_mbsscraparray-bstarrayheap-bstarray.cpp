// src/f4staging/f4blk_1405d0000_d_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1405ddde0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405ddde0 {
// src: PC_PDB_2019 0x1405ddde0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
	Stop = 0,
	Continue = 1,
	SkipChildren = 2
};
}

class TESQuest;
class BGSScene;

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
	BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

	bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
	const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
	BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

	T& operator*() const { return const_cast<T&>(*this->pCurrent); }
	BSTArrayIterator& operator++()
	{
		++this->pCurrent;
		return *this;
	}
};

template <class T, class BlockAllocator>
class BSTArray;

template <class T, class Sorter, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Sorter& arkSorter, unsigned int aiLow, unsigned int aiHigh);

// src: PDB 1.10.155 (function name); a private stand-in until include/ has the array's header form with its sort
// helpers. The partition swaps the misplaced elements either side of the first element's key and swaps that
// element into its final seat.
template <class T> void Swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <class T, class Sorter, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Sorter& arkSorter, unsigned int aiLow, unsigned int aiHigh)
{
    unsigned int low = aiLow;
    unsigned int high = aiHigh;
    if (low < high)
    {
        T& pivot = arArray[aiLow];
        while (low < high)
        {
            T rightPivot = pivot;
            while (low < high && arkSorter(arArray[high], rightPivot))
                --high;
            while (low < high && !arkSorter(arArray[low], pivot))
                ++low;
            if (low < high)
                Swap(arArray[low], arArray[high]);
        }
        Swap(arArray[aiLow], arArray[high]);
    }
    return high;
}

// src: PDB 1.10.155 (base types, QSize and QEmpty); the array over the shared BSTArray.h base types, with begin,
// end, element access, append and destruction as its inline members define them. A private stand-in until
// include/ has BSTArray itself.
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (this->QBuffer())
		{
			this->Deallocate();
			size = 0;
		}
	}

	unsigned int QSize() const { return size; }
	bool QEmpty() const { return size == 0; }

	BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
	BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

	T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
    unsigned int Find(const T& item) const
    {
        unsigned int result = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < size && result == static_cast<unsigned int>(-1); ++i)
            if ((*this)[i] == item)
                result = i;
        return result;
    }

	void push_back(const T& arkItem)
	{
		unsigned int uiIndex;
		{
			BSTArrayAllocatorFunctor<BlockAllocator> kAllocator(static_cast<BlockAllocator*>(this));
			uiIndex = AddUninitialized(kAllocator, this->QAllocSize(), sizeof(T));
		}
		if (uiIndex != static_cast<unsigned int>(-1))
		{
			T* pItem = &(*this)[uiIndex];
			if (pItem)
				*pItem = arkItem;
		}
	}
};

// BSScrapArray<T> is BSTArray<T, BSScrapArrayAllocator> (BSScrapArray.h); written as the derived
// class because this compiler takes no alias template here.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + this->size); }
};

// The first partition is made here; the two sides are sorted by the recursive helper the game keeps out of line.
template <class T, class Sorter, class Allocator>
void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Sorter& arkSorter)
{
    if (arArray.QSize() > 1)
    {
        unsigned int first = 0;
        unsigned int last = arArray.QSize() - 1;
        if (first < last)
        {
            unsigned int low = first;
            unsigned int high = last;
            T& pivot = arArray[first];
            while (low < high)
            {
                T rightPivot = pivot;
                while (low < high && arkSorter(arArray[high], rightPivot))
                    --high;
                while (low < high && !arkSorter(arArray[low], pivot))
                    ++low;
                if (low < high)
                {
                    T& lowItem = arArray[low];
                    T& highItem = arArray[high];
                    Swap(lowItem, highItem);
                }
            }
            Swap(arArray[first], arArray[high]);
            if (high > first)
                ArrayQuickSortRecursive(arArray, arkSorter, first, high - 1);
            if (high < arArray.QSize() - 1)
                ArrayQuickSortRecursive(arArray, arkSorter, high + 1, last);
        }
    }
}

// src: PDB 1.10.155 (class, base, members and methods); a private stand-in until include/ has TESForm with
// InitItem, which the shared header lacks. Only the members this function touches are named.
class TESForm
{
public:
	virtual ~TESForm();

	bool GetInitialized() const { return (iFormFlags >> 3) & 1; }
	void InitItem();

	uint8_t unknown008[0x8];
	unsigned int iFormFlags;    // 0x10
	unsigned int iFormID;       // 0x14
	unsigned short unknown018;  // 0x18
	unsigned char cFormType;    // 0x1a
	uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (class, base and method); a private stand-in until include/ has it
class BGSScene : public TESForm
{
public:
	void CopyInheritedPhasesAndActions();
};

// src: PDB 1.10.155 (closure, its call operator); a private stand-in. The flag is cleared on construction.
class LoadTopicInfo
{
public:

	bool unknown000;  // 0x0
};

// src: PDB 1.10.155 (class, members, the member template ForEachTopicInfo with its parameter, the static
// LoadAllChildDataForAllQuests); a private stand-in until include/ has TESQuest. Members the function does
// not touch are named by their offsets.
class TESQuest : public TESForm
{
public:
	bool QUnknown0F4Bit15() const { return (unknown0F4 >> 15) & 1; }

	template <class TopicFunctor>
	BSContainer::ForEachResult ForEachTopicInfo(const TopicFunctor& arkFunctor) const;

	static void LoadAllChildDataForAllQuests();

	uint8_t unknown020[0xD4];
	unsigned short unknown0F4;  // 0xF4, in the quest data words
	uint8_t unknown0F6[0x19A];
	BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 0x290
	uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (class and method); a private stand-in until include/ has it
class BGSStoryTeller
{
public:
	// src: PC_PDB_2019 BGSStoryTeller fields; kept getter 0x1400d9f10.
    bool GetIsQuestStarted(TESQuest* apQuest) const
    {
        return RunningQuestsA.Find(apQuest) != static_cast<unsigned int>(-1)
            || QueuedStartQuestsA.Find(apQuest) != static_cast<unsigned int>(-1)
            || QueuedStopQuestsA.Find(apQuest) != static_cast<unsigned int>(-1);
    }
    uint8_t unknown000[0x40];
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStartQuestsA;
    BSTArray<TESQuest*, BSTArrayHeapAllocator> RunningQuestsA;
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStopQuestsA;
};

// src: PDB 1.10.155 (class and the form array member); a private stand-in until include/ has it
class TESDataHandler
{
public:
	uint8_t unknown000[0x68];
	BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];  // 0x68
	uint8_t unknownF50[0xD0];
};

// src: PDB 1.10.155 (class, members and methods); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
	bool LoadForm(TESForm* apForm);
	void InitForms(bool abForce);
	bool GetDeferInitForms() const { return (iGlobalFlags >> 1) & 1; }

	uint8_t unknown000[0x360];
	unsigned int iGlobalFlags;  // 0x360
};

// The handler singleton, read through its placeholder.
extern TESDataHandler* DAT_1458cf080;
// The story teller singleton, read through its placeholder.
extern BGSStoryTeller* DAT_1458d0778;
// The save-load manager, read through its placeholder.
extern BGSSaveLoadGame* DAT_145a73360;
// The thread-local flag this function sets while it loads and restores afterwards, through its placeholder.
extern __declspec(thread) bool DAT_146a8c6f9;

// A guard that sets the thread-local flag for the loading below and restores the saved value when it goes
// out of scope at the end of the function. A private stand-in until include/ has the game's own guard.
class ChildDataLoadGuard
{
public:
	ChildDataLoadGuard() : bSavedThreadFlag(DAT_146a8c6f9) { DAT_146a8c6f9 = true; }
	~ChildDataLoadGuard() { DAT_146a8c6f9 = bSavedThreadFlag; }

private:
	bool bSavedThreadFlag;
};

// src: PDB 1.10.155 (struct name and the two arrays its call reads); the functor the compiled-file walk is
// handed, carrying the two arrays by their addresses
struct QuestChildLoadFunctor
{
	BSScrapArray<TESQuest*>& queststoloadA;
	BSScrapArray<TESForm*>& loadedformsA;
};

// src: PDB 1.10.155 (the compiled-file walk over the handler with this functor); declared by the name the
// shared map gives it
int LoadQuestChildDataFromCompiledFiles(TESDataHandler* apHandler, QuestChildLoadFunctor* apFunctor);

namespace
{

// src: PDB 1.10.155 (struct, its call operator); orders quests by form identifier
struct QuestSorter
{
	bool operator()(TESQuest* const& arkQuestA, TESQuest* const& arkQuestB) const
	{
		return arkQuestA->iFormID > arkQuestB->iFormID;
	}
};

}

void TESQuest::LoadAllChildDataForAllQuests()
{
	QuestSorter sorter;
	BSScrapArray<TESQuest*> queststoloadA;

	for (TESForm* pForm : DAT_1458cf080->pFormArrayA[80])
	{
		if (!pForm)
			continue;
		if (pForm->cFormType != 0x50)  // the quest form type
			continue;
		TESQuest* pQuest = static_cast<TESQuest*>(pForm);
		if (!DAT_1458d0778->GetIsQuestStarted(pQuest))
			continue;
		if (pQuest->QUnknown0F4Bit15())
			continue;
		queststoloadA.push_back(pQuest);
	}

	ArrayQuickSort<TESQuest*, QuestSorter, BSScrapArrayAllocator>(queststoloadA, sorter);

	const bool savedLoading = DAT_146a8c6f9;
	DAT_146a8c6f9 = true;
	BSScrapArray<TESForm*> loadedformsA;
    {
        QuestChildLoadFunctor kFunctor = { queststoloadA, loadedformsA };
        LoadQuestChildDataFromCompiledFiles(DAT_1458cf080, &kFunctor);
    }

	for (TESForm* pForm : loadedformsA)
	{
		if (pForm && !pForm->GetInitialized())
			pForm->InitItem();
	}

	for (TESForm* pForm : loadedformsA)
	{
		if (pForm->cFormType == 0x7e)  // the scene form type
			static_cast<BGSScene*>(pForm)->CopyInheritedPhasesAndActions();
	}

	for (TESQuest* pQuest : queststoloadA)
	{
		pQuest->ForEachTopicInfo(LoadTopicInfo());
		for (BGSScene* pScene : pQuest->ScenesA)
		{
			DAT_145a73360->LoadForm(pScene);
			pScene->iFormFlags &= ~0x200000u;
		}
	}

	if (!DAT_145a73360->GetDeferInitForms())
		DAT_145a73360->InitForms(false);
	DAT_146a8c6f9 = savedLoading;
}

}   // namespace f4m_1405ddde0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
