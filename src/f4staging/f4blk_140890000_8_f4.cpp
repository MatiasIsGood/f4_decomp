// src/f4staging/f4blk_140890000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x140898720
namespace f4m_140898720 {
class TESForm;
class TBO_InstanceData;
class BGSLoadFormBuffer;

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}

        template <class T> T* Get() const { return pStack ? (T*)(pStack->pDataBuffer + uiOffset) : 0; }

        CombatBehaviorStack* pStack;
        uint32_t uiOffset;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> ObjectPtr Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        new (pDataBuffer + kResult.uiOffset) T();
        return kResult;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        T* p = kResult.Get<T>();
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    ObjectPtr ContextPtr; // +0x128
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboardMemberArray
{
public:
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
    CombatStaticBlackboard();

    static uint32_t GetBlackboardSize() { return BSTSingletonImplicit<CombatStaticBlackboardMemberArray<B> >::QInstance().uiSize; }
};

struct SingletonArray_140898ec0
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_140898ec0* GetSingletonArray_140898ec0();

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};

class TESObjectWEAP;
class CombatProjectileAimController;

struct AITimer
{
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) {}
    float fStart;
    float fEnd;
};

struct BGSEquipIndex
{
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}
    uint32_t uiIndex;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    T* pPtr;
};

class CombatBehaviorContextGun : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextGun() : pCurrentAimController(0) {}

    static uint32_t GetStackSize() { return ((GetSingletonArray_140898ec0()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextGun); }

    void LoadGame(BGSLoadFormBuffer* apBuffer);

    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    BSTSmartPointer<CombatProjectileAimController> spAimController;
    BSTSmartPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    CombatBehaviorStack::ObjectPtr kObject = apThread->Stack.Allocate<T>();
    kObject.Get<T>()->LoadGame(apBuffer);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
}

// src: PC_PDB_2019 0x140898720
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>;
}   // namespace f4m_140898720

// @f4 0x140898a90
namespace f4m_140898a90 {
// addr: 0x140898a90
// src: public symbol name, PC_PDB_2019 0x140898a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::LoadGame

class BGSLoadGameBuffer_140898a90;
class CombatBehaviorStack_140898a90;

class CombatObject_140898a90
{
public:
    virtual ~CombatObject_140898a90();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        long lDecremented = _InterlockedDecrement(&refCount);
        if (lDecremented == 0)
            DeleteThis();
    }

    long refCount;
};

// CombatBehaviorStack::CheckBuffer
void FUN_14086c050(CombatBehaviorStack_140898a90* apStack, uint32_t auiSize);
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::CombatBehaviorEventSink
void FUN_140895100(void* apSink);
// CombatObjectT<CombatObject,...>::Load
CombatObject_140898a90* FUN_14108b190(BGSLoadGameBuffer_140898a90* apBuffer);
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_140898a90* apBuffer, void* apData, uint32_t auiSize, uint32_t auiElementSize);

class CombatObjectPointer_140898a90
{
public:
    CombatObjectPointer_140898a90() : pObject(0) {}

    CombatObjectPointer_140898a90& operator=(CombatObject_140898a90* apObject)
    {
        CombatObject_140898a90* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    CombatObject_140898a90* pObject;
};

struct NiPoint3_140898a90
{
    float x;
    float y;
    float z;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class CombatBehaviorEventSink_140898a90
{
public:
    CombatBehaviorEventSink_140898a90() { FUN_140895100(this); }

    uint8_t unk00;
};

class CombatBehaviorGunReloadBehindCover_140898a90
{
public:
    CombatBehaviorGunReloadBehindCover_140898a90()
    {
        kPosition.x = DAT_145c08da0;
        kPosition.y = DAT_145c08da4;
        kPosition.z = DAT_145c08da8;
    }

    uint8_t unk00;
    CombatBehaviorEventSink_140898a90 kEventSink;
    CombatObjectPointer_140898a90 spTarget;
    NiPoint3_140898a90 kPosition;
    uint32_t unk1c;
};

class CombatBehaviorStack_140898a90
{
public:
    char* Allocate(uint32_t auiSize)
    {
        uint32_t uiNewSize = uiSize + auiSize;
        FUN_14086c050(this, uiNewSize);
        uint32_t uiOffset = uiSize;
        uiSize = uiNewSize;
        return pBuffer + uiOffset;
    }

    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

class CombatBehaviorThread_140898a90
{
public:
    CombatBehaviorStack_140898a90 kStack;
    uint8_t unk10[0x110];
    uint32_t uiCurrent;
};

class CombatBehaviorTreeNodeObjectBase_140898a90
{
public:
    void FUN_140898a90(CombatBehaviorThread_140898a90* apThread, BGSLoadGameBuffer_140898a90* apLoadGameBuffer);
};

// Pushes a fresh node object onto the thread stack, then restores its target and position from the save.
void CombatBehaviorTreeNodeObjectBase_140898a90::FUN_140898a90(CombatBehaviorThread_140898a90* apThread, BGSLoadGameBuffer_140898a90* apLoadGameBuffer)
{
    new (apThread->kStack.Allocate(sizeof(CombatBehaviorGunReloadBehindCover_140898a90))) CombatBehaviorGunReloadBehindCover_140898a90;
    CombatBehaviorGunReloadBehindCover_140898a90* pData = reinterpret_cast<CombatBehaviorGunReloadBehindCover_140898a90*>(apThread->kStack.pBuffer + apThread->uiCurrent);
    pData->spTarget = FUN_14108b190(apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &pData->kPosition, sizeof(NiPoint3_140898a90), sizeof(float));
}
}   // namespace f4m_140898a90
