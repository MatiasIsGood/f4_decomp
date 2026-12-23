// src/f4staging/f4blk_140e90000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e9a510
namespace f4m_140e9a510 {
class HandleManager;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&iRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long iRefCount;
};

class TESObjectREFR
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abFlag2, bool abFlag3) const;

    uint64_t uiFormData[4];
    BSHandleRefObject kHandleRef;
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->kHandleRef.DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class DialoguePackage
{
public:
    BSPointerHandle<Actor> FUN_140f52fe0() const;
    BSPointerHandle<Actor> FUN_140f53000() const;
};

class PlayerCharacter : public Actor
{
public:
    void CheckForClosestConversation(Actor* apSpeaker, Actor* apTarget, DialoguePackage* apDialogPack);

    char pad30[0x9f8 - 0x30];
    DialoguePackage* pClosestConversation;
};

extern NiPointer<PlayerCharacter> pPlayer;

inline NiPointer<Actor> GetActorPointer(const BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor);
    return spActor;
}

// src: PC_PDB_2019 0x140e9a510
void PlayerCharacter::CheckForClosestConversation(Actor* apSpeaker, Actor* apTarget, DialoguePackage* apDialogPack)
{
    float fNewDist = apSpeaker->GetDistanceSqFromReference(pPlayer, false, false, true);
    float fTargetDist = apTarget->GetDistanceSqFromReference(pPlayer, false, false, true);
    if (!(fTargetDist >= fNewDist))
        fNewDist = fTargetDist;

    float fCloseDist = 3.402823466e+38f;
    if (pPlayer->pClosestConversation) {
        NiPointer<Actor> sptargetactor = GetActorPointer(pPlayer->pClosestConversation->FUN_140f52fe0());
        NiPointer<Actor> spcloseactor = GetActorPointer(pPlayer->pClosestConversation->FUN_140f53000());
        if (sptargetactor)
            fCloseDist = sptargetactor->GetDistanceSqFromReference(pPlayer, false, false, true);
        if (spcloseactor) {
            float fDist = spcloseactor->GetDistanceSqFromReference(pPlayer, false, false, true);
            if (!(fDist >= fCloseDist))
                fCloseDist = fDist;
        }
    }

    if (apTarget == pPlayer || apSpeaker == pPlayer) {
        pPlayer->pClosestConversation = 0;
    } else if ((!pPlayer->pClosestConversation && !(fNewDist > 1440000.0f)) || (pPlayer->pClosestConversation && fCloseDist >= fNewDist)) {
        pPlayer->pClosestConversation = apDialogPack;
    }
}
}   // namespace f4m_140e9a510
