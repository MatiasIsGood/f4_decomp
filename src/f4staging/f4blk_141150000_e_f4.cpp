// src/f4staging/f4blk_141150000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14115e800
namespace f4m_14115e800 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0xc];
    unsigned int iFormID;
    unsigned char pad18[8];
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor;
// The null handle.
extern const BSPointerHandle<Actor> DAT_1438cce04;

class NiAVObject;

class ActorMagicCaster
{
public:
    virtual ~ActorMagicCaster();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual NiAVObject* GetMagicNode();  // src: reasoned
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual void UnknownVirtualA8();  // placeholder, not used here
    virtual unsigned int GetCastingSource();  // src: reasoned
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void UnknownVirtual78();  // placeholder, not used here
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual void UnknownVirtualA8();  // placeholder, not used here
    virtual void UnknownVirtualB0();  // placeholder, not used here
    virtual void UnknownVirtualB8();  // placeholder, not used here
    virtual void UnknownVirtualC0();  // placeholder, not used here
    virtual void UnknownVirtualC8();  // placeholder, not used here
    virtual void UnknownVirtualD0();  // placeholder, not used here
    virtual void UnknownVirtualD8();  // placeholder, not used here
    virtual void UnknownVirtualE0();  // placeholder, not used here
    virtual void UnknownVirtualE8();  // placeholder, not used here
    virtual void UnknownVirtualF0();  // placeholder, not used here
    virtual void UnknownVirtualF8();  // placeholder, not used here
    virtual void UnknownVirtual100();  // placeholder, not used here
    virtual void UnknownVirtual108();  // placeholder, not used here
    virtual void UnknownVirtual110();  // placeholder, not used here
    virtual void UnknownVirtual118();  // placeholder, not used here
    virtual void UnknownVirtual120();  // placeholder, not used here
    virtual void UnknownVirtual128();  // placeholder, not used here
    virtual void UnknownVirtual130();  // placeholder, not used here
    virtual void UnknownVirtual138();  // placeholder, not used here
    virtual void UnknownVirtual140();  // placeholder, not used here
    virtual void UnknownVirtual148();  // placeholder, not used here
    virtual void UnknownVirtual150();  // placeholder, not used here
    virtual void UnknownVirtual158();  // placeholder, not used here
    virtual void UnknownVirtual160();  // placeholder, not used here
    virtual void UnknownVirtual168();  // placeholder, not used here
    virtual void UnknownVirtual170();  // placeholder, not used here
    virtual void UnknownVirtual178();  // placeholder, not used here
    virtual void UnknownVirtual180();  // placeholder, not used here
    virtual void UnknownVirtual188();  // placeholder, not used here
    virtual void UnknownVirtual190();  // placeholder, not used here
    virtual void UnknownVirtual198();  // placeholder, not used here
    virtual void UnknownVirtual1A0();  // placeholder, not used here
    virtual void UnknownVirtual1A8();  // placeholder, not used here
    virtual void UnknownVirtual1B0();  // placeholder, not used here
    virtual void UnknownVirtual1B8();  // placeholder, not used here
    virtual void UnknownVirtual1C0();  // placeholder, not used here
    virtual void UnknownVirtual1C8();  // placeholder, not used here
    virtual void UnknownVirtual1D0();  // placeholder, not used here
    virtual void UnknownVirtual1D8();  // placeholder, not used here
    virtual void UnknownVirtual1E0();  // placeholder, not used here
    virtual void UnknownVirtual1E8();  // placeholder, not used here
    virtual void UnknownVirtual1F0();  // placeholder, not used here
    virtual void UnknownVirtual1F8();  // placeholder, not used here
    virtual void UnknownVirtual200();  // placeholder, not used here
    virtual void UnknownVirtual208();  // placeholder, not used here
    virtual void UnknownVirtual210();  // placeholder, not used here
    virtual void UnknownVirtual218();  // placeholder, not used here
    virtual void UnknownVirtual220();  // placeholder, not used here
    virtual void UnknownVirtual228();  // placeholder, not used here
    virtual void UnknownVirtual230();  // placeholder, not used here
    virtual void UnknownVirtual238();  // placeholder, not used here
    virtual void UnknownVirtual240();  // placeholder, not used here
    virtual void UnknownVirtual248();  // placeholder, not used here
    virtual void UnknownVirtual250();  // placeholder, not used here
    virtual void UnknownVirtual258();  // placeholder, not used here
    virtual void UnknownVirtual260();  // placeholder, not used here
    virtual void UnknownVirtual268();  // placeholder, not used here
    virtual void UnknownVirtual270();  // placeholder, not used here
    virtual void UnknownVirtual278();  // placeholder, not used here
    virtual void UnknownVirtual280();  // placeholder, not used here
    virtual void UnknownVirtual288();  // placeholder, not used here
    virtual void UnknownVirtual290();  // placeholder, not used here
    virtual void UnknownVirtual298();  // placeholder, not used here
    virtual void UnknownVirtual2A0();  // placeholder, not used here
    virtual void UnknownVirtual2A8();  // placeholder, not used here
    virtual void UnknownVirtual2B0();  // placeholder, not used here
    virtual void UnknownVirtual2B8();  // placeholder, not used here
    virtual void UnknownVirtual2C0();  // placeholder, not used here
    virtual void UnknownVirtual2C8();  // placeholder, not used here
    virtual void UnknownVirtual2D0();  // placeholder, not used here
    virtual void UnknownVirtual2D8();  // placeholder, not used here
    virtual void UnknownVirtual2E0();  // placeholder, not used here
    virtual void UnknownVirtual2E8();  // placeholder, not used here
    virtual void UnknownVirtual2F0();  // placeholder, not used here
    virtual void UnknownVirtual2F8();  // placeholder, not used here
    virtual void UnknownVirtual300();  // placeholder, not used here
    virtual void UnknownVirtual308();  // placeholder, not used here
    virtual void UnknownVirtual310();  // placeholder, not used here
    virtual void UnknownVirtual318();  // placeholder, not used here
    virtual void UnknownVirtual320();  // placeholder, not used here
    virtual void UnknownVirtual328();  // placeholder, not used here
    virtual void UnknownVirtual330();  // placeholder, not used here
    virtual void UnknownVirtual338();  // placeholder, not used here
    virtual void UnknownVirtual340();  // placeholder, not used here
    virtual void UnknownVirtual348();  // placeholder, not used here
    virtual void UnknownVirtual350();  // placeholder, not used here
    virtual void UnknownVirtual358();  // placeholder, not used here
    virtual void UnknownVirtual360();  // placeholder, not used here
    virtual void UnknownVirtual368();  // placeholder, not used here
    virtual void UnknownVirtual370();  // placeholder, not used here
    virtual void UnknownVirtual378();  // placeholder, not used here
    virtual void UnknownVirtual380();  // placeholder, not used here
    virtual void UnknownVirtual388();  // placeholder, not used here
    virtual void UnknownVirtual390();  // placeholder, not used here
    virtual void UnknownVirtual398();  // placeholder, not used here
    virtual void UnknownVirtual3A0();  // placeholder, not used here
    virtual void UnknownVirtual3A8();  // placeholder, not used here
    virtual void UnknownVirtual3B0();  // placeholder, not used here
    virtual void UnknownVirtual3B8();  // placeholder, not used here
    virtual void UnknownVirtual3C0();  // placeholder, not used here
    virtual void UnknownVirtual3C8();  // placeholder, not used here
    virtual void UnknownVirtual3D0();  // placeholder, not used here
    virtual void UnknownVirtual3D8();  // placeholder, not used here
    virtual ActorMagicCaster* GetMagicCaster(int aeSource);  // src: reasoned
};

int FUN_140e11730(Actor* apActor, void* apSlot);  // Actor::GetMagicCastingSource

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        unsigned int iHandle = ahHandle.iBits;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & 0x1FFFFF;
            unsigned int uiAge = iHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || ((unsigned int)arspObject.m_pObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    NiPointer<Actor> spCachedAttacker;
};

struct CombatBehaviorTree
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;
};

struct CombatBehaviorThread
{
    unsigned char pad000[0x158];
    CombatBehaviorTree* pTree;
};

// The behavior thread that runs on this thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class BGSProjectile;

class EffectSetting
{
public:
    unsigned char pad00[0xe0];
    BGSProjectile* pProjectileBase;
};

class MagicItem : public TESForm
{
public:
    struct Data
    {
        int iCostOverride;
        unsigned int iFlags;
    };

    EffectSetting* GetAVEffect();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void UnknownVirtual78();  // placeholder, not used here
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual void UnknownVirtualA8();  // placeholder, not used here
    virtual void UnknownVirtualB0();  // placeholder, not used here
    virtual void UnknownVirtualB8();  // placeholder, not used here
    virtual void UnknownVirtualC0();  // placeholder, not used here
    virtual void UnknownVirtualC8();  // placeholder, not used here
    virtual void UnknownVirtualD0();  // placeholder, not used here
    virtual void UnknownVirtualD8();  // placeholder, not used here
    virtual void UnknownVirtualE0();  // placeholder, not used here
    virtual void UnknownVirtualE8();  // placeholder, not used here
    virtual void UnknownVirtualF0();  // placeholder, not used here
    virtual void UnknownVirtualF8();  // placeholder, not used here
    virtual void UnknownVirtual100();  // placeholder, not used here
    virtual void UnknownVirtual108();  // placeholder, not used here
    virtual void UnknownVirtual110();  // placeholder, not used here
    virtual void UnknownVirtual118();  // placeholder, not used here
    virtual void UnknownVirtual120();  // placeholder, not used here
    virtual void UnknownVirtual128();  // placeholder, not used here
    virtual void UnknownVirtual130();  // placeholder, not used here
    virtual void UnknownVirtual138();  // placeholder, not used here
    virtual void UnknownVirtual140();  // placeholder, not used here
    virtual void UnknownVirtual148();  // placeholder, not used here
    virtual void UnknownVirtual150();  // placeholder, not used here
    virtual void UnknownVirtual158();  // placeholder, not used here
    virtual void UnknownVirtual160();  // placeholder, not used here
    virtual void UnknownVirtual168();  // placeholder, not used here
    virtual void UnknownVirtual170();  // placeholder, not used here
    virtual void UnknownVirtual178();  // placeholder, not used here
    virtual void UnknownVirtual180();  // placeholder, not used here
    virtual void UnknownVirtual188();  // placeholder, not used here
    virtual void UnknownVirtual190();  // placeholder, not used here
    virtual void UnknownVirtual198();  // placeholder, not used here
    virtual void UnknownVirtual1A0();  // placeholder, not used here
    virtual void UnknownVirtual1A8();  // placeholder, not used here
    virtual void UnknownVirtual1B0();  // placeholder, not used here
    virtual void UnknownVirtual1B8();  // placeholder, not used here
    virtual void UnknownVirtual1C0();  // placeholder, not used here
    virtual void UnknownVirtual1C8();  // placeholder, not used here
    virtual void UnknownVirtual1D0();  // placeholder, not used here
    virtual void UnknownVirtual1D8();  // placeholder, not used here
    virtual void UnknownVirtual1E0();  // placeholder, not used here
    virtual void UnknownVirtual1E8();  // placeholder, not used here
    virtual void UnknownVirtual1F0();  // placeholder, not used here
    virtual void UnknownVirtual1F8();  // placeholder, not used here
    virtual void UnknownVirtual200();  // placeholder, not used here
    virtual void UnknownVirtual208();  // placeholder, not used here
    virtual void UnknownVirtual210();  // placeholder, not used here
    virtual void UnknownVirtual218();  // placeholder, not used here
    virtual void UnknownVirtual220();  // placeholder, not used here
    virtual void UnknownVirtual228();  // placeholder, not used here
    virtual void UnknownVirtual230();  // placeholder, not used here
    virtual void UnknownVirtual238();  // placeholder, not used here
    virtual void UnknownVirtual240();  // placeholder, not used here
    virtual void UnknownVirtual248();  // placeholder, not used here
    virtual void UnknownVirtual250();  // placeholder, not used here
    virtual void UnknownVirtual258();  // placeholder, not used here
    virtual void UnknownVirtual260();  // placeholder, not used here
    virtual void UnknownVirtual268();  // placeholder, not used here
    virtual void UnknownVirtual270();  // placeholder, not used here
    virtual void UnknownVirtual278();  // placeholder, not used here
    virtual void UnknownVirtual280();  // placeholder, not used here
    virtual void UnknownVirtual288();  // placeholder, not used here
    virtual void UnknownVirtual290();  // placeholder, not used here
    virtual void UnknownVirtual298();  // placeholder, not used here
    virtual void UnknownVirtual2A0();  // placeholder, not used here
    virtual void UnknownVirtual2A8();  // placeholder, not used here
    virtual void UnknownVirtual2B0();  // placeholder, not used here
    virtual void UnknownVirtual2B8();  // placeholder, not used here
    virtual void UnknownVirtual2C0();  // placeholder, not used here
    virtual void UnknownVirtual2C8();  // placeholder, not used here
    virtual void UnknownVirtual2D0();  // placeholder, not used here
    virtual void UnknownVirtual2D8();  // placeholder, not used here
    virtual void UnknownVirtual2E0();  // placeholder, not used here
    virtual void UnknownVirtual2E8();  // placeholder, not used here
    virtual void UnknownVirtual2F0();  // placeholder, not used here
    virtual void UnknownVirtual2F8();  // placeholder, not used here
    virtual void UnknownVirtual300();  // placeholder, not used here
    virtual void UnknownVirtual308();  // placeholder, not used here
    virtual void UnknownVirtual310();  // placeholder, not used here
    virtual void UnknownVirtual318();  // placeholder, not used here
    virtual void UnknownVirtual320();  // placeholder, not used here
    virtual void UnknownVirtual328();  // placeholder, not used here
    virtual void UnknownVirtual330();  // placeholder, not used here
    virtual void UnknownVirtual338();  // placeholder, not used here
    virtual void UnknownVirtual340();  // placeholder, not used here
    virtual int GetCastingType();  // src: reasoned
    virtual void UnknownVirtual350();  // placeholder, not used here
    virtual int GetDelivery();  // src: reasoned
    virtual void UnknownVirtual360();  // placeholder, not used here
    virtual void UnknownVirtual368();  // placeholder, not used here
    virtual void UnknownVirtual370();  // placeholder, not used here
    virtual void UnknownVirtual378();  // placeholder, not used here
    virtual void UnknownVirtual380();  // placeholder, not used here
    virtual void UnknownVirtual388();  // placeholder, not used here
    virtual void UnknownVirtual390();  // placeholder, not used here
    virtual void UnknownVirtual398();  // placeholder, not used here
    virtual void UnknownVirtual3A0();  // placeholder, not used here
    virtual void UnknownVirtual3A8();  // placeholder, not used here
    virtual void UnknownVirtual3B0();  // placeholder, not used here
    virtual void UnknownVirtual3B8();  // placeholder, not used here
    virtual void UnknownVirtual3C0();  // placeholder, not used here
    virtual void UnknownVirtual3C8();  // placeholder, not used here
    virtual void UnknownVirtual3D0();  // placeholder, not used here
    virtual void UnknownVirtual3D8();  // placeholder, not used here
    virtual void UnknownVirtual3E0();  // placeholder, not used here
    virtual void UnknownVirtual3E8();  // placeholder, not used here
    virtual void UnknownVirtual3F0();  // placeholder, not used here
    virtual void UnknownVirtual3F8();  // placeholder, not used here
    virtual Data* GetData();  // src: reasoned
};

class NiAVObject;

class CombatAimController
{
public:
    enum PRIORITY
    {
    };
};

class CombatProjectileAimController : public NiRefObject
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    CombatProjectileAimController(CombatController* apController, BGSProjectile* apProjectile,
                                  const BGSObjectInstance& arInstance, NiAVObject* apNode, float afSpeed,
                                  CombatAimController::PRIORITY aePriority);
    bool CanUpdate() const { return !((uiFlags >> 1) & 1); }
    void SetOwnerID(const TESForm* apForm, unsigned int auiSource) { uiOwnerID = (apForm ? apForm->iFormID << 8 : 0) | auiSource; }
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void Update();  // src: reasoned

    unsigned char pad10[0x20];
    unsigned int uiOwnerID;
    unsigned int uiFlags;
    float fTimerStart;
    float fTimerLength;
    unsigned char pad40[0x74];
    float fAimVariance;
    unsigned char padb8[0x18];
};

class CombatMagicCaster : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void SetAimController(CombatProjectileAimController* apController);  // src: reasoned
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual float GetSpeed();  // src: reasoned
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void UnknownVirtual78();  // placeholder, not used here
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual CombatMagicCaster* CreateMagicCaster();  // src: reasoned
    virtual MagicItem* GetMagicItem();  // src: reasoned

    unsigned char pad08[0x1c];
    int Flags;
    void* Slot;
};

// The magic aim speed multipliers for concentration and fire-and-forget spells, and the current game time.
extern float DAT_143721de8;
extern float DAT_143721dd0;
extern float DAT_145ac7a08;

class CombatBehaviorContextBase;
template <class T, class B>
class CombatBehaviorStaticBlackboardBase
{
};
template <class T>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};
template <class T>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
public:
    static CombatController* GetCombatController() { return DAT_146a8c8f0->pTree->pCombatController; }
};

class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic>
{
public:
    CombatBehaviorContextMagic(CombatInventoryItem* apEquippedItem);

    ActorMagicCaster* pMagicCaster;
    MagicItem* pMagic;
    NiPointer<CombatMagicCaster> spCaster;
    NiPointer<CombatProjectileAimController> spAimController;
};

// src: PC_PDB_2019 0x14115e800
CombatBehaviorContextMagic::CombatBehaviorContextMagic(CombatInventoryItem* apEquippedItem)
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
    pMagic = apEquippedItem->GetMagicItem();
    int eSource = (pMagic->GetData()->iFlags & 0x40000) ? 3 : FUN_140e11730(spattacker, apEquippedItem->Slot);
    pMagicCaster = spattacker->GetMagicCaster(eSource);
    spCaster = apEquippedItem->CreateMagicCaster();
    int eDelivery = pMagic->GetDelivery();
    if (eDelivery == 2 || eDelivery == 3)
    {
        BGSProjectile* pProjectile = eDelivery == 2 ? pMagic->GetAVEffect()->pProjectileBase : 0;
        spAimController = new CombatProjectileAimController(GetCombatController(), pProjectile,
                                                            pMagic, pMagicCaster->GetMagicNode(),
                                                            apEquippedItem->GetSpeed(), (CombatAimController::PRIORITY)4);
        {
            CombatProjectileAimController* pAim = spAimController;
            pAim->SetOwnerID(pMagic, pMagicCaster->GetCastingSource());
        }
        if (!(apEquippedItem->Flags & 0xf))
            spAimController->uiFlags |= 4;
        else
            spAimController->uiFlags &= ~4;
        {
            CombatProjectileAimController* pAim = spAimController;
            if (pMagic->GetCastingType() == 2)
                pAim->uiFlags |= 0x400;
            else
                pAim->uiFlags &= ~0x400;
        }
        spAimController->fAimVariance = pMagic->GetCastingType() == 2 ? DAT_143721de8 : DAT_143721dd0;
        spCaster->SetAimController(spAimController);
        CombatProjectileAimController* pAim = spAimController;
        if (DAT_145ac7a08 - pAim->fTimerStart >= pAim->fTimerLength && pAim->CanUpdate())
            pAim->Update();
    }
}
}   // namespace f4m_14115e800

// @f4 0x14115ec60
namespace f4m_14115ec60 {
class TESForm {
public:
    virtual ~TESForm();

    char pad08[0x20 - 0x08];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long refCount;  // 08
};

class MagicItem;
class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void QuickRelease(MagicItem* spell, TESObjectREFR* target, TESBoundObject* source);
};

class Actor : public TESObjectREFR {
public:
    bool DualCastSpell(TESObjectREFR* target);
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
    operator T*() const { return ptr; }

    T* ptr;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

// An actor known by a cached pointer, or by its handle when nothing is cached.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* ptr, BSPointerHandle<T> handle) : pPtr(ptr), hHandle(ptr ? DAT_1438cce04 : handle) {}

    T* pPtr;                     // 00
    BSPointerHandle<T> hHandle;  // 08
};

// Holds the actor a proxy names for as long as it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy)
    {
        if (proxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(proxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = proxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    NiPointer<T> spPtr;  // 00
    T* pPtr;             // 08
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetActor() const { return CombatHandlePtrProxy<Actor>(pCachedActor, hActor); }

    char pad000[0x68];
    BSPointerHandle<Actor> hActor;   // 68
    BSPointerHandle<Actor> hTarget;  // 6C
    char pad070[0x178 - 0x70];
    Actor* pCachedActor;   // 178
    Actor* pCachedTarget;  // 180
};

class CombatBehaviorController {
public:
    char pad000[0x68];
    CombatController* pCombatController;  // 68
};

class CombatBehaviorThread {
public:
    char pad000[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class MagicItem {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual int GetCastingType() const;  // 348
};

class MagicCaster {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual int GetCastingSource() const;  // B0

    bool CastSpell(MagicItem* spell, TESObjectREFR* target, bool loadCast);

    char pad08[0x30 - 0x08];
    uint32_t state;  // 30
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual CombatHandlePtrProxy<Actor> GetTarget(const CombatController* controller) const;  // 50
    virtual void NotifyStartCast(const CombatController* controller);                        // 58

    long refCount;  // 08
};

class CombatProjectileAimController {
public:
    void StartFiring();
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }

    T* ptr;
};

class CombatBehaviorContextMagic {
public:
    bool CastSpell(bool dualCast) const;

    MagicCaster* pMagicCaster;                                       // 00
    MagicItem* pSpell;                                               // 08
    BSTSmartPointer<CombatMagicCaster> spCombatMagicCaster;          // 10
    BSTSmartPointer<CombatProjectileAimController> spAimController;  // 18
};

// src: PC_PDB_2019 0x14115ec60
bool CombatBehaviorContextMagic::CastSpell(bool dualCast) const
{
    bool result = false;
    if (pMagicCaster->state == 0) {
        CombatHandlePtrProxy<Actor> targetProxy = spCombatMagicCaster->GetTarget(DAT_146a8c8f0->pController->pCombatController);
        CombatHandlePtr<Actor> target(targetProxy);
        if (dualCast) {
            CombatHandlePtr<Actor> actor(DAT_146a8c8f0->pController->pCombatController->GetActor());
            result = actor->DualCastSpell(target);
        } else if (pMagicCaster->GetCastingSource() == 3) {
            CombatHandlePtr<Actor> actor(DAT_146a8c8f0->pController->pCombatController->GetActor());
            actor->QuickRelease(pSpell, target, 0);
            result = true;
        } else {
            result = pMagicCaster->CastSpell(pSpell, target, false);
            if (result && pSpell->GetCastingType() == 2) {
                spCombatMagicCaster->NotifyStartCast(DAT_146a8c8f0->pController->pCombatController);
                if (spAimController) {
                    spAimController->StartFiring();
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14115ec60
