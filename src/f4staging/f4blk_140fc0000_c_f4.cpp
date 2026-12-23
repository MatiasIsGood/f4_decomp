// src/f4staging/f4blk_140fc0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fcc010
namespace f4m_140fcc010 {
class NiNode;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }

    volatile long m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class NiAVObject : public NiRefObject {
public:
    NiNode* GetParent() const { return m_pkParent; }

    char pad10[0x18];
    NiNode* m_pkParent;   // 0x28
};

class NiNode : public NiAVObject {
public:
    virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30();
    virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58();
    virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0(); virtual void VA8();
    virtual void VB0(); virtual void VB8(); virtual void VC0(); virtual void VC8(); virtual void VD0();
    virtual void VD8(); virtual void VE0(); virtual void VE8(); virtual void VF0(); virtual void VF8();
    virtual void V100(); virtual void V108(); virtual void V110(); virtual void V118(); virtual void V120();
    virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140(); virtual void V148();
    virtual void V150(); virtual void V158(); virtual void V160(); virtual void V168(); virtual void V170();
    virtual void V178(); virtual void V180(); virtual void V188(); virtual void V190(); virtual void V198();
    virtual void V1A0(); virtual void V1A8(); virtual void V1B0(); virtual void V1B8(); virtual void V1C0();
    virtual void V1C8(); virtual void V1D0(); virtual void V1D8(); virtual void V1E0();
    virtual void DetachChild(NiAVObject* apChild);   // 0x1e8
};

class NiLight : public NiAVObject {};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSClonePools {
public:
    void ReleaseClone(NiAVObject* apKey, NiAVObject* apClone);
};

extern BSClonePools* DAT_1458d4bf0;

class TESObjectREFR {
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    void ResetAnimation();
};

class Projectile : public TESObjectREFR {
public:
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

    char pad08[0x198 - 8];
    NiPointer<NiLight> spLight;          // 0x198
    char pad1a0[0x210 - 0x1a0];
    NiAVObject* pClonePoolKey;           // 0x210
    char pad218[0x260 - 0x218];
    uint64_t uiFlags;                    // 0x260
};

// src: PC_PDB_2019 0x140fcc010
void Projectile::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
    NiPointer<NiAVObject> spOld3D = Get3D();
    if (pClonePoolKey && spOld3D) {
        ResetAnimation();
        NiNode* pParent = spLight ? spLight->GetParent() : 0;
        if (pParent)
            pParent->DetachChild(spLight);
    }
    if (!apObject)
        uiFlags &= ~0x100ui64;
    TESObjectREFR::Set3D(apObject, abQueue3DTasks);
    if (pClonePoolKey && spOld3D && DAT_1458d4bf0) {
        DAT_1458d4bf0->ReleaseClone(pClonePoolKey, spOld3D);
        pClonePoolKey = 0;
    }
}
}   // namespace f4m_140fcc010
