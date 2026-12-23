// src/f4staging/f4blk_141190000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1411951a0
namespace f4m_1411951a0 {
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
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_141195790 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_141195790* GetSingletonArray_141195790();
class CombatBehaviorContextRangedMovement : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatObject> spObj;
    __forceinline CombatBehaviorContextRangedMovement() : spObj() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    }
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

// src: PC_PDB_2019 0x1411951a0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_141195790()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextRangedMovement();
    reinterpret_cast<CombatBehaviorContextRangedMovement*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1411951a0

// @f4 0x141195320
namespace f4m_141195320 {
struct CombatBehaviorStack;
void FUN_14086c050(CombatBehaviorStack* stack, uint32_t size);

// A timer with two thresholds that start unset.
struct BehaviorTimer {
    BehaviorTimer(float duration) {
        FUN_1410c5060(this, duration);
        first = -3.402823466e+38F;
        second = -3.402823466e+38F;
    }
    static void FUN_1410c5060(BehaviorTimer* timer, float duration);

    uint64_t unk00;
    float first;
    float second;
};

// The byte stack combat behavior nodes keep their state on.
struct CombatBehaviorStack {
    char* data;
    uint32_t capacity;
    uint32_t top;
};

inline uint32_t& FrameOffset(CombatBehaviorStack* stack) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(stack) + 0x120);
}

struct BehaviorFrame;
void FUN_1410c50e0(BehaviorFrame* frame, void* context);
void FUN_140e8f110(void* state, void* context);

extern float DAT_142c5fdb0;

// Pushes a fresh 16-byte timer onto the stack, then starts the current frame with context.
void FUN_141195320(void* node, CombatBehaviorStack* stack, void* context) {
    uint32_t newTop = stack->top + 0x10;
    FUN_14086c050(stack, newTop);
    uint32_t offset = stack->top;
    stack->top = newTop;
    void* memory = stack->data + offset;
    if (memory) {
        new (memory) BehaviorTimer(DAT_142c5fdb0);
    }
    BehaviorFrame* frame = reinterpret_cast<BehaviorFrame*>(stack->data + FrameOffset(stack));
    FUN_1410c50e0(frame, context);
    FUN_140e8f110(reinterpret_cast<char*>(frame) + 8, context);
}
}   // namespace f4m_141195320
