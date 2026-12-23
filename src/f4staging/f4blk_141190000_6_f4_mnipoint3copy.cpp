// src/f4staging/f4blk_141190000_6_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141196db0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141196db0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
class TESWorldSpace;
class BSNavmesh;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class TESRace;
class Actor;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class Actor : public TESObjectREFR
{
public:
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
	uint8_t pad030[0x418 - 0x30];
	TESRace* pRace;   // +418
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	NiPointer(const NiPointer& a) : m_pObject(a.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& a) { return operator=(a.m_pObject); }
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1u << IndexBits) - 1,
		AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
		IN_USE_BIT = 1u << (IndexBits + AgeBits)
	};

	BSUntypedPointerHandle() : iHandle(0) {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;
template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
	unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
	BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
	{
		typedef BSUntypedPointerHandle<21, 5> Handle;
		unsigned int iHandle = ahHandle.iHandle;
		if (iHandle)
		{
			unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
			unsigned int uiAge = iHandle & Handle::AGE_MASK;
			HandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arspObject = static_cast<T*>(rEntry.pObject);
			// The handle index is kept in the upper bits of the object's reference count.
			if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
				|| (arspObject->m_uiRefCount >> 11) != uiIndex)
				arspObject = 0;
		}
		else
		{
			arspObject = 0;
		}
		return arspObject != 0;
	}
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

	T* pPointer;                 // +00
	BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hHandle.iHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
		{
			pPointer = arProxy.pPointer;
		}
	}

	NiPointer<T> spPointer;  // +00
	T* pPointer;             // +08
};

class TESRace
{
public:
	uint8_t pad000[0x1a0];
	unsigned int uiFlags;   // +1A0 race data flags; bit 20 meaning not known
};

class CombatState;

class CombatController
{
public:
	uint8_t pad00[0x40];
	CombatState* pState;   // +40 name is a guess
	uint8_t pad48[0x68 - 0x48];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
	CombatController* GetCombatController() const { return pTree->pController; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
	static void Release(T* apPtr)
	{
		if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
			delete apPtr;
	}
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(T* apPtr) : pPtr(apPtr)
	{
		if (pPtr)
			RefManager<T>::Acquire(pPtr);
	}
	BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
	{
		if (pPtr)
			RefManager<T>::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		T* pObject = pPtr;
		if (pObject)
			RefManager<T>::Release(pObject);
	}
	T* pPtr;
};

class BSPathingLOSGridMap
{
public:
	virtual void* DeleteThis(unsigned int);
	uint8_t pad08[0x80 - 0x08];
	long uiRefCount;   // +80
};

class BSPathingLOSMap
{
public:
	~BSPathingLOSMap();
	void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
	uint8_t pad00[0x70];
	long uiRefCount;   // +70
};

template <> __forceinline BSTSmartPointer<BSPathingLOSMap>::~BSTSmartPointer()
{
	if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
	{
		BSPathingLOSMap* p = pPtr;
		p->~BSPathingLOSMap();
		BSPathingLOSMap::operator delete(p);
	}
}
template <> __forceinline BSTSmartPointer<BSPathingLOSGridMap>::~BSTSmartPointer()
{
	if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
		pPtr->DeleteThis(1);
}

class CombatState
{
public:
	uint8_t pad00[0xa0];
	BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;   // +A0 name is a guess
};

class BSPathingLockData
{
public:
	virtual ~BSPathingLockData();
	long uiRefCount;   // +08
};

class PathingLockData : public BSPathingLockData
{
public:
	PathingLockData(const unsigned int* apActorHandle, bool abFlag);
	void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
	uint8_t pad10[0x48 - 0x10];
};

class CombatSearchLockData : public PathingLockData
{
public:
	CombatSearchLockData(BSPointerHandle<Actor> ahActor) : PathingLockData(&ahActor.iHandle, true) {}
};

class BSPathingRequest
{
public:
	void SetActorLockData(const BSTSmartPointer<BSPathingLockData>& arspLockData);
	uint8_t pad00[0xba];
	unsigned short usFlags;   // +BA
};

class CombatObject : public NiRefObject
{
public:
	virtual int GetObjectType() const;
	virtual void SaveGame(void*) const;
	virtual void LoadGame(void*);
	virtual void Update();
	virtual void Queue();
};

class CombatPath : public CombatObject
{
public:
	virtual void Start();                                      // slot 7
	virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
	virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
	virtual BSPathingRequest* GetPathingRequest();             // slot 17
	enum SPEED {};
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) : Flags(aFlags) {}
	T Flags;
};

class CombatPathingGoalPolicy
{
public:
	CombatPathingGoalPolicy() : pRequest(0) {}
	void* pRequest;
};

class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
	CombatPathingGoalPolicySearchWander(BSPointerHandle<Actor> ahActor, const BSTSmartPointer<BSPathingLOSGridMap>& arspLOSGridMap)
		: hActor(ahActor), spLOSGridMap(arspLOSGridMap) {}
	BSPointerHandle<Actor> hActor;                     // +08
	BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap; // +10
	NiPoint3 WanderLocation;                           // +18
	BSTSmartPointer<BSPathingLOSMap> spLOSMap;         // +28
};

class CombatPathUtilities
{
public:
	template <class G>
	static CombatPath* CreateGenericPath(Actor* apActor, const G& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};

namespace
{
	CombatPath::SPEED CalculateSearchMovementSpeed();
}

extern float DAT_143723c30;   // search wander value kept in the top 16 flag bits

class CombatBehaviorSearchWander
{
public:
	void Enter();

	NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x141196db0
void CombatBehaviorSearchWander::Enter()
{
	CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->GetCombatController()->GetAttacker());
	CombatState* pState = DAT_146a8c8f0->GetCombatController()->pState;
	CombatPathingGoalPolicySearchWander goalPolicy(spattacker.pPointer->GetActorHandle(), pState->spLOSGridMap);
	__int64 iFlags = CalculateSearchMovementSpeed() | 0x9800;
	iFlags = (iFlags & 0xFFFFFFFFFFFFll) | ((__int64)(unsigned int)DAT_143723c30 << 48);
	spPath = CombatPathUtilities::CreateGenericPath(spattacker.pPointer, goalPolicy, CombatFlagsT<__int64>(iFlags));
	bool bCantOpenDoors = (spattacker.pPointer->pRace->uiFlags >> 20) & 1;
	spPath->GetPathingRequest()->SetActorLockData(!bCantOpenDoors
		? BSTSmartPointer<BSPathingLockData>(new CombatSearchLockData(DAT_146a8c8f0->GetCombatController()->hAttacker))
		: BSTSmartPointer<BSPathingLockData>());
	spPath->GetPathingRequest()->usFlags |= 1;
	spPath->Start();
}
}   // namespace f4m_141196db0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
