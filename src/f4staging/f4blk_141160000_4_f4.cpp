// src/f4staging/f4blk_141160000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141164030
namespace f4m_141164030 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;

class CombatBehaviorContextBase {};

template <class DerivedT, class BaseT>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboardMemberArray {
public:
    uint64_t aBase[3];
    uint32_t uiDataSize;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_141164350 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_141164350* GetSingletonArray_141164350();
class CombatBehaviorContextMagic : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase> > {
public:
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    __forceinline CombatBehaviorContextMagic() : u10(0), u18(0) {}
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x141164030
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_141164350()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x1d) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextMagic();
    reinterpret_cast<CombatBehaviorContextMagic*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_141164030

// @f4 0x141164d70
namespace f4m_141164d70 {
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }

    T* m_pObject;
};

class TESForm;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance
{
public:
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = pInstanceData;
        if (data)
        {
            long count = _InterlockedDecrement(&data->uiRefCount);
            if (count == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

struct CombatAttackData
{
    uint32_t unk00[4];
};

template <class T>
class CombatAttackDataArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~CombatAttackDataArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class CombatBehaviorContextBase;
class CombatMeleeAimController;

// Per-context member handler: tears down one blackboard member at its offset in the context.
class CombatBehaviorStaticBlackboardMember
{
public:
    virtual ~CombatBehaviorStaticBlackboardMember();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* apMember);

    void* pName;
    uint32_t uiOffset;
};

template <class T, class Base>
class CombatBehaviorStaticBlackboardBase
{
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    CombatBehaviorStaticBlackboardMember** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >& members =
            BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance();
        if (members.uiSize)
        {
            for (uint32_t i = 0; i < members.uiSize; ++i)
            {
                CombatBehaviorStaticBlackboardMember* member = members.pData[i];
                member->Destroy(reinterpret_cast<char*>(this) + member->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
    enum ATTACK_TYPE
    {
        ATTACK_NONE = 0
    };

    ~CombatBehaviorContextMelee();

    CombatAttackDataArray<CombatAttackData> AttackDataArray;
    CombatAttackDataArray<CombatAttackData> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    uint32_t EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
};

class CombatMeleeAimController : public NiRefObject
{
};

// src: PC_PDB_2019 0x141164d70
CombatBehaviorContextMelee::~CombatBehaviorContextMelee()
{
}
}   // namespace f4m_141164d70
