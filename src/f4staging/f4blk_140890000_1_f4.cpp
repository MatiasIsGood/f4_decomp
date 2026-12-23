// src/f4staging/f4blk_140890000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140891690
namespace f4m_140891690 {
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

struct CombatController
{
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
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class ActionInput
{
public:
	struct Data
	{
		float fValue;
		Data(float afValue = 0.0f) : fValue(afValue) {}
	};
};

class CombatAnimation
{
public:
	enum ANIM { ANIM_RELOAD = 0x1a };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

class CombatBehaviorGunReload
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x140891690
void CombatBehaviorGunReload::Enter()
{
	ActorSmartPtr<Actor> spAttacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
	if (!CombatAnimation::Execute(spAttacker, CombatAnimation::ANIM_RELOAD, ActionInput::Data()))
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_140891690

// @f4 0x140891790
namespace f4m_140891790 {
class Actor;
class HandleManager;

template <uint32_t T_BITS, uint32_t T_GEN>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
    operator bool() const { return m_uiHandle != 0; }
};

template <class T, class T_HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public T_HANDLE
{
};

typedef BSPointerHandle<Actor> ActorHandle;

extern const ActorHandle DAT_1438cce04;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() = 0;

    volatile long m_uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t m_unk30, m_unk38, m_unk40, m_unk48;
    uint64_t m_unk50, m_unk58, m_unk60, m_unk68;
    uint64_t m_unk70, m_unk78, m_unk80, m_unk88;
    uint64_t m_unk90, m_unk98, m_unkA0, m_unkA8;
    uint64_t m_unkB0, m_unkB8, m_unkC0, m_unkC8;
    uint64_t m_unkD0, m_unkD8, m_unkE0, m_unkE8;
    uint64_t m_unkF0, m_unkF8, m_unk100, m_unk108;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t m_unk110, m_unk118, m_unk120, m_unk128;
    uint32_t m_unk130;
    uint32_t m_uiWeaponStateFlags;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            static_cast<BSHandleRefObject*>(m_pObject)->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                static_cast<BSHandleRefObject*>(apObject)->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                static_cast<BSHandleRefObject*>(pOld)->DecRefCount();
            }
        }
        return *this;
    }
};

struct HandleEntry
{
    uint32_t m_uiNextFreeEntry;
    uint32_t m_uiPad;
    BSHandleRefObject* m_pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class T_MANAGER>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(pEntry->m_pObject));
            uint32_t uiEntryMeta = pEntry->m_uiNextFreeEntry;
            if (((uiEntryMeta >> 26) & 1) == 0 ||
                (uiEntryMeta & 0x3e00000) != uiAge ||
                (static_cast<uint32_t>(static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount) >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

struct CombatHandlePtrProxy
{
    Actor* m_pCached;
    ActorHandle m_hActor;

    CombatHandlePtrProxy(Actor* apCached, const ActorHandle& ahHandle)
        : m_pCached(apCached)
        , m_hActor(apCached ? DAT_1438cce04 : ahHandle)
    {
    }
};

class CombatHandlePtr
{
public:
    NiPointer<Actor> m_spActor;
    Actor* m_pActor;

    CombatHandlePtr(const CombatHandlePtrProxy& arProxy)
        : m_spActor(0)
    {
        if (arProxy.m_hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.m_hActor, m_spActor);
            m_pActor = m_spActor.m_pObject;
        }
        else
        {
            m_pActor = arProxy.m_pCached;
        }
    }

    Actor* const& GetPtr() const { return m_pActor; }
};

class CombatController
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58, m_unk60;
    ActorHandle m_hAttacker;
    uint32_t m_unk6c;
    uint64_t m_unk70, m_unk78, m_unk80, m_unk88;
    uint64_t m_unk90, m_unk98, m_unkA0, m_unkA8;
    uint64_t m_unkB0, m_unkB8, m_unkC0, m_unkC8;
    uint64_t m_unkD0, m_unkD8, m_unkE0, m_unkE8;
    uint64_t m_unkF0, m_unkF8, m_unk100, m_unk108;
    uint64_t m_unk110, m_unk118, m_unk120, m_unk128;
    uint64_t m_unk130, m_unk138, m_unk140, m_unk148;
    uint64_t m_unk150, m_unk158, m_unk160, m_unk168, m_unk170;
    Actor* m_pCachedAttacker;

    ActorHandle GetAttackerHandle() const { return m_hAttacker; }
    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(m_pCachedAttacker, GetAttackerHandle());
    }
};

class CombatBehaviorController
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58, m_unk60;
    CombatController* m_pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80, m_unk88, m_unk90, m_unk98;
    uint64_t m_unkA0, m_unkA8, m_unkB0, m_unkB8;
    uint64_t m_unkC0, m_unkC8, m_unkD0, m_unkD8;
    uint64_t m_unkE0, m_unkE8, m_unkF0, m_unkF8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150;
    CombatBehaviorController* m_pController;

    bool GetInitialUpdate() const;
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorGunReload
{
public:
    void Update();
};

// src: PC_PDB_2019 0x140891790
void CombatBehaviorGunReload::Update()
{
    CombatHandlePtr spattacker(DAT_146a8c8f0->m_pController->m_pCombatController->GetAttacker());

    if (!DAT_146a8c8f0->GetInitialUpdate())
    {
        if ((spattacker.GetPtr()->m_uiWeaponStateFlags & 0x3c000) != 0x10000)
        {
            DAT_146a8c8f0->Ascend();
        }
    }
}
}   // namespace f4m_140891790
