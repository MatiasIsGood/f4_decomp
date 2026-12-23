// src/f4staging/f4blk_1411d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x1411d87b0
namespace f4m_1411d87b0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
// src: RTTI (class key)
class CombatBehaviorContextMagic;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMagic...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_141164350();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_141164350(); }
};

// The context CombatBehaviorContextUsePotion behaviors run in.  src: RTTI (name); layout src: reasoned (40 bytes)
class CombatBehaviorContextUsePotion {
public:
    CombatBehaviorContextUsePotion() { FUN_14115e7d0(); }

    // CombatBehaviorContextMagic::CombatBehaviorContextMagic(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextUsePotion* FUN_14115e7d0();

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[40];
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->FUN_1410c7c40(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextUsePotion) + 3) & ~3u);
    thread->stack.FUN_14086c050(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextUsePotion();
    EnterContext(thread, object);
}
}   // namespace f4m_1411d87b0

// @f4 0x1411d8b40
namespace f4m_1411d8b40 {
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
class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};
class AlchemyItem : public TESForm {};
class CombatBehaviorContextMagic {
public:
    uint64_t aMagic[4];
    CombatBehaviorContextMagic();
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};
class CombatBehaviorContextUsePotion : public CombatBehaviorContextMagic {
public:
    AlchemyItem* pPotion;
    __forceinline CombatBehaviorContextUsePotion() : CombatBehaviorContextMagic() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatBehaviorContextMagic::LoadGame(apBuffer);
        uint32_t uiFormID = 0;
        apBuffer->LoadFormID(uiFormID);
        pPotion = dynamic_cast<AlchemyItem*>(TESForm::GetFormByNumericID(uiFormID));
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

// src: PC_PDB_2019 0x1411d8b40
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_141164350()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x25) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextUsePotion();
    reinterpret_cast<CombatBehaviorContextUsePotion*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1411d8b40

// @f4 0x1411d8ee0
namespace f4m_1411d8ee0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, uint64_t auiVal, unsigned int auiStart);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiThreadID;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObject : public CombatObjectBase {
};

class CombatPathController : public CombatObject {
};

struct AITimer {
    float fStartTime;
    float fTargetTime;
};

class CombatPath;

struct AlwaysMatchFunctor {
};

struct QueuedPathEntry;

class QueuedPathTableKernel {
public:
    bool FUN_1411dff20(QueuedPathEntry* apEntries, unsigned int auiHash, const CombatPath* const& arKey, AlwaysMatchFunctor& arFunctor);

    bool Remove(const CombatPath* const& arKey, uint64_t aRawKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aRawKey, 0);
        AlwaysMatchFunctor functor;
        return FUN_1411dff20(pEntries, uiHash, arKey, functor);
    }

    void* field00;
    void* field08;
    void* field10;
    void* field18;
    QueuedPathEntry* pEntries;
};

class CombatPathManager {
public:
    void RemoveQueuedPath(const CombatPath* apPath) {
        const CombatPath* pKey = apPath;
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(PathLock);
        QueuedPaths.Remove(pKey, reinterpret_cast<uint64_t>(apPath));
    }

    void* field00;
    void* field08;
    QueuedPathTableKernel QueuedPaths;
    BSReadWriteLock PathLock;
};

extern "C" CombatPathManager* DAT_145a5c770;

class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();

    uint32_t hActor;
    int32_t eState;
    int32_t eLastState;
    int32_t eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int32_t Flags;
};

// src: PC_PDB_2019 0x1411d8ee0
CombatPath::~CombatPath()
{
    DAT_145a5c770->RemoveQueuedPath(this);
}
}   // namespace f4m_1411d8ee0
