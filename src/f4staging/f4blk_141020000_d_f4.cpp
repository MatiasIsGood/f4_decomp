// src/f4staging/f4blk_141020000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x14102d020
namespace f4m_14102d020 {
class TESForm;
class TESObjectREFR;
class Actor;
class CombatTarget;
class CombatMember;
class CombatCluster;
class CombatBlackboard;
class CombatGroupDetectionListener;
class BSPathingLOSGridMap;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T> class NiPointer
{
public:
	T* pObject;
};

template <class T, class RefCountPolicy> class BSTSmartPointer
{
public:
	T* pObject;
};

class AITimer
{
public:
	float fStartTime;
	float fTargetTime;
};

class AITimeStamp
{
public:
	float fTime;
};

template <class T> class BSPointerHandle
{
public:
	uint32_t uiHandle;
};

class BGSWorldLocation
{
public:
	NiPoint3 Location;  // +0x00
	TESForm* pSpace;    // +0x10
};

class BSTObjectArenaScrapAllocBase
{
public:
	BSTObjectArenaScrapAllocBase();
	~BSTObjectArenaScrapAllocBase();

	void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned int PAGE_SIZE> class BSTObjectArena : public Alloc
{
public:
	struct Page
	{
		T Elements[PAGE_SIZE];
		Page* pNext;
	};

	struct Iterator
	{
		Iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}

		T* pCurrent;
		Page* pPage;

		T& operator*() const { return *pCurrent; }
		bool operator!=(const Iterator& arRHS) const { return pCurrent != arRHS.pCurrent; }
		Iterator& operator++()
		{
			++pCurrent;
			if (pCurrent >= (T*)&pPage->pNext)
			{
				pPage = pPage->pNext;
				if (pPage)
					pCurrent = pPage->Elements;
			}
			return *this;
		}
	};

	BSTObjectArena() :
		pHead(0),
		ppTail(&pHead),
		pTail(0),
		pFreePage(0),
		pEnd(0),
		pBegin(0),
		uiSize(0)
	{
	}
	~BSTObjectArena();

	T* GetEnd() const
	{
		T* pResult = pEnd;
		if (pTail && pResult >= (T*)&pTail->pNext && pTail->pNext)
			pResult = pTail->pNext->Elements;
		return pResult;
	}

	Iterator begin() const
	{
		return pBegin == pEnd ? end() : Iterator(pHead ? pBegin : 0, pHead);
	}

	Iterator end() const
	{
		return Iterator(GetEnd(), 0);
	}

	Page* pHead;       // +0x08
	Page** ppTail;     // +0x10
	Page* pTail;       // +0x18
	Page* pFreePage;   // +0x20
	T* pEnd;           // +0x28
	T* pBegin;         // +0x30
	unsigned int uiSize;  // +0x38
};

class Pathing
{
public:
	unsigned int FindTeleportDoorsForLocation(TESForm* apSpace, const NiPoint3& arLocation, float afRadius,
		BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arRetDoors);
};

extern Pathing* DAT_1458cd038;  // Pathing::pinstanceS

class CombatGroup
{
public:
	void BuildSearchTeleportDoorArray();
	void AddSearchDoor(TESObjectREFR* apDoor);

	uint32_t uiGroupID;                                                 // +0x00
	uint32_t uiGroupNum;                                                // +0x04
	BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;         // +0x08
	BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;         // +0x20
	NiPointer<CombatGroupDetectionListener> spDetectionListener;        // +0x38
	BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;  // +0x40
	AITimer CombatStrengthTimer;                                        // +0x58
	AITimer UpdateTimer;                                                // +0x60
	AITimer CombatMusicUpdateTimer;                                     // +0x68
	AITimer StealthPointUpdateTimer;                                    // +0x70
	CombatBlackboard* pCombatBlackboard;                                // +0x78
	float fMemberTotalHealth;                                           // +0x80
	float fMemberWeightedDPS;                                           // +0x84
	float fMemberCombatStrength;                                        // +0x88
	float fTargetTotalHealth;                                           // +0x8c
	float fTargetWeightedDPS;                                           // +0x90
	float fTargetCombatStrength;                                        // +0x94
	uint32_t uiSearchCount;                                             // +0x98
	BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;  // +0xa0
	AITimer SearchUpdateTimer;                                          // +0xa8
	AITimer SearchAreaUpdateTimer;                                      // +0xb0
	AITimeStamp fSearchStartedTimeStamp;                                // +0xb8
	BSPointerHandle<Actor> hSearchingMember;                            // +0xbc
	BGSWorldLocation SearchCenter;  // +0xc0
	float fSearchRadius;            // +0xd8
};

// src: PC_PDB_2019 0x14102d020
void CombatGroup::BuildSearchTeleportDoorArray()
{
	BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> doorArray;
	DAT_1458cd038->FindTeleportDoorsForLocation(SearchCenter.pSpace, SearchCenter.Location, fSearchRadius, doorArray);
	for (BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>::Iterator it = doorArray.begin(), itEnd = doorArray.end(); it != itEnd; ++it)
		AddSearchDoor(*it);
}
}   // namespace f4m_14102d020
