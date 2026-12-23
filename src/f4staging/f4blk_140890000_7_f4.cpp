// src/f4staging/f4blk_140890000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <new>

// @f4 0x1408970e0
namespace f4m_1408970e0 {
class TESForm;
class TBO_InstanceData;
class CombatAimController;
class CombatBehaviorTreeNode;
class CombatBehaviorContextBase;
class CombatBehaviorContextGun;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);

private:
    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

template <class Blackboard>
class CombatStaticBlackboardMemberArray
{
public:
    struct MemberList : BSTArrayHeapAllocator, BSTArrayBase {} Members;
    unsigned int uiMemberDataSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Blackboard>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase> GunBlackboard;

struct ControllerRefs
{
    void Reset()
    {
        pPrimary = nullptr;
        pAlternate = nullptr;
    }

    CombatAimController* pPrimary;
    CombatAimController* pAlternate;
};

class CombatBehaviorContextBase : public CombatStaticBlackboard<GunBlackboard>
{
protected:
    CombatBehaviorContextBase();

    float fAimUpdateTime;
    float fAimUpdateInterval;
    float fGunStateUpdateTime;
    float fGunStateUpdateInterval;
    ControllerRefs Controllers;
};

inline CombatBehaviorContextBase::CombatBehaviorContextBase()
{
    // Q14: Initialize both controller references between the timer pairs.
    fAimUpdateTime = -FLT_MAX;
    fAimUpdateInterval = -FLT_MAX;
    Controllers.Reset();
    fGunStateUpdateTime = -FLT_MAX;
    fGunStateUpdateInterval = -FLT_MAX;
}

struct GunWeaponState
{
    GunWeaponState() : pActiveAimController(nullptr), Weapon(nullptr, nullptr), uiEquipIndex(UINT32_MAX)
    {
    }

    CombatAimController* pActiveAimController;
    BGSObjectInstance Weapon;
    unsigned int uiEquipIndex;
};

class CombatBehaviorContextGun : public CombatBehaviorContextBase
{
public:
    CombatBehaviorContextGun();
    void Update();

private:
    GunWeaponState WeaponState;
};

inline CombatBehaviorContextGun::CombatBehaviorContextGun()
{
}

class CombatBehaviorStack
{
public:
    void CheckBuffer(unsigned int auiSize);

    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

template <class T, size_t Count>
class BSTSmallArray
{
public:
    unsigned int uiCapacity;
    union
    {
        T* pHeap;
        __declspec(align(8)) unsigned char InlineStorage[sizeof(T) * Count];
    };
    BSTArrayBase Base;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiStackFrame)
            : pThread(apThread), uiStackFrame(auiStackFrame)
        {
        }

        CombatBehaviorThread* pThread;
        unsigned int uiStackFrame;
    };

    enum STATUS { kStopTraversal = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
};

template <class Context>
class CombatBehaviorTreeCreateContextNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1408970e0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Enter(CombatBehaviorThread* apThread) const
{
    typedef CombatStaticBlackboardMemberArray<GunBlackboard> Members;
    const unsigned int memberSize = BSTSingletonImplicit<Members>::QInstance().uiMemberDataSize;
    const unsigned int alignedMemberSize = (memberSize + 3) & ~3u;
    const unsigned int contextSize = (sizeof(CombatBehaviorContextGun) + alignedMemberSize) & ~3u;

    CombatBehaviorStack& stack = apThread->Stack;
    unsigned int end = stack.uiSize + contextSize;
    stack.CheckBuffer(end);
    const unsigned int contextOffset = stack.uiSize;
    stack.uiSize = end;
    new (stack.pBuffer + contextOffset) CombatBehaviorContextGun;

    end = stack.uiSize + sizeof(CombatBehaviorThread::ObjectPtr);
    stack.CheckBuffer(end);
    unsigned char* previous = stack.pBuffer + stack.uiSize;
    stack.uiSize = end;
    memcpy(previous, &apThread->ContextPtr, sizeof(apThread->ContextPtr));
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->StackFrameArray.Base.size - 1);

    reinterpret_cast<CombatBehaviorContextGun*>(stack.pBuffer + contextOffset)->Update();
    if (apThread->eStatus != CombatBehaviorThread::kStopTraversal)
        apThread->Descend(0);
}
}   // namespace f4m_1408970e0
