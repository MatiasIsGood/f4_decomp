// src/f4staging/f4blk_1410d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1410d28f0
namespace f4m_1410d28f0 {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject_14070dfe0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    BSHandleRefObject_14070dfe0 handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            BSHandleRefObject_14070dfe0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool FUN_14000ab60(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int FUN_1410d2310(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int FUN_1410d28f0(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    FUN_14000ab60(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return FUN_1410d2310(apThis->pOwner, spref.m_pObject);
    }
    return 1;
}
}   // namespace f4m_1410d28f0

// @f4 0x1410d2cd0
namespace f4m_1410d2cd0 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPathRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

class CombatPath : public CombatPathRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& aPtr)
    {
        T* pObject = aPtr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* m_pObject;
};

class CombatBehaviorContextAcquireObject
{
public:
    NiPointer<CombatPath> GetPath();
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (DAT_146a8c8f0->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

// src: PC_PDB_2019 0x1410d2cd0
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>::operator NiPointer<CombatPath>() const;
}   // namespace f4m_1410d2cd0

// @f4 0x1410d2d60
namespace f4m_1410d2d60 {
class TESForm;

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;  // +00
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;  // +00
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

// Only the layout is known; the member names and the grouping of the floats are guesses.
class CombatAcquireObject
{
public:
    uint32_t uiUnknown00;        // meaning unknown
    BGSObjectInstance kObject;   // +08
    float fUnknown18;            // meaning unknown
    float fUnknown1C;            // meaning unknown
    NiPoint3 kUnknown20;         // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// Capacity at +0, its top bit set while the elements use the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        const T* pData = (this->uiCapacity & 0x80000000) ? (const T*)this->kData.cLocalBuffer : (const T*)this->kData.pHeapBuffer;
        return pData[auiIndex];
    }
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

class CombatBehaviorTreeNode;

class CombatBehaviorStack
{
public:
    char* pBuffer;        // name inferred
    unsigned uiCapacity;  // name inferred
    unsigned uiUsed;      // name inferred
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
        }

        CombatBehaviorThread* pThread;  // name inferred
        uint32_t uiStackPosition;        // name inferred
    };

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;

    template <class T>
    T* GetCurrentContext() const
    {
        ObjectPtr kPtr = ContextPtr;
        return kPtr.Get<T>();
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the behavior thread that runs on this thread

template <class Context, class Func>
class CombatBehaviorMemberFunc;

template <class Context, class R>
class CombatBehaviorMemberFunc<Context, const R& (Context::*)() const>
{
public:
    typedef const R& (Context::*Func)() const;

    R operator()() const
    {
        return (DAT_146a8c8f0->GetCurrentContext<Context>()->*pFunc)();
    }

    Func pFunc;  // +00
};

template <class Expr>
class CombatBehaviorExpression
{
public:
    template <class T>
    operator T() const
    {
        return T(kExpr());
    }

    Expr kExpr;  // +00
};

class CombatBehaviorContextAcquireObject
{
};

// src: PC_PDB_2019 0x1410d2d60
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const> >::operator CombatAcquireObject() const;
}   // namespace f4m_1410d2d60
