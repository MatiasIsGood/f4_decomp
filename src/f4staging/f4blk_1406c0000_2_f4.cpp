// src/f4staging/f4blk_1406c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1406c2130
namespace f4m_1406c2130 {
extern BSFixedString DAT_145a030b8;

class TESBoundObject;
class PackageTarget;
class BGSProcessParams;
class IProcedureTreeExecState;
class IAIWorldLocation;
class IAITarget;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject refObj;
};

template <int I1, int I2>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_handle(0) {}
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    Handle m_handle;
};

bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESObjectREFR*& arOut) throw();

inline bool GetTargetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESObjectREFR*& arOut)
{
    arOut = 0;
    return FUN_14000ac90(arHandle, arOut);
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObj) : m_pObject(apObj) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        T* result = 0;
        FUN_14000ac90(arHandle, result);
        m_pObject = result;
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->refObj.IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->refObj.DecRefCount();
    }
    T* m_pObject;
};

class BGSProcessParams
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState)
        : rParams(arParams)
        , rExecState(arExecState)
        , bNodeDone(false)
        , bNodeSucceeded(false)
        , bSuccessCompletesPackage(false)
    {}

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
public:
    void Init(IAITarget* apTarget, int aiActivationType, TESBoundObject* apObject, const IAIWorldLocation* apLocation, bool abFlag) throw();
    void Process(BGSProcessContext& arContext) throw();
};

class AITargetContext
{
public:
    AITargetContext(void* ap0, void* ap1) : unk00(ap0), unk08(ap1) {}
    void* unk00;
    void* unk08;
};

class AILocationContext
{
public:
    AILocationContext(void* ap0, void* ap1, void* ap2) : unk00(ap0), unk08(ap1), unk10(ap2) {}
    void* unk00;
    void* unk08;
    void* unk10;
};

class IAITarget
{
public:
    virtual ~IAITarget();
    virtual const IAIWorldLocation* ResolveLocation(const AILocationContext& arContext) throw();
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    uint64_t unk08;
    uint64_t unk10;
    TESBoundObject* pBoundObject;
    BGSProcedureActivateExecState* pActivateState;
    IAITarget target;
    uint64_t unk30;
    uint64_t unk38;
    PackageTarget* pPackageTarget;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext& arContext) const throw();
};

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* Create() throw();
};

void FUN_141b10830(uint32_t& arCRC, BSFixedString aKey, uint32_t aInit) throw();

template <class Key, class Value, int Size>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key key;
        Value* creator;
        Entry* next;
    };

    inline Entry* FindEntry(uint32_t aCRC, const Key& aKey)
    {
        if (!buckets)
            return 0;
        Entry* entry = &buckets[aCRC & (size - 1)];
        Entry* found = 0;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key.pData == aKey.pData)
                    found = entry;
                else
                    entry = entry->next;
            } while (!found && entry && entry != sentinel);
        }
        return found;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint64_t unk10;
    Entry* sentinel;
    uint8_t buffer[0x1800];
    Entry* buckets;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256> FactoryManager_ExecState;

class BGSPackageDataBase1
{
public:
    virtual ~BGSPackageDataBase1();
};

class BGSPackageDataBase2
{
public:
    virtual ~BGSPackageDataBase2();
};

class BGSPackageDataActivate : public BGSPackageDataBase1, public BGSPackageDataBase2
{
public:
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual int GetType() throw();
};

BGSPackageDataBase2* FUN_1406c09e0(const void* apParams, uint32_t aIndex, void* apExtra) throw();

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    struct ParameterArray
    {
        void* GetParam(uint32_t aIndex, void* apExtra) const throw();
        uint8_t data[0x30];
    } parameterArray;
};

inline void* BGSProcedureBase::ParameterArray::GetParam(uint32_t aIndex, void* apExtra) const throw()
{
    return FUN_1406c09e0(this, aIndex, apExtra);
}

class BGSProcedureAcquire : public BGSProcedureBase
{
protected:
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcedureComplete(BGSProcessContext& arContext, bool abSucceeded) const;
};

FactoryManager_ExecState& FUN_1406bf130() throw();

// src: PC_PDB_2019 0x1406c2130
void BGSProcedureAcquire::SubProcessActivate(BGSProcessContext& arContext) const
{
    void* pActor = arContext.rParams.unk00;
    BGSProcedureAcquireExecState* activateContext = static_cast<BGSProcedureAcquireExecState*>(&arContext.rExecState);
    if (!activateContext->pActivateState)
    {
        AITargetContext targetCtx(pActor, arContext.rParams.unk08);
        TESObjectREFR* pRef;
        GetTargetRef(activateContext->pPackageTarget->GetRef(targetCtx), pRef);
        NiPointer<TESObjectREFR> sptargetRef(pRef);
        if (!sptargetRef.m_pObject)
            return;

        AILocationContext locContext(pActor, arContext.rParams.unk10, arContext.rParams.unk08);
        const IAIWorldLocation* pLocation = activateContext->target.ResolveLocation(locContext);

        BGSProcedureActivateExecState* pNewState = 0;
        FactoryManager_ExecState& manager = FUN_1406bf130();
        uint32_t crc;
        FUN_141b10830(crc, DAT_145a030b8, 0);
        FactoryManager_ExecState::Entry* found = manager.FindEntry(crc, DAT_145a030b8);
        if (found && found->creator)
            pNewState = static_cast<BGSProcedureActivateExecState*>(found->creator->Create());
        activateContext->pActivateState = pNewState;

        BGSPackageDataActivate* pData = static_cast<BGSPackageDataActivate*>(static_cast<BGSPackageDataBase2*>(parameterArray.GetParam(0, arContext.rParams.unk10)));
        activateContext->pActivateState->Init(&activateContext->target, pData->GetType(), activateContext->pBoundObject, pLocation, false);
    }

    BGSProcessContext targContext(arContext.rParams, *activateContext->pActivateState);
    activateContext->pActivateState->Process(targContext);
    if (targContext.bNodeDone)
        SubProcedureComplete(arContext, targContext.bNodeSucceeded);
}
}   // namespace f4m_1406c2130
