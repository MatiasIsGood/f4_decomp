// src/f4staging/f4blk_140800000_e_f4_mnipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x14080e860
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14080e860 {
#define NIPOINT4_SPECIAL_MEMBERS

using namespace DirectX;

class HandleManager;
class BSTransformDeltaEvent;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// One slot of the global reference handle table.
struct HandleEntry {
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

enum {
    HANDLE_INDEX_MASK = (1u << 21) - 1,
    HANDLE_AGE_MASK = ((1u << 5) - 1) << 21,
    HANDLE_IN_USE = 1u << 26
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle) {
            const unsigned int uiIndex = uiHandle & HANDLE_INDEX_MASK;
            const unsigned int uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex) {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

struct CharacterData {
    NiTransform kUnknown00;
    NiTransform kModelSpace;     // 0x40
    NiTransform kUnknown80;
    NiTransform kUnknownC0;
    void* pUnknown100;
    ObjectRefHandle hRefr;       // 0x108
    char unknown10C[0x37];
    bool bDone;                  // 0x143
};

namespace {
// A transform that starts at scale one.
struct Transform : NiTransform {
    Transform() { m_fScale = 1.0f; }
};

// The elements of the scene's character list.
struct CharacterArray : BSTArrayHeapAllocator, BSTArrayBase {
    CharacterData* begin()
    {
        if (size == 0)
            return 0;
        return static_cast<CharacterData*>(data);
    }
    CharacterData* end()
    {
        if (size == 0)
            return 0;
        return static_cast<CharacterData*>(data) + size;
    }
};
}

extern float DAT_142c5442c;         // the shortest sync time that counts
extern const float DAT_142c48d60;   // 1.0f

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    void UpdateModelSpace();
    bool GetAnimTransformForCharacter(CharacterData* apCharacter, NiTransform& arTransform, float& arTime) const;
    void RevertActorForSyncAnim(Actor& arActor);

    CharacterArray CurSceneCharactersA;   // 0x10
    char unknown28[0x18];
    BSReadWriteLock CharacterALock;       // 0x40
    CharacterData* pLeadCharacter;        // 0x48
    NiTransform LeadOffsetMS;             // 0x50
    float fSceneLocalTimeOffset;          // 0x90
    float fTotalSyncTime;                 // 0x94
};

inline XMVECTOR Rotate(FXMVECTOR aVector, FXMVECTOR aRow0, FXMVECTOR aRow1, FXMVECTOR aRow2)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, aRow0);
    y = _mm_mul_ps(y, aRow1);
    z = _mm_mul_ps(z, aRow2);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    return _mm_shuffle_ps(result, result, 0x27);
}

// NiTransform::Invert: the transposed rotation, the negated translation and one over the scale.
inline void InvertTransform(const NiTransform& arSource, NiTransform& arDest)
{
    XMVECTOR row0 = _mm_load_ps(arSource.m_Rotate.m_pEntry[0].m_pt);
    XMVECTOR row1 = _mm_load_ps(arSource.m_Rotate.m_pEntry[1].m_pt);
    XMVECTOR row2 = _mm_load_ps(arSource.m_Rotate.m_pEntry[2].m_pt);
    const XMVECTOR xy01 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR zw01 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(3, 2, 3, 2));
    const XMVECTOR xy23 = _mm_shuffle_ps(row2, g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR translate = _mm_load_ps(&arSource.m_Translate.x);
    const XMVECTOR zw23 = _mm_shuffle_ps(row2, g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
    row0 = _mm_shuffle_ps(xy01, xy23, _MM_SHUFFLE(2, 0, 2, 0));
    row1 = _mm_shuffle_ps(xy01, xy23, _MM_SHUFFLE(3, 1, 3, 1));
    row2 = _mm_shuffle_ps(zw01, zw23, _MM_SHUFFLE(2, 0, 2, 0));

    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), row0, row1, row2);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, row0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, row1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, row2);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

// Places every character of a synchronized animation relative to its lead; characters whose animation is over are reverted.
// src: PC_PDB_2019 0x14080e860
void BGSSynchronizedAnimationInstance::UpdateModelSpace()
{
    if (!pLeadCharacter)
        return;

    NiPointer<TESObjectREFR> spleadRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pLeadCharacter->hRefr, spleadRef);
    if (spleadRef) {
        NiTransform animTransform;
        animTransform.m_fScale = DAT_142c48d60;
        float ftime;
        if (!((GetAnimTransformForCharacter(pLeadCharacter, animTransform, ftime) || fTotalSyncTime <= DAT_142c5442c)
            && ftime + 1.0f >= fTotalSyncTime)) {
            Actor* pActor = spleadRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spleadRef)) : 0;
            if (pActor)
                RevertActorForSyncAnim(*pActor);
            pLeadCharacter->bDone = true;
            pLeadCharacter = 0;
        } else {
            Transform leadMSInv;
            pLeadCharacter->kModelSpace = pLeadCharacter->kUnknown00 * animTransform;
            const CharacterData* __restrict pLead = pLeadCharacter;
            InvertTransform(pLead->kModelSpace, leadMSInv);

            for (CharacterData* it = CurSceneCharactersA.begin(), *end = CurSceneCharactersA.end(); it != end; ++it) {
                if (it == pLeadCharacter)
                    continue;
                if (!(GetAnimTransformForCharacter(it, animTransform, ftime) || fTotalSyncTime <= DAT_142c5442c)) {
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, spRef);
                    if (spRef) {
                        Actor* pActor = spRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spRef)) : 0;
                        if (pActor)
                            RevertActorForSyncAnim(*pActor);
                    }
                    it->bDone = true;
                }
                it->kModelSpace = leadMSInv * (it->kUnknown00 * animTransform);
            }
        }
    }
}
}   // namespace f4m_14080e860
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
