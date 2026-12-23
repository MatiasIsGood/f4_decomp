#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140422180 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases and layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

class BGSArtObject;
class NiAVObject;
class ReferenceEffectController;
class TESEffectShader;
class TESObjectREFR;

// src: PDB 1.10.155 (member, the default constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(unsigned int aiBits) : iBits(aiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

// src: PDB 1.10.155 (the null handle the map does not name)
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// src: PDB 1.10.155 (base, the constructors taking the handle and an unsigned int, the size, 0x4)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle(0) {}
    BSPointerHandle(unsigned int aiBits) : Handle(aiBits) {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base, the size, 0x120)
class NiAVObject : public NiRefObject
{
private:
    uint8_t unknown010[0x110];
};

// src: PDB 1.10.155 (the virtual destructor, the size, 0x8)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: PDB 1.10.155 (base, members, the default constructor, the size, 0x28)
class OwnedController : public ReferenceEffectController
{
public:
    OwnedController()
        : pShader(0), pArt(0), spAttachRootOverride(0), hTarget(0), hFacingTarget(DAT_1438cce04)
    {
    }
    OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget,
                    NiAVObject* apAttachRootOverride);

private:
    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiPointer<NiAVObject> spAttachRootOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFacingTarget;
};

// src: PDB 1.10.155 (base, member, the constructor, the size, 0x30)
class OwnedCameraEffectController : public OwnedController
{
public:
    OwnedCameraEffectController(TESEffectShader*, bool) : OwnedController(), bInheritRotation(false) {}

private:
    bool bInheritRotation;
};

// src: PDB 1.10.155 (the virtual destructor, the size, 0x30)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();

private:
    uint8_t unknown008[0x28];
};

// src: PDB 1.10.155 (base, members, InitializeTransientHitEffect and its parameters, the size, 0x48)
class ReferenceEffect : public BSTempEffect
{
public:
    template <class TShader, class TEffect>
    static TEffect* InstantiateTransientHitEffect(TESObjectREFR* apRefObject, TESEffectShader* apArt, float afTime,
                                                  TESObjectREFR* apFacingTarget, bool abAttachToCamera,
                                                  bool abInheritRotation, NiAVObject* ap3D, bool abInterfaceEffect);

    static void InitializeTransientHitEffect(ReferenceEffect* apEffect, float afTime, bool abInterfaceEffect);

private:
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
    uint8_t unknown042[0x6];
};

// src: PDB 1.10.155 (base, ShaderReferenceEffect's constructor and its parameter, the size, 0x120)
class ShaderReferenceEffect : public ReferenceEffect
{
public:
    ShaderReferenceEffect(ReferenceEffectController& arController);

private:
    uint8_t unknown048[0xd8];
};

template <>
ShaderReferenceEffect* ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(
    TESObjectREFR* apRefObject, TESEffectShader* apArt, float afTime, TESObjectREFR* apFacingTarget,
    bool abAttachToCamera, bool abInheritRotation, NiAVObject* ap3D, bool abInterfaceEffect)
{
    OwnedController* pController;

    if (abAttachToCamera)
        pController = new OwnedCameraEffectController(apArt, abInheritRotation);
    else
        pController = new OwnedController(apRefObject, apArt, apFacingTarget, ap3D);

    ShaderReferenceEffect* pEffect = new ShaderReferenceEffect(*pController);
    InitializeTransientHitEffect(pEffect, afTime, abInterfaceEffect);
    return pEffect;
}
