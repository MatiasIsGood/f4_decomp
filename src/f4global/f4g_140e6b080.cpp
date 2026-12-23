#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"

class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle DAT_1438cce04;   // the invalid handle
extern float DAT_14371a958;
extern float DAT_14371a970;

class CombatFormulas
{
public:
    static float GetRandomBetween(float afMin, float afMax);
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One slot of the global reference handle table (names are reasoned).
struct HandleEntry
{
    uint32_t uiBits;             // 0x0 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // 0x8
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

enum
{
    HANDLE_INDEX_MASK = (1u << 21) - 1,
    HANDLE_AGE_MASK = ((1u << 5) - 1) << 21,
    HANDLE_IN_USE_BIT = 1u << 26
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of each form per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & HANDLE_INDEX_MASK;
            uint32_t uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE_BIT) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & HANDLE_INDEX_MASK;
            uint32_t uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE_BIT) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// The high-process fields this visitor uses (names are reasoned).
struct HighProcessData
{
    unsigned char pad_0000[0x384];
    float fRandomDialogueTimer;            // 0x384
    ActorHandle hRandomDialogueTarget;     // 0x388
    unsigned char pad_038c[0xb4];
    ActorHandle hDialoguePartner;          // 0x440
    unsigned char pad_0444[0x14d];
    bool bInRandomDialogue;                // 0x591
};
namespace
{
namespace RandomDialogueStoryEventProcessor
{
struct VisitHighProcesses
{
    ActorHandle hSpeaker;   // 0x0
    bool bStart;            // 0x4

    static uint32_t GetDialogueTarget(const AIProcess* apProcess)
    {
        return apProcess->pHigh ? apProcess->pHigh->hRandomDialogueTarget.iBits : 0xffffffff;
    }

    static const ActorHandle& GetDialoguePartner(const AIProcess* apProcess)
    {
        return apProcess->pHigh ? apProcess->pHigh->hDialoguePartner : DAT_1438cce04;
    }

    bool operator()(ActorHandle& ahActor);
};

// src: PC_PDB_2019 0x140e6b080
bool VisitHighProcesses::operator()(ActorHandle& ahActor)
{
    bool bContinue = true;
    NiPointer<Actor> spActor;
    ActorHandleManager::GetSmartPointer(ahActor, spActor);
    if (spActor && spActor->pCurrentProcess)
    {
        AIProcess* pProcess = spActor->pCurrentProcess;
        if (GetDialogueTarget(pProcess)== hSpeaker.iBits)
        {
            const ActorHandle hPartner(GetDialoguePartner(pProcess));
            NiPointer<Actor> sptarget;
            ActorHandleManager::GetSmartPointer(hPartner, sptarget);
            if (sptarget && sptarget->pCurrentProcess)
            {
                const ActorHandle hPartnerTarget(GetDialoguePartner(sptarget->pCurrentProcess));
                NiPointer<Actor> sptarg;
                ActorHandleManager::GetSmartPointer(hPartnerTarget, sptarg);
                if (bStart)
                {
                    if (GetDialogueTarget(sptarget->pCurrentProcess)== hSpeaker.iBits)
                    {
                        sptarget->uiFlags |= 0x10;
                        AIProcess* pPartnerProcess = sptarget->pCurrentProcess;
                        float fTimer = CombatFormulas::GetRandomBetween(DAT_14371a970, DAT_14371a958);
                        if (pPartnerProcess->pHigh)
                            pPartnerProcess->pHigh->fRandomDialogueTimer = fTimer;
                    }
                }
                else
                {
                    if (GetDialogueTarget(sptarget->pCurrentProcess)== hSpeaker.iBits)
                    {
                        sptarget->uiFlags &= ~0x10;
                        if (sptarget->pCurrentProcess->pHigh)
                            sptarget->pCurrentProcess->pHigh->bInRandomDialogue = false;
                        const ActorHandle hOther(GetDialoguePartner(sptarget->pCurrentProcess));
                        NiPointer<Actor> spstart;
                        ActorHandleManager::GetSmartPointer(hOther, spstart);
                        if (spstart)
                        {
                            spstart->uiFlags &= ~0x10;
                            if (spstart->pCurrentProcess->pHigh)
                                spstart->pCurrentProcess->pHigh->bInRandomDialogue = false;
                        }
                    }
                }
                if (sptarget->pCurrentProcess->pHigh)
                    sptarget->pCurrentProcess->pHigh->hRandomDialogueTarget.iBits = 0xffffffff;
            }
            if (pProcess->pHigh)
                pProcess->pHigh->hRandomDialogueTarget.iBits = 0xffffffff;
            float fTimer = CombatFormulas::GetRandomBetween(DAT_14371a970, DAT_14371a958);
            if (pProcess->pHigh)
                pProcess->pHigh->fRandomDialogueTimer = fTimer;
            bContinue = false;
        }
    }
    return bContinue;
}
}   // namespace RandomDialogueStoryEventProcessor
}   // namespace
