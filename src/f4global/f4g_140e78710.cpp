// src: PC_PDB_2019 0x140e78710 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumeration names, layouts)
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global delete over the memory manager)
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// src: PDB 1.10.155 (members, constructor, destructor)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count)
class NiNode : public NiRefObject
{
};

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_NONE = -1
};
}

// src: PDB 1.10.155 (members; the size, 0x28)
struct DeferredHideLimb
{
    float fDismemberTimer;
    BGSBodyPartDefs::LIMB_ENUM eLimbIndex;
    NiPointer<NiNode> spDismemberedLimbRoot;
    NiPointer<NiNode> spReplacementLimb;
    DeferredHideLimb* pNext;
    bool bExplosion;
};

// src: PDB 1.10.155 (HideDismemberedLimb and its parameters)
class Actor
{
public:
    void HideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiNode* apDismemberedLimbRoot,
                             NiNode* apReplacementLimb, bool abExplosion);
};

// src: PDB 1.10.155 (the mode member and its enumeration; the size, 0xd8)
class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE = 0,
        VATS_PLAYBACK = 1,
        VATS_MODE_COUNT = 2
    };

    VATS_MODE_ENUM GetMode() const { return eMode; }

    uint8_t unknown000[0x40];
    VATS_MODE_ENUM eMode;
    uint8_t unknown044[0x94];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x230];
    DeferredHideLimb* pHeadDeferredHideLimb;
    uint8_t unknown238[0x288];
};

// src: PDB 1.10.155 (members, UpdateDeferredHideDismemberedLimbs and its parameters; the size, 0xe8)
class AIProcess
{
public:
    void UpdateDeferredHideDismemberedLimbs(Actor* apActor, float afDeltaTime);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// The VATS singleton's instance pointer (a function static of its singleton base in the game).
extern VATS* DAT_1458e2a30;
// Two float values in the game's static data: the longest a deferred record may wait before its limb is forced hidden
// (the first normally, the second while VATS plays back).
extern float DAT_1437280a0;
extern float DAT_1437280b8;

// Ages the deferred-hide records. A record is unlinked from the list and deleted once nobody else holds its limb node
// (or its replacement), or once its wait ran out, in which case the limb is hidden first.
void AIProcess::UpdateDeferredHideDismemberedLimbs(Actor* apActor, float afDeltaTime)
{
    if (pMiddleHigh)
    {
        float fMaxWait = (DAT_1458e2a30->GetMode() == VATS::VATS_PLAYBACK) ? DAT_1437280b8 : DAT_1437280a0;
        DeferredHideLimb* pPrevious = 0;
        DeferredHideLimb* pCurrent = pMiddleHigh->pHeadDeferredHideLimb;
        while (pCurrent)
        {
            DeferredHideLimb* pLimb = pCurrent;   // the record this pass handles; pCurrent is the cursor
            bool bRemove = false;
            if (!pLimb->spDismemberedLimbRoot || pLimb->spDismemberedLimbRoot->GetRefCount() <= 1 ||
                (pLimb->spReplacementLimb && pLimb->spReplacementLimb->GetRefCount() <= 1))
                bRemove = true;
            pLimb->fDismemberTimer += afDeltaTime;
            if (!bRemove && pLimb->fDismemberTimer > fMaxWait)
            {
                apActor->HideDismemberedLimb(pLimb->eLimbIndex, pLimb->spDismemberedLimbRoot,
                                             pLimb->spReplacementLimb, pLimb->bExplosion);
                bRemove = true;
            }
            if (bRemove)
            {
                if (pPrevious)
                    pPrevious->pNext = pLimb->pNext;
                else
                    pMiddleHigh->pHeadDeferredHideLimb = pLimb->pNext;
                pCurrent = pLimb->pNext;
                delete pLimb;
            }
            else
            {
                pPrevious = pLimb;
                pCurrent = pLimb->pNext;
            }
        }
    }
}
