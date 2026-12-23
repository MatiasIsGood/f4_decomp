// src/f4staging/f4blk_1406c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406c8960
namespace f4m_1406c8960 {
class Actor;
class BGSProcessContext;

class HandleRefObject {
public:
    virtual void release();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class Actor {
public:
    char m_padding[0x20];
    HandleRefObject m_handleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject != nullptr) {
            HandleRefObject* ref = &m_pObject->m_handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t m_bits;
    BSUntypedPointerHandle() : m_bits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t m_bits;
    BSPointerHandle() : m_bits(0) {}
    BSPointerHandle(const BSPointerHandle& other) : m_bits(other.m_bits) {}
};

class HandleManager {};

class HandleEntry {
public:
    uint32_t m_bits;
    Actor* m_object;
};
extern HandleEntry DAT_1438cd030[];

static inline void ReleaseRefObject(Actor* actor)
{
    if (actor == nullptr)
        return;
    HandleRefObject* ref = &actor->m_handleRef;
    if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
        ref->DeleteThis();
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out)
    {
        uint32_t bits = handle.m_bits;
        if (bits == 0) {
            Actor* old = out.m_pObject;
            out.m_pObject = nullptr;
            ReleaseRefObject(old);
            return false;
        }
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        Actor* found = entry.m_object;
        if (found != nullptr)
            found = reinterpret_cast<Actor*>(reinterpret_cast<char*>(found) - 0x20);
        Actor* old = out.m_pObject;
        if (old != found) {
            if (found != nullptr)
                _InterlockedIncrement(&found->m_handleRef.m_uiRefCount);
            out.m_pObject = found;
            ReleaseRefObject(old);
        }
        uint32_t stored = entry.m_bits;
        if ((stored & 0x4000000) != 0 && (stored & 0x3e00000) == age &&
            found != nullptr && (found->m_handleRef.m_uiRefCount >> 11) == (long)index)
            return out.m_pObject != nullptr;
        handle.m_bits = 0;
        out.m_pObject = nullptr;
        ReleaseRefObject(found);
        return false;
    }
};

struct ProcessActor {
    char m_padding[0x300];
    void* pCurrentProcess;
};

struct BGSProcessParams {
    ProcessActor* rProcessingActor;
};

class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    void* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void FUN_1407170e0(BGSProcessContext* context);
void FUN_140d892e0(Actor* actor, bool bUnknown);

class BGSProcedureDialogueExecState {
protected:
    char m_base[8];
    float fEventWaitTimer;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hInitiatingActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;
    char m_topic[8];
    bool bCompleted;
    void ProcessLow(BGSProcessContext& arContext);
};

// src: PC_PDB_2019 0x1406c8960
void BGSProcedureDialogueExecState::ProcessLow(BGSProcessContext& arContext)
{
    if (arContext.rParams.rProcessingActor->pCurrentProcess != nullptr)
    {
        NiPointer<Actor> spinitiatingActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hInitiatingActor, spinitiatingActor);
        if (spinitiatingActor.m_pObject != nullptr)
            FUN_140d892e0(spinitiatingActor.m_pObject, false);

        NiPointer<Actor> sptargetActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetActor, sptargetActor);
        if (sptargetActor.m_pObject != nullptr)
            FUN_140d892e0(sptargetActor.m_pObject, false);

        bCompleted = true;
        FUN_1407170e0(&arContext);
    }
}
}   // namespace f4m_1406c8960
