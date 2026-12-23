// src/f4staging/f4blk_140010000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140015080
namespace f4m_140015080 {
class Actor;
class TESPackage;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    void* formVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint32_t uiInGameFormFlags;
    uint8_t ucFormType;
    BSHandleRefObject handleRef;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }

    static TESObjectREFR* FromHandleRef(BSHandleRefObject* apObject)
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(apObject) - 0x20);
    }
};

template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }

    operator T*() const { return m_pObject; }
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(0) {}
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the global handle table: age and in-use bits plus the object's handle-reference base.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
{
    const uint32_t uiValue = arHandle.m_uiHandle;
    if (uiValue == 0)
    {
        arSmartPointer = 0;
        return false;
    }

    const uint32_t uiIndex = uiValue & 0x1fffff;
    const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
    arSmartPointer = rEntry.pObject ? T::FromHandleRef(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiValue & 0x3e00000) &&
        (static_cast<uint32_t>(arSmartPointer.m_pObject->handleRef.m_uiRefCount) >> 11) == uiIndex)
    {
        return true;
    }
    arSmartPointer = 0;
    return false;
}

extern TESObjectREFR* DAT_145aa4388;

struct BGSProcessParams
{
    Actor* pActor;
    TESPackage* pPackage;
    void* pPackageData;
};

class IProcedureTreeExecState
{
public:
    uint8_t execStateData[0xf8];
    NiPointer<TESObjectREFR> spLeader;
};

struct BGSProcessContext
{
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct PackageTargetContext
{
    Actor* pActor;
    TESPackage* pPackage;

    PackageTargetContext(Actor* apActor, TESPackage* apPackage) : pActor(apActor), pPackage(apPackage) {}
};

class BGSPackageDataBase
{
public:
    virtual ~BGSPackageDataBase();
};

class BGSPackageDataTarget
{
public:
    virtual ~BGSPackageDataTarget();
};

class BGSPackageDataTargetSelector : public BGSPackageDataTarget, public BGSPackageDataBase
{
public:
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual ObjectRefHandle GetTargetHandle(const PackageTargetContext& arContext) const;
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual bool HasNextTarget() const;
    virtual void NextTarget() const;
};

class BGSProcedureParameterArray
{
public:
    void* pData;
};

// BGSProcedureBase::ParameterArray::GetParam
BGSPackageDataBase* FUN_1406c09e0(const BGSProcedureParameterArray* apArray, uint32_t auiIndex, void* apPackageData);

class BGSProcedureRange
{
public:
    void* vtable;
    BGSProcedureParameterArray kParams;

    void UpdateLeader(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140015080
void BGSProcedureRange::UpdateLeader(BGSProcessContext& arContext) const
{
    NiPointer<TESObjectREFR> spleaderRef;
    Actor* pActor = arContext.rParams.pActor;
    BGSPackageDataTargetSelector* pSelector =
        static_cast<BGSPackageDataTargetSelector*>(FUN_1406c09e0(&kParams, 11, arContext.rParams.pPackageData));
    if (pSelector)
    {
        PackageTargetContext targContext(pActor, arContext.rParams.pPackage);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pSelector->GetTargetHandle(targContext), spleaderRef);
        while (!spleaderRef && pSelector->HasNextTarget())
        {
            pSelector->NextTarget();
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pSelector->GetTargetHandle(targContext), spleaderRef);
        }
    }
    else
    {
        spleaderRef = DAT_145aa4388;
    }
    arContext.rExecState.spLeader = spleaderRef;
}
}   // namespace f4m_140015080
