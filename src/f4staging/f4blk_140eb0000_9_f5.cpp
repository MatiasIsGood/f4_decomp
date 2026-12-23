// src/f4staging/f4blk_140eb0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <new.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140eb9410
namespace f4m_140eb9410 {
class BGSKeyword;
class NiAVObject;
class NiNode;
class NiLight;
class BSLight;
class TESObjectLIGH;
class TESDataHandler;
class BGSAddonNode;
class BGSDefaultObjectManager;
class ShadowSceneNode;
class PipboyLightEvent;

template<class TPointee> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPointee* pObject) : m_pObject(0) { *this = pObject; }
    NiPointer(const NiPointer& other) : m_pObject(0) { *this = other; }
    ~NiPointer() { TPointee* pObject = m_pObject; if (pObject) pObject->DecRefCount(); }
    NiPointer& operator=(TPointee* pObject)
    {
        TPointee* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject)
        {
            TPointee* pOld = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    operator TPointee*() const { return m_pObject; }
    TPointee* operator->() const { return m_pObject; }
    TPointee* m_pObject;
};

struct AddonListNode
{
    uint8_t unknown000[8];
    AddonListNode* unknown008;
};

class NiObject : public NiRefObject
{
public:
    virtual AddonListNode* unknownVirtual010();
    virtual void unknownVirtual018();
    virtual NiNode* IsNode();
};

class NiAVObject : public NiObject
{
public:
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknown168(bool abCulled);
    uint8_t unknown010[0x18];
    NiNode* unknown028;
    uint8_t unknown030[0x114];
    uint32_t unknown144;
};

class NiNode : public NiAVObject
{
public:
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void DetachChild(NiAVObject* pChild);
};

class NiLight : public NiAVObject
{
};

class BSLight : public NiLight
{
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    bool WornHasKeyword(BGSKeyword* pKeyword) const;
};

class Actor : public TESObjectREFR
{
};

class TESObjectLIGH : public TESForm
{
public:
    NiLight* GenDynamic(TESObjectREFR* pRef, NiAVObject* pObject, bool ab1, bool ab2, bool ab3, NiPointer<BSLight>* pLight, float f1, bool ab4);
    uint8_t unknown020[0x130];
    uint32_t unknown150;
    uint32_t unknown154;
};

class BGSAddonNode
{
public:
    uint8_t unknown000[0xb8];
    TESObjectLIGH* unknown0b8;
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int uiIndex);
};

class BGSDefaultObjectManager
{
public:
    uint8_t unknown000[0xbc8];
    TESForm* unknown0bc8;
};

template<class TEvent> class BSTEventSource
{
public:
    void Notify(const TEvent& event);
    uint8_t unknown000[0x58];
};

class PipboyLightEvent
{
public:
    bool unknown000;
    bool unknown001;
};

class BSTGlobalEvent
{
public:
    class KillSDMEventSource
    {
    };

    template<class TEvent> class EventSource
    {
    public:
        EventSource(KillSDMEventSource* pSource);
        uint8_t unknown000[0x10];
        BSTEventSource<TEvent> unknown010;
    };

    uint8_t unknown000[0x10];
    KillSDMEventSource unknown010;
};

class ShadowSceneNode
{
public:
    void RemoveLight(const NiPointer<BSLight>& spLight);
};

namespace PowerArmor
{
    BGSKeyword* GetPipboyLightOverrideKeyword();
    TESObjectLIGH* GetPipboyLightOverride();
    bool QActorInPowerArmor(const Actor& actor);
}

int FUN_140ed5140(NiAVObject* pObject, const void* pLambda); // BSVisit::TraverseScenegraphNodes (src: PDB 1.10.155)
int FUN_140ed4fc0(NiAVObject* pObject, const void* pLambda); // BSVisit::TraverseScenegraphAVObjects (src: PDB 1.10.155)
void FUN_140ec7280(NiNode* pNode, bool abShow, bool abSkip); // EnableLightEffects (src: f4decomp symbol map)

extern bool DAT_145ac7ba9;
extern bool DAT_143796210;
extern float DAT_1438ca458;
extern float DAT_1438ca470;
extern float DAT_142c75d78;
extern float DAT_1438ca440;
extern float DAT_142c67568;
extern float DAT_142d458bc;
extern float DAT_142c89538;
extern float DAT_143796228;
extern float DAT_143796070;
extern ShadowSceneNode* DAT_146721b70;
extern BSTGlobalEvent::EventSource<PipboyLightEvent>* DAT_145a66340;
extern BSTGlobalEvent::EventSource<PipboyLightEvent> DAT_145a663b0;
extern BSTGlobalEvent* DAT_1458cec18;
extern TESDataHandler* DAT_1458cf080;
extern AddonListNode DAT_145fff100;

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    void ShowPipboyLight(bool abShow, bool abSkipEffects);
protected:
    void ShowHidePipboyFX(bool abShow);
public:
    uint8_t unknown008[0xb70];
    NiPointer<NiNode> sp1stPerson3D;
    uint8_t unknown0b80[0xb8];
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
    uint8_t unknown0c48[0x1c8];
};

// src: PC_PDB_2019 0x140eb9410
void PlayerCharacter::ShowPipboyLight(bool abShow, bool abSkipEffects)
{
    TESObjectLIGH* plightObj = 0;
    bool bDefaultLight; // Q14: marks the default light object, kept for the bytes (the PDB lists no such local)
    NiPointer<NiNode> spNode;
    bDefaultLight = false;
    NiAVObject* pObject3D = Get3D(false); // Q14: the player's third-person object, kept for the bytes (the PDB lists no such local)
    {
        TESObjectLIGH** ppLight = &plightObj;
        TESObjectLIGH* pFound = 0;
        NiPointer<NiNode> spFoundNode;
        auto traverseLambda = [&](NiAVObject* pObject2) -> int {
            if (pObject2)
            {
                AddonListNode* pNode = pObject2->unknownVirtual010();
                while (pNode && pNode != &DAT_145fff100)
                    pNode = pNode->unknown008;
                if (pNode)
                {
                    BGSAddonNode* pAddon = DAT_1458cf080->GetAddonNode(pObject2->unknown144);
                    if (pAddon)
                        pFound = pAddon->unknown0b8;
                    if (pFound && ((pFound->unknown154 >> 5) & 1))
                        spFoundNode = (NiNode*)pObject2;
                }
            }
            return pFound ? 1 : 0;
        };
        FUN_140ed5140(pObject3D, &traverseLambda);
        if (pFound && spFoundNode)
            *ppLight = pFound;
        spNode = spFoundNode;
    }
    if (abShow)
    {
        if (!spPipboyLight)
        {
            if (!spNode && !pObject3D)
            {
                DAT_145ac7ba9 = true;
            }
            else
            {
                if (!plightObj)
                {
                    if (WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword()))
                    {
                        plightObj = PowerArmor::GetPipboyLightOverride();
                    }
                    else
                    {
                        TESForm* pForm = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().unknown0bc8;
                        if (pForm && pForm->cFormType == 0x22) // kFormTypeLIGH
                            plightObj = (TESObjectLIGH*)pForm;
                        else
                            plightObj = 0;
                        bDefaultLight = true;
                    }
                }
                if (plightObj)
                {
                    if (DAT_143796210 && bDefaultLight)
                    {
                        float fScale = DAT_142c75d78;
                        float fBlue = DAT_1438ca458 * fScale;
                        float fGreen = DAT_1438ca470 * fScale;
                        float fRed = DAT_1438ca440 * fScale;
                        float fLength = fBlue * fBlue * DAT_142d458bc;
                        fLength += fRed * fRed * DAT_142c67568;
                        fLength += fGreen * fGreen * DAT_142c89538;
                        fLength = sqrtf(fLength);
                        fRed = (fRed - fLength) * DAT_143796228 + fLength;
                        fBlue = (fBlue - fLength) * DAT_143796228 + fLength;
                        fGreen = (fGreen - fLength) * DAT_143796228 + fLength;
                        if (fRed > fScale)
                            fRed = fScale;
                        else if (fRed < 0.0f)
                            fRed = 0.0f;
                        if (fBlue > fScale)
                            fBlue = fScale;
                        else if (fBlue < 0.0f)
                            fBlue = 0.0f;
                        if (fGreen > fScale)
                            fGreen = fScale;
                        else if (fGreen < 0.0f)
                            fGreen = 0.0f;
                        plightObj->unknown150 = (uint32_t)(((unsigned char)(int)fRed | ((unsigned short)(unsigned char)(int)fBlue << 8)) | ((uint32_t)(unsigned char)(int)fGreen << 16));
                    }
                    spNiPipboyLight = plightObj->GenDynamic(0, spNode ? (NiAVObject*)spNode : pObject3D, true, true, false, &spPipboyLight, DAT_143796070, false);
                    if (spPipboyLight && !Is3rdPersonVisible())
                    {
                        if (spNiPipboyLight && spNiPipboyLight->unknown028)
                            spNiPipboyLight->unknown028->DetachChild(spNiPipboyLight);
                    }
                }
                goto effects;
                }
            }
        }
    else if (spPipboyLight)
    {
        if (DAT_146721b70)
            DAT_146721b70->RemoveLight(spPipboyLight);
        if (spNiPipboyLight && spNiPipboyLight->unknown028)
            spNiPipboyLight->unknown028->DetachChild(spNiPipboyLight);
        spPipboyLight = 0;
        spNiPipboyLight = 0;
        goto effects;
    }
    goto notify;
effects:
    if (!abSkipEffects)
    {
        if (spNode)
        {
            auto traverseLambda2 = [&](NiAVObject* pObject) { pObject->unknown168(!abShow); };
            FUN_140ed4fc0(spNode.m_pObject, &traverseLambda2);
            if (!PowerArmor::QActorInPowerArmor(*this))
                ShowHidePipboyFX(false);
        }
        else if (!WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword()))
        {
            ShowHidePipboyFX(abShow);
        }
        else
        {
            NiAVObject* pObject = Get3D(false);
            if (pObject)
                FUN_140ec7280(pObject->IsNode(), abShow, false);
            if (sp1stPerson3D)
                FUN_140ec7280(sp1stPerson3D, abShow, false);
        }
    }
notify:
    ;
    PipboyLightEvent event;
    event.unknown000 = spPipboyLight ? true : false;
    event.unknown001 = true;
    if (!DAT_145a66340)
        DAT_145a66340 = new (&DAT_145a663b0) BSTGlobalEvent::EventSource<PipboyLightEvent>(&DAT_1458cec18->unknown010);
    DAT_145a66340->unknown010.Notify(event);
}
}   // namespace f4m_140eb9410
