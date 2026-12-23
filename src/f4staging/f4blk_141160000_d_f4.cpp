// src/f4staging/f4blk_141160000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14116d0c0
namespace f4m_14116d0c0 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf0a();
	virtual void vf0b();
	virtual void vf0c();
	virtual void vf0d();
	virtual void vf0e();
	virtual void vf0f();
	virtual void vf10();
	virtual void vf11();
	virtual void vf12();
	virtual void vf13();
	virtual void vf14();
	virtual void vf15();
	virtual void vf16();
	virtual void vf17();
	virtual void vf18();
	virtual void vf19();
	virtual void vf1a();
	virtual void vf1b();
	virtual void vf1c();
	virtual void vf1d();
	virtual void vf1e();
	virtual void vf1f();
	virtual void vf20();
	virtual void vf21();
	virtual void vf22();
	virtual void vf23();
	virtual void vf24();
	virtual void vf25();
	virtual void vf26();
	virtual void vf27();
	virtual void vf28();
	virtual void vf29();
	virtual void vf2a();
	virtual void vf2b();
	virtual void vf2c();
	virtual void vf2d();
	virtual void vf2e();
	virtual void vf2f();
	virtual void vf30();
	virtual void vf31();
	virtual void vf32();
	virtual void vf33();
	virtual void vf34();
	virtual void vf35();
	virtual void vf36();
	virtual void vf37();
	virtual void vf38();
	virtual void vf39();
	virtual void vf3a();
	virtual void vf3b();
	virtual void vf3c();
	virtual void vf3d();
	virtual void vf3e();
	virtual void vf3f();
	virtual void vf40();
	virtual void vf41();
	virtual void vf42();
	virtual void vf43();
	virtual void vf44();
	virtual void vf45();
	virtual void vf46();
	virtual void vf47();
	virtual void vf48();
	virtual void vf49();
	virtual void vf4a();
	virtual void vf4b();
	virtual void vf4c();
	virtual void vf4d();
	virtual void vf4e();
	virtual void vf4f();
	virtual void vf50();
	virtual void vf51();
	virtual void vf52();
	virtual void vf53();
	virtual void vf54();
	virtual void vf55();
	virtual void vf56();
	virtual void vf57();
	virtual void vf58();
	virtual void vf59();
	virtual void vf5a();
	virtual void vf5b();
	virtual void vf5c();
	virtual void vf5d();
	virtual void vf5e();
	virtual void vf5f();
	virtual void vf60();
	virtual void vf61();
	virtual void vf62();
	virtual void vf63();
	virtual void vf64();
	virtual void vf65();
	virtual void vf66();
	virtual void vf67();
	virtual void vf68();
	virtual void vf69();
	virtual void vf6a();
	virtual void vf6b();
	virtual void vf6c();
	virtual void vf6d();
	virtual void vf6e();
	virtual void vf6f();
	virtual void vf70();
	virtual void vf71();
	virtual void vf72();
	virtual void vf73();
	virtual void vf74();
	virtual void vf75();
	virtual void vf76();
	virtual void vf77();
	virtual void vf78();
	virtual void vf79();
	virtual void vf7a();
	virtual void vf7b();
	virtual void vf7c();
	virtual void vf7d();
	virtual void vf7e();
	virtual void vf7f();
	virtual void vf80();
	virtual void vf81();
	virtual void vf82();
	virtual void vf83();
	virtual void vf84();
	virtual void vf85();
	virtual void vf86();
	virtual void vf87();
	virtual void vf88();
	virtual void vf89();
	virtual void vf8a();
	virtual void vf8b();
	virtual void vf8c();
	virtual void vf8d();
	virtual void vf8e();
	virtual void vf8f();
	virtual void vf90();
	virtual void vf91();
	virtual void vf92();
	virtual void vf93();
	virtual void vf94();
	virtual void vf95();
	virtual void vf96();
	virtual void vf97();
	virtual void vf98();
	virtual void vf99();
	virtual void vf9a();
	virtual void vf9b();
	virtual void vf9c();
	virtual void vf9d();
	virtual void vf9e();
	virtual void vf9f();
	virtual void vfa0();
	virtual void vfa1();
	virtual void vfa2();
	virtual void vfa3();
	virtual void vfa4();
	virtual void vfa5();
	virtual void vfa6();
	virtual void vfa7();
	virtual void vfa8();
	virtual void vfa9();
	virtual void vfaa();
	virtual void vfab();
	virtual void vfac();
	virtual void vfad();
	virtual void vfae();
	virtual void vfaf();
	virtual void vfb0();
	virtual void vfb1();
	virtual void vfb2();
	virtual void vfb3();
	virtual void vfb4();
	virtual void vfb5();
	virtual void vfb6();
	virtual void vfb7();
	virtual void vfb8();
	virtual void vfb9();
	virtual void vfba();
	virtual void vfbb();
	virtual void vfbc();
	virtual void vfbd();
	virtual void vfbe();
	virtual void vfbf();
	virtual void vfc0();
	virtual void vfc1();
	virtual void vfc2();
	virtual void vfc3();
	virtual void vfc4();
	virtual void vfc5();
	virtual void vfc6();
	virtual float vfc7();   // slot 199 (+0x638)
	uint8_t pad08[0x18];
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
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

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? DAT_1438cce04 : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
	CombatController* GetCombatController() const { return pTree->pController; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};


extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_14116d0c0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class CombatAimController
{
public:
	enum PRIORITY { PRIORITY_2 = 2 };
	void* operator new(size_t auiSize) { return GetMemoryManager_14116d0c0().Allocate(auiSize, 0, false); }
	void operator delete(void* apMemory) { GetMemoryManager_14116d0c0().Deallocate(apMemory, false); }
	CombatAimController(CombatController* apController, PRIORITY aePriority);
	virtual ~CombatAimController();
	virtual void DeleteThis();
	void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
	void DecRef() { if (!_InterlockedDecrement((long*)&uiRefCount)) DeleteThis(); }
	uint32_t uiRefCount;
	uint8_t pad0c[0x40 - 0xc];
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer& operator=(T* apPtr)
	{
		T* pOld = pPtr;
		if (pOld != apPtr)
		{
			if (apPtr)
				apPtr->IncRef();
			pPtr = apPtr;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}
	T* pPtr;
};

class CombatBehaviorFaceAngle
{
public:
	CombatBehaviorFaceAngle(float afAngle, bool abRelative);

	BSTSmartPointer<CombatAimController> spAimController;
	float fAngle;
};

// src: PC_PDB_2019 0x14116d0c0
CombatBehaviorFaceAngle::CombatBehaviorFaceAngle(float afAngle, bool abRelative)
{
	spAimController = new CombatAimController(DAT_146a8c8f0->GetCombatController(), CombatAimController::PRIORITY_2);
	fAngle = afAngle;
	if (abRelative)
	{
		ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
		fAngle += spattacker.pPointer->vfc7();
	}
}
}   // namespace f4m_14116d0c0

// @f4 0x14116d800
namespace f4m_14116d800 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a5ccf4;
extern int DAT_145ad85a4;

// The scatter table's destructor, called by address.
void FUN_1411759a0(void* a_table);

struct CombatBehaviorAction {};

struct UnreachableTargetAddedSink
{
	~UnreachableTargetAddedSink();
};

struct AreaChangedSink
{
	~AreaChangedSink();
};

struct UnreachableTargetMap
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28

	~UnreachableTargetMap() { FUN_1411759a0(&m_unk08); }
};

struct CombatBehaviorCheckUnreachableTarget : CombatBehaviorAction, UnreachableTargetAddedSink, AreaChangedSink
{
	UnreachableTargetMap   m_map;      // 08
	NiPointer<NiRefObject> m_path;     // 38
	void*                  m_timer;    // 40
	int                    m_target;   // 48

	~CombatBehaviorCheckUnreachableTarget();
};

CombatBehaviorCheckUnreachableTarget::~CombatBehaviorCheckUnreachableTarget()
{
	m_path.Release();
}

AreaChangedSink::~AreaChangedSink()
{
	ThreadHeap* heap = DAT_146a8c8f0;
	CombatBehaviorCheckUnreachableTarget* owner = static_cast<CombatBehaviorCheckUnreachableTarget*>(this);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	queue->FUN_14087ecd0(DAT_145a5ccf4, *handle.FUN_1409b3c00(heap, owner));
}

UnreachableTargetAddedSink::~UnreachableTargetAddedSink()
{
	ThreadHeap* heap = DAT_146a8c8f0;
	CombatBehaviorCheckUnreachableTarget* owner = static_cast<CombatBehaviorCheckUnreachableTarget*>(this);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	queue->FUN_14087ecd0(DAT_145ad85a4, *handle.FUN_1409b3c00(heap, owner));
}
}   // namespace f4m_14116d800
