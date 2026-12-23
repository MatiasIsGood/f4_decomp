// src/f4staging/f4blk_140890000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14089c030
namespace f4m_14089c030 {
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

class CombatBehaviorContextThrow : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextThrow() : pUnk00(0), kObject(0, 0), uiUnk18(0xFFFFFFFF), fUnk1c(-3.402823466e+38F) {}

    static uint32_t GetStackSize() { return ((GetBlackboardSize() + 3) & ~3u) + sizeof(CombatBehaviorContextThrow); }

    void LoadGame(BGSLoadFormBuffer* apBuffer);

    void* pUnk00;
    BGSObjectInstance kObject;
    uint32_t uiUnk18;
    float fUnk1c;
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

// src: PC_PDB_2019 0x14089c030
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>;
}   // namespace f4m_14089c030
