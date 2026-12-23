// src/f4staging/f4blk_1410f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410f2100
namespace f4m_1410f2100 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f060(NiObject* object, void* arg);

void FUN_1410f2100(NiObject* object, void* arg)
{
    FUN_140e8f060(object, arg);
    FUN_140e8f060(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2100

// @f4 0x1410f2140
namespace f4m_1410f2140 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f110(NiObject* object, void* arg);

void FUN_1410f2140(NiObject* object, void* arg)
{
    FUN_140e8f110(object, arg);
    FUN_140e8f110(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2140

// @f4 0x1410f2510
namespace f4m_1410f2510 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f060(NiObject* object, void* arg);

void FUN_1410f2510(NiObject* object, void* arg)
{
    FUN_140e8f060(object, arg);
    FUN_140e8f060(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2510

// @f4 0x1410f2550
namespace f4m_1410f2550 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f110(NiObject* object, void* arg);

void FUN_1410f2550(NiObject* object, void* arg)
{
    FUN_140e8f110(object, arg);
    FUN_140e8f110(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1410f2550

// @f4 0x1410f2bc0
namespace f4m_1410f2bc0 {
extern "C" void FUN_140e8f060(void* self, void* arg);

extern "C" void FUN_1410f2bc0(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140e8f060(p, arg);
    FUN_140e8f060(p + 8, arg);
    FUN_140e8f060(p + 0x10, arg);
}
}   // namespace f4m_1410f2bc0

// @f4 0x1410f2c00
namespace f4m_1410f2c00 {
extern "C" void FUN_140e8f110(void* self, void* arg);

extern "C" void FUN_1410f2c00(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140e8f110(p, arg);
    FUN_140e8f110(p + 8, arg);
    FUN_140e8f110(p + 0x10, arg);
}
}   // namespace f4m_1410f2c00

// @f4 0x1410f2e50
namespace f4m_1410f2e50 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
class CombatBehaviorTreeNode;
class HandleManager;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    uint32_t GetAttackState() const { return (uiActorStateFlags >> 25) & 7; }

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
    char pad30[0x130 - 0x30];
    uint32_t uiActorStateFlags;     // 0x130 (ActorState)
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle DAT_1438cce04;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource_1410f2e50
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource_1410f2e50(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? DAT_1438cce04 : ahActor) {}
};

struct CombatActorResolver_1410f2e50
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource_1410f2e50& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1410f2e50
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard_1410f2e50
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    StackFrameArray_1410f2e50 StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard_1410f2e50* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorBash
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1410f2e50
void CombatBehaviorBash::Update()
{
    CombatController* controller = DAT_146a8c8f0->pBlackboard->pCombatController;
    CombatActorSource_1410f2e50 source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver_1410f2e50 spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    if (attacker->GetAttackState() == 0)
        DAT_146a8c8f0->Ascend();
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace f4m_1410f2e50
