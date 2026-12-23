#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

class Actor;
class TESPackage;
class BGSPackageDataList;
class IAIWorldLocation;
struct AITargetContext {
    Actor *pActor; TESPackage *pPackage;
    AITargetContext(Actor *actor, TESPackage *package) : pActor(actor), pPackage(package) {}
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

template <class H>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
        Interface::GetSmartPointer(aHandle, *this);
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0 - 0x30];
    TESForm *pBaseObject;
    ObjectHandle FUN_140411410();
};
struct BGSEquipIndex { unsigned index; };
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
struct BGSObjectInstance {
    TESForm *pObject;
    TBO_InstanceData *instanceData;
    BGSObjectInstance(TESForm *, TBO_InstanceData *);
    ~BGSObjectInstance() {
        TBO_InstanceData *data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount)) delete data;
    }
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
    BGSObjectInstanceT() : BGSObjectInstance(0,0) {}
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - 0xe8];
    void *pCurrentProcess;
    BGSEquipIndex FUN_140dffdd0(const BGSObjectInstanceT<TESObjectWEAP> &) const;
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex) const;
};
struct PackageTarget {
    int FUN_140729520() const;
    ObjectHandle FUN_1407293f0(AITargetContext &) const;
    ObjectHandle FUN_14072a210() const;
    int FUN_140729550() const;
    TESForm *FUN_140729530() const;
};
class IAITarget {
public:
    virtual ~IAITarget();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual ObjectHandle GetTargetHandle(AITargetContext &) const;
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual bool HasNextTarget() const;
    virtual void AdvanceTarget();
};
struct IPackageData { virtual ~IPackageData(); unsigned flags; PackageTarget *target; };
struct BGSPackageDataTarget : IAITarget, IPackageData {};
struct BGSProcedureUseWeaponExecState {
    void *vtable, *sink;
    const IAIWorldLocation *pLocation, *pTargetLocation;
    void *pTravelExecState;
    TESForm *pWeaponObject;
    int uiWeaponType;
    ObjectHandle actorHandle, attackTarget;
};
struct PackageContext { Actor *pActor; TESPackage *pPackage; BGSPackageDataList *pData; };
class BGSProcessContext {
public:
    PackageContext *pPackageContext;
    BGSProcedureUseWeaponExecState *pExecState;
};
class BGSProcedureBase {
public:
    virtual ~BGSProcedureBase();
    struct ParameterArray {
        IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const;
    } Parameters;
    void *FUN_1406c0780(BGSProcessContext &,unsigned,const IAIWorldLocation *&) const;
};
class BGSProcedureUseWeapon : public BGSProcedureBase {
public:
    virtual void InitExecState(BGSProcessContext &arContext) const;
};


extern int FUN_14071e420(TESForm *);

// src: PC_PDB_2019 0x14070ede0
void BGSProcedureUseWeapon::InitExecState(BGSProcessContext &arContext) const {
    Actor *actor = arContext.pPackageContext->pActor;
    if (!actor->pCurrentProcess) return;
    BGSProcedureUseWeaponExecState &state = *arContext.pExecState;
    if (state.pWeaponObject || state.uiWeaponType) return;
    BGSPackageDataList &data = *arContext.pPackageContext->pData;
    FUN_1406c0780(arContext, 0, state.pLocation);
    AITargetContext targContext(actor, arContext.pPackageContext->pPackage);
    IAITarget *targets = static_cast<BGSPackageDataTarget *>(Parameters.FUN_1406c09e0(2, data));
    state.actorHandle = actor->FUN_140411410();
    state.attackTarget = targets->GetTargetHandle(targContext);
    NiPointer<TESObjectREFR> spattackTarget;
    RefManager::GetSmartPointer(state.attackTarget, spattackTarget);
    while (!spattackTarget && targets->HasNextTarget()) {
        targets->AdvanceTarget();
        state.attackTarget = targets->GetTargetHandle(targContext);
        RefManager::GetSmartPointer(state.attackTarget, spattackTarget);
    }
    if (!state.pWeaponObject && !state.uiWeaponType) {
        TESForm *weapon = 0;
        PackageTarget *target = Parameters.FUN_1406c09e0(1, data)->target;
        switch (target->FUN_140729520()) {
        case 1:
        {
            TESForm *form = target->FUN_140729530();
            if (form && form->IsBoundObject()) weapon = form;
            break;
        }
        case 2:
            state.pWeaponObject = 0;
            state.uiWeaponType = target->FUN_140729550();
            break;
        case 6: {
            BSPointerHandleSmartPointer<RefManager> spweaponRef(target->FUN_14072a210());
            if (spweaponRef) {
                BGSEquipIndex weaponEquipIndex = actor->FUN_140dffdd0(BGSObjectInstanceT<TESObjectWEAP>());
                weapon = actor->FUN_140dffd00(weaponEquipIndex).pObject;
            }
            break;
        }
        default: {
            AITargetContext targetContext(actor, arContext.pPackageContext->pPackage);
            BSPointerHandleSmartPointer<RefManager> spweaponRef(target->FUN_1407293f0(targetContext));
            if (spweaponRef) weapon = spweaponRef->pBaseObject;
        }
        }
        if (weapon) {
            state.pWeaponObject = weapon;
            state.uiWeaponType = FUN_14071e420(weapon);
        }
        if (!state.pWeaponObject && !state.uiWeaponType) state.uiWeaponType = 18;
    }
}
