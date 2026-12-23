// src/f4staging/f4blk_1400e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1400e6250
namespace f4m_1400e6250 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
    long m_uiRefCount;
};

class NiAVObject;
class TESNPC;
class QueuedReference;
class QueuedFile;
class QueuedHead;

enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};

class BipedAnim {
public:
    ~BipedAnim();
    void QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedReference* apQueued);
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (arOther.pObject)
            _InterlockedIncrement(&arOther.pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T>
class NiPointer {
public:
    T* pObject;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; }
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x12];
    uint8_t cFormType;         // 1a
    char pad1b[0x5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    char pad30[0xe0 - 0x30];
    TESNPC* pObjectReference;       // e0
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : pObject(0) {}
    ~SmartPtr_14000ac90()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
    TESObjectREFR* pObject;
};

__declspec(noalias) bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPointer);

class AIProcess {
public:
    bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    void ClearAll3DUpdateFlags();
};

struct ActorRuntimeData {
    char pad00[0x10];
    uint32_t uiFlags;
    bool QSkinFlag() const { return (uiFlags >> 13) & 1; }
};

class Actor : public TESObjectREFR {
public:
    bool UpdateSkyCellSkin();
    char pade8[0xb8 - 0xe8 + 0x100];
};

struct RaceData {
    char pad00[0x1a0];
    uint32_t uiFlags;
    bool QHeadFlag() const { return (uiFlags >> 1) & 1; }
};

class TESNPC {
public:
    void InitParts(TESObjectREFR* apRef, const BSTSmartPointer<BipedAnim>& arBiped, bool abUpdate);
    char pad00[0x1b8];
    RaceData* pRace;
};

class ModelLoader {
public:
    void QueueHead(BSPointerHandle<TESObjectREFR> ahRef, NiPointer<QueuedHead>& arHead, IO_TASK_PRIORITY aePriority, QueuedFile* apFile);
};
extern ModelLoader* DAT_1458cee90;
inline ModelLoader* GetModelLoader() { return DAT_1458cee90; }

void FUN_1400e64e0(BSTSmartPointer<BipedAnim>& arBiped, TESObjectREFR* apRef);

class QueuedReference {
public:
    virtual ~QueuedReference();
    char pad08[0x7];
    uint8_t cPriority;            // 0f
    char pad10[0x30];
    uint32_t uiMemContext;        // 40
    char pad44[0x308 - 0x44];
    BSPointerHandle<TESObjectREFR> hRef; // 308
    char pad30c[0x328 - 0x30c];
};

class QueuedActor : public QueuedReference {
protected:
    virtual void QueueModels();
};

class QueuedCharacter : public QueuedActor {
protected:
    virtual void QueueModels();
public:
    NiPointer<QueuedHead> spQueuedHead;   // 328
};

// src: PC_PDB_2019 0x1400e6250
void QueuedCharacter::QueueModels()
{
    MemoryContextScope scope(uiMemContext);
    SmartPtr_14000ac90 spref;
    uint32_t handle = hRef.uiHandle;
    ResolveHandle_14000ac90(&handle, spref);
    if (spref) {
        TESNPC* pnpc = spref->pObjectReference;
        BSTSmartPointer<BipedAnim> spbipedAnim((*(BSTSmartPointer<BipedAnim>& (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x510))(spref));
        if (!spbipedAnim)
            FUN_1400e64e0(spbipedAnim, spref);
        if (spbipedAnim) {
            bool bupdate = false;
            Actor* pactor = spref->cFormType == 0x41 ? (Actor*)spref.pObject : 0;
            ActorRuntimeData* pdata = *(ActorRuntimeData**)((char*)pactor + 0xb8);
            if (pdata && pdata->QSkinFlag()) {
                if (!(*(void* (**)(Actor*))(*(int64_t*)pactor + 0x460))(pactor)) {
                    if (pactor->UpdateSkyCellSkin())
                        bupdate = true;
                }
            }
            AIProcess* pprocess = *(AIProcess**)((char*)pactor + 0x300);
            if (pprocess && pprocess->Get3DUpdateFlag((RESET_3D_FLAGS)0x40))
                bupdate = true;
            pnpc->InitParts(spref, spbipedAnim, bupdate);
            spbipedAnim->QueueBipedParts((IO_TASK_PRIORITY)cPriority, this);
            if (*(AIProcess**)((char*)pactor + 0x300) && !(*(AIProcess**)((char*)pactor + 0x300))->Get3DUpdateFlag((RESET_3D_FLAGS)0x20))
                (*(AIProcess**)((char*)pactor + 0x300))->ClearAll3DUpdateFlags();
            if (pnpc->pRace->QHeadFlag() && !(*(void* (**)(TESObjectREFR*))(*(int64_t*)spref.pObject + 0x408))(spref)) {
                IO_TASK_PRIORITY epriority = (IO_TASK_PRIORITY)cPriority;
                GetModelLoader()->QueueHead(spref->GetHandle(), spQueuedHead, epriority, (QueuedFile*)this);
            }
        }
        QueuedActor::QueueModels();
    }
}
}   // namespace f4m_1400e6250

// @f4 0x1400e67a0
namespace f4m_1400e67a0 {
// A background task. Its holders count it, and the last one to let go deletes it.
class IOTask
{
public:
    virtual ~IOTask();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void PostProcess();   // 0x30

    unsigned int DecRef()
    {
        unsigned int uiCount = _InterlockedDecrement(&uiRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    unsigned char pad_0008[0x28];
    long          uiRefCount;   // 0x30
};

// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    // Q14: the pointer is cleared after the release. With the store there, the release of an already empty
    // pointer is only dropped once the frame has been laid out, which leaves the home slot ahead of the
    // pointer unused, as in the game.
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRef();
        m_pObject = 0;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

namespace IOManager
{
    // Tasks that have finished on the loader threads and wait for the main thread.
    class ProcessQueue
    {
    public:
        // Hands out the next waiting task, or clears the pointer when none is left.
        void Pop(NiPointer<IOTask>& arTask);
    };
}

class ModelLoader
{
public:
    bool UpdateReferencesToQueue();

    unsigned char           pad_0000[0x80];
    IOManager::ProcessQueue SecondaryQueue;   // 0x80
};

// ModelLoader* pinstanceS
extern ModelLoader* DAT_1458cee90;

namespace
{
    // src: PC_PDB_2019 0x1400e67a0
    // Post-processes every task waiting in the loader's secondary queue, then has the loader bring its
    // queued references up to date.
    // Q14: the block is the body of ModelLoader::UpdateAttachDistant3DQueue (0x1400e47b0), which the game
    // expands here; that function always answers true, so "!= false" stands for the "&&" with its result.
    bool UpdateSecondaryQueueCallback()
    {
        ModelLoader* pLoader = DAT_1458cee90;
        {
            NiPointer<IOTask> spTask;
            for (pLoader->SecondaryQueue.Pop(spTask); spTask; pLoader->SecondaryQueue.Pop(spTask))
                spTask->PostProcess();
        }
        return DAT_1458cee90->UpdateReferencesToQueue() != false;
    }
}
}   // namespace f4m_1400e67a0
