// src/f4staging/f4blk_140df0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140df6c50
namespace f4m_140df6c50 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct Modifiers {
    float GetSum() const;
    float fModifiers[3];
};

class ActorValueInfo {
public:
    float ClampActorValue(float afValue) const;
    bool GetCached() const { return ((uFlags >> 4) & 1) != 0; }
    bool GetClamped() const { return ((uFlags >> 6) & 1) != 0; }
    char cPad[0x16c];
    unsigned int uFlags;
};

class CachedValues {
public:
    bool GetCachedActorValue(const ActorValueInfo& arInfo, float& arValue);
    void SetCachedActorValue(const ActorValueInfo& arInfo, float afValue);
};

class AIProcess {
public:
    char cPad[0x58];
    CachedValues* GetCachedValues() const { return pCachedValues; }
    CachedValues* pCachedValues;
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
    char cPad[0x38];
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    char cPad[0x50];
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& arInfo) const;
public:
    char cPad2[0x300 - 0x60];
    AIProcess* pCurrentProcess;
    char cPad3[0x338 - 0x308];
    ActorValueStorage AVStorage;
};

// src: PC_PDB_2019 0x140df6c50
float Actor::GetActorValue(const ActorValueInfo& arInfo) const
{
    bool bUseCache = arInfo.GetCached() && pCurrentProcess && pCurrentProcess->pCachedValues;
    float fcachedValue = 0.0f;
    float fValue = 0.0f;
    if (bUseCache && pCurrentProcess->GetCachedValues()->GetCachedActorValue(arInfo, fcachedValue)) {
        fValue = fcachedValue;
    } else {
        MemoryContextScope kScope(0x65);
        const Actor* pActor = this;
        float fBase = pActor->GetBaseActorValue(arInfo);
        const Modifiers* pModifiers = pActor->GetLocalModifiers(arInfo);
        if (!pModifiers)
            pModifiers = pActor->AVStorage.GetModifiers(arInfo);
        if (pModifiers)
            fValue = pModifiers->GetSum();
        fValue += fBase;
        if (bUseCache)
            pCurrentProcess->pCachedValues->SetCachedActorValue(arInfo, fValue);
    }
    if (arInfo.GetClamped())
        return arInfo.ClampActorValue(fValue);
    return fValue;
}
}   // namespace f4m_140df6c50
