// src/f4staging/f4blk_1401c0000_6_f4_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"

// @f4 0x1401c6740
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1401c6740 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class BGSArtObject;
class HandleManager;
class NiAVObject;
class TESEffectShader;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
};

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

class OwnedController : public ReferenceEffectController
{
public:
    OwnedController(TESObjectREFR* apRefObject, BGSArtObject* apArt)
        : pShader(0),
          pArt(apArt)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(0);
        hFacingTarget = h;
        SetTargetReference(apRefObject);
        UpdateAttachRootOverride();
    }

    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    virtual ~OwnedController();

protected:
    void UpdateAttachRootOverride();

private:
    void SetTargetReference(TESObjectREFR* apTarget);

    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiPointer<NiAVObject> spAttachRootOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFacingTarget;
};

class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    static bool InitializeBipedAnimHitEffect(ReferenceEffect* apEffect);

    template <class TArt, class TEffect>
    static TEffect* InstantiateBipedAnimHitEffect(TESObjectREFR* apRefObject, TArt* apArt);

    char pad_08[0x48 - 0x8];
};

class ModelReferenceEffect : public ReferenceEffect
{
public:
    ModelReferenceEffect(ReferenceEffectController& arController);

    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    char pad_48[0xd8 - 0x48];
};

// src: PC_PDB_2019 0x1401c6740
template <class TArt, class TEffect>
TEffect* ReferenceEffect::InstantiateBipedAnimHitEffect(TESObjectREFR* apRefObject, TArt* apArt)
{
    OwnedController* pController = new OwnedController(apRefObject, apArt);
    TEffect* pEffect = new TEffect(*pController);
    TEffect* pResult = pEffect;
    if (!ReferenceEffect::InitializeBipedAnimHitEffect(pEffect))
    {
        delete pEffect;
        pResult = 0;
    }
    return pResult;
}

template ModelReferenceEffect* ReferenceEffect::InstantiateBipedAnimHitEffect<BGSArtObject, ModelReferenceEffect>(
    TESObjectREFR*, BGSArtObject*);
}   // namespace f4m_1401c6740
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
