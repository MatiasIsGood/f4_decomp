// src/f4staging/f4blk_140db0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dbd4a0
namespace f4m_140dbd4a0 {
class BSFixedString
{
public:
    const char* data;
    BSFixedString(const BSFixedString& o);
    ~BSFixedString();
    uint32_t QLength() const;
};

struct BSAnimationGraphEvent
{
    uint64_t uiHolderIDC;
    BSFixedString TagC;
    BSFixedString PayloadC;
};

enum BSEventNotifyControl
{
    BENC_CONTINUE = 0,
    BENC_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x20];
    uint32_t formFlags;
};

class DummySink
{
public:
    virtual ~DummySink() {}
};

template <unsigned int A = 21, unsigned int B = 5>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& o) { this->m_handle = o.m_handle; }
    BSPointerHandle() {}
};

extern "C" const uint32_t DAT_1438cce04;

class HandleManager;
template <class T, class Mgr = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObj);
};

class Actor;
__forceinline BSPointerHandle<Actor> MakeActorHandle(Actor* apActor);

class DoNothingUnhandledPolicy;
template <class T1, class T2, class T3, class T4>
class BSResponse
{
public:
    virtual ~BSResponse();
    volatile long m_refCount;

private:
    friend class Actor;
    bool handleEventHelper(const BSFixedString& arEvent, Actor& arActor, const BSFixedString& arArg, bool& abHandled);

public:
    bool HandleEvent(const BSFixedString& arEvent, Actor& arActor, const BSFixedString& arArg)
    {
        bool bHandled = false;
        return handleEventHelper(arEvent, arActor, arArg, bHandled);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_ptr;
    BSTSmartPointer(T* p = 0) : m_ptr(p) {}
    ~BSTSmartPointer()
    {
        T* p = m_ptr;
        if (p)
        {
            if (_InterlockedDecrement(&p->m_refCount) == 0)
                delete p;
        }
    }
    T* operator->() const { return m_ptr; }
};

class AIProcess
{
public:
    bool GetAnimationEventResponse(BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> >& arOut) const;
};

struct BGSFootstepEvent
{
    BSPointerHandle<Actor> handle;
    BSFixedString tag;
    BGSFootstepEvent(BSPointerHandle<Actor> aHandle, const BSFixedString& arTag) : handle(aHandle), tag(arTag) {}
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

class BGSFootstepManager
{
public:
    uint8_t pad0[8];
    BSTEventSource<BGSFootstepEvent> m_source;
    bool IsFootstepEvent(const BSAnimationGraphEvent& arEvent) const;
    bool IsValidMidairFootstep(const BSFixedString& arEvent) const;
};
extern "C" BGSFootstepManager* DAT_145aa4718;

class TESObjectREFR : public TESForm, public DummySink, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);
};

class AnimationObjects
{
public:
    void CheckEvent(BSPointerHandle<TESObjectREFR> aHandle, const BSFixedString& arEvent);
};
extern "C" AnimationObjects* DAT_1459d75c0;

class CombatAnimationEvent
{
public:
    Actor* actor;
    BSFixedString name;
    BSFixedString arg;
    CombatAnimationEvent(Actor* apActor, const BSFixedString& arName, const BSFixedString& arArg)
        : actor(apActor), name(arName), arg(arArg) {}
};

class CombatController
{
public:
    uint8_t pad0[0x38];
    uint32_t m_flags38;
    template <class T>
    void QueueNotify(const T& arEvent);
};

extern "C" uint32_t DAT_145a5cad8;
extern "C" Actor* DAT_1459d6fd0;
extern "C" Actor* DAT_145aa4388;

class Actor : public TESObjectREFR
{
public:
    uint8_t pad40[0x2c0];
    AIProcess* pCurrentProcess;
    uint8_t pad308[0x20];
    CombatController* pCombatController;
    uint8_t pad330[0xace];
    uint8_t m_flagsdfe;

    bool IsInAir() const;

protected:
    // src: PC_PDB_2019 0x140dbd4a0
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEventC, BSTEventSource<BSAnimationGraphEvent>* apSrc);
};

__forceinline BSPointerHandle<Actor> MakeActorHandle(Actor* apActor)
{
    if (apActor && (apActor->formFlags & 0x3ff) == 0)
    {
        BSPointerHandle<Actor> h;
        h.m_handle = DAT_1438cce04;
        return h;
    }
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

BSEventNotifyControl Actor::ProcessEvent(const BSAnimationGraphEvent& arEventC, BSTEventSource<BSAnimationGraphEvent>* apSrc)
{
    BSEventNotifyControl ctrl = TESObjectREFR::ProcessEvent(arEventC, apSrc);
    if (ctrl == BENC_CONTINUE)
    {
        BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> > spresponseMap;
        if (!pCurrentProcess || !pCurrentProcess->GetAnimationEventResponse(spresponseMap) ||
            !spresponseMap->HandleEvent(arEventC.TagC, *this, arEventC.PayloadC))
        {
            if (DAT_145aa4718->IsFootstepEvent(arEventC))
            {
                if (this != DAT_1459d6fd0 || (DAT_145aa4388->m_flagsdfe & 0x10) || !IsInAir() || DAT_145aa4718->IsValidMidairFootstep(arEventC.TagC))
                {
                    DAT_145aa4718->m_source.Notify(BGSFootstepEvent(MakeActorHandle(this), arEventC.TagC));
                }
            }

            if (arEventC.TagC.QLength() > 0)
            {
                AnimationObjects* pAnim = DAT_1459d75c0;
                pAnim->CheckEvent(GetHandle(), arEventC.TagC);
            }
        }

        if (pCombatController && (pCombatController->m_flags38 & (1u << DAT_145a5cad8)) > 0)
            pCombatController->QueueNotify(CombatAnimationEvent(this, arEventC.TagC, arEventC.PayloadC));
    }
    return ctrl;
}
}   // namespace f4m_140dbd4a0
